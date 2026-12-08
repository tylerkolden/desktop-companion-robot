#pragma once
#include "Logic.h"
// Build-time regression tests execute the same pure logic used by the firmware.
namespace companion_tests {
static_assert(companion::showPhase(2999, 0) == 0, "hello lasts three seconds");
static_assert(companion::showPhase(3000, 0) == 1, "curious scene boundary");
static_assert(companion::showPhase(6000, 0) == 2, "happy scene boundary");
static_assert(companion::showPhase(9000, 0) == 3, "rest at center before stop");
static_assert(companion::showPhase(12000, 0) == 4, "show deadline stops");
static_assert(companion::showPhase(20000, 0) == 4, "late loop cannot restart show");
static_assert(companion::showPhase(11744, 0xFFFFFF00u) == 4, "show rollover stop");
constexpr bool tapSequence() {
  companion::TapDetector t;
  if (t.update(16, 1000)) return false;
  if (t.update(18, 1100)) return false; // held high is not a second tap
  t.update(9.8f, 1150);
  return t.update(16, 1300);
}
constexpr bool expiredTap() {
  companion::TapDetector t;
  t.update(16, 1000); t.update(9.8f, 1200);
  return !t.update(16, 1600);
}
constexpr bool bounce() {
  companion::TapDetector t;
  t.update(16, 1000); t.update(9, 1010);
  return !t.update(16, 1050);
}
constexpr bool wrappedTap() {
  companion::TapDetector t;
  t.update(16, 0xFFFFFF00u); t.update(9, 0xFFFFFF20u);
  return t.update(16, 44);
}
static_assert(companion::benchPhase(499, 0) == 0, "bench center duration");
static_assert(companion::benchPhase(500, 0) == 1, "bench offset boundary");
static_assert(companion::benchPhase(999, 0) == 1, "bench offset duration");
static_assert(companion::benchPhase(1000, 0) == 2, "bench automatic stop");
static_assert(companion::benchPhase(2000, 0) == 2, "late loop must stop");
static_assert(companion::benchPhase(744, 0xFFFFFF00u) == 2, "bench rollover stop");
static_assert(tapSequence(), "double tap or edge detection regression");
static_assert(expiredTap(), "expired tap accepted");
static_assert(bounce(), "tap bounce accepted");
static_assert(wrappedTap(), "millis rollover breaks taps");
static_assert(companion::elapsed(20, 0xFFFFFFF0u) == 36, "rollover timer");
static_assert(companion::clampPulse(1200, 1400, 1600) == 1400, "low clamp");
static_assert(companion::clampPulse(1800, 1400, 1600) == 1600, "high clamp");
static_assert(companion::clampPulse(1500, 1400, 1600) == 1500, "center clamp");
static_assert(!companion::validLimits(1600, 1500, 1400), "reversed limits");
static_assert(!companion::validLimits(500, 1500, 2500), "unsafe limits");
static_assert(companion::validLimits(1450, 1500, 1550), "valid limits");
static_assert(companion::uprightState(true, 5), "orientation hysteresis");
static_assert(!companion::uprightState(false, 5), "orientation hysteresis");
static_assert(companion::batteryMv(1850) == 7400, "divider gives a quarter of the battery voltage");
static_assert(companion::batteryState(companion::Battery::Ok, 1200) == companion::Battery::Absent, "USB only reads as absent");
static_assert(companion::batteryState(companion::Battery::Absent, 8200) == companion::Battery::Ok, "full battery ok");
static_assert(companion::batteryState(companion::Battery::Ok, 6900) == companion::Battery::Low, "low threshold");
static_assert(companion::batteryState(companion::Battery::Low, 7200) == companion::Battery::Low, "low hysteresis holds");
static_assert(companion::batteryState(companion::Battery::Low, 7400) == companion::Battery::Ok, "recovers above hysteresis");
static_assert(companion::batteryState(companion::Battery::Ok, 6400) == companion::Battery::Empty, "empty threshold");
static_assert(companion::batteryState(companion::Battery::Empty, 6800) == companion::Battery::Empty, "empty hysteresis holds");
static_assert(companion::batteryState(companion::Battery::Empty, 6950) == companion::Battery::Low, "empty recovers to low, not ok");
static_assert(!companion::motionAllowed(companion::Battery::Low), "no new motion on low battery");
static_assert(companion::motionAllowed(companion::Battery::Absent), "bench (wall supply) still works");
static_assert(companion::mayStartMove(3) && !companion::mayStartMove(4), "all four legs may move at once");
}
