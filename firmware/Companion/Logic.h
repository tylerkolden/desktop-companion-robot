#pragma once
#include <stdint.h>

namespace companion {
constexpr uint32_t elapsed(uint32_t now, uint32_t then) { return now - then; }
constexpr int showPhase(uint32_t now, uint32_t start) {
  return elapsed(now, start) >= 12000 ? 4 : elapsed(now, start) / 3000;
}
// 0=center, 1=small offset, 2=off. Unsigned elapsed handles millis rollover.
constexpr int benchPhase(uint32_t now, uint32_t start) {
  return elapsed(now, start) >= 1000 ? 2 : (elapsed(now, start) >= 500 ? 1 : 0);
}
constexpr int clampPulse(int value, int low, int high) {
  return value < low ? low : (value > high ? high : value);
}
constexpr bool validLimits(int low, int center, int high) {
  return low >= 1300 && high <= 1700 && low < center && center < high;
}
// Magnitude thresholds are provisional and must be tuned on the actual rigid mount.
struct TapDetector {
  bool pending = false;
  bool high = false;
  uint32_t first = 0;
  constexpr bool update(float magnitude, uint32_t now) {
    if (pending && elapsed(now, first) > 500) pending = false;
    const bool rising = !high && magnitude > 15.0f;
    if (magnitude < 12.0f) high = false;
    if (!rising) return false;
    high = true;
    if (pending) {
      const uint32_t gap = elapsed(now, first);
      if (gap >= 100 && gap <= 500) { pending = false; return true; }
      return false;
    }
    pending = true;
    first = now;
    return false;
  }
};
constexpr bool uprightState(bool previous, float z) {
  return previous ? z > 3.0f : z > 7.0f;
}
// --- Battery (cordless 2S power belly, 2026-12-08) ---
// Battery: 2S 7.4V LiPo (8.4V full, 6.0V flat). Its voltage reaches pin A1 (GPIO3) through a divider:
// three 100k resistors in a row on top, one 100k to GND, so the pin sees a quarter (8.4V -> 2.1V, under the
// ~2.5V the ESP32-C3 ADC reads at 11dB). A reading under 2000mV (500mV at the pin) means no battery is switched on.
constexpr int batteryMv(int pinMv) { return pinMv * 4; }
enum class Battery : uint8_t { Absent, Ok, Low, Empty };
// Thresholds for 2 cells, measured while the dog is working (voltage sags under load):
// Low = 3.5V per cell: no NEW movement starts. Empty = 3.3V per cell: everything stops.
// Going back up needs 300mV more (hysteresis), so a sag during one step doesn't flicker the state.
// This pack has NO protection board: never leave it switched on when EMPTY.
constexpr int BATTERY_LOW_MV = 7000, BATTERY_EMPTY_MV = 6600, BATTERY_HYSTERESIS_MV = 300;
constexpr Battery batteryState(Battery previous, int mv) {
  return mv < 2000 ? Battery::Absent
       : mv < BATTERY_EMPTY_MV ? Battery::Empty
       : (previous == Battery::Empty && mv < BATTERY_EMPTY_MV + BATTERY_HYSTERESIS_MV) ? Battery::Empty
       : mv < BATTERY_LOW_MV ? Battery::Low
       : ((previous == Battery::Low || previous == Battery::Empty) && mv < BATTERY_LOW_MV + BATTERY_HYSTERESIS_MV) ? Battery::Low
       : Battery::Ok;
}
constexpr bool motionAllowed(Battery b) { return b == Battery::Absent || b == Battery::Ok; }
// Current budget: the 5V 5A UBEC (6A for 20s) feeds the servos. Four SG90 legs moving under load draw
// roughly 2-3A, so all four legs may move at once (plus the tail). Only stalled servos (~0.7A each) come near the limit.
constexpr int MAX_LEGS_MOVING = 4;
constexpr bool mayStartMove(int legsMovingNow) { return legsMovingNow < MAX_LEGS_MOVING; }
}
