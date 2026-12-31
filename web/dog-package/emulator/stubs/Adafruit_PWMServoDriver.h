#pragma once
#include <Wire.h>
struct Adafruit_PWMServoDriver {
  Adafruit_PWMServoDriver(uint8_t,TwoWire&) {}
  bool begin() { emu::spend(10000); return emu::pcaThere; }
  void setPWMFreq(float) { emu::spend(5000); }
  int setPWM(uint8_t ch,uint16_t on,uint16_t off) {
    emu::spend(550); if(!emu::pcaThere) return 2;
    emu::on[ch]=on; emu::off[ch]=off; return 0;
  }
};
