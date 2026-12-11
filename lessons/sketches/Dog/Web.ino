// RobotDog hotspot and phone page. Uses only libraries that ship with the ESP32 core.
// The hotspot password is made on the board the first time it starts and saved in its flash,
// so no password is ever written in this repository. Type "wifi" in the monitor to see it.
// Safety: motors armed from the page stay on only while the page keeps checking in (every second);
// if the phone leaves or the page closes for 4 seconds, every servo output turns off.
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

WebServer web(80);
DNSServer dns;
char wifiName[]="RobotDog";
char wifiPass[13]={0};
bool wifiUp=false, armedByWeb=false;
uint32_t lastWebPoll=0;
constexpr uint32_t WEB_DEADMAN_MS=4000;

const char PAGE[] PROGMEM = R"HTML(<!doctype html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>RobotDog</title><style>
body{font-family:system-ui,sans-serif;margin:0;background:#111;color:#eee}
header{padding:12px 16px;background:#222;display:flex;justify-content:space-between;align-items:center}
h1{font-size:20px;margin:0}h2{font-size:15px;margin:18px 16px 6px;color:#aaa;text-transform:uppercase}
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(100px,1fr));gap:8px;padding:0 16px}
button{font-size:17px;padding:14px 6px;border:0;border-radius:12px;background:#2d3a4d;color:#fff}
button:active{filter:brightness(1.4)}.on{background:#1f6f3a}.off{background:#555}
#stop{position:sticky;top:0;width:100%;font-size:24px;padding:18px;border-radius:0;background:#c62828;z-index:2}
#st{padding:8px 16px;line-height:1.6}#msg{padding:0 16px;color:#ffd54f;min-height:1.4em}
.dot{display:inline-block;width:10px;height:10px;border-radius:50%;background:#c62828;margin-right:6px}
.live .dot{background:#4caf50}</style></head><body>
<button id="stop" onclick="send('stop')">STOP</button>
<header><h1>RobotDog</h1><span id="link"><span class="dot"></span><span id="lt">connecting</span></span></header>
<div id="st"></div><div id="msg"></div>
<h2>Motors</h2><div class="grid"><button class="on" onclick="send('motors on')">Motors on</button>
<button class="off" onclick="send('motors off')">Motors off</button></div>
<h2>Actions</h2><div class="grid" id="act"></div>
<h2>Moods</h2><div class="grid" id="moods"></div>
<h2>Touch reactions</h2><div class="grid"><button onclick="send('reactions on')">On</button>
<button class="off" onclick="send('reactions off')">Off</button></div>
<h2>Calibrate legs</h2><div id="calhelp" style="padding:0 16px;color:#bbb;line-height:1.5">
1. Legs in the air. Press <b>Motors on</b>, then <b>stand</b> (all legs go to their straight-down point).<br>
2. For each leg: slide or tap &minus;/+ until the leg points <b>straight down</b>.<br>
3. Press <b>Swing forward</b>. If the foot swings toward the tail, press <b>Flip</b> and try again.<br>
4. Press <b>Save calibration</b>. Saved values survive power-off.</div>
<div id="cal" style="padding:0 16px"></div>
<div class="grid" style="margin-top:8px"><button class="on" onclick="calSave()">Save calibration</button>
<button class="off" onclick="calLoad()">Undo unsaved</button></div><div style="height:40px"></div>
<script>
const LEGS=['Front left','Front right','Back left','Back right'];
async function calGet(u){try{const r=await fetch(u);const c=await r.json();drawCal(c)}catch(e){bad()}}
function calLoad(){calGet('/cal?reload=1')}
function calSave(){calGet('/cal?save=1')}
function calSet(ch,center,dir){calGet('/calset?ch='+ch+'&center='+center+'&dir='+dir)}
function drawCal(c){document.getElementById('msg').textContent=c.event||'';const box=document.getElementById('cal');box.innerHTML='';
c.legs.forEach((l,ch)=>{const d=document.createElement('div');d.style.cssText='background:#1b2430;border-radius:12px;padding:10px;margin:8px 0';
d.innerHTML='<b>'+LEGS[ch]+'</b> (connector '+ch+') &middot; straight down = <b id="v'+ch+'">'+l.center+'</b> us &middot; direction '+(l.dir>0?'+':'&minus;')+
'<input type="range" min="600" max="2400" step="5" value="'+l.center+'" style="width:100%;margin:10px 0" id="r'+ch+'">'+
'<div class="grid" style="padding:0;grid-template-columns:repeat(5,1fr)"><button id="m'+ch+'">&minus;10</button><button id="p'+ch+'">+10</button>'+
'<button id="f'+ch+'">Flip</button><button id="s'+ch+'" style="grid-column:span 2">Swing forward</button></div>';box.appendChild(d);
const r=d.querySelector('#r'+ch);r.oninput=()=>{d.querySelector('#v'+ch).textContent=r.value};r.onchange=()=>calSet(ch,r.value,l.dir);
d.querySelector('#m'+ch).onclick=()=>calSet(ch,l.center-10,l.dir);d.querySelector('#p'+ch).onclick=()=>calSet(ch,l.center+10,l.dir);
d.querySelector('#f'+ch).onclick=()=>calSet(ch,l.center,-l.dir);d.querySelector('#s'+ch).onclick=()=>calGet('/calswing?ch='+ch)})}
calGet('/cal');
</script>
<script>
const acts=['stand','sit','bow','lie','wag'],moods=['awake','happy','sleepy','curious','surprised','cool','cheeky'];
const mk=(id,l)=>l.forEach(w=>{const b=document.createElement('button');b.textContent=w;b.onclick=()=>send(w);document.getElementById(id).appendChild(b)});
mk('act',acts);mk('moods',moods);
async function send(c){try{const r=await fetch('/cmd?c='+encodeURIComponent(c));show(await r.json())}catch(e){bad()}}
function bad(){document.getElementById('link').className='';document.getElementById('lt').textContent='not connected'}
function show(s){document.getElementById('link').className='live';document.getElementById('lt').textContent='connected';
document.getElementById('st').innerHTML='Mood <b>'+s.mood+'</b> &middot; Pose <b>'+s.pose+'</b><br>Motors <b>'+(s.armed?'ON ('+s.left+'s left)':'off')+'</b>'+(s.moving?' &middot; moving':'')+
'<br>Tilt X '+s.ax+' Y '+s.ay+' Z '+s.az+' m/s&sup2; &middot; chip '+s.temp+'&deg;C<br>Sensors: motion '+(s.imu?'OK':'X')+', face '+(s.oled?'OK':'X')+', servos '+(s.pca?'OK':'X');
document.getElementById('msg').textContent=s.event||''}
async function poll(){try{const r=await fetch('/state');show(await r.json())}catch(e){bad()}setTimeout(poll,1000)}poll();
</script></body></html>)HTML";

void makePassword() {
  store.begin("dogwifi",false);
  String saved=store.getString("pass","");
  if(saved.length()!=12) {
    const char *abc="abcdefghjkmnpqrstuvwxyz23456789";   // no look-alike letters
    for(int i=0;i<12;i++) wifiPass[i]=abc[esp_random()%31];
    wifiPass[12]=0; store.putString("pass",wifiPass);
  } else { strncpy(wifiPass,saved.c_str(),sizeof wifiPass-1); }
  store.end();
}
void printWifi() {
  Serial.printf("Hotspot: %s | password: %s | then open http://192.168.4.1\n",wifiName,wifiPass);
  Serial.println("(The password lives only on this board. 'wifi new' makes a new one.)");
}
void sendState() {
  sample();
  char j[560];
  const unsigned long left=armed ? (ARM_MS-lesson::elapsed(millis(),armedAt))/1000 : 0;
  snprintf(j,sizeof j,"{\"mood\":\"%s\",\"pose\":\"%s\",\"armed\":%s,\"left\":%lu,\"moving\":%s,\"ax\":%.1f,\"ay\":%.1f,\"az\":%.1f,\"temp\":%.1f,"
    "\"imu\":%s,\"oled\":%s,\"pca\":%s,\"event\":\"%s\"}",
    faceName(mood),poseName(pose),armed ? "true" : "false",left,(moving||wagging) ? "true" : "false",ax,ay,az,temp,
    imuReady ? "true" : "false",displayReady ? "true" : "false",driverReady ? "true" : "false",lastEvent);
  web.sendHeader("Cache-Control","no-store");
  web.send(200,"application/json",j);
}
// ---------- calibration from the phone ----------
int swingCh=-1; uint32_t swingStart=0, lastSwingWrite=0;
void sendCal() {
  char j[400]; int n=snprintf(j,sizeof j,"{\"legs\":[");
  for(int ch=0;ch<4;ch++) n+=snprintf(j+n,sizeof j-n,"%s{\"center\":%d,\"dir\":%d}",ch ? "," : "",cal[ch].center,cal[ch].dir);
  snprintf(j+n,sizeof j-n,"],\"event\":\"%s\"}",lastEvent);
  web.sendHeader("Cache-Control","no-store");
  web.send(200,"application/json",j);
}
// After a calibration change, move the legs to their (new) straight-down point if the motors are live.
void calHold() {
  if(!armed || !outputsLive || moving || wagging) return;
  for(int ch=0;ch<CHANNELS;ch++) nowDeg[ch]=0;
  pose=STAND; writeServos(); lastMotionEnd=millis();
}
void swingTick(uint32_t now) {   // one leg: 0 -> +20 deg (0.5s) -> hold 1s -> back (0.5s)
  if(swingCh<0) return;
  if(!armed || !outputsLive) { swingCh=-1; return; }
  if(!lesson::finished(now,lastSwingWrite,20)) return;
  lastSwingWrite=now;
  const uint32_t a=lesson::elapsed(now,swingStart);
  nowDeg[swingCh]= a<500 ? ramp(0,20,a,500) : a<1500 ? 20 : a<2000 ? ramp(20,0,a-1500,500) : 0;
  writeServos(); lastMotionEnd=now;
  if(a>=2000) swingCh=-1;
}
void webBegin() {
  makePassword();
  WiFi.mode(WIFI_AP);
  wifiUp=WiFi.softAP(wifiName,wifiPass,6,0,2);   // channel 6, visible, at most 2 phones
  if(!wifiUp) { Serial.println("[X] Hotspot did not start. Serial commands still work."); return; }
  dns.start(53,"*",WiFi.softAPIP());               // any web address opens the dog page
  web.on("/",[]{ web.send_P(200,"text/html",PAGE); });
  web.on("/state",[]{ lastWebPoll=millis(); sendState(); });
  web.on("/cmd",[]{
    lastWebPoll=millis();
    char c[40]; strncpy(c,web.arg("c").c_str(),sizeof c-1); c[sizeof c-1]=0;
    if(!strncmp(c,"cal",3) || !strncmp(c,"wifi",4)) { setEvent("Calibration and Wi-Fi changes are USB-only."); sendState(); return; }
    Serial.printf("[web] %s\n",c);
    command(c);
    if(!strcmp(c,"motors on") && armed) armedByWeb=true;
    sendState();
  });
  web.on("/cal",[]{
    lastWebPoll=millis();
    if(web.hasArg("save")) setEvent(saveCal() ? "Calibration saved. It stays after power-off." : "Save failed.");
    if(web.hasArg("reload")) { loadCal(); calHold(); setEvent("Back to the last saved calibration."); }
    sendCal();
  });
  web.on("/calset",[]{
    lastWebPoll=millis();
    const int ch=web.arg("ch").toInt();
    if(ch<0 || ch>3 || !web.hasArg("ch")) { setEvent("Pick leg 0-3."); sendCal(); return; }
    Cal c=cal[ch]; c.center=web.arg("center").toInt(); c.dir=web.arg("dir").toInt();
    if(!validCal(ch,c)) { setEvent("Rejected: straight-down point must be 600-2400us."); sendCal(); return; }
    cal[ch]=c; calHold();
    const bool edge=c.center<1100 || c.center>1900;
    char e[160]; snprintf(e,sizeof e,"%s: straight down %dus, direction %+d (not saved yet)%s%s",channelName(ch),c.center,c.dir,edge ? ". Near the end: less swing on one side" : "",
      armed && outputsLive ? "" : ". Motors on + stand to see it");
    setEvent(e); sendCal();
  });
  web.on("/calswing",[]{
    lastWebPoll=millis();
    const int ch=web.arg("ch").toInt();
    if(ch<0 || ch>3 || !web.hasArg("ch")) { setEvent("Pick leg 0-3."); }
    else if(!armed || !outputsLive) setEvent("Press Motors on, then stand, before Swing forward.");
    else if(moving || wagging || swingCh>=0) setEvent("Wait for the current move to finish.");
    else { swingCh=ch; swingStart=millis(); char e[96]; snprintf(e,sizeof e,"%s swings 20 degrees: the foot should go toward the head.",channelName(ch)); setEvent(e); }
    sendCal();
  });
  web.onNotFound([]{ web.sendHeader("Location","http://192.168.4.1/"); web.send(302,"text/plain",""); });
  web.begin();
  printWifi();
}
void webTick(uint32_t now) {
  if(!wifiUp) return;
  dns.processNextRequest();
  web.handleClient();
  if(!armed) armedByWeb=false;
  swingTick(now);
  if(armedByWeb && lesson::finished(now,lastWebPoll,WEB_DEADMAN_MS)) {
    armedByWeb=false; halt("Phone page stopped checking in: motors off.");
  }
}
bool wifiCommand(int n, char **tok) {
  if(strcmp(tok[0],"wifi")) return false;
  if(n==2 && !strcmp(tok[1],"new")) {
    store.begin("dogwifi",false); store.remove("pass"); store.end();
    Serial.println("New password made. Restart the board (unplug USB and plug it back in) to use it.");
    makePassword(); printWifi(); return true;
  }
  printWifi(); return true;
}
