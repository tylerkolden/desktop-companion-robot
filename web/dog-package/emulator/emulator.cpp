// The Dog program, running in a web page. Dog.ino and Web.ino below are the real files, unchanged.
#include <Arduino.h>
#include <Preferences.h>
namespace emu {
  uint64_t us=0; bool pcaThere=true, imuThere=true, oledThere=true, senseWired=true, pulldown=false; int cellMv=0;
  float ax=0,ay=0,az=-9.81f,gx=0,gy=0,gz=0,temp=26; uint16_t on[16]={0}, off[16]={0}; uint8_t oled[1024]={0};
  char log[16384]; int logLen=0;
  void out(const char *s,size_t n) { spend(uint32_t(n)*2); for(size_t i=0;i<n && logLen<int(sizeof log);i++) log[logLen++]=s[i]; }
}
SerialPort Serial;
Preferences::Item Preferences::items[64]; int Preferences::count=0;
void setup(); void loop();
#include "Dog.ino"
#include "Web.ino"
TwoWire Wire; WiFiClass WiFi;
#define API extern "C" __attribute__((visibility("default"), used))
static char text[512];
API char *textIn() { return text; }
API void boot() { setup(); }
API void run(int ms) { const uint64_t end=emu::us+uint64_t(ms)*1000; while(emu::us<end) { loop(); emu::spend(200); } }
API double clockMs() { return emu::us/1000.0; }
API void parts(int pca,int imuOn,int oled,int sense,int mv) { emu::pcaThere=pca; emu::imuThere=imuOn; emu::oledThere=oled; emu::senseWired=sense; emu::cellMv=mv; }
API void feel(float ax,float ay,float az,float gx,float gy,float gz,float t) { emu::ax=ax; emu::ay=ay; emu::az=az; emu::gx=gx; emu::gy=gy; emu::gz=gz; emu::temp=t; }
API void key(int c) { Serial.feed(char(c)); }
API void request() { web.request(text); }
API int answered() { return web.waiting ? 0 : web.code; }
API const uint8_t *answer() { return web.body; }
API int answerLen() { return int(web.len); }
API const char *answerType() { return web.type; }
API const char *logText() { return emu::log; }
API int logTake() { const int n=emu::logLen; emu::logLen=0; return n; }
API const uint8_t *screen() { return emu::oled; }
API int pulse(int ch) { return emu::off[ch]>=4096 || !emu::off[ch] ? 0 : (int(emu::off[ch])*20000+2048)/4096; }   // microseconds; 0 = no signal
API void flashClear() { Preferences::count=0; }
API void flashPut(int v) { store.putInt(text,v); }
API int flashCount() { return Preferences::count; }
API const char *flashKey(int i) { return Preferences::items[i].k; }
API int flashValue(int i) { return Preferences::items[i].v; }
