#pragma once
// Pure logic for the Dog program: poses, moods, per-leg calibration and safety clamps.
// Host-checkable with static_assert; nothing here is a physical measurement.
#include <stdint.h>
#include "LessonLogic.h"
namespace dog {
using lesson::ramp;
constexpr int CHANNELS=5;                 // 0 FL, 1 FR, 2 BL, 3 BR legs; 4 tail (PCA channels)
constexpr int TAIL=lesson::DOG_TAIL_CHANNEL;
static_assert(TAIL==4 && lesson::DOG_LEGS==4, "legs 0-3, tail 4");

// One-leg bench report 2026-11-27: 1000-2000us moved about +/-45 degrees, so about 11us per degree.
// Approximate; each leg's center, direction and limits are set and saved separately.
constexpr int US_PER_10_DEG=111;
constexpr int PULSE_MIN=500, PULSE_MAX=2500;   // never request outside this, whatever the calibration says
constexpr int HARD_LEG_DEG=90, HARD_TAIL_DEG=lesson::DOG_TAIL_MAX_DEG;
constexpr int DEFAULT_LEG_DEG=lesson::DOG_MAX_DEG, DEFAULT_TAIL_DEG=lesson::DOG_TAIL_MAX_DEG;

struct Cal { int center; int dir; int minDeg; int maxDeg; };
// Straight-down point range. Widened 2026-12-10 because back-right calibrated at the old 2000us end.
// Near the ends a leg has less room on one side: pulses are still clamped to 500-2500us.
constexpr int CENTER_MIN=600, CENTER_MAX=2400;
constexpr Cal defaultCal(int ch) {
  return ch==TAIL ? Cal{1500,1,-DEFAULT_TAIL_DEG,DEFAULT_TAIL_DEG} : Cal{1500,1,-DEFAULT_LEG_DEG,DEFAULT_LEG_DEG};
}
constexpr int hardDeg(int ch) { return ch==TAIL ? HARD_TAIL_DEG : HARD_LEG_DEG; }
constexpr bool validCal(int ch, Cal c) {
  return c.center>=CENTER_MIN && c.center<=CENTER_MAX && (c.dir==1 || c.dir==-1)
    && c.minDeg<=0 && c.maxDeg>=0 && c.minDeg>=-hardDeg(ch) && c.maxDeg<=hardDeg(ch);
}
constexpr int clampDeg(Cal c, int deg) { return deg<c.minDeg ? c.minDeg : deg>c.maxDeg ? c.maxDeg : deg; }
constexpr int pulseFor(Cal c, int deg) {
  const int p=c.center+c.dir*clampDeg(c,deg)*US_PER_10_DEG/10;
  return p<PULSE_MIN ? PULSE_MIN : p>PULSE_MAX ? PULSE_MAX : p;
}
constexpr uint16_t ticksFor(int pulse) { return static_cast<uint16_t>((pulse*4096L+10000)/20000); }  // 50Hz

// Poses: leg angles FL, FR, BL, BR; + = foot forward. Tail is centred in every pose.
enum Pose { STAND=0, SIT, BOW, LIE, POSE_COUNT };
constexpr int POSE_DEG[POSE_COUNT][4]={
  {0,0,0,0},          // stand (same as the lesson routine)
  {0,0,35,35},        // sit: back legs forward
  {-35,-35,0,0},      // bow: front legs back
  {90,90,90,90},      // lie flat: Puppy V2 legs swing forward to horizontal (CAD intent)
};
inline const char *poseName(int p) {
  static const char *n[]={"stand","sit","bow","lie"};
  return p>=0 && p<POSE_COUNT ? n[p] : "none";
}
constexpr uint32_t POSE_RAMP_MS=1500, LIE_RAMP_MS=2500;
// Same-side legs touch if the front paw goes far back while the back paw goes far forward.
constexpr bool sidesClear(const int *deg) {
  return lesson::dogSideClear(deg[0],deg[2]) && lesson::dogSideClear(deg[1],deg[3]);
}
// A pose is allowed only if every leg's own limits cover it (no silent clamping of a pose).
constexpr bool poseFits(const Cal *cal, int pose) {
  for(int leg=0;leg<4;leg++) if(clampDeg(cal[leg],POSE_DEG[pose][leg])!=POSE_DEG[pose][leg]) return false;
  return sidesClear(POSE_DEG[pose]);
}
constexpr bool allPosesClear() {
  for(int p=0;p<POSE_COUNT;p++) if(!sidesClear(POSE_DEG[p])) return false;
  return true;
}
static_assert(allPosesClear(), "no pose can make same-side legs touch");

// Moods use the seven existing face animations, in FaceArt order.
enum Mood { AWAKE=0, HAPPY, SLEEPY, CURIOUS, SURPRISED, COOL, CHEEKY, MOOD_COUNT };
struct MoodPlan { int pose; bool wag; };   // pose -1 = stay as is
constexpr MoodPlan MOOD_PLAN[MOOD_COUNT]={
  {STAND,false},   // awake
  {STAND,true},    // happy: stand and wag
  {LIE,false},     // sleepy: lie down (falls back to sit if lie is not calibrated)
  {-1,false},      // curious: face only for now
  {STAND,false},   // surprised: stand up
  {-1,false},      // cool
  {BOW,true},      // cheeky: play bow and wag
};

// Motion is allowed only while armed; arming expires.
constexpr uint32_t ARM_MS=5UL*60UL*1000UL;
constexpr uint32_t WAG_MS=lesson::DOG_WAG_MS*lesson::DOG_WAG_COUNT;
constexpr int tailWag(uint32_t into) { return into>=WAG_MS ? 0 : lesson::dogWagDeg(into%lesson::DOG_WAG_MS); }

// Sensor reactions (MPU6050, m/s2 and deg/s). Ignored while servos move and for a while after.
constexpr float GRAVITY=9.81f, PAT_JOLT=3.0f, TURN_RATE=90.0f;
constexpr uint32_t QUIET_AFTER_MOVE_MS=800, REACT_GAP_MS=2500, IDLE_SLEEP_MS=2UL*60UL*1000UL, TIP_MS=400;

static_assert(validCal(0,defaultCal(0)) && validCal(TAIL,defaultCal(TAIL)), "defaults valid");
static_assert(validCal(0,Cal{2100,1,-40,40}) && !validCal(0,Cal{500,1,-40,40}) && !validCal(0,Cal{2500,1,-40,40}) && !validCal(0,Cal{1500,2,-40,40}) && !validCal(TAIL,Cal{1500,1,-40,40}), "bad cal rejected");
static_assert(pulseFor(defaultCal(0),0)==1500 && pulseFor(defaultCal(0),90)==1500+40*US_PER_10_DEG/10, "default limits clamp to 40 deg");
static_assert(pulseFor(Cal{1500,-1,-45,45},45)==1500-45*US_PER_10_DEG/10, "direction flips the pulse");
static_assert(pulseFor(Cal{2000,1,-90,90},90)==PULSE_MAX, "pulse never leaves 500-2500us");
static_assert(ticksFor(1500)==307, "1500us at 50Hz");
constexpr Cal DEFAULTS[4]={defaultCal(0),defaultCal(1),defaultCal(2),defaultCal(3)};
static_assert(poseFits(DEFAULTS,STAND) && poseFits(DEFAULTS,SIT) && poseFits(DEFAULTS,BOW), "stand, sit, bow fit default limits");
static_assert(!poseFits(DEFAULTS,LIE), "lie down needs measured, widened limits first");
static_assert(tailWag(200)==lesson::DOG_TAIL_WAG_DEG && tailWag(WAG_MS)==0, "tail wag then rest");
}
