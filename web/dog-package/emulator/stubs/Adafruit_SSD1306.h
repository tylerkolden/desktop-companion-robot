#pragma once
#include <Wire.h>
enum { SSD1306_WHITE=1, SSD1306_SWITCHCAPVCC=2 };
struct Adafruit_SSD1306 {
  uint8_t b[1024];
  Adafruit_SSD1306(int,int,TwoWire*,int,long,long) {}
  bool begin(int,int,bool,bool) { return emu::oledThere; }
  void clearDisplay() { memset(b,0,sizeof b); }
  void drawBitmap(int,int,const uint8_t *p,int,int,int) { memcpy(b,p,1024); }
  void display() { emu::spend(24000); if(emu::oledThere) memcpy(emu::oled,b,1024); }   // 1 KB at 400 kHz
};
