#pragma once
// Pure logic for the Dog program: poses, tricks, moods, per-leg calibration and safety clamps.
// Host-checkable with static_assert; nothing here is a physical measurement.
// Poses and tricks match the Puppy V2 3D viewer (robot-dog/puppy-3d-viewer.html): stand, sit,
// play bow, lie flat, shake hands, sit and scratch, pee, walk, wag. Tummy rub needs the dog to roll
// itself over, which hip-only legs cannot do, so it is not included.
#include <stdint.h>
#include "LessonLogic.h"
namespace dog {
using lesson::ramp;
constexpr int CHANNELS=5;                 // 0 FL, 1 FR, 2 BL, 3 BR legs; 4 tail (connectors: PCA_PIN)
constexpr int TAIL=lesson::DOG_TAIL_CHANNEL;
// Which PCA9685 connector each leg/tail is plugged into. Calibration stays with the LEG (0 FL,
// 1 FR, 2 BL, 3 BR, 4 tail), so moving a plug only needs this table changed.
// 2026-12-11: front left was tried on connector 5 and still did not move, so connector 0 is not the
// fault (the servo or its cable is); it is back on connector 0. Connector 5 is a known-good spare.
constexpr uint8_t PCA_PIN[5]={0,1,2,3,4};
static_assert(TAIL==4 && lesson::DOG_LEGS==4, "legs 0-3, tail 4");

// ===================== Calibration model (one per servo channel) =====================
// A servo is told where to go by a pulse 0.5-2.5 ms long, 50 times a second. Longer pulse = horn
// turns further one way. Each leg saves these numbers (Preferences "dogcal"):
//   center  pulse (us) at which the leg points straight down          -> angle 0
//   dir     +1 if a longer pulse swings the foot toward the head, else -1
//   lo, hi  shortest and longest pulse this leg may ever get (its "ends"). Default 500/2500us.
//           Widen them (down to 400, up to 2600) to get more travel from a servo that has it;
//           narrow them if the leg hits the body. They are the hard safety stops in software.
//   minDeg, maxDeg  angle limits; legs default to the full +/-90 the Puppy V2 CAD allows.
// Angle -> pulse:  pulse = center + dir * angle * US_PER_10_DEG/10, then clamped to [lo, hi].
// So how far a leg can turn each way ("reach") is set by how far center is from lo and hi:
// a leg with center 1500 and ends 500/2500 reaches 90 both ways; center 2100 only reaches ~36
// one way. Re-seating the leg one spline notch on its servo moves center back toward 1500.

// One-leg bench report 2026-11-27: 1000-2000us moved about +/-45 degrees, so about 11us per degree.
// Approximate; it is the same for every leg.
constexpr int US_PER_10_DEG=111;
constexpr int PULSE_HARD_MIN=400, PULSE_HARD_MAX=2600;   // no calibration may go past these
constexpr int PULSE_MIN=500, PULSE_MAX=2500;             // default ends
constexpr int MIN_SPAN_US=200;                           // ends at least this far apart
constexpr int HARD_LEG_DEG=90, HARD_TAIL_DEG=lesson::DOG_TAIL_MAX_DEG;
constexpr int DEFAULT_LEG_DEG=HARD_LEG_DEG, DEFAULT_TAIL_DEG=lesson::DOG_TAIL_MAX_DEG;
// Limits saved by earlier builds (+/-40) are upgraded to the new default when loaded.
constexpr int OLD_DEFAULT_LEG_DEG=40;

struct Cal { int center; int dir; int minDeg; int maxDeg; int lo; int hi; };
constexpr Cal defaultCal(int ch) {
  return ch==TAIL ? Cal{1500,1,-DEFAULT_TAIL_DEG,DEFAULT_TAIL_DEG,PULSE_MIN,PULSE_MAX}
                  : Cal{1500,1,-DEFAULT_LEG_DEG,DEFAULT_LEG_DEG,PULSE_MIN,PULSE_MAX};
}
constexpr int hardDeg(int ch) { return ch==TAIL ? HARD_TAIL_DEG : HARD_LEG_DEG; }
// A calibration is accepted only if: ends inside 400-2600 and 200us apart, straight-down point
// between the ends, direction +/-1, and angle limits that include 0 and stay within +/-90.
constexpr bool validCal(int ch, Cal c) {
  return c.lo>=PULSE_HARD_MIN && c.hi<=PULSE_HARD_MAX && c.hi-c.lo>=MIN_SPAN_US
    && c.center>=c.lo && c.center<=c.hi && (c.dir==1 || c.dir==-1)
    && c.minDeg<=0 && c.maxDeg>=0 && c.minDeg>=-hardDeg(ch) && c.maxDeg<=hardDeg(ch);
}
// Reach: furthest angle each way this leg can go, from its angle limits and its pulse ends.
constexpr int pulseRoomDeg(int us) { return us*10/US_PER_10_DEG; }
constexpr int reachHigh(Cal c) {   // most forward (+) angle
  const int room=pulseRoomDeg(c.dir>0 ? c.hi-c.center : c.center-c.lo);
  return room<c.maxDeg ? room : c.maxDeg;
}
constexpr int reachLow(Cal c) {    // most backward (-) angle
  const int room=-pulseRoomDeg(c.dir>0 ? c.center-c.lo : c.hi-c.center);
  return room>c.minDeg ? room : c.minDeg;
}
constexpr int reachDeg(Cal c, int deg) { return deg>reachHigh(c) ? reachHigh(c) : deg<reachLow(c) ? reachLow(c) : deg; }
// Angle (degrees, + = foot forward) -> pulse (us), never outside this leg's ends.
constexpr int pulseFor(Cal c, int deg) {
  const int p=c.center+c.dir*reachDeg(c,deg)*US_PER_10_DEG/10;
  return p<c.lo ? c.lo : p>c.hi ? c.hi : p;
}
// The angle a leg is at when it gets pulse 'us' (used to turn an end into an angle for "test end").
constexpr int degForPulse(Cal c, int us) { return c.dir*(us-c.center)*10/US_PER_10_DEG; }
constexpr uint16_t ticksFor(int pulse) { return static_cast<uint16_t>((pulse*4096L+10000)/20000); }  // 50Hz

// Poses: leg angles FL, FR, BL, BR; + = foot forward. Tail is centred in every pose.
enum Pose { STAND=0, SIT, BOW, LIE, LEAN, POSE_COUNT };
constexpr int POSE_DEG[POSE_COUNT][4]={
  {0,0,0,0},          // stand
  {0,0,70,70},        // sit: back legs forward under the body (3D viewer: back 70)
  {-60,-60,0,0},      // play bow: front legs back (3D viewer: front -60)
  {90,90,90,90},      // lie flat: all legs forward to horizontal (3D viewer: 90 / 90)
  {-20,-20,20,20},    // lean: the base of the pee trick (3D viewer: front -20, back 20)
};
inline const char *poseName(int p) {
  static const char *n[]={"stand","sit","bow","lie","lean"};
  return p>=0 && p<POSE_COUNT ? n[p] : "none";
}
constexpr uint32_t POSE_RAMP_MS=600, LIE_RAMP_MS=900;   // faster than the lesson routine, still not a jump

// Tricks: a base pose, then one or more legs animate on top of it for a while.
enum Trick { T_NONE=0, T_SHAKE, T_SCRATCH, T_PEE, T_WALK, TRICK_COUNT };
struct TrickPlan { int base; uint32_t ms; };
constexpr TrickPlan TRICK_PLAN[TRICK_COUNT]={
  {STAND,0},
  {SIT,5000},      // shake hands: sit, lift the left front paw and wave it
  {SIT,4000},      // sit and scratch: sit, kick the left back leg up and scratch fast
  {LEAN,4000},     // pee: lean forward, lift the left back leg up behind
  {STAND,12000},   // walk: diagonal legs swing together (a shuffle in place on hip-only legs)
};
inline const char *trickName(int t) {
  static const char *n[]={"none","shake","scratch","pee","walk"};
  return t>=0 && t<TRICK_COUNT ? n[t] : "none";
}
constexpr int SHAKE_LIFT=70, SHAKE_WAVE=20, SCRATCH_LIFT=80, SCRATCH_KICK=12, PEE_LIFT=-60, WALK_SWING=22;
constexpr uint32_t TRICK_RAMP_MS=500, SHAKE_PERIOD_MS=1000, SCRATCH_PERIOD_MS=250, WALK_PERIOD_MS=1600;

// Same-side legs touch if the front paw goes far back while the back paw goes far forward.
constexpr bool sidesClear(const int *deg) {
  return lesson::dogSideClear(deg[0],deg[2]) && lesson::dogSideClear(deg[1],deg[3]);
}
constexpr bool allPosesClear() {
  for(int p=0;p<POSE_COUNT;p++) if(!sidesClear(POSE_DEG[p])) return false;
  return true;
}
static_assert(allPosesClear(), "no pose can make same-side legs touch");
// Worst cases of each trick stay clear: shake (front-left up to 90 while sitting), scratch
// (back-left to 92 with front 0), pee (back-left -60 with front -20), walk (+/-22).
constexpr int SHAKE_WORST[4]={SHAKE_LIFT+SHAKE_WAVE,0,70,70}, SCRATCH_WORST[4]={0,0,SCRATCH_LIFT+SCRATCH_KICK,70};
constexpr int PEE_WORST[4]={-20,-20,PEE_LIFT,20}, WALK_WORST[4]={-WALK_SWING,WALK_SWING,WALK_SWING,-WALK_SWING};
static_assert(sidesClear(SHAKE_WORST) && sidesClear(SCRATCH_WORST) && sidesClear(PEE_WORST) && sidesClear(WALK_WORST), "tricks keep legs apart");

// Moods use the seven existing face animations, in FaceArt order, and the 3D viewer's actions.
enum Mood { AWAKE=0, HAPPY, SLEEPY, CURIOUS, SURPRISED, COOL, CHEEKY, MOOD_COUNT };
struct MoodPlan { int pose; int trick; bool wag; };   // pose -1 = stay as is
constexpr MoodPlan MOOD_PLAN[MOOD_COUNT]={
  {STAND,T_NONE,false},   // awake: stand up
  {STAND,T_NONE,true},    // happy: stand and wag
  {LIE,T_NONE,false},     // sleepy: lie flat
  {BOW,T_NONE,true},      // curious: play bow and wag
  {STAND,T_NONE,false},   // surprised: stand up straight away
  {SIT,T_NONE,false},     // cool: sit
  {-1,T_SHAKE,false},     // cheeky: shake hands
};

// Motion is allowed only while armed; arming expires.
constexpr uint32_t ARM_MS=5UL*60UL*1000UL;
// ---------- battery guard (one protected 18650 cell; docs/POWER-BELLY.md section 9) ----------
// Wiring: switched cell + -> 100k -> XIAO D1 (GPIO3) -> 100k -> GND, so the pin sees half the cell.
// GPIO3 is used because GPIO2 (D0) is a boot pin. Lower than the Companion program's 3.5/3.3V (see below).
//   Absent  under 1.0V: no battery switched on (wall supply or USB only). Everything works as before.
//   Ok      3.3V and up.
//   Low     under 3.3V for 2 seconds: no NEW movement starts (motors on, poses, tricks, calibration swings).
//   Empty   under 3.0V for half a second: all servo outputs stop.
// These are readings WHILE the motors pull. Walking drops the cell by an estimated 0.25-0.3V, so the old
// 3.5V would have refused to move with more than half the charge left. The cell itself allows 2.5V.
// Going back up needs 150mV more (hysteresis), so a dip while the legs move doesn't flicker the state.
// The thresholds are first guesses for a cell that sags under load: tune them after a real runtime test.
// No one-leg-at-a-time limit here: the 18650 cell is chosen to feed all the legs together.
constexpr uint8_t BATTERY_PIN=3;
constexpr int BATTERY_LOW_MV=3300, BATTERY_EMPTY_MV=3000, BATTERY_HYSTERESIS_MV=150, BATTERY_ABSENT_MV=1000;
constexpr uint32_t BATTERY_READ_MS=100;
constexpr int SENSE_FITTED_MV=200;   // at the pin, with the chip's pull-down on
constexpr uint32_t WAKE_STEP_MS=150; // gap between servos on the first move after arming
constexpr int batteryMv(int pinMv) { return pinMv*2; }
enum class Battery : uint8_t { Absent, Ok, Low, Empty };
constexpr Battery batteryState(Battery previous, int mv) {
  return mv<BATTERY_ABSENT_MV ? Battery::Absent
       : mv<BATTERY_EMPTY_MV ? Battery::Empty
       : (previous==Battery::Empty && mv<BATTERY_EMPTY_MV+BATTERY_HYSTERESIS_MV) ? Battery::Empty
       : mv<BATTERY_LOW_MV ? Battery::Low
       : ((previous==Battery::Low || previous==Battery::Empty) && mv<BATTERY_LOW_MV+BATTERY_HYSTERESIS_MV) ? Battery::Low
       : Battery::Ok;
}
constexpr int batteryReadings(Battery next) { return next==Battery::Empty ? 5 : next==Battery::Low ? 20 : 5; }
constexpr bool motionAllowed(Battery b) { return b==Battery::Absent || b==Battery::Ok; }

constexpr uint32_t WAG_MS=lesson::DOG_WAG_MS*lesson::DOG_WAG_COUNT;
constexpr int tailWag(uint32_t into) { return into>=WAG_MS ? 0 : lesson::dogWagDeg(into%lesson::DOG_WAG_MS); }

// Sensor reactions (MPU6050, m/s2 and deg/s). Ignored while servos move and for a while after.
constexpr float GRAVITY=9.81f, PAT_JOLT=3.0f, TURN_RATE=90.0f;
constexpr uint32_t QUIET_AFTER_MOVE_MS=800, REACT_GAP_MS=2500, IDLE_SLEEP_MS=2UL*60UL*1000UL, TIP_MS=400;

static_assert(validCal(0,defaultCal(0)) && validCal(TAIL,defaultCal(TAIL)), "defaults valid");
static_assert(validCal(0,Cal{2100,1,-90,90,500,2500}) && !validCal(0,Cal{450,1,-40,40,500,2500}) && validCal(0,Cal{2550,1,-40,40,400,2600})
  && !validCal(0,Cal{1500,1,-40,40,300,2500}) && !validCal(0,Cal{1500,1,-40,40,1450,1550})
  && !validCal(0,Cal{1500,2,-40,40,500,2500}) && !validCal(TAIL,Cal{1500,1,-40,40,500,2500}), "calibration checks");
static_assert(pulseFor(defaultCal(0),0)==1500 && pulseFor(defaultCal(0),90)==1500+90*US_PER_10_DEG/10, "centred leg reaches 90");
static_assert(pulseFor(Cal{1500,-1,-90,90,500,2500},45)==1500-45*US_PER_10_DEG/10, "direction flips the pulse");
static_assert(reachHigh(Cal{1875,1,-90,90,500,2500})==56 && reachDeg(Cal{1875,1,-90,90,500,2500},70)==56, "a leg calibrated at 1875us reaches only 56 deg forward");
static_assert(reachHigh(Cal{2000,-1,-90,90,500,2500})==90 && reachLow(Cal{2000,-1,-90,90,500,2500})==-45, "direction -1 at 2000us: full forward, 45 back");
static_assert(pulseFor(Cal{2400,1,-90,90,500,2500},90)<=2500 && pulseFor(Cal{600,1,-90,90,500,2500},-90)>=500, "pulse never leaves the ends");
static_assert(reachLow(Cal{2100,-1,-90,90,500,2600})==-45 && reachLow(Cal{2100,-1,-90,90,500,2500})==-36, "wider ends give more reach");
static_assert(degForPulse(Cal{1500,1,-90,90,500,2500},2500)==90 && degForPulse(Cal{1500,-1,-90,90,500,2500},2500)==-90, "end to angle");
static_assert(ticksFor(1500)==307, "1500us at 50Hz");
static_assert(batteryMv(1850)==3700, "divider halves the cell voltage");
static_assert(batteryState(Battery::Ok,200)==Battery::Absent && batteryState(Battery::Low,0)==Battery::Absent, "wall power or USB only: no battery");
static_assert(batteryState(Battery::Absent,4100)==Battery::Ok && batteryState(Battery::Ok,3250)==Battery::Low, "full is ok, under 3.3V is low");
static_assert(batteryState(Battery::Low,3400)==Battery::Low && batteryState(Battery::Low,3500)==Battery::Ok, "low holds until 150mV above");
static_assert(batteryState(Battery::Ok,2950)==Battery::Empty && batteryState(Battery::Empty,3100)==Battery::Empty, "under 3.0V is empty, and holds");
static_assert(batteryState(Battery::Empty,3200)==Battery::Low, "empty recovers to low, not ok");
static_assert(motionAllowed(Battery::Absent) && motionAllowed(Battery::Ok) && !motionAllowed(Battery::Low) && !motionAllowed(Battery::Empty), "only ok or no battery may move");
static_assert(tailWag(200)==lesson::DOG_TAIL_WAG_DEG && tailWag(WAG_MS)==0, "tail wag then rest");
}
