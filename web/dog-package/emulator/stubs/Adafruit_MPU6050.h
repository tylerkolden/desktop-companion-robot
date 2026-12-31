#pragma once
#include <Wire.h>
enum { MPU6050_RANGE_8_G, MPU6050_RANGE_500_DEG, MPU6050_BAND_21_HZ };
struct sensors_event_t { struct { float x,y,z; } acceleration, gyro; float temperature; };
struct Adafruit_MPU6050 {
  bool begin(uint8_t,TwoWire*) { emu::spend(100000); return emu::imuThere; }
  void setAccelerometerRange(int) {} void setGyroRange(int) {} void setFilterBandwidth(int) {}
  bool getEvent(sensors_event_t *a,sensors_event_t *g,sensors_event_t *t) {
    emu::spend(1700); if(!emu::imuThere) return false;
    a->acceleration={emu::ax,emu::ay,emu::az}; const float r=PI/180;
    g->gyro={emu::gx*r,emu::gy*r,emu::gz*r}; t->temperature=emu::temp; return true;
  }
};
