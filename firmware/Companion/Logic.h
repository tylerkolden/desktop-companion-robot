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
// --- Battery (cordless power belly, 2026-12-08) ---
// The battery voltage reaches pin A1 (GPIO3) through two equal 100k resistors, so the pin sees half.
// A reading under 500mV at the pin means no battery is switched on (USB only, or the divider is absent).
constexpr int batteryMv(int pinMv) { return pinMv * 2; }
enum class Battery : uint8_t { Absent, Ok, Low, Empty };
// Thresholds are for the JLJLUP 3.7V pack measured while the dog is working (voltage sags under load).
// Low: no NEW movement starts; Empty: everything stops. Going back up needs 150mV more (hysteresis),
// so a sag during one step doesn't flicker the state.
constexpr int BATTERY_LOW_MV = 3500, BATTERY_EMPTY_MV = 3300, BATTERY_HYSTERESIS_MV = 150;
constexpr Battery batteryState(Battery previous, int mv) {
  return mv < 1000 ? Battery::Absent
       : mv < BATTERY_EMPTY_MV ? Battery::Empty
       : (previous == Battery::Empty && mv < BATTERY_EMPTY_MV + BATTERY_HYSTERESIS_MV) ? Battery::Empty
       : mv < BATTERY_LOW_MV ? Battery::Low
       : ((previous == Battery::Low || previous == Battery::Empty) && mv < BATTERY_LOW_MV + BATTERY_HYSTERESIS_MV) ? Battery::Low
       : Battery::Ok;
}
constexpr bool motionAllowed(Battery b) { return b == Battery::Absent || b == Battery::Ok; }
// Current budget: the battery's listing gives about 1.5A maximum. Standing (all legs holding) plus
// ONE leg moving fits; two legs moving at once does not. Walking code must move one leg at a time.
constexpr int MAX_LEGS_MOVING = 1;
constexpr bool mayStartMove(int legsMovingNow) { return legsMovingNow < MAX_LEGS_MOVING; }
}
