#pragma once
// Pure logic for the Dog program: poses, tricks, moods, per-leg calibration and safety clamps.
// Host-checkable with static_assert; nothing here is a physical measurement.
// Poses and tricks match the Puppy V2 3D viewer (robot-dog/puppy-3d-viewer.html): stand, sit,
// play bow, lie flat, shake hands, sit and scratch, pee, walk, wag. Tummy rub needs the dog to roll
// itself over, which hip-only legs cannot do, so it is not included.
#include <stdint.h>
#include "LessonLogic.h"
namespace dog {
using lesson::ramp;
constexpr int CHANNELS=5;                 // 0 FL, 1 FR, 2 BL, 3 BR legs; 4 tail (PCA channels)
constexpr int TAIL=lesson::DOG_TAIL_CHANNEL;
static_assert(TAIL==4 && lesson::DOG_LEGS==4, "legs 0-3, tail 4");

// One-leg bench report 2026-11-27: 1000-2000us moved about +/-45 degrees, so about 11us per degree.
// Approximate; each leg's straight-down point and direction are calibrated and saved separately.
constexpr int US_PER_10_DEG=111;
constexpr int PULSE_MIN=500, PULSE_MAX=2500;   // never request outside this, whatever the calibration says
constexpr int HARD_LEG_DEG=90, HARD_TAIL_DEG=lesson::DOG_TAIL_MAX_DEG;
// Legs may use the full +/-90 degrees the Puppy V2 CAD allows (lie flat = +90). A leg whose
// straight-down point is far from 1500us reaches less on one side; reachDeg() reports that.
constexpr int DEFAULT_LEG_DEG=HARD_LEG_DEG, DEFAULT_TAIL_DEG=lesson::DOG_TAIL_MAX_DEG;
// Limits saved by earlier builds (+/-40) are upgraded to the new default when loaded.
constexpr int OLD_DEFAULT_LEG_DEG=40;

struct Cal { int center; int dir; int minDeg; int maxDeg; };
// Straight-down point range. Widened 2026-12-10 because back-right calibrated at the old 2000us end.
constexpr int CENTER_MIN=600, CENTER_MAX=2400;
constexpr Cal defaultCal(int ch) {
  return ch==TAIL ? Cal{1500,1,-DEFAULT_TAIL_DEG,DEFAULT_TAIL_DEG} : Cal{1500,1,-DEFAULT_LEG_DEG,DEFAULT_LEG_DEG};
}
constexpr int hardDeg(int ch) { return ch==TAIL ? HARD_TAIL_DEG : HARD_LEG_DEG; }
constexpr bool validCal(int ch, Cal c) {
  return c.center>=CENTER_MIN && c.center<=CENTER_MAX && (c.dir==1 || c.dir==-1)
    && c.minDeg<=0 && c.maxDeg>=0 && c.minDeg>=-hardDeg(ch) && c.maxDeg<=hardDeg(ch);
}
// Furthest angle each way that this leg can reach: its limits, and the 500-2500us pulse range.
constexpr int pulseRoomDeg(int us) { return us*10/US_PER_10_DEG; }
constexpr int reachHigh(Cal c) {   // most forward (+) angle
  const int room=pulseRoomDeg(c.dir>0 ? PULSE_MAX-c.center : c.center-PULSE_MIN);
  return room<c.maxDeg ? room : c.maxDeg;
}
constexpr int reachLow(Cal c) {    // most backward (-) angle
  const int room=-pulseRoomDeg(c.dir>0 ? c.center-PULSE_MIN : PULSE_MAX-c.center);
  return room>c.minDeg ? room : c.minDeg;
}
constexpr int reachDeg(Cal c, int deg) { return deg>reachHigh(c) ? reachHigh(c) : deg<reachLow(c) ? reachLow(c) : deg; }
constexpr int pulseFor(Cal c, int deg) {
  const int p=c.center+c.dir*reachDeg(c,deg)*US_PER_10_DEG/10;
  return p<PULSE_MIN ? PULSE_MIN : p>PULSE_MAX ? PULSE_MAX : p;
}
constexpr uint16_t ticksFor(int pulse) { return static_cast<uint16_t>((pulse*4096L+10000)/20000); }  // 50Hz

// Poses: leg angles FL, FR, BL, BR; + = foot forward. Tail is centred in every pose.
enum Pose { STAND=0, SIT, BOW, LIE, LEAN, POSE_COUNT };
constexpr int POSE_DEG[POSE_COUNT][4]={
  {0,0,0,0},          // stand
  {0,0,70,70},        // sit: back legs forward under the body (3D viewer: back 70)
  {-60,-60,0,0},      // play bow: front legs back (3D viewer: front -60)
  {90,90,90,90},      // lie flat: all legs forward to horizontal (3D viewer: 90 / 90)
  {-20,-20,20,20},    // lean: the base of the pee trick (3D viewer: front -20, back 20)
};
inline const char *poseName(int p) {
  static const char *n[]={"stand","sit","bow","lie","lean"};
  return p>=0 && p<POSE_COUNT ? n[p] : "none";
}
constexpr uint32_t POSE_RAMP_MS=600, LIE_RAMP_MS=900;   // faster than the lesson routine, still not a jump

// Tricks: a base pose, then one or more legs animate on top of it for a while.
enum Trick { T_NONE=0, T_SHAKE, T_SCRATCH, T_PEE, T_WALK, TRICK_COUNT };
struct TrickPlan { int base; uint32_t ms; };
constexpr TrickPlan TRICK_PLAN[TRICK_COUNT]={
  {STAND,0},
  {SIT,5000},      // shake hands: sit, lift the left front paw and wave it
  {SIT,4000},      // sit and scratch: sit, kick the left back leg up and scratch fast
  {LEAN,4000},     // pee: lean forward, lift the left back leg up behind
  {STAND,12000},   // walk: diagonal legs swing together (a shuffle in place on hip-only legs)
};
inline const char *trickName(int t) {
  static const char *n[]={"none","shake","scratch","pee","walk"};
  return t>=0 && t<TRICK_COUNT ? n[t] : "none";
}
constexpr int SHAKE_LIFT=70, SHAKE_WAVE=20, SCRATCH_LIFT=80, SCRATCH_KICK=12, PEE_LIFT=-60, WALK_SWING=22;
constexpr uint32_t TRICK_RAMP_MS=500, SHAKE_PERIOD_MS=1000, SCRATCH_PERIOD_MS=250, WALK_PERIOD_MS=1600;

// Same-side legs touch if the front paw goes far back while the back paw goes far forward.
constexpr bool sidesClear(const int *deg) {
  return lesson::dogSideClear(deg[0],deg[2]) && lesson::dogSideClear(deg[1],deg[3]);
}
constexpr bool allPosesClear() {
  for(int p=0;p<POSE_COUNT;p++) if(!sidesClear(POSE_DEG[p])) return false;
  return true;
}
static_assert(allPosesClear(), "no pose can make same-side legs touch");
// Worst cases of each trick stay clear: shake (front-left up to 90 while sitting), scratch
// (back-left to 92 with front 0), pee (back-left -60 with front -20), walk (+/-22).
constexpr int SHAKE_WORST[4]={SHAKE_LIFT+SHAKE_WAVE,0,70,70}, SCRATCH_WORST[4]={0,0,SCRATCH_LIFT+SCRATCH_KICK,70};
constexpr int PEE_WORST[4]={-20,-20,PEE_LIFT,20}, WALK_WORST[4]={-WALK_SWING,WALK_SWING,WALK_SWING,-WALK_SWING};
static_assert(sidesClear(SHAKE_WORST) && sidesClear(SCRATCH_WORST) && sidesClear(PEE_WORST) && sidesClear(WALK_WORST), "tricks keep legs apart");

// Moods use the seven existing face animations, in FaceArt order, and the 3D viewer's actions.
enum Mood { AWAKE=0, HAPPY, SLEEPY, CURIOUS, SURPRISED, COOL, CHEEKY, MOOD_COUNT };
struct MoodPlan { int pose; int trick; bool wag; };   // pose -1 = stay as is
constexpr MoodPlan MOOD_PLAN[MOOD_COUNT]={
  {STAND,T_NONE,false},   // awake: stand up
  {STAND,T_NONE,true},    // happy: stand and wag
  {LIE,T_NONE,false},     // sleepy: lie flat
  {BOW,T_NONE,true},      // curious: play bow and wag
  {STAND,T_NONE,false},   // surprised: stand up straight away
  {SIT,T_NONE,false},     // cool: sit
  {-1,T_SHAKE,false},     // cheeky: shake hands
};

// Motion is allowed only while armed; arming expires.
constexpr uint32_t ARM_MS=5UL*60UL*1000UL;
constexpr uint32_t WAG_MS=lesson::DOG_WAG_MS*lesson::DOG_WAG_COUNT;
constexpr int tailWag(uint32_t into) { return into>=WAG_MS ? 0 : lesson::dogWagDeg(into%lesson::DOG_WAG_MS); }

// Sensor reactions (MPU6050, m/s2 and deg/s). Ignored while servos move and for a while after.
constexpr float GRAVITY=9.81f, PAT_JOLT=3.0f, TURN_RATE=90.0f;
constexpr uint32_t QUIET_AFTER_MOVE_MS=800, REACT_GAP_MS=2500, IDLE_SLEEP_MS=2UL*60UL*1000UL, TIP_MS=400;

static_assert(validCal(0,defaultCal(0)) && validCal(TAIL,defaultCal(TAIL)), "defaults valid");
static_assert(validCal(0,Cal{2100,1,-90,90}) && !validCal(0,Cal{500,1,-40,40}) && !validCal(0,Cal{2500,1,-40,40})
  && !validCal(0,Cal{1500,2,-40,40}) && !validCal(TAIL,Cal{1500,1,-40,40}), "calibration checks");
static_assert(pulseFor(defaultCal(0),0)==1500 && pulseFor(defaultCal(0),90)==1500+90*US_PER_10_DEG/10, "centred leg reaches 90");
static_assert(pulseFor(Cal{1500,-1,-90,90},45)==1500-45*US_PER_10_DEG/10, "direction flips the pulse");
static_assert(reachHigh(Cal{1875,1,-90,90})==56 && reachDeg(Cal{1875,1,-90,90},70)==56, "a leg calibrated at 1875us reaches only 56 deg forward");
static_assert(reachHigh(Cal{2000,-1,-90,90})==90 && reachLow(Cal{2000,-1,-90,90})==-45, "direction -1 at 2000us: full forward, 45 back");
static_assert(pulseFor(Cal{2400,1,-90,90},90)<=PULSE_MAX && pulseFor(Cal{600,1,-90,90},-90)>=PULSE_MIN, "pulse never leaves 500-2500us");
static_assert(ticksFor(1500)==307, "1500us at 50Hz");
static_assert(tailWag(200)==lesson::DOG_TAIL_WAG_DEG && tailWag(WAG_MS)==0, "tail wag then rest");
}
