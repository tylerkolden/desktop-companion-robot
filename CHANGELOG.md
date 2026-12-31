# Changelog

## Package fixes after a second check — 2026-12-31

- Every connection and polarity in the four drawings was traced again and is right.
- Guide: how to join wires to push-on pins, which power board holes to use, USB before the wall supply, and a check of the motor board's capacitor before VOUT is connected.
- Drawing 4 shows the fuse, resistors and 0.1 uF capacitor. README describes the insert and screw kit.

## Complete robot dog package — 2026-12-31

- `robot-dog-package/`: one folder that opens in a browser and works without internet. Emulator, simulator, STL files, wiring, code links, guide and reference.
- Emulator: the unmodified Dog program compiled for the browser, with stand-in parts. It reproduces both bugs of the 11 December program (Full sweep, phone stop) and shows the updated program fixes them in software.
- Simulator: real part shapes, motors, resting tilt, motion sensor, battery and power board. Currents are estimates.
- Four new wiring drawings for the battery-inside design, wall power and part placement.
- New hands-on guide and reference. README, plan, CAD and wiring pages now point to them; older pages are marked as history.
- README: a full shopping list for the whole dog, with confirmed and unconfirmed links marked.
- Brings the work of pull requests 1 to 6 together. Nothing here was tried on the real dog.

## Dog program: fixes from the final design review — 2026-12-31

- **Full sweep and Swing did nothing.** The page's request arrived after the loop had read the clock, so "time since start" wrapped round to a huge number and the swing ended at once. The clock is now read again after each request.
- **The 4-second safety stop never worked.** The program compared the command with "motors on" after the command had been cut into words, so it never knew the page had switched the motors on. Closing the page now stops the motors after 4 seconds. The ground station checks in when the motors were switched on from it.
- **Servos start one at a time** (150 ms apart) on the first move after Motors on, so their starting currents don't add up.
- **Battery guard:** several readings in a row must agree. LOW is 3.3 V for 2 seconds, EMPTY is 3.0 V for half a second. A bare D1 pin (no sense wire) is found at boot and ignored. The phone can no longer turn the guard off.
- **Servo driver:** if it drops out, the program finds it again and turns every output off first.
- The review checked the program's code on a PC with stand-in parts, before and after. It now also builds with robot.ps1 for the XIAO ESP32C3, and the build-time checks pass. Not uploaded, and not tested on the dog. The pull-down test for a bare D1 pin is untested on the chip: if it can't tell, the guard stays on.

## Dog program: low-battery guard — 2026-12-31

- The Dog program reads the battery from a sense wire on D1 (GPIO3), through a 100k/100k divider, as in docs/POWER-BELLY.md section 9. The thresholds and logic are the same as in the Companion program.
- **LOW** is under 3.5 V: no new movement starts (motors on, poses, tricks, calibration swings). **EMPTY** is under 3.3 V: every servo output stops at once. The state goes back up only after a 150 mV rise.
- On wall power or USB, the pin reads under 1 V, so the dog reports no battery and works as before. There is no one-leg-at-a-time limit, because the 18650 cell feeds all the legs together.
- New commands: `battery`, and `battery ignore on|off` (saved) in case the pin misreads on a dog without the sense wire. The phone page, `/state` (`bat`, `bst`), the ground station tiles and the recordings show the battery.
- Builds without errors, and the build-time checks pass. Not uploaded, and not tested with a battery: the battery parts are not bought yet. The thresholds are first guesses until a real runtime test.

## Ground station modes and session analysis — 2026-12-11

- The dashboard has Kid, High school and College modes. Kid mode has big buttons, the real face and a plain sentence about the dog. High school mode has charts, each explained. College mode adds raw readings, analysis, the calibration table and a report.
- Each run records a session folder: session.json, telemetry.csv, events.jsonl, calibration.jsonl and report.md. The report shows how each pose changed the measured body tilt, how long each command took to start and finish, sensor and link faults, and heading drift. It ends with a section for Claude.
- Dog firmware: `/state` now reports a firmware tag (build date and time) and the uptime. `/cal?watch=1` reads the calibration without counting as a control-page check-in.
- Checked against a stand-in dog. Not yet run against the real dog.

## Ground station — 2026-12-10

- `web/ground-station/groundstation.py`: a laptop dashboard (Python standard library only) for the club. It shows live telemetry tiles, 60 s charts, an event log and CSV recording to `build/telemetry/`, alongside the dog's own control page. Other computers get view-only access with `--share`, or control with `--share-control`.
- Dog firmware: `/state?watch=1` reads status without counting as a control-page check-in, so the 4 s motor stop still works. The hotspot now allows 4 devices instead of 2. A refused Motors on (dog tipped over, or the servo driver not answering) is now explained on the phone page, where before nothing happened.
- Joining the hotspot now opens the control page by itself (captive portal: DHCP option 114 plus redirects). `start-groundstation.ps1` joins the PC to RobotDog, starts the ground station and opens the dashboard.
- Design change (owner's choice): the RobotDog hotspot is now open, with no password. Anyone in range can join and use the controls. The motor safety limits are unchanged: Motors on, the 5-minute limit, STOP, and the 4-second page stop. `wifi new` is removed.
- Checked against a stand-in dog on the PC. Not yet run against the real dog.

## Dog program: 3D-model parity and live 3D phone page — 2026-12-10

- Poses now match the Puppy V2 3D viewer: sit back legs +70, play bow front legs -60, lie flat all +90. Added the viewer's tricks: shake hands, sit and scratch, pee, walk (tummy rub left out: the dog can't roll itself over). Moods map to these actions.
- Design change: leg limits default to +/-90 (the CAD range) instead of +/-40, and lie is no longer blocked. Limits saved as +/-40 by earlier builds are upgraded on load. Each leg is clamped to what its straight-down point can reach in 500-2500us, and left/right legs are matched. Not tested on the robot yet.
- Pose moves take 0.6 s (lie 0.9 s) instead of 1.5 s.
- Calibration: each leg now also has its own pulse ends (default 500/2500us, adjustable 400-2600us, `cal <ch> ends <lo> <hi>` or Low/High buttons with Test on the phone), so a servo with more travel can use it. Phone calibration adds Full sweep (furthest back to furthest forward in 4 s). Code comments explain the calibration model and program layout.
- Motion sensor: tilt from gravity and a relative heading from the gyro (drifts; `heading zero`).
- Phone page: a live 3D dog drawn without any library (the hotspot has no internet) that shows sensor tilt/heading, the commanded leg angles and the actual OLED face; calibration collapsed by default with Swing back and per-leg reach; touch reactions explained.

## Body, head and power design — 2026-12-02 to 2026-12-31

- Full-dog check + Body V9 (2026-12-08): every hole, screw reach, insert wall, motion sweep and load checked from the STLs. Body V9: tail servo holes back to 1.7 pilots for M2 x 6 (the 3.4 insert holes left 0.7mm beside the servo opening). Head V4 face bosses widened to leave 1.55mm around the inserts. Not printed.
- Head V4 + Ears V3 (2026-12-08): the screen now slides in from the FRONT and is held by a separate face plate with 2 screws from the front (the V3 keeper bar could not be screwed in: the screwdriver had no way in). Ears get a hub that passes through the head wall onto the chin post, so the M2 x 10 grabs the whole insert (V2/V3: about 1.4mm). Chin insert holes 3.4mm deep (were 2.0 for a 3mm insert). Checked from the STLs: no overlaps, screen insertion path clear, every screw length checked. Not printed.
- Fit fixes: Head V3 (screen held in the head cover, chin cut to the head opening), Body V8, Deck V7, battery tub V2 with more wiggle room and M2 inserts.
- Body V7 / Deck V6 / battery tub V1: M2 heat-set insert holes everywhere (no nut slots), a front servo wire slot per side, screw-down red block, belly tub for the 3000mAh LiPo.
- Body V6: 3.4mm deck and tail-servo holes with M2 nut pockets. Deck V5: XIAO ESP32C3 saddle and red 25-hole wiring block replace the mini breadboard.

## Checkpoint 6 (in progress): dog body and electronics deck — 2026-11-27

- Added the Dog program (`lessons/sketches/Dog`, logic in `DogLogic.h`, phone page in `Web.ino`): RobotDog hotspot with a phone control page (password generated on the board, never in git; phone-armed motors stop if the page stops checking in for 4 s), seven moods on the OLED, stand/sit/bow/lie poses for legs on PCA 0-3, tail wag on 4, pat/pick-up/tip-over/idle reactions from the MPU6050, per-channel center/direction/limits saved in flash, motors armed only by `motors on` for 5 minutes, outputs off at boot. Lie down blocked until limits are measured. Compiled only.
- Scanner sketch now names each I2C address it finds (servo driver, screen, motion sensor, possible 10DOF compass/barometer) and prints an OK/-- checklist. It still only probes for acknowledgements and never enables PCA outputs. Compiled only; not yet run on hardware.
- Added Dog body V1 (four servos, deck posts, MPU6050 floor mount).
- Owner asked for a cute look: added Puppy V1 parts (deck V2 with neck, round body shell with tail, round head with screen window and nose, chin plate with OLED slot and breadboard, floppy ears, Leg V7 with paws). Deck V1 was replaced before printing. Nothing printed yet.
- Owner asked for lie-flat (legs 90 deg) and a cuter face: added Puppy V2 (body V2, deck V3 with breadboard, slim shell V2 with gear slots, small head V2 with big screen window, round ears V2, Leg V8 with round thighs). Legs now sit outside the shell. Puppy V1 replaced before printing. Nothing printed yet.
- Owner asked for a wagging tail servo: added Body V3 (tail servo plate), Shell V3 (tail slot, no fixed tail), Dog tail V1 (Leg V6 hip, upside down), and tail wag logic on PCA channel 4 in LessonLogic.h (host-compiled static checks only). Not printed.
- Owner asked for a tail-mount review: added Body V5. The tail plate in V3/V4 was held only by a 3mm floor tongue (its side ribs missed it by 1mm) and its cable slot opened it to the edge; V5 boxes it in with angled webs into the side walls, a full floor, and a closed notch. Collision check rerun: nothing touches. Not printed.
- Owner asked for inside-mounted servos (black PETG): added Body V4 (walls 50mm apart inside, servos from the inside, no slot above each servo, narrow pilot slots for M2 x 6 without nuts, plan trimmed to the shell, deck posts at x=+/-4) and Deck V4 (screws moved to match). Legs now 1.6mm closer to the body. Re-ran the collision check: nothing touches; legs 3.4mm outside the shell, facing servos 8mm apart. Not printed.
- Pre-print collision check (CAD only, all parts, legs -90..+90, tail +/-35): tail servo lowered 1.5mm off the deck, wider shell tail slot, deck screws changed to M2 x 10 (not enough big servo-bag screws), and `dogSideClear()` added so same-side legs never touch. Nothing printed yet.
- Added dog stand/sit/bow pose timing to LessonLogic.h (host-compiled static checks only; the Dog sketch is not written yet).

## Checkpoint 5: one working leg — 2026-11-27

- Leg V1 and single-leg test stand (OpenSCAD source, STLs, previews, mesh bounds checks).
- `Leg` sketch: nine fixed measuring poses between 1000 and 2000us with 4-second holds and HOLD markers; same test/run/stop safety flow as Servo. Compile-time assertions keep poses inside 1000–2000us.
- Checkpoint 5 learner guide: horn fit, centering with the Leg program, assembly, angle measurement.
- Leg V2 after V1 failed the owner's fit test; V3 adds a disc-and-ramp recess (spotted by Andrew) but printed too tight; V4 adds clearance; V5 tried kit M2 screws; V6 (current) uses only the servo-bag screws.
- Not physically tested. The Leg sketch's pose logic was host-compiled; the full ESP32 build was not run in this change.

## Training workflow — 2026-09-20

- Repository-local Windows x64 setup with verified Arduino CLI download, pinned board/libraries, and no dependency on the author's tool directories or PATH.
- One `robot.ps1` entry point for setup, inventory, compilation, port discovery, explicit upload, bounded status capture, and interactive monitoring.
- Standalone Hello, Scanner, Face, and Motion sketches; staged learner experiments before Companion integration.
- Beginner setup, command explanations, troubleshooting, experiment template, Codex handoff, contribution guide, and book/CAD reproduction instructions.
- Computer-only script guard checks and local documentation-link checker. Hardware and physical print validation remain pending.

## 0.1.0 — bench prototype (2026-09-13)

- Original XIAO ESP32C3 firmware for PCA9685, SSD1306 and MPU6050.
- Serial hardware diagnostics and bounded command parser.
- Single-channel servo calibration, stored limits, manual arming and timeouts.
- Animated eyes, double-tap face wake, idle sleep and orientation-gated small gesture.
- Build-time regression assertions for control logic.
- Two original editable fit gauges, STL exports and mesh validation script.
- First-power-on instructions and exact dependency versions.

Not a V1 robot release. No hardware or physical print validation; no walking gait, full enclosure, Wi-Fi interface or cordless subsystem.
