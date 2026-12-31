// RobotDog hotspot and phone page. Uses only libraries that ship with the ESP32 core.
// Routes: /          the page (HTML+JS below, stored in flash)
//         /state     JSON status, polled 4x a second (also the dead-man check-in; ?watch=1 is not)
//         /cmd?c=    run one command, same words as the USB monitor (not cal/wifi)
//         /face?i=   one 128x64 OLED face picture, so the page shows the real face
//         /cal       calibration JSON (?save=1 saves to flash, ?reload=1 undoes unsaved changes)
//         /calset    change one leg: ch, and any of center, dir, lo, hi
//         /calswing  move one leg to test it: fwd (default), back=1, full=1, end=lo|hi
// The hotspot is OPEN (no password), by the owner's choice on 2026-12-10, so anyone can join and
// open the page. Anyone in Wi-Fi range can therefore press buttons: motors still need "Motors on",
// stop after 5 minutes, and STOP works from every page.
// Safety: motors armed from the page stay on only while the page keeps checking in (every second);
// if the phone leaves or the page closes for 4 seconds, every servo output turns off.
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <esp_netif.h>

// Firmware tag sent with every status, so each recorded session says which build it ran.
const char FIRMWARE[]="Dog " __DATE__ " " __TIME__;
WebServer web(80);
DNSServer dns;
char wifiName[]="RobotDog";
bool wifiUp=false, armedByWeb=false;
uint32_t lastWebPoll=0;
constexpr uint32_t WEB_DEADMAN_MS=4000;

const char PAGE[] PROGMEM = R"HTML(<!doctype html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>RobotDog</title><style>
body{font-family:system-ui,sans-serif;margin:0;background:#111;color:#eee}
header{padding:12px 16px;background:#222;display:flex;justify-content:space-between;align-items:center}
h1{font-size:20px;margin:0}h2{font-size:15px;margin:18px 16px 6px;color:#aaa;text-transform:uppercase}
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(100px,1fr));gap:8px;padding:0 16px}
button{font-size:16px;padding:12px 6px;border:0;border-radius:12px;background:#2d3a4d;color:#fff}
button small{display:block;font-size:11px;color:#9ab;margin-top:3px}
button:active{filter:brightness(1.4)}.on{background:#1f6f3a}.off{background:#555}
#stop{position:sticky;top:0;width:100%;font-size:24px;padding:18px;border-radius:0;background:#c62828;z-index:2}
#st{padding:8px 16px;line-height:1.6}#msg{padding:0 16px;color:#ffd54f;min-height:1.4em}
.dot{display:inline-block;width:10px;height:10px;border-radius:50%;background:#c62828;margin-right:6px}
.live .dot{background:#4caf50}.note{padding:0 16px;color:#bbb;line-height:1.5;font-size:14px}
#view{position:relative;margin:0 16px;background:#1a222c;border-radius:12px;overflow:hidden}
#dog3d{width:100%;height:300px;display:block;touch-action:none}
#oled{position:absolute;right:8px;top:8px;width:128px;height:64px;image-rendering:pixelated;border:2px solid #333;border-radius:4px}
#vt{position:absolute;left:10px;bottom:8px;font-size:12px;color:#9ab;line-height:1.5}
details{margin:18px 16px}summary{font-size:15px;color:#aaa;text-transform:uppercase;cursor:pointer}</style></head><body>
<button id="stop" onclick="send('stop')">STOP</button>
<header><h1>RobotDog</h1><span id="link"><span class="dot"></span><span id="lt">connecting</span></span></header>
<h2>Live dog</h2><div id="view"><canvas id="dog3d"></canvas><canvas id="oled" width="128" height="64"></canvas><div id="vt"></div></div>
<p class="note">The 3D dog shows the body tilt and heading from the motion sensor, the leg angles the board is sending to the servos (the servos can't report where they really are), and the face on the screen right now. Drag to turn the view.</p>
<div class="grid"><button onclick="send('heading zero')">Heading = 0</button><button id="tm" onclick="nextMap()">Tilt axes 1/8</button></div>
<div id="st"></div><div id="msg"></div>
<h2>Motors</h2><div class="grid"><button class="on" onclick="send('motors on')">Motors on</button>
<button class="off" onclick="send('motors off')">Motors off</button></div>
<h2>Actions</h2><div class="grid" id="act"></div>
<p class="note">Same actions as the 3D model. Tummy rub is left out: the dog can't roll itself over. Tricks are untested on the real dog, so watch the first try.</p>
<h2>Moods</h2><div class="grid" id="moods"></div>
<p class="note">A mood changes the face, and moves the body if the motors are on.</p>
<h2>Touch reactions</h2><div class="grid"><button onclick="send('reactions on')">On</button>
<button class="off" onclick="send('reactions off')">Off</button></div>
<p class="note">When on, the motion sensor lets the dog react by itself:<br>
&bull; <b>Pat or tap</b> its back: happy face, stands and wags.<br>
&bull; <b>Pick it up or turn it fast</b>: surprised face.<br>
&bull; <b>Tipped on its side</b> for half a second: motors turn off at once, surprised face.<br>
&bull; <b>Nobody touches it for 2 minutes</b>: sleepy face, lies down.<br>
Pats and turns are ignored while the legs are moving. Turn reactions <b>off</b> while the dog is held upside down (for example to calibrate), or tipped-over will keep stopping the motors.</p>
<details><summary>Calibrate legs</summary><div class="note" style="padding:8px 0">
Every leg keeps its own numbers: straight down, direction, and two ends. Nothing is saved until you press Save.<br>
1. Legs in the air. Press <b>Motors on</b>, then <b>stand</b> (all legs go to their straight-down point).<br>
2. For each leg: slide or tap &minus;/+ until the leg points <b>straight down</b>.<br>
3. Press <b>Swing fwd</b>: the foot should go toward the head. If it goes toward the tail, press <b>Flip</b>.<br>
4. Press <b>Swing back</b>: the foot should go toward the tail.<br>
&bull; <b>Full sweep</b> moves the leg as far back as it can, then as far forward, in 4 seconds. Legs in the air only; press STOP if it hits anything.<br>
5. Press <b>Save calibration</b>. Saved values survive power-off.<br>
<b>Reach</b> is how far each leg can turn. Under 70 means sit and lie can't go all the way.<br>
<b>Getting the most range:</b> (a) move the leg one notch on its servo so straight down lands near 1500; (b) widen the <b>ends</b>: press Low &minus;50 or High +50, then <b>Test</b> that end. If the servo buzzes or the leg stops moving or hits the body, go back 50. Ends can go from 400 to 2600.</div>
<div id="cal"></div>
<div class="grid" style="padding:0;margin-top:8px"><button class="on" onclick="calSave()">Save calibration</button>
<button class="off" onclick="calLoad()">Undo unsaved</button></div></details><div style="height:40px"></div>
<script>
const LEGS=['Front left','Front right','Back left','Back right'];
async function calGet(u){try{const r=await fetch(u);const c=await r.json();drawCal(c)}catch(e){bad()}}
function calLoad(){calGet('/cal?reload=1')}
function calSave(){calGet('/cal?save=1')}
function calSet(ch,center,dir){calGet('/calset?ch='+ch+'&center='+center+'&dir='+dir)}
function drawCal(c){document.getElementById('msg').textContent=c.event||'';const box=document.getElementById('cal');box.innerHTML='';
c.legs.forEach((l,ch)=>{const d=document.createElement('div');d.style.cssText='background:#1b2430;border-radius:12px;padding:10px;margin:8px 0';
d.innerHTML='<b>'+LEGS[ch]+'</b> (connector '+ch+') &middot; straight down = <b id="v'+ch+'">'+l.center+'</b> us &middot; direction '+(l.dir>0?'+':'&minus;')+
'<br><small style="color:'+(l.fwd<70||l.back>-70?'#ffd54f':'#9ab')+'">reach '+(-l.back)+'&deg; back, '+l.fwd+'&deg; forward</small>'+
'<input type="range" min="400" max="2600" step="5" value="'+l.center+'" style="width:100%;margin:10px 0" id="r'+ch+'">'+
'<div class="grid" style="padding:0;grid-template-columns:repeat(5,1fr)"><button id="m'+ch+'">&minus;10</button><button id="p'+ch+'">+10</button>'+
'<button id="f'+ch+'">Flip</button><button id="s'+ch+'">Swing fwd</button><button id="b'+ch+'">Swing back</button></div>'+
'<button id="w'+ch+'" style="width:100%;margin-top:8px">Full sweep (all the way back, then all the way forward)</button>'+
'<div style="margin-top:10px;font-size:14px">Ends (the furthest this servo may be driven): low <b>'+l.lo+'</b> us, high <b>'+l.hi+'</b> us</div>'+
'<div class="grid" style="padding:0;margin-top:6px;grid-template-columns:repeat(4,1fr)"><button id="la'+ch+'">Low &minus;50</button><button id="lb'+ch+'">Low +50</button>'+
'<button id="ha'+ch+'">High &minus;50</button><button id="hb'+ch+'">High +50</button><button id="lt'+ch+'" style="grid-column:span 2">Test low end</button>'+
'<button id="ht'+ch+'" style="grid-column:span 2">Test high end</button></div>';box.appendChild(d);
const r=d.querySelector('#r'+ch);r.oninput=()=>{d.querySelector('#v'+ch).textContent=r.value};r.onchange=()=>calSet(ch,r.value,l.dir);
d.querySelector('#m'+ch).onclick=()=>calSet(ch,l.center-10,l.dir);d.querySelector('#p'+ch).onclick=()=>calSet(ch,l.center+10,l.dir);
d.querySelector('#f'+ch).onclick=()=>calSet(ch,l.center,-l.dir);d.querySelector('#s'+ch).onclick=()=>calGet('/calswing?ch='+ch);
d.querySelector('#b'+ch).onclick=()=>calGet('/calswing?back=1&ch='+ch);d.querySelector('#w'+ch).onclick=()=>calGet('/calswing?full=1&ch='+ch);
const ends=(lo,hi)=>calGet('/calset?ch='+ch+'&lo='+lo+'&hi='+hi);
d.querySelector('#la'+ch).onclick=()=>ends(l.lo-50,l.hi);d.querySelector('#lb'+ch).onclick=()=>ends(l.lo+50,l.hi);
d.querySelector('#ha'+ch).onclick=()=>ends(l.lo,l.hi-50);d.querySelector('#hb'+ch).onclick=()=>ends(l.lo,l.hi+50);
d.querySelector('#lt'+ch).onclick=()=>calGet('/calswing?end=lo&ch='+ch);d.querySelector('#ht'+ch).onclick=()=>calGet('/calswing?end=hi&ch='+ch)})}
calGet('/cal');
</script>
<script>
const acts=[['stand','Stand'],['sit','Sit'],['bow','Play bow'],['lie','Lie flat'],['wag','Wag tail'],['shake','Shake hands'],['scratch','Sit and scratch'],['pee','Pee'],['walk','Walk']];
const moods=[['awake','stand'],['happy','stand, wag'],['sleepy','lie flat'],['curious','play bow, wag'],['surprised','stand'],['cool','sit'],['cheeky','shake hands']];
acts.forEach(([c,l])=>{const b=document.createElement('button');b.textContent=l;b.onclick=()=>send(c);document.getElementById('act').appendChild(b)});
moods.forEach(([c,l])=>{const b=document.createElement('button');b.innerHTML=c+'<small>'+l+'</small>';b.onclick=()=>send(c);document.getElementById('moods').appendChild(b)});
let S=null;
async function send(c){try{const r=await fetch('/cmd?c='+encodeURIComponent(c));show(await r.json())}catch(e){bad()}}
function bad(){document.getElementById('link').className='';document.getElementById('lt').textContent='not connected'}
function show(s){S=s;document.getElementById('link').className='live';document.getElementById('lt').textContent='connected';
document.getElementById('st').innerHTML='Mood <b>'+s.mood+'</b> &middot; Pose <b>'+s.pose+'</b>'+(s.trick!='none'?' &middot; Trick <b>'+s.trick+'</b>':'')+'<br>Motors <b>'+(s.armed?'ON ('+s.left+'s left)':'off')+'</b>'+(s.moving?' &middot; moving':'')+
'<br>Legs sent (FL FR BL BR): '+s.deg.slice(0,4).join(' / ')+'&deg;<br>Chip '+s.temp+'&deg;C &middot; reactions '+(s.react?'on':'off')+'<br>Sensors: motion '+(s.imu?'OK':'X')+', face '+(s.oled?'OK':'X')+', servos '+(s.pca?'OK':'X')+'<br>Battery: '+({none:'none (wall power)',ok:'OK',low:'LOW, charge me',empty:'EMPTY, switch off',ignored:'check off'}[s.bst]||'-')+(s.bst=='ok'||s.bst=='low'||s.bst=='empty'?' ('+(s.bat/1000).toFixed(2)+' V)':'');
document.getElementById('msg').textContent=(s.tipped?'TIPPED OVER: motors are locked off. Set the dog upright, or turn touch reactions off. ':'')+(s.bst=='low'||s.bst=='empty'?'BATTERY '+s.bst.toUpperCase()+': charge it before moving. ':'')+(s.event||'');getFace(s.face)}
async function poll(){try{const r=await fetch('/state');show(await r.json())}catch(e){bad()}setTimeout(poll,250)}poll();
// ----- OLED face: the same 128x64 picture the board is showing -----
const faces={},oled=document.getElementById('oled'),oc=oled.getContext('2d');let faceNow=-1;
async function getFace(i){if(i===faceNow)return;faceNow=i;if(!faces[i]){try{const r=await fetch('/face?i='+i);const b=new Uint8Array(await r.arrayBuffer());
const im=oc.createImageData(128,64);for(let k=0;k<1024;k++)for(let bit=0;bit<8;bit++){const on=b[k]&(128>>bit),p=((k>>4)*128+(k&15)*8+bit)*4;
im.data[p]=on?120:0;im.data[p+1]=on?220:16;im.data[p+2]=on?255:24;im.data[p+3]=255}faces[i]=im}catch(e){faceNow=-1;return}}
if(i===faceNow)oc.putImageData(faces[i],0,0)}
// ----- 3D dog, drawn by hand (no internet on the hotspot, so no 3D library) -----
const MAPS=[[0,1,1,1],[0,-1,1,1],[0,1,1,-1],[0,-1,1,-1],[1,1,0,1],[1,-1,0,1],[1,1,0,-1],[1,-1,0,-1]];
let map=+(localStorage.tm||0);function nextMap(){map=(map+1)%8;localStorage.tm=map;tmLabel()}
function tmLabel(){document.getElementById('tm').textContent='Tilt axes '+(map+1)+'/8'}tmLabel();
const cv=document.getElementById('dog3d'),g=cv.getContext('2d');
let camY=-0.7,camP=0.35,drag=null;const V={deg:[0,0,0,0,0],p:0,r:0,h:0};
cv.onpointerdown=e=>{drag=[e.clientX,e.clientY,camY,camP];cv.setPointerCapture(e.pointerId)};
cv.onpointermove=e=>{if(drag){camY=drag[2]+(e.clientX-drag[0])/120;camP=Math.max(-0.3,Math.min(1.3,drag[3]+(e.clientY-drag[1])/150))}};
cv.onpointerup=()=>drag=null;
const rx=(v,a)=>[v[0],v[1]*Math.cos(a)-v[2]*Math.sin(a),v[1]*Math.sin(a)+v[2]*Math.cos(a)];
const ry=(v,a)=>[v[0]*Math.cos(a)+v[2]*Math.sin(a),v[1],-v[0]*Math.sin(a)+v[2]*Math.cos(a)];
const rz=(v,a)=>[v[0]*Math.cos(a)-v[1]*Math.sin(a),v[0]*Math.sin(a)+v[1]*Math.cos(a),v[2]];
const D=Math.PI/180;let lift=0;
function body(v){v=[v[0],v[1]-0.9,v[2]];v=rz(v,V.r*D);v=rx(v,-V.p*D);v=[v[0],v[1]+0.9,v[2]];return ry(v,V.h*D)}
function cam(v){v=[v[0],v[1]+lift-0.6,v[2]];v=ry(v,camY);return rx(v,camP)}
let W,H,F;function proj(v){const z=5-v[2];return[W/2+F*v[0]/z,H*0.55-F*v[1]/z,z]}
const P=v=>proj(cam(body(v)));
function boxQ(c,s,col,q,face){const[x,y,z]=c,[a,b,d]=s.map(t=>t/2);const k=[[-a,-b,-d],[a,-b,-d],[a,b,-d],[-a,b,-d],[-a,-b,d],[a,-b,d],[a,b,d],[-a,b,d]].map(o=>P([x+o[0],y+o[1],z+o[2]]));
[[0,1,2,3,0.7],[5,4,7,6,1],[4,0,3,7,0.8],[1,5,6,2,0.8],[3,2,6,7,1.15],[4,5,1,0,0.5]].forEach((f,i)=>q.push({t:'q',p:f.slice(0,4).map(j=>k[j]),c:col,l:f[4],face:face&&i==1}))}
function legQ(hip,deg,len,q){const a=deg*D,foot=[hip[0],hip[1]-len*Math.cos(a),hip[2]+len*Math.sin(a)];q.push({t:'l',a:P(hip),b:P(foot),w:0.22,c:'#d8d2c4'});q.push({t:'c',a:P(foot),w:0.15,c:'#555'});return foot}
function shade(c,l){const n=parseInt(c.slice(1),16);return'rgb('+[n>>16,(n>>8)&255,n&255].map(x=>Math.min(255,x*l|0)).join(',')+')'}
function frame(){requestAnimationFrame(frame);const dpr=devicePixelRatio||1;W=cv.clientWidth*dpr;H=cv.clientHeight*dpr;if(cv.width!=W){cv.width=W;cv.height=H}F=Math.min(W,H)*2.1;
if(S){const t=[S.tx,S.ty],m=MAPS[map];for(let i=0;i<5;i++)V.deg[i]+=(S.deg[i]-V.deg[i])*0.2;V.p+=(t[m[0]]*m[1]-V.p)*0.2;V.r+=(t[m[2]]*m[3]-V.r)*0.2;V.h+=(S.hd-V.h)*0.2}
const hips=[[0.45,0.85,0.6],[-0.45,0.85,0.6],[0.45,0.85,-0.6],[-0.45,0.85,-0.6]],L=0.8;
let low=9;hips.forEach((h,i)=>{const a=V.deg[i]*D;low=Math.min(low,body([h[0],h[1]-L*Math.cos(a),h[2]+L*Math.sin(a)])[1])});
lift=0.07-low;
g.setTransform(1,0,0,1,0,0);g.clearRect(0,0,W,H);
g.fillStyle='#24303c';g.beginPath();for(let i=0;i<=40;i++){const a=i/40*2*Math.PI,v=proj(rx(ry([1.6*Math.cos(a),-0.6,1.6*Math.sin(a)],camY),camP));i?g.lineTo(v[0],v[1]):g.moveTo(v[0],v[1])}g.fill();
const q=[];boxQ([0,1.0,0],[1.0,0.5,1.6],'#e9e3d3',q);boxQ([0,1.45,1.0],[0.95,0.65,0.55],'#e9e3d3',q,true);
hips.forEach((h,i)=>legQ(h,V.deg[i],L,q));
const ta=V.deg[4]*D,tb=[0,1.15,-0.8];q.push({t:'l',a:P(tb),b:P([0.45*Math.sin(ta),1.55,-0.8-0.3*Math.cos(ta)]),w:0.12,c:'#f0a35a'});
q.forEach(o=>o.z=o.t=='q'?o.p.reduce((s,p)=>s+p[2],0)/4:o.t=='l'?(o.a[2]+o.b[2])/2:o.a[2]);q.sort((a,b)=>b.z-a.z);
for(const o of q){g.setTransform(1,0,0,1,0,0);if(o.t=='q'){const p=o.p;if((p[1][0]-p[0][0])*(p[2][1]-p[0][1])-(p[1][1]-p[0][1])*(p[2][0]-p[0][0])<0)continue;
g.fillStyle=shade(o.c,o.l);g.beginPath();p.forEach((v,i)=>i?g.lineTo(v[0],v[1]):g.moveTo(v[0],v[1]));g.closePath();g.fill();
if(o.face){const[a,b,c,d]=[p[3],p[2],p[1],p[0]];g.save();g.clip();g.fillStyle='#000';g.fill();
g.setTransform((b[0]-a[0])/128*0.9,(b[1]-a[1])/128*0.9,(d[0]-a[0])/64*0.85,(d[1]-a[1])/64*0.85,a[0]+(b[0]-a[0])*0.05+(d[0]-a[0])*0.075,a[1]+(b[1]-a[1])*0.05+(d[1]-a[1])*0.075);
g.imageSmoothingEnabled=false;g.drawImage(oled,0,0);g.restore()}}
else{g.strokeStyle=g.fillStyle=o.c;g.lineCap='round';if(o.t=='l'){g.lineWidth=F*o.w/o.a[2]*0.5;g.beginPath();g.moveTo(o.a[0],o.a[1]);g.lineTo(o.b[0],o.b[1]);g.stroke()}
else{g.beginPath();g.arc(o.a[0],o.a[1],F*o.w/o.a[2]*0.5,0,7);g.fill()}}}
g.setTransform(1,0,0,1,0,0);
document.getElementById('vt').innerHTML='Nose up/down '+V.p.toFixed(0)+'&deg; &middot; lean '+V.r.toFixed(0)+'&deg; &middot; heading '+V.h.toFixed(0)+'&deg;'}
frame();
</script></body></html>)HTML";

void printWifi() {
  Serial.printf("Hotspot: %s (open, no password) | the page opens by itself, or go to http://192.168.4.1\n",wifiName);
}
void sendState() {
  static char j[900];
  const unsigned long left=armed ? (ARM_MS-lesson::elapsed(millis(),armedAt))/1000 : 0;
  int deg[CHANNELS]; for(int ch=0;ch<CHANNELS;ch++) deg[ch]=outputsLive ? reachDeg(cal[ch],nowDeg[ch]) : 0;
  const int face=pgm_read_word(&FACE_SEQUENCE[mood][shownFrame<0 ? 0 : shownFrame]);
  snprintf(j,sizeof j,"{\"mood\":\"%s\",\"pose\":\"%s\",\"trick\":\"%s\",\"armed\":%s,\"left\":%lu,\"moving\":%s,"
    "\"deg\":[%d,%d,%d,%d,%d],\"tx\":%.1f,\"ty\":%.1f,\"hd\":%.1f,\"ax\":%.1f,\"ay\":%.1f,\"az\":%.1f,\"temp\":%.1f,"
    "\"imu\":%s,\"oled\":%s,\"pca\":%s,\"react\":%s,\"tipped\":%s,\"face\":%d,\"up\":%lu,\"bat\":%d,\"bst\":\"%s\",\"fw\":\"%s\",\"event\":\"%s\"}",
    faceName(mood),poseName(pose),trickName(trick),armed ? "true" : "false",left,(moving||wagging||trick!=T_NONE) ? "true" : "false",
    deg[0],deg[1],deg[2],deg[3],deg[4],tiltX,tiltY,heading,ax,ay,az,temp,
    imuReady ? "true" : "false",displayReady ? "true" : "false",driverReady ? "true" : "false",reactions ? "true" : "false",tipped ? "true" : "false",face,static_cast<unsigned long>(millis()/1000),batteryMillivolts,batteryCode(),FIRMWARE,lastEvent);
  web.sendHeader("Cache-Control","no-store");
  web.send(200,"application/json",j);
}
// ---------- calibration from the phone ----------
int swingCh=-1, swingDeg=20; bool swingFull=false; uint32_t swingStart=0, lastSwingWrite=0;
void sendCal() {
  char j[700]; int n=snprintf(j,sizeof j,"{\"legs\":[");
  // Per leg: straight-down pulse, direction, pulse ends, and the reach those give (degrees).
  for(int ch=0;ch<4;ch++) n+=snprintf(j+n,sizeof j-n,"%s{\"center\":%d,\"dir\":%d,\"lo\":%d,\"hi\":%d,\"back\":%d,\"fwd\":%d}",ch ? "," : "",
    cal[ch].center,cal[ch].dir,cal[ch].lo,cal[ch].hi,reachLow(cal[ch]),reachHigh(cal[ch]));
  snprintf(j+n,sizeof j-n,"],\"event\":\"%s\"}",lastEvent);
  web.sendHeader("Cache-Control","no-store");
  web.send(200,"application/json",j);
}
// After a calibration change, move the legs to their (new) straight-down point if the motors are live.
void calHold() {
  if(!armed || !outputsLive || moving || wagging || trick!=T_NONE) return;
  for(int ch=0;ch<CHANNELS;ch++) nowDeg[ch]=0;
  pose=STAND; writeServos(); lastMotionEnd=millis();
}
void swingTick(uint32_t now) {   // one leg: 0 -> +/-20 deg (0.5s) -> hold 1s -> back (0.5s)
  if(swingCh<0) return;
  if(!armed || !outputsLive) { swingCh=-1; return; }
  if(!lesson::finished(now,lastSwingWrite,20)) return;
  lastSwingWrite=now;
  const uint32_t a=lesson::elapsed(now,swingStart);
  if(swingFull) {   // full sweep: 0 -> furthest back (0.8s) -> furthest forward (1.6s) -> 0 (0.8s), short holds at the ends
    const int lo=reachLow(cal[swingCh]), hi=reachHigh(cal[swingCh]);
    nowDeg[swingCh]= a<800 ? ramp(0,lo,a,800) : a<1200 ? lo : a<2800 ? ramp(lo,hi,a-1200,1600) : a<3200 ? hi : a<4000 ? ramp(hi,0,a-3200,800) : 0;
    writeServos(); lastMotionEnd=now;
    if(a>=4000) swingCh=-1;
    return;
  }
  nowDeg[swingCh]= a<500 ? ramp(0,swingDeg,a,500) : a<1500 ? swingDeg : a<2000 ? ramp(swingDeg,0,a-1500,500) : 0;
  writeServos(); lastMotionEnd=now;
  if(a>=2000) swingCh=-1;
}
void webBegin() {
  WiFi.mode(WIFI_AP);
  wifiUp=WiFi.softAP(wifiName,nullptr,6,0,4);   // nullptr = open network, no password
  // channel 6, visible, at most 4 devices (phones + ground station)
  if(!wifiUp) { Serial.println("[X] Hotspot did not start. Serial commands still work."); return; }
  dns.start(53,"*",WiFi.softAPIP());               // any web address opens the dog page
  // Captive portal: tell joining phones/laptops "sign in at this page" so it opens by itself.
  // (DHCP option 114, RFC 8910, for newer Android/iOS; the redirects below cover older checks.)
  static char portal[]="http://192.168.4.1/";
  esp_netif_t *ap=esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");
  if(ap) { esp_netif_dhcps_stop(ap); esp_netif_dhcps_option(ap,ESP_NETIF_OP_SET,ESP_NETIF_CAPTIVEPORTAL_URI,portal,strlen(portal)); esp_netif_dhcps_start(ap); }
  web.on("/",[]{ web.send_P(200,"text/html",PAGE); });
  // /state?watch=1 is the ground station's telemetry: it reads but does not count as a check-in,
  // so closing the control page still stops phone-armed motors after 4 seconds.
  web.on("/state",[]{ if(!web.hasArg("watch")) lastWebPoll=millis(); sendState(); });
  web.on("/face",[]{   // one 128x64 face picture (1024 bytes, same format as the OLED)
    const int i=web.arg("i").toInt();
    if(i<0 || i>=int(sizeof FACE_BITMAPS/sizeof FACE_BITMAPS[0])) { web.send(404,"text/plain","no face"); return; }
    web.sendHeader("Cache-Control","max-age=86400");
    web.send_P(200,"application/octet-stream",reinterpret_cast<PGM_P>(FACE_BITMAPS[i]),1024);
  });
  web.on("/cmd",[]{
    lastWebPoll=millis();
    char c[40]={0}; strncpy(c,web.arg("c").c_str(),sizeof c-1); c[sizeof c-1]=0;
    if(!strncmp(c,"cal",3) || !strncmp(c,"wifi",4) || !strncmp(c,"battery ",8)) { setEvent("Calibration, Wi-Fi and battery-check changes are USB-only."); sendState(); return; }
    Serial.printf("[web] %s\n",c);
    const bool turningOn=!strcmp(c,"motors on");   // compare BEFORE command(): it cuts c up into words
    command(c);
    if(turningOn && armed) armedByWeb=true;
    sendState();
  });
  web.on("/cal",[]{
    if(!web.hasArg("watch")) lastWebPoll=millis();   // ?watch=1: ground station reading, not a check-in
    if(web.hasArg("save")) setEvent(saveCal() ? "Calibration saved. It stays after power-off." : "Save failed.");
    if(web.hasArg("reload")) { loadCal(); calHold(); setEvent("Back to the last saved calibration."); }
    sendCal();
  });
  web.on("/calset",[]{
    lastWebPoll=millis();
    const int ch=web.arg("ch").toInt();
    if(ch<0 || ch>3 || !web.hasArg("ch")) { setEvent("Pick leg 0-3."); sendCal(); return; }
    // Any of center, dir, lo, hi may be sent; the rest keep their current values.
    Cal c=cal[ch];
    if(web.hasArg("center")) c.center=web.arg("center").toInt();
    if(web.hasArg("dir")) c.dir=web.arg("dir").toInt();
    if(web.hasArg("lo")) c.lo=web.arg("lo").toInt();
    if(web.hasArg("hi")) c.hi=web.arg("hi").toInt();
    if(!validCal(ch,c)) { setEvent("Rejected: ends must be 400-2600us and 200us apart, with straight down between them."); sendCal(); return; }
    cal[ch]=c; calHold();
    const bool edge=reachHigh(c)<70 || reachLow(c)>-70;
    char e[160]; snprintf(e,sizeof e,"%s: down %dus, dir %+d, ends %d-%dus (not saved yet)%s%s",channelName(ch),c.center,c.dir,c.lo,c.hi,edge ? ". Short reach on one side" : "",
      armed && outputsLive ? "" : ". Motors on + stand to see it");
    setEvent(e); sendCal();
  });
  web.on("/calswing",[]{
    lastWebPoll=millis();
    const int ch=web.arg("ch").toInt();
    if(ch<0 || ch>3 || !web.hasArg("ch")) { setEvent("Pick leg 0-3."); }
    else if(!armed || !outputsLive) setEvent("Press Motors on, then stand, before Swing forward.");
    else if(!batteryAllowsMotion(true)) {}   // event already says why
    else if(moving || wagging || trick!=T_NONE || swingCh>=0) setEvent("Wait for the current move to finish.");
    else {
      const bool back=web.hasArg("back"); swingDeg=back ? -20 : 20; swingFull=web.hasArg("full");
      // "Test end": go to the lo or hi pulse end, hold 1s, come back (shows where that end is).
      const bool endLo=web.arg("end")=="lo", endHi=web.arg("end")=="hi";
      if(endLo || endHi) swingDeg=reachDeg(cal[ch],degForPulse(cal[ch],endLo ? cal[ch].lo : cal[ch].hi));
      for(int i=0;i<CHANNELS;i++) nowDeg[i]=0;
      swingCh=ch; swingStart=millis(); char e[96];
      if(endLo || endHi) snprintf(e,sizeof e,"%s goes to its %s end (%dus), holds 1 second, comes back.",channelName(ch),endLo ? "low" : "high",endLo ? cal[ch].lo : cal[ch].hi);
      else if(swingFull) snprintf(e,sizeof e,"%s full sweep: %d deg back to +%d deg forward, 4 seconds.",channelName(ch),reachLow(cal[ch]),reachHigh(cal[ch]));
      else snprintf(e,sizeof e,"%s swings 20 degrees: the foot should go toward the %s.",channelName(ch),back ? "tail" : "head");
      setEvent(e);
    }
    sendCal();
  });
  // Phones and laptops check these addresses right after joining. Any answer other than the
  // one they expect makes them show "Sign in to network", which opens the dog's page.
  // Android: /generate_204  Apple: /hotspot-detect.html  Windows: /connecttest.txt, /ncsi.txt
  web.onNotFound([]{ web.sendHeader("Location","http://192.168.4.1/"); web.send(302,"text/html","<a href='http://192.168.4.1/'>RobotDog controls</a>"); });
  web.begin();
  printWifi();
}
void webTick(uint32_t now) {
  if(!wifiUp) return;
  dns.processNextRequest();
  web.handleClient();
  now=millis();   // a request just handled may have started a swing or checked in later than the loop's 'now';
                  // now-start would wrap to a huge number, ending the swing at once and tripping the 4s stop
  if(!armed) armedByWeb=false;
  swingTick(now);
  if(armedByWeb && lesson::finished(now,lastWebPoll,WEB_DEADMAN_MS)) {
    armedByWeb=false; halt("Phone page stopped checking in: motors off.");
  }
}
bool wifiCommand(int n, char **tok) {
  if(strcmp(tok[0],"wifi")) return false;
  printWifi(); return true;
}
