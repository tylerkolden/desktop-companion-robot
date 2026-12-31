// Dog: the whole robot in one program. Moods (faces), poses (stand, sit, bow, lie), tricks
// (shake, scratch, pee, walk) matching the Puppy V2 3D viewer, tail wag, tilt/roll/heading,
// pat / pick-up / tip-over reactions from the MPU6050, per-leg calibration saved in flash.
// Servo outputs are OFF at boot. Nothing moves until "motors on"; arming expires after 5 minutes.
// Wiring: XIAO D4=SDA (GPIO6), D5=SCL (GPIO7). PCA9685 0x40 (connectors: FL 0, FR 1, BL 2, BR 3, tail 4; see PCA_PIN),
// SSD1306 0x3C/0x3D, MPU6050 0x68/0x69. Compiled only until tested on the robot.
//
// How the program is laid out (Arduino joins Dog.ino, then Web.ino, into one program):
//   calibration  load/save each leg's numbers (see DogLogic.h for what they mean)
//   face         draws the current mood's animation on the OLED
//   motion       poses ramp every leg from where it is to the target; tricks animate on top of a
//                base pose; the tail wags. tickMotion() runs every 20ms and writes all servos.
//   moods        change the face and, when motors are on, run that mood's pose/trick/wag
//   sensors      MPU6050 sample every 50ms -> tilt, heading, and pat/turn/tip-over reactions
//   commands     the same words work in the USB monitor and from the phone page (/cmd)
// Safety: outputs start full-off; nothing moves until 'motors on' (5-minute limit); 'stop' and
// faults turn every output off; the phone page must check in every 4s or motors turn off.
#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include <Preferences.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_PWMServoDriver.h>
#include <driver/gpio.h>
#include "FaceArt.h"
#include "DogLogic.h"

using namespace dog;
using lesson::FACE_SEQUENCE; using lesson::FACE_BITMAPS; using lesson::FACE_FRAME_MS; using lesson::faceName;

Adafruit_MPU6050 imu;
Adafruit_SSD1306 display(128,64,&Wire,-1,400000,100000);
Adafruit_PWMServoDriver driver(0x40,Wire);
Preferences store;

bool imuReady=false, displayReady=false, driverReady=false;
uint8_t imuAddress=0, displayAddress=0;
Cal cal[CHANNELS];

// Motion state
bool armed=false; uint32_t armedAt=0;
bool outputsLive=false;                  // pulses are being sent (false = all outputs full-off)
int fromDeg[CHANNELS]={0}, toDeg[CHANNELS]={0}, nowDeg[CHANNELS]={0};
uint32_t moveStart=0, moveMs=0; bool moving=false;
bool waking=false; uint32_t wakeStart=0;   // first move after arming: servos get power one at a time
bool wagging=false, wagAfterMove=false; uint32_t wagStart=0;
uint32_t lastServo=0, lastMotionEnd=0;
int pose=-1;
int trick=T_NONE; uint32_t trickStart=0; bool trickWaits=false;

// Battery guard (see DogLogic.h). On wall power or USB only, the sense pin reads about 0 = Absent.
Battery battery=Battery::Absent; int batteryMillivolts=0; uint32_t lastBattery=0;
uint8_t batteryCount=0;      // readings in a row that disagree with 'battery'
bool senseFitted=true;       // false: nothing is wired to D1, so the pin's reading means nothing
bool batteryIgnored=false;   // 'battery ignore on': for a dog with no sense wire whose pin floats high

// Behaviour state
int mood=AWAKE; bool reactions=true;
uint32_t lastAttention=0, lastReaction=0, tipSince=0; bool tipped=false, sleeping=false;
float ax=0,ay=0,az=0,gx=0,gy=0,gz=0,temp=0; uint32_t lastSample=0, lastHealth=0;
// Orientation: tiltX/tiltY from gravity (degrees, smoothed). Heading is the gyro's vertical
// rate added up over time: there is no compass, so it drifts and is relative to 'heading zero'.
float tiltX=0, tiltY=0, heading=0, gzBias=0; uint32_t lastOrient=0;
bool streaming=false; uint32_t streamStart=0, lastStream=0;

// Face animation
uint32_t faceStarted=0, lastFrame=0; int shownFrame=-1;

char line[64]; size_t used=0; bool overflow=false;
char lastEvent[160]="";
extern bool armedByWeb;   // defined in Web.ino
extern int swingCh;       // Web.ino calibration swing, cancelled by any pose
void webBegin(); void webTick(uint32_t now); bool wifiCommand(int n, char **tok);   // Web.ino
bool batteryAllowsMotion(bool quiet); const char *batteryCode();                    // used by Web.ino
void setEvent(const char *e) { strncpy(lastEvent,e,sizeof lastEvent-1); lastEvent[sizeof lastEvent-1]=0; }

bool probe(uint8_t a) { Wire.beginTransmission(a); return Wire.endTransmission()==0; }

// Full-off on all 16 PCA9685 outputs: servos get no pulse at all and go limp.
bool allOff() {
  bool ok=true;
  if(driverReady) for(int ch=0;ch<16;ch++) if(driver.setPWM(ch,0,4096)!=0) ok=false;
  if(!ok) { driverReady=false; Serial.println("[FAULT] Output-off write failed. Unplug servo power."); }
  outputsLive=false;
  return ok;
}
// Emergency/normal stop: disarm, cancel every move and trick, outputs off, say why.
void halt(const char *why) {
  armed=moving=wagging=wagAfterMove=false; pose=-1; trick=T_NONE;
  allOff();
  if(why) { Serial.println(why); setEvent(why); }
}

// ---------- calibration ----------
// Read each channel's calibration from flash; anything invalid falls back to the default.
void loadCal() {
  store.begin("dogcal",true);
  for(int ch=0;ch<CHANNELS;ch++) {
    Cal c=defaultCal(ch);
    char k[8];
    snprintf(k,sizeof k,"c%d",ch); c.center=store.getInt(k,c.center);
    snprintf(k,sizeof k,"d%d",ch); c.dir=store.getInt(k,c.dir);
    snprintf(k,sizeof k,"n%d",ch); c.minDeg=store.getInt(k,c.minDeg);
    snprintf(k,sizeof k,"x%d",ch); c.maxDeg=store.getInt(k,c.maxDeg);
    snprintf(k,sizeof k,"a%d",ch); c.lo=store.getInt(k,c.lo);        // pulse ends (added 2026-12-10;
    snprintf(k,sizeof k,"b%d",ch); c.hi=store.getInt(k,c.hi);        // older saves get 500/2500)
    // Earlier builds saved +/-40 for every leg; upgrade those to the new full default.
    if(ch!=TAIL && c.minDeg==-OLD_DEFAULT_LEG_DEG && c.maxDeg==OLD_DEFAULT_LEG_DEG) { c.minDeg=-DEFAULT_LEG_DEG; c.maxDeg=DEFAULT_LEG_DEG; }
    cal[ch]=validCal(ch,c) ? c : defaultCal(ch);
  }
  batteryIgnored=store.getBool("bi",false);
  store.end();
}
// Write every channel's calibration to flash (survives power-off and new uploads).
bool saveCal() {
  if(!store.begin("dogcal",false)) return false;
  for(int ch=0;ch<CHANNELS;ch++) {
    char k[8];
    snprintf(k,sizeof k,"c%d",ch); store.putInt(k,cal[ch].center);
    snprintf(k,sizeof k,"d%d",ch); store.putInt(k,cal[ch].dir);
    snprintf(k,sizeof k,"n%d",ch); store.putInt(k,cal[ch].minDeg);
    snprintf(k,sizeof k,"x%d",ch); store.putInt(k,cal[ch].maxDeg);
    snprintf(k,sizeof k,"a%d",ch); store.putInt(k,cal[ch].lo);
    snprintf(k,sizeof k,"b%d",ch); store.putInt(k,cal[ch].hi);
  }
  store.end(); return true;
}
const char *channelName(int ch) {
  static const char *n[]={"front-left","front-right","back-left","back-right","tail"};
  return ch>=0 && ch<CHANNELS ? n[ch] : "?";
}
void showCal() {
  Serial.println("Calibration (saved in flash; 'cal save' to keep changes):");
  for(int ch=0;ch<CHANNELS;ch++)
    Serial.printf("  %d %-11s center %4dus  dir %+d  ends %4d..%4dus  limits %+3d..%+3d deg  reach %+3d..%+3d deg\n",ch,channelName(ch),
      cal[ch].center,cal[ch].dir,cal[ch].lo,cal[ch].hi,cal[ch].minDeg,cal[ch].maxDeg,reachLow(cal[ch]),reachHigh(cal[ch]));
  Serial.println("  reach = how far the leg can really go from its straight-down point (500-2500us pulses).");
}

// ---------- face ----------
void renderFace(int frame) {
  if(!displayReady) return;
  display.clearDisplay();
  const uint16_t index=pgm_read_word(&FACE_SEQUENCE[mood][frame]);
  display.drawBitmap(0,0,FACE_BITMAPS[index],128,64,SSD1306_WHITE);
  display.display();
  shownFrame=frame;
}
void animateFace(uint32_t now) {
  if(!displayReady || !lesson::finished(now,lastFrame,FACE_FRAME_MS)) return;
  lastFrame=now;
  const int next=lesson::faceFrame(lesson::elapsed(now,faceStarted));
  if(next!=shownFrame) renderFace(next);
}

// ---------- motion ----------
// Send nowDeg[] to all five servos, converted through each channel's calibration.
void writeServos() {
  if(!driverReady) return;
  if(waking && lesson::finished(millis(),wakeStart,CHANNELS*WAKE_STEP_MS)) waking=false;
  for(int ch=0;ch<CHANNELS;ch++) {
    if(waking && !lesson::finished(millis(),wakeStart,ch*WAKE_STEP_MS)) continue;   // not this one's turn yet
    if(driver.setPWM(PCA_PIN[ch],0,ticksFor(pulseFor(cal[ch],nowDeg[ch])))!=0) { driverReady=false; halt("[FAULT] Servo write failed. Unplug servo power."); return; }
  }
  outputsLive=true;
}
// ---------- battery ----------
const char *batteryName() {
  if(batteryIgnored) return "check off (battery ignore on)";
  if(!senseFitted) return "no battery sense wire on D1";
  return battery==Battery::Ok ? "OK" : battery==Battery::Low ? "LOW - charge me"
       : battery==Battery::Empty ? "EMPTY - switch off and charge" : "no battery switched on (wall or USB power)";
}
const char *batteryCode() {   // short word for the phone page and ground station
  return batteryIgnored ? "ignored" : battery==Battery::Ok ? "ok" : battery==Battery::Low ? "low" : battery==Battery::Empty ? "empty" : "none";
}
int readBatteryMv() {   // average 8 readings; the divider halves the cell voltage
  uint32_t sum=0;
  for(int i=0;i<8;i++) sum+=analogReadMilliVolts(BATTERY_PIN);
  return batteryMv(static_cast<int>(sum/8));
}
void showBattery() {
  Serial.printf("Battery: %d mV | %s\n",batteryMillivolts,batteryName());
  Serial.println("Full is about 4200 mV. Under 3300 mV for 2 s no new movement starts; under 3000 mV for 0.5 s every output stops.");
}
// Low or Empty refuses new movement (the phone page shows why). Wall power reads as no battery.
bool batteryAllowsMotion(bool quiet) {
  if(batteryIgnored || motionAllowed(battery)) return true;
  char e[120]; snprintf(e,sizeof e,"Battery %s (%d mV): nothing will move. Switch off and charge the battery.",battery==Battery::Low ? "LOW" : "EMPTY",batteryMillivolts);
  if(!quiet) Serial.println(e);
  setEvent(e); return false;
}
// At boot: is the divider really wired to D1? A bare pin floats and can read anything. The chip's own weak
// pull-down drags a bare pin to 0, but the two 100k resistors still hold it at 0.4V or more on any live cell.
// If this test cannot tell, the answer is "fitted", so the guard stays on.
void checkSenseWire() {
  if(readBatteryMv()<BATTERY_ABSENT_MV) { senseFitted=true; return; }
  gpio_pulldown_en(static_cast<gpio_num_t>(BATTERY_PIN)); delay(20);
  const int pulled=analogReadMilliVolts(BATTERY_PIN);
  gpio_pulldown_dis(static_cast<gpio_num_t>(BATTERY_PIN)); delay(40);
  senseFitted=pulled>=SENSE_FITTED_MV;
}
// Every 100ms: read the cell. A new state counts only after several readings in a row agree, so one motor
// start or Wi-Fi burst can't stop the dog. Empty for half a second (also a bad jam) stops every output.
void tickBattery(uint32_t now) {
  if(!senseFitted || !lesson::finished(now,lastBattery,BATTERY_READ_MS)) return;
  lastBattery=now;
  batteryMillivolts=readBatteryMv();
  const Battery next=batteryState(battery,batteryMillivolts);
  if(next==battery) { batteryCount=0; return; }
  if(++batteryCount<batteryReadings(next)) return;
  batteryCount=0;
  battery=next;
  Serial.printf("Battery now %s (%d mV)\n",batteryName(),batteryMillivolts);
  if(batteryIgnored) return;
  if(battery==Battery::Empty && (armed || outputsLive)) halt("[STOP] Battery empty: all servo outputs off. Switch the dog off and charge it.");
  else if(battery==Battery::Low) setEvent("Battery low: the current move finishes, then nothing new starts. Charge soon.");
}
// Movement needs 'motors on' and a working servo driver.
bool canMove(bool quiet=false) {
  if(!armed) { if(!quiet) Serial.println("Motors are off. Type 'motors on' first (face changes still work)."); setEvent("Motors are off. Press Motors on first."); return false; }
  if(!driverReady) { if(!quiet) Serial.println("Servo driver not ready. Type status."); setEvent("Servo driver not answering: check its wires, then restart."); return false; }
  if(!batteryAllowsMotion(quiet)) return false;
  return true;
}
// Leg targets for a pose. Each leg is clamped to what it can reach; left and right legs of a
// pair are then matched to the smaller angle so the dog stays level. Returns true if clamped.
bool legTargets(const int *want, int *out) {
  bool clamped=false;
  for(int ch=0;ch<4;ch++) { out[ch]=reachDeg(cal[ch],want[ch]); if(out[ch]!=want[ch]) clamped=true; }
  for(int a=0;a<4;a+=2) {
    const int l=out[a], r=out[a+1];
    if(want[a]==want[a+1] && l!=r) { const int m=abs(l)<abs(r) ? l : r; out[a]=out[a+1]=m; }
  }
  return clamped;
}
bool goPose(int p, bool quiet=false) {
  if(!canMove(quiet)) return false;
  int tgt[4]; const bool clamped=legTargets(POSE_DEG[p],tgt);
  for(int ch=0;ch<CHANNELS;ch++) { fromDeg[ch]=nowDeg[ch]; toDeg[ch]=ch<4 ? tgt[ch] : 0; }
  // First move after arming: positions are unknown, so the servos go there at their own speed.
  // They start 150ms apart, so five motors never draw their starting current together.
  moveMs=outputsLive ? (p==LIE ? LIE_RAMP_MS : POSE_RAMP_MS) : CHANNELS*WAKE_STEP_MS;
  moveStart=millis();
  if(!outputsLive) { waking=true; wakeStart=moveStart; for(int ch=0;ch<CHANNELS;ch++) fromDeg[ch]=toDeg[ch]; } moving=true; wagging=wagAfterMove=false; swingCh=-1; pose=p; trick=T_NONE;
  Serial.printf("Pose: %s%s%s\n",poseName(p),outputsLive ? "" : " (first move: servos jump to it)",clamped ? " - a leg can't reach the full angle" : "");
  if(clamped) {
    char e[120]; snprintf(e,sizeof e,"%s: legs at %d/%d/%d/%d deg (a leg can't reach the full angle).",poseName(p),tgt[0],tgt[1],tgt[2],tgt[3]);
    setEvent(e);
  }
  return true;
}
bool startTrick(int t, bool quiet=false) {
  if(t<=T_NONE || t>=TRICK_COUNT) return false;
  if(!goPose(TRICK_PLAN[t].base,quiet)) return false;
  trick=t; trickWaits=true;   // starts when the base pose is reached
  Serial.printf("Trick: %s\n",trickName(t));
  char e[80]; snprintf(e,sizeof e,"Trick %s (untested on the real dog: watch it).",trickName(t)); setEvent(e);
  return true;
}
// One trick frame: legs = base pose + an offset that fades in and out over TRICK_RAMP_MS.
void trickFrame(uint32_t t) {
  const uint32_t dur=TRICK_PLAN[trick].ms;
  float env=1;
  if(t<TRICK_RAMP_MS) env=float(t)/TRICK_RAMP_MS;
  if(t+TRICK_RAMP_MS>dur) env=t>=dur ? 0 : float(dur-t)/TRICK_RAMP_MS;
  int off[4]={0,0,0,0};
  const float ph=2*PI*t;
  if(trick==T_SHAKE) off[0]=SHAKE_LIFT+int(SHAKE_WAVE*sinf(ph/SHAKE_PERIOD_MS));
  if(trick==T_SCRATCH) off[2]=SCRATCH_LIFT-toDeg[2]+int(SCRATCH_KICK*sinf(ph/SCRATCH_PERIOD_MS));
  if(trick==T_PEE) off[2]=PEE_LIFT-toDeg[2];
  if(trick==T_WALK) { const int a=int(WALK_SWING*sinf(ph/WALK_PERIOD_MS)); off[0]=a; off[3]=a; off[1]=-a; off[2]=-a; }
  for(int ch=0;ch<4;ch++) nowDeg[ch]=reachDeg(cal[ch],toDeg[ch]+int(env*off[ch]));
}
// Wag the tail a few times (the tail is channel 4).
bool startWag(bool quiet=false) {
  if(!canMove(quiet)) return false;
  if(!outputsLive) { if(!quiet) Serial.println("Choose a pose first (stand), then wag."); return false; }
  wagging=true; wagStart=millis();
  if(!quiet) Serial.println("Wagging.");
  return true;
}
// Every 20ms: advance the current pose ramp, trick or wag and write the servos.
// Also ends the 5-minute arming window.
void tickMotion(uint32_t now) {
  if(armed && lesson::finished(now,armedAt,ARM_MS)) { halt("Motors off: the 5-minute arming ended. Type 'motors on' to continue."); return; }
  if(!armed || !lesson::finished(now,lastServo,20)) return;
  lastServo=now;
  bool active=false;
  if(moving) {
    const uint32_t age=lesson::elapsed(now,moveStart);
    for(int ch=0;ch<CHANNELS;ch++) nowDeg[ch]= age>=moveMs ? toDeg[ch] : ramp(fromDeg[ch],toDeg[ch],age,moveMs);
    if(age>=moveMs) { moving=false; if(wagAfterMove) { wagAfterMove=false; wagging=true; wagStart=now; } if(trickWaits) { trickWaits=false; trickStart=now; } }
    active=true;
  } else if(trick!=T_NONE && !trickWaits) {
    const uint32_t t=lesson::elapsed(now,trickStart);
    trickFrame(t);
    if(t>=TRICK_PLAN[trick].ms) { trick=T_NONE; setEvent("Trick done."); }
    active=true;
  }
  if(wagging) {
    const uint32_t into=lesson::elapsed(now,wagStart);
    nowDeg[TAIL]=tailWag(into);
    if(into>=WAG_MS) wagging=false;
    active=true;
  }
  if(active) { writeServos(); lastMotionEnd=now; }
}

// ---------- moods ----------
// Change the face; if 'move' and motors are on, also run the mood's pose/trick/wag (DogLogic MOOD_PLAN).
void setMood(int m, bool move, const char *reason) {
  mood=m; faceStarted=lastFrame=millis(); renderFace(0);
  sleeping=(m==SLEEPY);
  Serial.printf("Mood: %s%s%s\n",faceName(m),reason ? " - " : "",reason ? reason : "");
  char e[96]; snprintf(e,sizeof e,"Mood %s%s%s",faceName(m),reason ? ": " : "",reason ? reason : ""); setEvent(e);
  if(move && armed) {
    if(MOOD_PLAN[m].trick!=T_NONE) startTrick(MOOD_PLAN[m].trick,true);
    else if(MOOD_PLAN[m].pose>=0) goPose(MOOD_PLAN[m].pose,true);
    if(MOOD_PLAN[m].wag) { if(moving) wagAfterMove=true; else if(outputsLive) { wagging=true; wagStart=millis(); } }
  }
}

// ---------- sensors ----------
uint32_t lastImuRetry=0;
// Set up the motion sensor. Called at boot, and every 2s while it is missing (e.g. after a loose wire).
void startImu(bool retry) {
  imuAddress=probe(0x68) ? 0x68 : probe(0x69) ? 0x69 : 0;
  imuReady=imuAddress && imu.begin(imuAddress,&Wire);
  if(!imuReady) return;
  imu.setAccelerometerRange(MPU6050_RANGE_8_G); imu.setGyroRange(MPU6050_RANGE_500_DEG); imu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  tipSince=0; tipped=false; lastReaction=millis();
  if(retry) { Serial.println("[OK] Motion sensor is back."); setEvent("Motion sensor is back."); }
}
// Read the MPU6050 once: acceleration (m/s2), rotation (deg/s), chip temperature.
// Also updates tilt (from gravity) and heading (added-up gyro turning).
bool sample() {
  if(!imuReady) return false;
  sensors_event_t a,g,t;
  if(!imu.getEvent(&a,&g,&t)) { imuReady=false; Serial.println("[FAULT] Motion sensor stopped answering."); return false; }
  ax=a.acceleration.x; ay=a.acceleration.y; az=a.acceleration.z;
  gx=lesson::degreesPerSecond(g.gyro.x); gy=lesson::degreesPerSecond(g.gyro.y); gz=lesson::degreesPerSecond(g.gyro.z);
  temp=t.temperature;
  if(isfinite(ax)&&isfinite(ay)&&isfinite(az)&&isfinite(gz)) {
    const uint32_t now=millis(); const float dt=lastOrient ? lesson::elapsed(now,lastOrient)/1000.0f : 0; lastOrient=now;
    // The sensor reads about -9.8 on Z when the dog is upright (its Z axis points down).
    const float x=atan2f(ax,-az)*180/PI, y=atan2f(ay,-az)*180/PI;
    tiltX+=0.25f*(x-tiltX); tiltY+=0.25f*(y-tiltY);
    const bool still=fabsf(gz-gzBias)<2.0f && !moving && trick==T_NONE;
    if(still) gzBias+=0.02f*(gz-gzBias);                 // learn the gyro's resting offset
    const float rate=gz-gzBias;
    if(fabsf(rate)>1.0f && dt<0.5f) heading-=rate*dt;    // minus: Z points down, so this is turning left/right
    while(heading>180) heading-=360; while(heading<-180) heading+=360;
  }
  return isfinite(ax)&&isfinite(ay)&&isfinite(az)&&isfinite(gx)&&isfinite(gy)&&isfinite(gz);
}
// Touch reactions from the motion sensor: tip-over stop, pat = happy, pick-up = surprised,
// 2 minutes alone = sleepy. Pats and turns are ignored while the dog's own legs move.
void react(uint32_t now) {
  if(!reactions || !imuReady) return;
  // Tip-over: gravity has left the sensor's Z axis (sensor assumed flat in the body). Always stops motors.
  const bool sideways=fabsf(az)<GRAVITY*0.5f;
  if(sideways) { if(!tipSince) tipSince=now; } else { tipSince=0; tipped=false; }
  if(tipSince && !tipped && lesson::finished(now,tipSince,TIP_MS)) {
    tipped=true;
    if(armed) halt("TIPPED OVER: motors off. Set the dog upright, then 'motors on'.");
    setMood(SURPRISED,false,"tipped over");
    lastAttention=lastReaction=now; return;
  }
  // The dog's own servos shake the sensor: ignore pats and turns while moving and just after.
  if(moving || wagging || trick!=T_NONE || !lesson::finished(now,lastMotionEnd,QUIET_AFTER_MOVE_MS)) return;
  if(!lesson::finished(now,lastReaction,REACT_GAP_MS)) return;
  const float jolt=fabsf(sqrtf(ax*ax+ay*ay+az*az)-GRAVITY);
  const float turn=fmaxf(fmaxf(fabsf(gx),fabsf(gy)),fabsf(gz));
  if(turn>TURN_RATE) { lastAttention=lastReaction=now; setMood(SURPRISED,false,"picked up / turned"); return; }
  if(jolt>PAT_JOLT) { lastAttention=lastReaction=now; setMood(HAPPY,true,"pat"); return; }
  if(!sleeping && lesson::finished(now,lastAttention,IDLE_SLEEP_MS)) { setMood(SLEEPY,true,"no attention for 2 minutes"); }
}

// ---------- reports ----------
void status() {
  Serial.println("\nDOG status");
  Serial.printf("%s MPU6050 at 0x%02X\n",imuReady ? "[OK]" : "[X]",imuAddress ? imuAddress : 0x68);
  Serial.printf("%s OLED at 0x%02X\n",displayReady ? "[OK]" : "[X]",displayAddress ? displayAddress : 0x3C);
  Serial.printf("%s PCA9685 at 0x40\n",driverReady ? "[OK]" : "[X]");
  Serial.printf("Mood: %s | pose: %s | trick: %s | reactions: %s\n",faceName(mood),poseName(pose),trickName(trick),reactions ? "on" : "off");
  Serial.printf("Tilt X %.0f deg, tilt Y %.0f deg, heading %.0f deg (relative; drifts)\n",tiltX,tiltY,heading);
  if(armed) Serial.printf("Motors: ON, %lu s left | moving: %s | wagging: %s\n",
    static_cast<unsigned long>((ARM_MS-lesson::elapsed(millis(),armedAt))/1000),moving ? "yes" : "no",wagging ? "yes" : "no");
  else Serial.println("Motors: OFF (all outputs full-off)");
  Serial.printf("%s Battery %d mV - %s\n",batteryIgnored || motionAllowed(battery) ? "[OK]" : "[!!]",batteryMillivolts,batteryName());
}
void state() {   // one machine-readable line for a future phone/PC remote
  Serial.printf("{\"mood\":\"%s\",\"pose\":\"%s\",\"armed\":%s,\"moving\":%s,\"ax\":%.2f,\"ay\":%.2f,\"az\":%.2f,\"temp\":%.1f}\n",
    faceName(mood),poseName(pose),armed ? "true" : "false",(moving||wagging) ? "true" : "false",ax,ay,az,temp);
}
void readRow(bool header) {
  if(!sample()) { Serial.println("[X] Motion sensor not ready."); return; }
  if(header) Serial.printf("%10s %7s %7s %7s %7s %7s %7s %7s\n","TIME_MS","AX","AY","AZ","GX","GY","GZ","TEMP_C");
  Serial.printf("%10lu %7.2f %7.2f %7.2f %7.2f %7.2f %7.2f %7.2f\n",static_cast<unsigned long>(millis()),ax,ay,az,gx,gy,gz,temp);
}
void help() {
  Serial.println("\nDOG -- type one command, then Enter");
  Serial.println("Moods : awake | happy | sleepy | curious | surprised | cool | cheeky");
  Serial.println("        (face always changes; the body follows only while motors are on)");
  Serial.println("Motors: motors on (5 min, then off by itself) | motors off | stop");
  Serial.println("Poses : stand | sit | bow | lie | wag     Tricks: shake | scratch | pee | walk");
  Serial.println("Sensor: heading zero (sets the current direction as 0)");
  Serial.println("Info  : status | state | read | start (sensor rows 60s) | scan | cal | battery");
  Serial.println("Setup : reactions on|off | cal <ch> center <us> | cal <ch> dir <1|-1>");
  Serial.println("        cal <ch> ends <lo> <hi> (400-2600us) | cal <ch> limits <min> <max>");
  Serial.println("        cal save | cal reset   (ch 0-3 legs, 4 tail)");
  Serial.println("        battery ignore on|off (only if no battery sense wire is fitted and the pin misreads)");
  Serial.println("Phone : wifi (hotspot name and address; the hotspot is open)");
  Serial.println("stop turns every servo output off. It is not a power switch: unplug servo power to be sure.");
}

// ---------- commands ----------
// One text command from USB or the phone. Words are split on spaces: op, then arguments.
void command(char *cmd) {
  lastAttention=millis();
  char *tok[5]; int n=0;
  for(char *p=strtok(cmd," "); p && n<5; p=strtok(nullptr," ")) tok[n++]=p;
  if(!n) return;
  const char *op=tok[0];
  if(!strcmp(op,"stop") || (!strcmp(op,"motors") && n==2 && !strcmp(tok[1],"off"))) { streaming=false; halt("Stopped: all servo outputs off."); return; }
  if(!strcmp(op,"help")) { help(); return; }
  if(wifiCommand(n,tok)) return;
  if(!strcmp(op,"status")) { status(); return; }
  if(!strcmp(op,"state")) { sample(); state(); return; }
  if(!strcmp(op,"read")) { readRow(true); return; }
  if(!strcmp(op,"start")) { streaming=true; streamStart=lastStream=millis(); readRow(true); return; }
  if(!strcmp(op,"scan")) {
    halt(nullptr); streaming=false; Serial.println("Fresh scan (motors off):");
    for(uint8_t a=1;a<127;a++) if(probe(a)) Serial.printf("  0x%02X answered\n",a);
    return;
  }
  if(!strcmp(op,"motors") && n==2 && !strcmp(tok[1],"on")) {
    // Refusals are also sent to the phone page (setEvent), so a button press never fails silently.
    if(!driverReady || !probe(0x40)) { Serial.println("Servo driver not answering; motors stay off."); setEvent("Motors stay off: servo driver not answering."); return; }
    if(!batteryAllowsMotion(false)) return;
    if(tipped) { Serial.println("The dog looks tipped over. Set it upright first."); setEvent("Motors stay off: the dog looks tipped over. Set it upright, or turn touch reactions off."); return; }
    armed=true; armedAt=millis(); armedByWeb=false;
    setEvent("Motors armed for 5 minutes. Pick a pose or mood.");
    Serial.println("Motors ARMED for 5 minutes. Nothing moves until you pick a pose or mood. stop = all off.");
    return;
  }
  if(!strcmp(op,"battery") && n==1) { batteryMillivolts=readBatteryMv(); showBattery(); return; }
  if(!strcmp(op,"battery") && n==3 && !strcmp(tok[1],"ignore") && (!strcmp(tok[2],"on") || !strcmp(tok[2],"off"))) {
    // Only for a dog with no battery sense wire whose pin reads a false voltage. Saved in flash.
    batteryIgnored=!strcmp(tok[2],"on");
    if(store.begin("dogcal",false)) { store.putBool("bi",batteryIgnored); store.end(); }
    Serial.printf("Battery check %s (saved).%s\n",batteryIgnored ? "OFF" : "ON",batteryIgnored ? " Turn it back on before running on the battery." : "");
    return;
  }
  if(!strcmp(op,"reactions") && n==2) { reactions=!strcmp(tok[1],"on"); if(!reactions) { tipped=false; tipSince=0; } Serial.printf("Reactions %s.\n",reactions ? "on" : "off"); return; }
  if(!strcmp(op,"stand")) { goPose(STAND); return; }
  if(!strcmp(op,"sit")) { goPose(SIT); return; }
  if(!strcmp(op,"bow")) { goPose(BOW); return; }
  if(!strcmp(op,"lie")) { goPose(LIE); return; }
  if(!strcmp(op,"lean")) { goPose(LEAN); return; }
  if(!strcmp(op,"wag")) { startWag(); return; }
  if(!strcmp(op,"shake")) { startTrick(T_SHAKE); return; }
  if(!strcmp(op,"scratch")) { startTrick(T_SCRATCH); return; }
  if(!strcmp(op,"pee")) { startTrick(T_PEE); return; }
  if(!strcmp(op,"walk")) { startTrick(T_WALK); return; }
  if(!strcmp(op,"heading") && n==2 && !strcmp(tok[1],"zero")) { heading=0; setEvent("Heading set to 0."); Serial.println("Heading set to 0."); return; }
  const char *moods[MOOD_COUNT]={"awake","happy","sleepy","curious","surprised","cool","cheeky"};
  for(int m=0;m<MOOD_COUNT;m++) if(!strcmp(op,moods[m]) || (m==SLEEPY && !strcmp(op,"sleep"))) { setMood(m,true,nullptr); return; }
  if(!strcmp(op,"cal")) {
    if(n==1) { showCal(); return; }
    if(n==2 && !strcmp(tok[1],"save")) { Serial.println(saveCal() ? "Calibration saved." : "[X] Save failed."); return; }
    if(n==2 && !strcmp(tok[1],"reset")) { for(int ch=0;ch<CHANNELS;ch++) cal[ch]=defaultCal(ch); Serial.println("Defaults restored (not saved yet)."); showCal(); return; }
    if(armed) { Serial.println("Type 'motors off' before changing calibration."); return; }
    const int ch=atoi(tok[1]);
    if(ch<0 || ch>=CHANNELS || tok[1][0]<'0' || tok[1][0]>'9') { Serial.println("Channel must be 0-4."); return; }
    Cal c=cal[ch];
    if(n==4 && !strcmp(tok[2],"center")) c.center=atoi(tok[3]);
    else if(n==4 && !strcmp(tok[2],"dir")) c.dir=atoi(tok[3]);
    else if(n==5 && !strcmp(tok[2],"limits")) { c.minDeg=atoi(tok[3]); c.maxDeg=atoi(tok[4]); }
    else if(n==5 && !strcmp(tok[2],"ends")) { c.lo=atoi(tok[3]); c.hi=atoi(tok[4]); }
    else { Serial.println("Use: cal <ch> center <us> | dir <1|-1> | ends <lo> <hi> | limits <min> <max>"); return; }
    if(!validCal(ch,c)) { Serial.printf("Rejected: ends within %d-%dus and %dus apart, center between the ends, dir 1 or -1, limits within +/-%d and including 0.\n",
      PULSE_HARD_MIN,PULSE_HARD_MAX,MIN_SPAN_US,hardDeg(ch)); return; }
    cal[ch]=c; showCal(); return;
  }
  Serial.println("Unknown command. Type help.");
}

uint32_t lastDriverRetry=0;
void setup() {
  Serial.begin(115200);
  Wire.begin(6,7); Wire.setClock(100000); Wire.setTimeOut(25);
  driverReady=probe(0x40) && driver.begin();
  if(driverReady && allOff()) { driver.setPWMFreq(50); allOff(); }
  startImu(false);
  displayAddress=probe(0x3C) ? 0x3C : probe(0x3D) ? 0x3D : 0;
  displayReady=displayAddress && display.begin(SSD1306_SWITCHCAPVCC,displayAddress,true,false);
  loadCal();
  analogSetPinAttenuation(BATTERY_PIN,ADC_11db);   // the pin sees up to about 2.1V for a full cell
  checkSenseWire();
  batteryMillivolts=senseFitted ? readBatteryMv() : 0; battery=batteryState(Battery::Absent,batteryMillivolts);
  lastAttention=millis();
  setMood(AWAKE,false,"booted");
  webBegin();
  Serial.println("[BOOT] Dog program. Motors are OFF. Type help.");
  status();
}

void loop() {
  for(int budget=0;budget<64 && Serial.available();budget++) {
    const char c=Serial.read();
    if(c=='\r') continue;
    if(c=='\n') { if(!overflow) { line[used]=0; command(line); } else { halt("Input too long; motors off."); } used=0; overflow=false; }
    else if(!overflow) { if(used<sizeof(line)-1) line[used++]=c; else overflow=true; }
  }
  const uint32_t now=millis();
  if(armed && lesson::finished(now,lastHealth,250)) {
    lastHealth=now;
    if(!probe(0x40)) { driverReady=false; halt("[FAULT] Servo driver stopped answering: motors off."); }
  }
  // Servo driver missing (loose wire, or a power dip): look again every 2s. Until it answers its outputs
  // may still be pulsing, so the first thing it gets when it comes back is "all off".
  if(!driverReady && lesson::finished(now,lastDriverRetry,2000)) {
    lastDriverRetry=now;
    if(probe(0x40) && driver.begin()) { driverReady=true; if(allOff()) { driver.setPWMFreq(50); allOff(); setEvent("Servo driver is back. Motors are off."); } }
  }
  tickBattery(now);
  tickMotion(now);
  if(!imuReady && lesson::finished(now,lastImuRetry,2000)) { lastImuRetry=now; startImu(true); }
  if(lesson::finished(now,lastSample,50)) { lastSample=now; if(sample()) react(now); }
  if(streaming) {
    if(lesson::finished(now,streamStart,lesson::TEST_MS)) { streaming=false; Serial.println("DONE: 60 seconds of rows."); }
    else if(lesson::finished(now,lastStream,lesson::SAMPLE_MS)) { lastStream=now; readRow(false); }
  }
  webTick(now);
  animateFace(millis());   // not 'now': a mood set by the page just now would look 49 days old
}
