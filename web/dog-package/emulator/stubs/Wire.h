#pragma once
#include <Arduino.h>
struct TwoWire {
  uint8_t a=0;
  void begin(int,int) {} void setClock(long) {} void setTimeOut(int) {}
  void beginTransmission(uint8_t x) { a=x; }
  int endTransmission() {
    emu::spend(200);
    const bool ok=(a==0x40 && emu::pcaThere) || (a==0x68 && emu::imuThere) || (a==0x3C && emu::oledThere);
    return ok ? 0 : 2;
  }
};
extern TwoWire Wire;
