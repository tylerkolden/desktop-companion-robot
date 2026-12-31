#pragma once
// Stand-in for the Arduino core, so the real Dog program compiles for a web page.
// Time is a pretend clock: each I2C message, print and sensor read costs about as long as on the real
// chip, so millis() moves forward while the program works, as it does on the dog.
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define PROGMEM
#define PI 3.1415926535897932384626433832795
#define pgm_read_word(p) (*(const uint16_t*)(p))
#define pgm_read_byte(p) (*(const uint8_t*)(p))
typedef const char *PGM_P;
enum { ADC_11db=3 };
namespace emu {
  extern uint64_t us;                      // the pretend clock, microseconds
  inline void spend(uint32_t t) { us+=t; }
  void out(const char *s, size_t n);       // text for the USB monitor
  // The stand-in parts, set from the page
  extern bool pcaThere, imuThere, oledThere, senseWired;
  extern int cellMv;                       // battery voltage after the switch; 0 = none
  extern bool pulldown;
  extern float ax,ay,az,gx,gy,gz,temp;     // what the motion sensor feels
  extern uint16_t on[16], off[16];         // servo board registers
  extern uint8_t oled[1024];
}
inline uint32_t millis() { return uint32_t(emu::us/1000); }
inline uint32_t micros() { return uint32_t(emu::us); }
inline void delay(uint32_t ms) { emu::spend(ms*1000); }
struct String {
  char s[128]={0};
  String() {}
  String(const char *c) { strncpy(s,c,sizeof s-1); }
  const char *c_str() const { return s; }
  long toInt() const { return atol(s); }
  bool operator==(const char *c) const { return !strcmp(s,c); }
};
struct SerialPort {
  char in[512]; int head=0, tail=0;
  void begin(long) {}
  int available() { return (tail-head+512)%512; }
  int read() { if(head==tail) return -1; const char c=in[head]; head=(head+1)%512; return c; }
  void feed(char c) { const int n=(tail+1)%512; if(n!=head) { in[tail]=c; tail=n; } }
  void print(const char *s) { emu::out(s,strlen(s)); }
  void println(const char *s="") { print(s); print("\n"); }
  __attribute__((format(printf,2,3))) void printf(const char *f, ...) {
    char b[512]; va_list v; va_start(v,f); vsnprintf(b,sizeof b,f,v); va_end(v); print(b);
  }
};
extern SerialPort Serial;
inline void analogSetPinAttenuation(int,int) {}
// The battery wire goes through two 100k resistors, so the pin sees half. A bare pin floats.
inline uint32_t analogReadMilliVolts(int) {
  emu::spend(60);
  if(emu::senseWired) return emu::pulldown ? emu::cellMv*45/145 : emu::cellMv/2;   // 45k pull-down is typical
  return emu::pulldown ? 0 : 900;
}
