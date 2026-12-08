# Changelog

- Full-dog check + Body V9 (2026-12-08): every hole, screw reach, insert wall, motion sweep and load checked from the STLs. Body V9: tail servo holes back to 1.7 pilots for M2 x 6 (the 3.4 insert holes left 0.7mm beside the servo opening). Head V4 face bosses widened to leave 1.55mm around the inserts. Not printed.

- Head V4 + Ears V3 (2026-12-08): the screen now slides in from the FRONT and is held by a separate face plate with 2 screws from the front (the V3 keeper bar could not be screwed in: the screwdriver had no way in). Ears get a hub that passes through the head wall onto the chin post, so the M2 x 10 grabs the whole insert (V2/V3: about 1.4mm). Chin insert holes 3.4mm deep (were 2.0 for a 3mm insert). Checked from the STLs: no overlaps, screen insertion path clear, every screw length checked. Not printed.

- Fit fixes: Head V3 (screen held in the head cover, chin cut to the head opening), Body V8, Deck V7, battery tub V2 with more wiggle room and M2 inserts.

- Body V7 / Deck V6 / battery tub V1: M2 heat-set insert holes everywhere (no nut slots), a front servo wire slot per side, screw-down red block, belly tub for the 3000mAh LiPo.

- Body V6: 3.4mm deck and tail-servo holes with M2 nut pockets. Deck V5: XIAO ESP32C3 saddle and red 25-hole wiring block replace the mini breadboard.

## Checkpoint 6 (in progress): dog body and electronics deck — 2026-11-27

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
