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
  char j[360];
  const unsigned long left=armed ? (ARM_MS-lesson::elapsed(millis(),armedAt))/1000 : 0;
  snprintf(j,sizeof j,"{\"mood\":\"%s\",\"pose\":\"%s\",\"armed\":%s,\"left\":%lu,\"moving\":%s,\"ax\":%.1f,\"ay\":%.1f,\"az\":%.1f,\"temp\":%.1f,"
    "\"imu\":%s,\"oled\":%s,\"pca\":%s,\"event\":\"%s\"}",
    faceName(mood),poseName(pose),armed ? "true" : "false",left,(moving||wagging) ? "true" : "false",ax,ay,az,temp,
    imuReady ? "true" : "false",displayReady ? "true" : "false",driverReady ? "true" : "false",lastEvent);
  web.sendHeader("Cache-Control","no-store");
  web.send(200,"application/json",j);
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
  web.onNotFound([]{ web.sendHeader("Location","http://192.168.4.1/"); web.send(302,"text/plain",""); });
  web.begin();
  printWifi();
}
void webTick(uint32_t now) {
  if(!wifiUp) return;
  dns.processNextRequest();
  web.handleClient();
  if(!armed) armedByWeb=false;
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
