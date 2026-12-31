# CAD workspace

## Current parts (31 December 2026)

Everything else on this page is design history. Print settings are in the [package](../robot-dog-package/index.html).

| Print now, in this order | Already printed, still current |
|---|---|
| battery-holder-fit-test, dog-power-bracket-v3, dog-deck-v9 (PETG), dog-spot-v1, dog-shell-v5 | dog-body-v9, leg-v8 (4), dog-tail-v1, dog-head-v4-chin, dog-head-v4-shell, dog-head-v4-face, dog-ears-v3-left, dog-ears-v3-right |

None of the first group has been printed or fitted yet. Don't print Deck V7, Shell V3, Power tray V1 or any battery tub.

## History


Original fit gauges are available now. **These are measurement samples, not the final enclosure or structural servo mounts.** The owner has tested the two-dot opening and reported loose V2 retention. V4 screw retention is not physically tested yet.

| File | Purpose | Overall dimensions |
|---|---|---|
| [servo-fit-gauge.stl](stl/servo-fit-gauge.stl) | Compare three servo-body clearances | 94 x 28 x 2.4mm |
| [oled-fit-gauge.stl](stl/oled-fit-gauge.stl) | Check PCB outline clearance with open header edge | 32 x 32.3 x 2.4mm |
| [fit-tests.scad](fit-tests.scad) | Editable OpenSCAD source for both | Parameters in millimeters |

![Servo clearance gauge](fit-tests-preview.png)

## Print and measure

1. Import STL into Bambu Studio, select your A1 and actual nozzle. Use **100% scale** and verify displayed dimensions.
2. For a standard 0.4mm nozzle and PLA, start with 0.20mm layers and 3 walls. Lay flat as exported; supports should not be needed. These are provisional settings; assess the sliced preview before printing.
3. With power off, pass the servo cable through a notch and gently try the servo body in each opening. Do not force it. The ears stay above the gauge.
4. One dimple marks a 22.6 x 12.5mm aperture, two mark 23.0 x 12.9mm, and three mark 23.4 x 13.3mm. Report which is snug without squeezing. The notches are cable escape gaps, not final cable channels.
5. The OLED gauge's opening is 28.0 x 28.3mm, based on an unmeasured nominal PCB. Hold the module by its PCB and compare the outline. It has no retaining lip: **support the module so it cannot fall through**. Do not press the display glass. A too-small opening is useful measurement feedback, not a reason to force insertion.
6. Record fit, measured board sizes and photos in the measurement sheet. The visible-screen window, screw holes and final mounts are still to be designed.

## Reproduce exports

OpenSCAD 2021.01 was used. From repository root:

```powershell
openscad -o cad/stl/servo-fit-gauge.stl -D 'part="servo"' cad/fit-tests.scad
openscad -o cad/stl/oled-fit-gauge.stl -D 'part="oled"' cad/fit-tests.scad
python scripts/validate_meshes.py
```

The mesh check verifies closed edges, winding, one connected shell, positive volume and expected bounds. It does not verify real-world dimensions, part fit, print strength or printer output. Update expected bounds if deliberately changing the source dimensions.

Next: use [actual measurements](../docs/MEASUREMENTS.md) and gauge results to create the servo cradle, OLED mount, lightweight chassis, legs, removable shell and power-cord strain relief. Final fasteners and STLs await those checks.

Servo openings use your Amazon WWZMDiB SG90 listing, with three clearance choices. See [dimension sources and the seller drawing discrepancy](SERVO-DIMENSIONS.md). Use the regenerated STL; an earlier copy used generic SG90 dimensions.

## First servo cradle

The owner reports the two-dot gauge opening fits best. [Print and check one cradle](../docs/BUILD-CHECKPOINT-02.md), using that opening and adjustable mounting slots. [STL](stl/servo-cradle-v1.stl) / [editable source](servo-cradle-v1.scad). This is an untested fit prototype, not yet a load-bearing robot mount.

## Historical prototype: screw-free V2

Use [checkpoint 3](../docs/BUILD-CHECKPOINT-03.md) and [V2 STL](stl/servo-cradle-v2.stl). It replaces V1 for the next fit test: side-entry cable channel and four releaseable snap tabs. V1 remains as design history; its closed opening obstructed the side cable during installation. V2 retention and durability are unverified.

## Historical revision: V3 retention adjustment

The owner reports loose V2 hooks. Use [V3 STL](stl/servo-cradle-v3.stl) and [updated checkpoint 3](../docs/BUILD-CHECKPOINT-03.md). Each hook reaches 1.0mm farther inward and sits 0.2mm lower; body opening and cable channel are unchanged. This remains an unverified fit prototype. V1/V2 are retained for comparison.

## Current prototype: V4 screw retention

Use [checkpoint 4](../docs/BUILD-CHECKPOINT-04.md) and [V4 STL](stl/servo-cradle-v4.stl). Two M2 x 10mm screws, two M2 nuts and four flat washers retain the servo. The 44 x 30 x 4mm plate preserves the proven opening and moves cable entry to the long side to keep both screw supports intact. V1–V3 are design history; do not print snap-tab versions for the next checkpoint. Physical validation remains pending.

## Current: Leg V1 and single-leg stand

Use [checkpoint 5](../docs/BUILD-CHECKPOINT-05.md). [Leg STL](stl/leg-v1.stl) (14 x 70 x 8mm) has a pocket for the SG90 double-arm horn, sized from the 33mm listing length with 0.6mm clearance, a 5.5mm screwdriver hole over the shaft screw, and 6mm of plastic under the horn for the horn screws. [Stand STL](stl/leg-stand-v1.stl) (80 x 60 x 58mm) holds a V4 mount upright by its continuous long edge so the shaft sits about 65mm above the table. Source: [leg-v1.scad](leg-v1.scad), `part="leg"` or `part="stand"`. Horn hub and tip widths are assumptions, not measurements. No print, fit or motion test yet.

## Leg V2 (replaces Leg V1)

Leg V1 was printed by the owner and did not fit the horn. [Leg V2](stl/leg-v2.stl) (13 x 70 x 5mm, [source](leg-v2.scad)) follows the owner's horn as measured from grid-sheet photos: about 35.7mm long, with a 7.2mm spline boss and a raised 8.7mm disc on the screw side. The horn's flat side goes into the pocket. An M2 x 6 screw through the leg and horn into the shaft clamps it. A [horn gauge](stl/horn-gauge.stl) and [measuring sheet](../docs/measure/README.md) support re-measuring. Not yet printed.

## Leg V3 (replaces Leg V2)

Andrew noticed from close-up photos that the horn's screw side is a straight-sided disc (about 8.0-8.7mm across, about 1.1mm tall) with small ramps where it joins the arm; from the side the ramps make it look sloped. [Leg V3](stl/leg-v3.stl) (13 x 70 x 5.3mm, [source](leg-v3.scad)) has a 9.4mm round recess 1.3mm deep for the disc, plus a sloped clearance (9.4mm at the bottom to 13.4mm at the arm face, trimmed to the arm pocket) for the ramps. V2's recess was only 1.0mm deep. The leg is 0.3mm thicker to keep 2mm of plastic under the hub. Owner's printed gauge: arm 2.0mm, spline boss 7.5mm. Not yet printed.

## Leg V4 (replaces Leg V3)

The owner printed V3: the horn would not go in and the screw holes were too small. [Leg V4](stl/leg-v4.stl) (14 x 70 x 5.8mm, [source](leg-v4.scad)) keeps the V3 layout with more clearance: 0.5mm per side around the horn arms (was 0.2), a 10.0mm x 1.5mm disc recess (was 9.4 x 1.3), a 2.2mm pocket (was 2.0), a 2.9mm shaft-screw hole (was 2.4) and 1.6mm pilot holes (was 1.0). The leg is wider and thicker to keep 2mm walls and floor. Not yet printed.

## Leg V5 (replaces Leg V4)

Owner's screw plan: the servo's own centre screw holds the horn on the shaft, and two M2 x 4 screws go down through the leg into the horn's 4th arm holes (13.4mm from centre), cutting their own thread in the horn plastic. [Leg V5](stl/leg-v5.stl) (14 x 70 x 5.8mm, [source](leg-v5.scad)) keeps V4's clearances, replaces the centre hole with a 5.5mm screwdriver hole, and adds two 2.6mm side holes with 4.4mm x 1.2mm head recesses on the outside face. Not yet printed.

## Leg V6 (replaces Leg V5) — current

Owner found that the servo bag has the right screws: two large pointed self-tapping screws (about 2.2mm thread, 7mm shank, 4.7mm flanged head) and one small screw (about 2.0mm thread, 3.5mm shank, 2.8mm head), measured from grid-sheet photos. [Leg V6](stl/leg-v6.stl) (14 x 70 x 8.5mm, [source](leg-v6.scad)): the large screws go up through the horn's 4th arm holes (13.4mm from centre) into 2.0mm blind pilot holes 5.6mm deep; the small screw holds the horn on the shaft, reached through a 6.0mm centre hole. Keeps V4 clearances (0.5mm per side, 10.0 x 1.5mm disc recess, 2.2mm pocket). The leg is 8.5mm thick so the 7mm screws stay blind. The large screw heads sit under the horn: their clearance to the servo case through the swing is not verified. Not yet printed.

## Leg test stand V2

The owner printed stand V1: the mount sat loose in the 4.3mm slot and leaned badly. The mount plate's real thickness is not measured, so [stand V2](stl/leg-stand-v2.stl) ([source](leg-stand-v2.scad)) has a 6.0mm slot, 4mm walls and two [wedges](stl/leg-stand-v2-wedge.stl) (print two) pushed in at the slot ends beside the plate. The wedges taper 0.8 to 3.8mm, covering plates about 2.2 to 4.7mm thick, and sit outside the servo body and ear screws. Slot depth stays 8mm because the servo body sticks out of the plate just above the tower top. Not yet printed.

## Puppy V2 (checkpoint 6, current)

![Puppy V2](dog-puppy-v2.png)

Owner feedback on V1 (2026-11-27): the dog must be able to lie flat with the legs swung at least 90 deg, and the head was too big for its small screen face. V2 fixes both:

- The body shell is slimmer (64 wide) than the legs, so the legs and their round thighs stay **outside** it and can swing all the way round. U-slots, open at the bottom, slide over the servo gear towers; the round thighs hide them. Lying down, the dog rests on its tummy and thighs.
- The breadboard and XIAO moved into the body, so the head is small (50 x 56 x 54) and the screen window (25 x 17) is most of the face. No neck, like a chubby puppy. Bigger, rounder ears.

Shared numbers live in `dog-puppy2-common.scad` (whole-dog coordinates: x forward, z=0 under the body frame).

| Part | File | Print |
|---|---|---|
| Body frame V7 (current, 2026-12-02): built around M2 brass heat-set inserts (3.2mm across). The 4 top-plate holes are plain 3.4mm holes 7 deep (M2 x 4 insert, M2 x 8 screw), the 2 tail holes are round 3.4mm (M2 x 4 insert from the ear side, M2 x 6 screw), and 4 floor holes take M2 x 3 inserts from underneath for the battery tub. A floor hole between the front servos lets the battery lead up | `dog-body-v7.scad` | flat, no supports |
| Deck V6 (current): Deck V5 plus a front wire slot on each side (one slot per leg servo), and the red block on a 1.5mm pad held by 2 M2 x 5 screws from underneath into its hollow pegs | `dog-deck-v6.scad` | flat, no supports |
| Battery tub V1: rounded belly tub for the JLJLUP LP103665 (65 x 36 x 10) under the floor, 4 M2 x 5 screws into floor inserts, lead notch at the front | `dog-battery-tub-v1.scad` | open side up, no supports |
| Battery tub V3 + Power tray V1 (2026-12-08, the "power belly"): tub runs under the whole body (126 long, same 4 tabs as V2), battery at the back, front bay with USB-C opening + toggle switch hole; the tray snaps in a TP4056 charger and a 5V boost and screws to 2 M2x4 inserts. Shared numbers in `dog-power-common.scad`. See docs/POWER-BELLY.md | `dog-battery-tub-v3.scad`, `dog-power-tray-v1.scad` | tub open side up; tray floor down; no supports |
| Battery holder fit test (2026-12-31): the battery corner of Deck V9. Print before Deck V9, because Keystone changed the 1042P base (PCN 26-026) | `battery-holder-fit-test.scad` | flat, no supports |
| Deck V9 (2026-12-31, chosen): Deck V7 with the 18650 holder and 5V boost on top, inside the cover. PCA9685 moved 7.9mm to the left, all servo cables up the left side, 3 cover screws. Shared numbers in `dog-inside-power.scad`. See docs/POWER-INSIDE-18650.md | `dog-deck-v9.scad` | flat, no supports |
| Power bracket V3 (2026-12-31, chosen): hangs under the front of Deck V9; charger port and a small C&K slide switch face down, hidden under the chest. Replaces V2 (metal toggle) | `dog-power-bracket-v3.scad` | ports down as exported, no supports |
| Shell V5 (2026-12-31, chosen): Shell V3 with 3 cover screws to match Deck V9; no port, switch or vent holes | `dog-shell-v5.scad` | open side down, tree supports |
| Puppy spot V1 (2026-12-31, chosen): snap-in cap for the side USB hole | `dog-spot-v1.scad` | flat face down, no supports |
| Body frame V6 (replaced by V7, 2026-12-02): Body V5 with bigger holes. The 4 top-plate (deck) holes are 3.4mm like the sensor holes, with an M2 nut slot that opens toward the middle: slide a nut in, then an M2 x 10 goes down through the deck into it. The 2 tail servo holes are 3.4mm with M2 nut pockets on the front face of the tail plate (the top pocket is open at the top so the nut drops in) | `dog-body-v6.scad` | flat, no supports |
| Deck V5 (replaced by V6): Deck V4 with the mini breadboard replaced by an ESP32 saddle and the red 25-hole wiring block. The XIAO ESP32C3 snaps in at the same spot (USB-C still lines up with the shell). Its pin rows hang over a window, so female jumpers push up onto 3V3, GND, D4 (SDA) and D5 (SCL) from below and run back up through the wire slot to the red block. Each row of 5 holes in the block is one shared line: 3V3, GND, SDA, SCL for the XIAO + 4 more boards. Logic power only: servo 5V stays on the PCA's green terminal | `dog-deck-v5.scad` | flat, no supports |
| Body frame V5 (replaced by V6, black PETG): Body V4 with a stronger tail mount. The tail plate is now a closed box: two angled side webs tie it into the side walls and a full floor joins them (in V4 the side ribs stopped 1mm short of the plate, so it stood on a 3mm floor tongue). The cable slot that cut the plate open to its edge is now a short closed notch beside the opening (for the servo cable on the way in, then the 5V wires out to the shell's tail slot) | `dog-body-v5.scad` | flat, no supports |
| Body frame V4 (replaced by V5): servos mount from the **inside** (ears on the inner wall face), walls 50 apart inside (58 outside) so facing servos have 8-10mm between them, no cable slot above each servo, narrow pilot slots so M2 x 6 screws thread straight into the wall (no nuts), deck posts at x=+/-4, tail plate as V3 | `dog-body-v4.scad` | flat, no supports |
| Deck V4 (replaced by V5): Deck V3 with the 4 deck screws moved to x=+/-4, y=+/-26 to match Body V4 | `dog-deck-v4.scad` | flat, no supports |
| Body frame V3 (replaced by V4): Body V2 plus a plate at the back for the tail servo (same opening, screw slots and cable gap as the V4 cradle) | `dog-body-v3.scad` | flat, no supports |
| Body frame V2 (no tail): same as V1 but the 4 deck posts moved in to x=+/-10 | `dog-body-v2.scad` | flat, no supports |
| Deck V3 (replaced by V4): PCA9685 at the back (header pointing to the tail), breadboard sideways at the front (XIAO USB-C to the left), 2 wire slots, 4 shell screw blocks | `dog-deck-v3.scad` | flat, no supports |
| Body shell V3 (current): Shell V2 without the fixed tail, plus a fifth U-slot at the back for the tail servo (also the exit for the 5V wires) | `dog-shell-v3.scad` | open side down, tree supports |
| Wagging tail (print 1): Leg V6 hip turned upside down, round disc, curly tip | `dog-tail-v1.scad` | pocket up, no supports |
| Body shell V2 (no tail servo): slim capsule, curly tail, 4 gear U-slots, USB-C hole on the left, OLED wire hole and 2 chin screw holes on top | `dog-shell-v2.scad` | open side down, tree supports |
| Head shell V2: small round head, big screen window, nose | `dog-head-v2.scad` (`part="shell"`) | open side down, tree supports |
| Chin plate V2: OLED slot, ear posts; screws to the body roof | `dog-head-v2.scad` (`part="chin"`) | flat, no supports |
| Ear V2 (print 2) | `dog-ears-v2.scad` | flat, no supports |
| Leg V8 (print 4): Leg V6 hip unchanged + round paw + 32mm round thigh | `leg-v8.scad` | pocket up, no supports |

Tail servo (added 2026-11-28): a fifth SG90 lies at the back with its shaft pointing backward and its long side up and down, held by the plate on Body V3 exactly like the V4 cradle. The tail fits on its horn like a leg and wags side to side. It plugs into PCA channel 4. The PCA's header plugs hang just above the plate (0.5mm+ gap), so plug the 4 XIAO wires in after the tail servo is in. Uses the same 5V supply; 5 SG90s are still within the 4A adapter.

Body V4 (2026-11-28, owner request after fitting Body V3): with servos from the outside, the owner preferred the screws to thread into the printed part. Now each leg servo goes in from the middle of the body; its ears sit on the inner face of the wall and its case end and gear tower poke out through the wall. Drive an M2 x 6 screw from the inside through each ear into the narrow slot in the wall (it cuts its own thread; no nut, and it stops short of the outer face). Use a 1.5mm L-key with the short arm in the screw and the long arm sticking up out of the open body. The legs now sit 1.6mm closer to the body (gear tower 30.7 from the middle instead of 32.3), still 3.4mm outside the shell. Picture: `dog-body-v4-inside.png`.

![Body V4 inside](dog-body-v4-inside.png)

Review notes (2026-11-28, CAD only): lying flat needs only about 72 deg of leg swing, not 90 (past 72 deg the round thighs are already the lowest point), which matters because the lessons have only used 1000-2000us (about +/-45 deg) so far. Taking the shell off means taking the 4 legs and the tail off first (their hubs sit in the shell's U-slots), so leave slack in the OLED wires. The tail disc wags through the space behind the shell from about 7 to 39mm high, so lead the 5V wires out of the bottom of the tail slot and away, not up past the tail. Body V5 was designed for black PETG but the 23 x 12.9 opening was proven in PLA: check it with the fit gauge printed in PETG first.

Fasteners: the 5 servo bags hold 10 big + 5 small screws, and the 4 legs + tail use all 10 big ones (2 each) and 5 small ones (1 each, horn onto shaft). Servos on Body V4: 10 M2 x 6, no nuts (8 for the legs from the inside, 2 for the tail from behind into the plate). Everything else is M2 x 10: 4 (deck to body, they cut their own thread in the posts); 6 + nuts (PCA, MPU); 2 + nuts (chin to body roof, before the shell goes on); 4 (shell sides into the deck blocks); 2 (ears through head into the chin posts). That is 10 M2 x 6, plus 18 M2 x 10 and 8 nuts.

Pre-print check (2026-11-28, CAD only): every part pair was tested for overlap with the legs swept -90 to +90 deg in 10 deg steps and the tail +/-35 deg. Three fixes came out of it: the tail servo moved down 1.5mm (its case top touched the deck underside), the shell's tail slot is wider (the case corners had 0.3mm), and the deck screws became M2 (there were not enough big servo-bag screws). One limit for the program: legs on the same side touch if the front paw swings back past -55 deg while the back paw swings forward past +55 deg; `dogSideClear()` in `LessonLogic.h` keeps 10 deg spare.

Build order: servos (4 legs + tail) into the body, deck on, boards on, chin plate onto the shell roof, shell down over the deck and screwed at the sides, OLED in, head shell and ears on, legs and tail last.

Not checked yet: the 90 deg swing is clear of the body in the CAD, but whether each servo can reach +/-90 deg from straight down depends on where the horn lands on the spline; the program will find out per leg. Gear tower size, leg position and servo protrusion come from the SG90 drawing, not a measurement. Board sizes from the owner's grid photos (about +/-1mm). Nothing in this section has been printed or fitted.

Reproduce: `openscad -o cad/stl/<name>.stl cad/<file>.scad` (add `-D part="chin"` for the chin plate; the ear STL is `dog-ear-v2.stl`), then `python3 scripts/validate_meshes.py`. Picture: `cad/dog-v2-assembly.scad` with `-D pose="stand"` or `-D pose="lie"`.

## Puppy V1 (checkpoint 6, replaced by V2 before printing)

![Puppy V1](dog-puppy-v1.png)

The owner asked for a cute, lovable dog that still works. The tested parts stay inside; the cute parts go on the outside. Shared numbers live in `dog-puppy-common.scad` (whole-dog coordinates: x forward, z=0 under the body frame).

| Part | File | Print |
|---|---|---|
| Body frame: 4 servos (V4 openings), 4 deck posts, MPU6050 floor posts | `dog-body-v1.scad` | flat, no supports |
| Deck V2: PCA9685 (header forward), hollow neck for wires, 2 rear rests | `dog-deck-v2.scad` | flat, no supports |
| Body shell: one round bean (150 x 120) with curly tail; hides frame, servos and hips; legs poke out the open belly | `dog-shell-v1.scad` | open side down, tree supports |
| Head shell: round head, screen window, nose, USB hole; lower edge hugs the body | `dog-head-v1.scad` (`part="shell"`) | open side down, tree supports |
| Chin plate: OLED slot, mini breadboard (XIAO), ear posts | `dog-head-v1.scad` (`part="chin"`) | flat, no supports |
| Ear (print 2) | `dog-ears-v1.scad` | flat, no supports |
| Leg V7 (print 4): Leg V6 hip unchanged + round paw | `leg-v7.scad` | pocket up, no supports |

Fasteners: 4 big servo-bag screws (deck to body); 2 M2 x 10 + nuts (tail servo, like the V4 cradle); 2 big + 1 small servo-bag screw (tail onto its horn, like a leg); 6 M2 x 10 + nuts (PCA, MPU); 4 M2 x 10 (chin to neck, ears through head into the chin posts).

Owner feedback (2026-11-27): the first versions looked boxy, then piecemeal; this version encloses the whole body.

Estimates, not measurements: board sizes from the owner's grid photos (about +/-1mm); PCA hole spacing 57.2 x 19.8 and MPU 15.5 (3.4mm holes forgive about 0.7mm); leg position and servo protrusion from the SG90 drawing. Nothing in this section has been printed or fitted. `dog-deck-v1.scad` (all electronics on one long deck) was replaced before printing; it is kept for history.

Reproduce: `openscad -o cad/stl/<name>.stl cad/<file>.scad` (add `-D part="chin"` for the chin plate), then `python3 scripts/validate_meshes.py`. Picture: `cad/dog-v1-assembly.scad`.

### Body V6 + Deck V5 (2026-12-02)

![Body V6 and Deck V5](dog-body-v6-preview.png)

Red wiring block from the owner's grid photos (about +/-0.5mm): 22 x 16.5 x 10.5, two hollow pegs underneath about 4.5 across and 11.2 apart. The deck holes are 0.5mm longer each way in case the spacing is off. XIAO numbers are from Seeed's drawing, not measured: the saddle has 0.9mm play each side. Jumper housings reach about 2.5mm below the deck, 6mm above the front servo. Fasteners change: the 4 deck screws now need 4 M2 nuts, and the 2 tail servo screws become M2 x 10 + nuts (the plate is 4mm and the ear about 2.5mm). Nothing in this section has been printed yet. No battery bay yet.

### Body V7 + Deck V6 + battery tub (2026-12-02)

![Body V7, Deck V6 and battery tub](dog-body-v7-preview.png)

The owner's kit (2A set): M2 inserts 2/3/4/5/6 long, 3.2 across; M2 screws 5/6/7/8/10. 3.4mm printed holes come out a bit small on this printer, which suits a 3.2 insert. Tail insert holes sit 13.9 from the opening centre (SG90 drawing, not measured): check a tail servo's ear holes line up before pressing the inserts. Battery: 1S LiPo 3.7V 3000mAh with a 2-pin lead; it needs a 5V boost converter to run the servos, and its built-in protection board usually cuts out around 3A, so five SG90s straining at once may brown out. Battery tub is CAD only, nothing printed.

### Fit fixes: Head V3, Body V8, Deck V7, battery tub V2 (2026-12-02)

![Head V3](head-v3-preview.png)

Owner report: the OLED did not fit the head slot (too tight) and the head would not go over the head mount. Causes: (1) the head is round, so its bottom opening is narrower than its middle; the V2 chin plate and OLED slot were drawn at the middle's size (the opening reaches x=65.5 at the front, the slot stood out to 72.7), so the head could never be lowered over them; (2) the slot was drawn for a 27.5 x 27.8 board, the owner's board is about 29.6 x 28.4 x 4.0 (grid photos, +/-0.5).

- **Head V3** (`dog-head-v3.scad`, parts shell/chin/keeper): the head cover holds the screen itself (ledge, side guides, a keeper bar on 2 M2 x 4 inserts, 0.75mm wiggle each side). The chin is cut to the head's opening minus 1mm (a sweep test drops the head from 45mm onto it with no contact). Chin: 2 M2 x 3 inserts underneath (M2 x 5 up through the body roof), M2 x 4 insert in each ear post (ear screws M2 x 10). 1.0mm gap where the head hugs the body cover (was 0.5).
- **Body V8**: 0.75mm to the body cover at the rounded corners (was 0.5; 1.0 would cut the wall around the leg servo screws).
- **Deck V7**: PCA posts and body-cover blocks take M2 x 4 inserts (no nut traps, no self-tap pilots); outline 1.0mm inside the cover, blocks 0.8. Cover screws are M2 x 6.
- **Battery tub V2**: pocket 67.5 x 37.3 x 11 (1.25 / 0.65 / 1.0 wiggle), tighter inside corners for the square battery corners.
- **Body cover** (`dog-shell-v3`): reviewed, no change needed; it clears all the new parts.

All parts were checked together in CAD (frame, deck, cover, head, chin, keeper, tub, servos and boards as blocks): no overlaps. Not printed.

### Head V4 and Ears V3: everything fastened from outside (2026-12-08)

Owner report: the Head V3 keeper bar could not be screwed in. Its screws point at the face, so the screwdriver would have to come through the closed back of the head. An STL check of every screw joint found two more problems. The ear screws (M2 x 10) caught only about 1.4mm of the 4mm insert in the chin post, because the head curves away from the flat ear (about 8.6mm of ear, gap, head wall and gap before the post). And the 2 chin insert holes were 2.0mm deep for 3mm inserts.

- **Head V4** (`dog-head-v4.scad`, parts `shell`, `face`, `chin`): the front 2mm of the head is now a separate **face plate** with the window and the nose. The screen slides in from the front onto 2 back stops (beside the board, clear of the header) and sits on the old ledge between the old side guides. The face plate then goes on with 2 M2 x 6 screws (the cheek dots) into M2 x 4 inserts pressed into 2 bosses from the front. The screen can come out without taking the head off. The ear holes in the head are 9mm, for the ear hubs. The chin has a boss over each underside insert, so the holes are 3.4mm deep (M2 x 3 insert, M2 x 5 screw from under the 2mm cover roof).
- **Ears V3** (`dog-ears-v3.scad`, `left` and `right`): an 8mm hub on the inside of each ear reaches through the head wall and sits on the chin post. Its end is shaped to the post's slanted face (0.15mm gap). The M2 x 10 goes down a 5mm counterbore, so the head sits 3mm above the post on the axis, the screw passes through the whole M2 x 4 insert, and the tip stays 2mm off the bottom of the hole. The hubs also lock the head on.
- Checked from the exported STLs, all in place with the body, deck and cover (trimesh + manifold): no part overlaps another, the screen (29.6 x 28.4 x 4 block) slides in from the front without touching the head, and the ear hubs pass through the head holes. OpenSCAD asserts and `validate_meshes.py` pass. Not printed.

### Full-dog check and Body V9 (2026-12-08)

Every part was checked together from the exported STLs (body V9, deck V7, tub V2, cover V3, Head V4, Ears V3, Leg V8, Tail V1, plus servos, boards, screen and battery as blocks):
- Holes found by slicing each part. Every screw hole lines up with its insert within 0.05mm. Every screw length was checked by ray casting: each one engages its insert and none bottoms out.
- Plastic around every insert: 1.3mm or more after the fixes. **Body V9** (`dog-body-v9.scad`): the tail servo insert holes left 0.7mm beside the servo opening, so they are 1.7mm pilots for M2 x 6 again (like the leg servos). The Head V4 face bosses are 3.25 radius (were 2.75, 1.05mm wall).
- Motion: each leg -90 to +90 deg in 10 deg steps and the tail +/-45 deg in 5 deg steps against every part: nothing touches. Same-side legs touch only when the front is at -60 deg or more and the back at +60 deg or more (already blocked by `dogSideClear()`).
- Load (estimate: printed parts at 70% solid, about 190g, plus about 150g of electronics, about 340g in all; centre of mass x=+0.3, z=23): servo torque is at most about 0.44 kg cm (getting up from lying flat), a quarter of an SG90's 1.8. Leg bending stress is under 1 MPa, far below PLA's 20+. It stands with the centre of mass in the middle of the paws.
- Still estimates until measured on real parts: PCA9685 hole spacing (57.2 x 19.8), sensor holes (15.5), SG90 ear holes (27.8), red block pegs, screen size, and the 5V boost converter, which has no place yet.
