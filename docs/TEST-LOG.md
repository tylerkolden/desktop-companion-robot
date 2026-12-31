# Test log

No physical hardware or print tests have been completed. The following checks were performed on the development computer.

## 2026-09-13 — initial bench implementation

- Firmware: `firmware/Companion/Companion.ino`, bench prototype 0.1.0.
- Arduino CLI 1.5.1, ESP32 core 3.3.0, exact libraries in [firmware README](../firmware/README.md).
- Target: `esp32:esp32:XIAO_ESP32C3:CDCOnBoot=default` (USB CDC enabled).
- Result: final build passed with all compile-time logic assertions; 357,140 bytes flash (27%), 13,144 bytes global RAM (4%). No upload performed.
- A second incremental build verified the final OLED transfer-rate and frame-interval changes. This is not an independent clean-machine reproduction.
- Windows long toolchain paths initially caused a missing `bits/c++config.h` error. A short drive mapping and matching Arduino configuration resolved it; keep installation paths short.
- OpenSCAD 2021.01 exported both fit gauges. Render previews were inspected.
- `scripts/validate_meshes.py`: both meshes passed closed-edge, consistent-winding, connected-shell, positive-volume and expected-bounds checks.
- Servo gauge: 1,452 triangles; 94 x 28 x 2.4mm; volume 4,002.4mm3.
- OLED gauge: 236 triangles; 32 x 32.3 x 2.4mm; volume 455.4mm3.
- Not tested: electrical wiring, USB upload, module detection, servo current/travel, tap sensitivity, stop latency, physical prints, fit or runtime.

## 2026-09-14 — Windows terminal setup correction

The owner encountered `arduino-cli` not found because the CLI used for the initial build was outside PATH. Added ignored local toolchain settings, automatic temporary short-path mapping, and a clearer missing-CLI error. Running `./scripts/build.ps1 -Install` from the real checkout succeeded using the existing pinned dependencies: 357,140 bytes flash and 13,144 bytes global RAM. No device was uploaded or powered by this check.

## 2026-09-20 — repository-local training setup

- Ran `robot.ps1 setup` with an initially empty `.tools/` directory. Downloaded CLI 1.5.1, checked its pinned SHA-256, and installed ESP32 3.3.0 plus all six pinned libraries. No prior author tool installation was used by the new workflow.
- Parsed scripts and tested required-port and disconnected-servo-power guards for upload/status/monitor without opening any serial port. These checks passed in the current PowerShell and Windows PowerShell 5.1.
- Verified that a competing command was rejected while a build held the checkout lock.
- Local Markdown destination checks and both existing STL mesh checks passed. These do not validate external web links, anchors, prints, or electrical hardware.
- All five sketches compiled successfully for XIAO ESP32C3 with USB CDC enabled. Flash / global RAM bytes: Hello 283,516 / 11,944; Scanner 309,786 / 12,648; Face 324,220 / 12,784; Motion 319,912 / 12,768; Companion 357,116 / 13,144. Companion compile-time assertions passed as part of its build.
- `doctor` reported the pinned CLI, core, and six library versions. `ports` listed COM1 and a generic ESP32-family USB device at COM5. This identifies a candidate connection, not a verified XIAO model or installed program; unplug/replug confirmation remains necessary. No port was opened.
- No upload, serial session, powered robot test, or physical print was performed. The user reports that the ESP32 may already be programmed; that remains unconfirmed.

## 2026-09-20 — user-reported Hello upload attempt

- User's Hello compilation passed: 283,516 bytes flash and 11,944 bytes global RAM.
- Earlier COM5 status probe was denied access. A subsequent upload opened COM5 and identified ESP32-C3 revision v0.4 with native USB-Serial/JTAG, then started its stub flasher.
- Transfer failed with `Packet content transfer stopped`; output includes a requested switch to 921600 baud. No successful flash verification or Hello greeting was shown. Cause remains unknown; no device identifiers beyond model/revision are recorded here.
- Added selectable upload baud, default 115200, and documented cable/monitor checks plus manual BOOT recovery. This change has not yet been demonstrated to resolve the physical transfer failure. No firmware source changed.

## Physical session template

Copy this template for each session:

```text
Date / tester:
Firmware commit / sketch:
Board package / library versions:
CAD revision / filament / slicer profile:
Hardware variants:
Supply measured without load / with motion:
Meter or instrument and limitations:
I2C addresses found:
Servo channel / center / inversion / travel limits:
Test performed and duration:
Expected result:
Observed result:
Pass / fail / not tested:
Photos or recordings:
Next change:
```
## 2026-09-20 — wiring documentation revision

Added six reproducible functional wiring illustrations, component pinouts and endpoint tables across nine guides and eleven book chapters. Updated the self-contained EPUB and browser book. Local Markdown destinations and EPUB XML, image references and reading-order checks passed. Visually inspected the diagrams for readability. Physical pin positions on clone modules remain unverified; no hardware was connected, uploaded or tested for this documentation revision. These are custom illustrations, not actual Tinkercad simulations.

## 2026-09-20 — lesson transition review

Checked Face and Motion sketch behavior against the teaching sequence. Made lessons 2–3 OLED-only, explicitly replaced OLED with GY-521 in lesson 4, and introduced the first servo only after lesson 5 logic checks. Aligned book workshop sessions and integration entry/exit states. Rebuilt wiring documentation and EPUB; local-link and book structural checks passed. Documentation-only change: no upload or physical hardware test performed.

## 2026-09-20 — teaching-state review

Removed unintroduced hardware from early-lesson prose and generated warnings. Split lesson 5 into a logic communication checkpoint and a motor/power checkpoint with an explicit parts introduction. Clarified first supply measurement versus subsequent disconnection. Checked lessons 0–4 for premature hardware references, regenerated diagrams and book, and checked local links and EPUB structure. No hardware test or firmware change.

## 2026-09-20 — individual device validation and timed output test

Added explicit `test N` command: 500ms center, 500ms center+10us, then pulse-off request; stopped-state and existing travel limits required. Stop/scan cancel, no boot activation, no saved calibration changes. Companion compiled for the pinned XIAO target (358062 bytes flash, 13152 bytes globals), including phase-boundary, overdue and rollover assertions. Documentation now tests ESP32 persistence/timing, OLED repeated rendering, sensor orientation, driver communication and observed unloaded output before combined validation. Documentation links and EPUB structure checked. No upload or physical movement test performed; cooperative timer and I2C stop limitations remain.

## 2026-09-20 — owner-reported lesson 5A result

Owner supplied serial output after a successful Companion upload: scan returned 0x40; status reported PCA=1, OLED=0, MPU=0, storage=1, timed_test=0 and cal_channel=-1. This supports driver communication and initialization at the driver-only checkpoint, not motor output or movement. Added explicit instructions distinguishing monitor input from PowerShell and explaining missed startup text. Documentation/book checks passed; no new upload or physical action performed by the assistant.

## 2026-09-20 — beginner device reports

Added named device/address reports with ASCII [OK]/[X] markers, fresh scan replies, readiness explanations and details command retaining numeric diagnostics. Documentation links and EPUB structure passed. Compilation attempted twice but blocked by the existing robot command session lock; no process interrupted, no port opened, no upload performed. Firmware compilation and physical output verification remain pending.


## 2026-09-20 — guided motor monitor and channel identification

Added motor preparation guide and one-shot go command for channel 0, progress labels and observation prompt. Opening the guide requests stop; go requires preparation and consumes it. Updated channel identification using printed 0 and three-pin grouping, without claiming verified clone orientation. Companion compiled successfully: 362592 bytes flash, 13152 bytes globals, including existing timing assertions. This build also validates the previously pending beginner reports. Script guard checks, local documentation links and EPUB structure passed. No upload, serial connection or physical movement test performed.


## 2026-09-20 — sequential channel finder

Added hunt preparation and hunt start diagnostic: 16 outputs sequentially, center/offset/off pause, one active output, checked all-off writes and manual stop. Companion compiled: 364964 bytes flash, 13168 bytes globals. Existing compile-time assertions passed; new sequence has not been exercised on hardware. Documentation checks passed. No upload or movement performed by assistant.

## 2026-09-20 — no motion on channel search

Owner reported no visible motion on any channel. Root cause remains unconfirmed. Reviewed installed Adafruit library: setPWM success convention, 50Hz prescale setup and pulse conversion match firmware use. Added read-only diagnose command for MODE1/MODE2/PRESCALE and all channel registers, with explicit physical measurement limitations. Build passed: 366936 bytes flash, 13168 bytes globals. Script guards and documentation links passed. No upload or physical test performed by assistant.


## 2026-09-20 — combined bench check and personality-show implementation
Owner confirmed screen expression changes. Live serial showed OLED 0x3C, MPU 0x68 and PCA 0x40 together, with changing acceleration readings during handling. Earlier owner confirmed channel-0 movement in the 1450–1550us test; cause of the earlier no-motion result remains unproven. Added a 12-second, channel-0-only personality show with four face/motion scenes, capped travel, explicit preparation/start, cancellation and automatic pulse-off. New sequence is not yet physically tested. Display wording now distinguishes servo inactivity from sensor operation.

## 2026-09-20 — personality show observed on hardware
Companion revision 1501ffd uploaded successfully to the XIAO ESP32C3 on COM5. After the owner confirmed motor power connected, the assistant sent show start through the existing monitor. Serial reported all four scenes and automatic completion. Owner then confirmed: 'it worked!' in response to the question about coordinated eye changes and servo sway/wiggles. Post-run status reported show off, no active calibration channel, and all three modules initialized. Driver readback showed full-off=1 on all 16 channels. This supports one successful coordinated bench performance and output-register shutdown; it does not establish measured servo angles, repeatability, emergency-stop behavior or loaded mechanism performance. Motor-supply disconnection was requested afterward but has not been confirmed.

## 2026-09-25 — Big Wiggle lesson added
Owner reported NOT SURE after two 1500/1510us tests. Added lesson 5B.1 and wiggle / wiggle start: channel 0 only, three ramped low/high pairs with holds, center return and eight-second automatic pulse-off. Range capped at center +/-50us and existing calibration limits; no automatic widening. Optional screen/sensor need not be removed. Added compile-time checks for ramp endpoints, bounded trajectory samples, asymmetric limits and amplitude cap. Companion compiled successfully (370740 bytes flash, 13192 bytes globals); script guards, 184 local documentation destinations and EPUB structure passed. New test has not been uploaded or physically observed.

## 2026-09-25 — independent workshop refactor
Replaced the current stacked lesson index with seven separate plans and seven independent sketch entry points: Basics, Accelerometer, Gyroscope, Temperature, Display, Servo, Integration. Shared compile-time-selected library provides consistent commands without Companion or its saved settings. MPU6050 functions have separate measurement outputs and correct units; temperature is explicitly die temperature. Motor programs require test then run, expire preparation after 60 seconds, perform fresh pre-run device checks, limit channel 0 to 1450–1550us, and request all outputs off after eight seconds or stop/fault. No new sketch starts motion at boot.
All seven course sketches compiled for the pinned XIAO ESP32C3 toolchain; Servo and Integration were recompiled after the final pre-run check change. Compile-time assertions cover trajectory bounds, ramps, center return, unit conversion and timer rollover. Script argument guards, course/profile contracts, 237 local Markdown destinations and EPUB structure passed. Updated book and standalone pages generated. No serial port opened, upload performed or physical test attempted in this refactor. Prior Companion observations do not validate the new sketches; follow each plan's physical exit criteria.

## 2026-09-28 — one-minute lesson tests and aligned data tables
All seven current course programs now end timed reading/movement runs after 60 seconds and schedule data rows every 100ms. Accelerometer and Gyroscope share fixed-width X/Y/Z tables; Integration shows both three-axis measurements, chip temperature and requested pulse width. Single read remains a snapshot. Servo motion retains channel 0 and 1450–1550us limits, repeats seven eight-second cycles, rests centered for four seconds, then requests pulse-off. Stop/fault cancellation and explicit preparation remain in place. Archived firmware is unchanged.
All seven compiled through robot.ps1 with the pinned toolchain: Basics 312536, Accelerometer 324108, Gyroscope 324100, Temperature 323952, Display 328756, Servo 319780, Integration 341444 bytes flash. Compile-time assertions check the minute deadline across timer rollover, 100ms boundary, repeated trajectory bounds and final center. Script guards, seven lesson contracts, 238 local Markdown destinations and book structural checks passed. Regenerated the seven plans and HTML/EPUB, including per-lesson example tables; refreshed the external book copy. No upload or serial connection performed. Actual timing, movement and sensor behavior have not been measured on hardware for this revision.

## 2026-09-28 — seven full OLED faces
Redesigned Awake, Happy and Sleep with eyes, nose and mouth; added Curious, Surprised, Love and Cheeky. Display and Integration share generated 128x64 monochrome bitmaps. The enlarged gallery uses the same source pixels and was visually reviewed. Display test cycles seven faces every two seconds for the existing minute; Integration cycles them during its existing bounded motor sequence and ends in Sleep. Named face commands remain non-motion commands and require stop during a motor run. Archived Companion is unchanged.
Display compiled (335176 flash bytes, 12912 globals) and Integration compiled (347808 flash bytes, 13032 globals). Lesson contracts, 243 local Markdown destinations, script guards and whitespace checks passed. No upload, serial connection or hardware observation performed. Updated repository lessons and command guide only; book files and external book copy deliberately unchanged at the owner's request. Lesson generator now leaves the book alone unless --book is explicitly used in the final pass.

## 2026-09-28 — simpler cartoon artwork
Replaced all seven face bitmaps with large cartoon eyes and mouths only. Removed noses, pupils, eyebrows, decorative symbols and screen labels; mouths now use the lower screen area. Command names remain in the monitor. Reviewed the exact-pixel gallery and updated the OLED lesson and face guide. Display (335176 flash bytes) and Integration (347808 flash bytes) compiled; lesson contracts, 243 documentation destinations and whitespace checks passed. No upload or physical screen check performed. Book unchanged.

## 2026-09-28 — animated canine expressions
Added four-second, 40-frame routines for Awake, Happy, Sleep, Curious, Surprised, Cool and Cheeky. Cool sunglasses replaces Love. Current OLED lessons show only cartoon eyes and mouths, with no labels or noses. Frame scheduling uses elapsed time without delay/catch-up loops. stop/fault freezes animation; clear blanks it; startup stays static. Named face commands preserve an existing readings stream but never start motors. Display parade and Integration face changes now allow four seconds per expression; minute deadlines and motor travel remain unchanged.
Generated 81 deduplicated flash bitmaps (82944 bytes), firmware sequences and animated preview. Reviewed representative frames visually; check_faces.py verified all 280 exported frames against source pixels, distinct animation per face and a 4000ms GIF loop. Display compiled (411882 flash bytes, 12928 globals); Integration compiled (424540 flash bytes, 13040 globals). Lesson contracts, 243 documentation destinations and script guards passed. This validates compilation and digital assets, not measured on-device animation timing, stop latency or physical operation. No serial connection or upload performed. Book and external book copy unchanged.

## 2026-09-28 — full checked-range servo sweep
Owner requested full travel in both directions and confirmed the servo is not calibrated. Added calibrate/run preparation, ramped 25us lower/higher steps, center return, observed marklow/markhigh endpoints and finish acceptance. Calibration expires after 60 seconds; stop/fault requests pulse-off. Endpoints remain session-only for channel 0 and must be reset for a changed servo/mechanism; range LOW HIGH imports the owner's checked notebook values without moving. test refuses sweep preparation until endpoints are supplied. test/run now sweeps center/low/high/center seven times over 56 seconds, rests centered four seconds, then requests outputs off. This is the entire checked usable range, not forced mechanical travel or an assumed angle. Initial centering still requests 1500us from an unknown physical position.
Final Servo and Integration builds passed (350026 and 454662 flash bytes respectively). Compile-time assertions check both endpoints, asymmetric ramps, range bounds, center return, calibration increments and timer rollover. Lesson contracts, 246 local documentation destinations, script guards and whitespace checks passed. Added the guided endpoint lesson and updated the current course; book unchanged. No upload, serial connection, calibration or physical movement performed. Hardware endpoint values and behavior remain unverified.

## 2026-09-28 — child-friendly servo setup
Replaced lower/higher/marklow/markhigh/finish with a guided more/back/keep interaction. The first keep records side 1 and ramps back to center; the second accepts both positions and switches pulses off. Prompts identify the current side, wait for each requested ramp, reject selecting center, explain mistyped commands and provide explicit next actions. help repeats the current step and quiets data. Calibration hides numeric rows by default while retaining 100ms sampling; numbers/quiet toggle optional data. Normal test output remains at 100ms. Stop, timeout, device checks, preparation and range limits remain in place. Updated the current lesson and simplified guide; no book changes.
Final Servo, Integration and Basics builds passed (351284, 455974 and 314066 flash bytes respectively). Compile-time checks cover more/back direction on both sides, center clamping and endpoint acceptance, alongside existing trajectory/deadline checks. Seven lesson contracts, 246 documentation destinations, script guards and whitespace checks passed. No serial connection, upload or physical test was performed; child usability and hardware behavior still require observation.

## 2026-09-28 — replace calibration with a simple practice test
Owner reported repeated more commands, a limit and a crash-like interruption. Without serial output the cause is unconfirmed; the old firmware had both software travel ceilings and a one-minute calibration deadline. Removed that prerequisite and command-state workflow. Servo and Integration now use test, adult power check, run with a fixed moderate 1300–1700us practice sweep around 1500us, not a full-travel claim. No endpoints are entered, discovered or stored. Old setup commands direct learners to test without moving. Added periodic countdown, explicit normal DONE, separate preparation timeout, existing FAULT reporting and a BOOT marker to distinguish restart output. Tests still last 60 seconds with 100ms data; stop and pre-run device checks remain.
Servo, Integration and Basics compiled (320626, 425402 and 312650 flash bytes). Static checks cover preset bounds, endpoint requests, center return and timer rollover. Seven lesson contracts, 246 local documentation destinations, script guards and whitespace checks passed. Updated the current lesson plans and quick motor guide; book unchanged. No upload, serial connection or physical motion performed. The preset has not been observed on the owner's hardware, and this change does not establish or repair a hardware-reset cause.

## 2026-09-28 — 2.5x practice pulse excursion
Owner reported limited travel with the prior preset and requested 2.5x movement. Changed the shared Servo/Integration preset from 1500us +/-200us to +/-500us (1000–2000us). This is exactly 2.5x commanded pulse excursion, not a measured angle guarantee. Existing ramp durations, 60-second test, 100ms rows, explicit test/run start and stop controls remain. Servo and Integration compiled (320632 and 425408 flash bytes). Compile-time bounds/endpoint/timing assertions include the 2.5x ratio; documentation checks, lesson contracts and script guards passed. Updated current documentation only; book unchanged. No upload or physical test performed for this range.

## 2026-09-28 — double the wider practice excursion
Owner reported improvement and requested twice the current travel. Changed Servo/Integration from 1000–2000us to 500–2500us around 1500us center: twice the commanded excursion on each side, not a measured angle or verified mechanical limit. Gradual ramps, explicit test/run, stop, 60-second deadline and 100ms output remain unchanged. Servo and Integration compiled (320650 and 425426 flash bytes). Compile-time checks cover the doubled excursion, endpoints, envelope and timing. Seven lesson contracts, 246 documentation destinations, script guards and whitespace checks passed. Current lesson documentation updated; book unchanged. No upload, serial connection or physical movement performed. Test unloaded; stop and disconnect motor power if it binds or buzzes continuously.

## 2026-09-28 — owner reports course completion
Owner called the larger sweep perfect and reported all seven lessons great and done. Record this as user-reported completion of Basics, Accelerometer, Gyroscope, Temperature, Display, Servo and Integration. Last committed firmware baseline at this report: 720f248; the exact binary installed was not independently read back. Dependencies are pinned in toolchain.psd1. No new serial capture, angle measurement, current measurement, print-fit test or four-servo mechanism test accompanied this report. The 500–2500us bench preset is satisfactory by owner observation; it is not a measured mechanical limit for future mounted legs. Next: print one servo fit gauge and collect the fit result. Book remains deferred.

## 2026-09-28 - exact Amazon servo listing fit gauge
Reviewed WWZMDiB B0C7KPXPQV seller dimension illustration and matching owner screenshot. Updated generic 23.0 x 12.2mm basis to listing-derived 22.6 x 12.5mm; documented conflicting ear-to-ear dimension rather than claiming exact mechanical geometry. Regenerated OpenSCAD STL and preview. Mesh closure, winding, connected shell, positive volume and bounds passed; 255 Markdown destinations checked. Preview visually reviewed. Physical print fit remains pending. Book unchanged.

## 2026-09-30 — first servo gauge fit result
Owner reports: "the two dot size fit the best" after the listing-based gauge revision 416532b. Interpreted as the current two-dimple aperture, nominal CAD opening 23.0 x 12.9mm. Use this opening as the next cradle prototype basis. This is a reported fit result, not a measured servo body size or a structural mount test. Actual print dimensions, material, nozzle and settings were not supplied. Mounting-hole spacing, shaft clearance and assembled leg travel remain unchecked. Gauge geometry and book unchanged.

## 2026-10-13 - first servo cradle prototype
Created original editable OpenSCAD cradle and STL with confirmed 23.0 x 12.9mm gauge aperture, two 7mm guide walls, 3mm flange and adjustable slots. Slot positions and 2.2mm width are provisional design choices, not measured hardware geometry. Exported with OpenSCAD 2021.01. Mesh checks passed: closed edges, consistent winding, one connected shell, positive volume and 42 x 24.9 x 10mm bounds. Preview visually reviewed; 262 documentation links checked. Added unpowered fit checkpoint. No physical print, screw fit, load or motion test performed. Book unchanged.

## 2026-10-17 - cable-slot snap cradle prototype
Owner reported that V1 trapped the servo side cable during insertion. Created V2 retaining the 23.0 x 12.9mm opening, with a 6mm side-entry cable channel and four in-plane flexible fingers with ear-retaining hooks. Removed V1 guide walls and screw slots. Hook underside is 2.9mm above the flange; dimensions are provisional pending fit. No connector removal or screw installation required. Exported and visually reviewed STL preview. Mesh checks passed for closed edges, winding, connected shell, positive volume and 42 x 28 x 7.2mm bounds; 268 local Markdown destinations checked. No physical print, snap retention, release, fatigue or loaded motion test performed. Added checkpoint 3 and marked checkpoint 2 superseded. Firmware and book unchanged.

## 2026-10-25 - V2 retention failure and V3 fit revision
Owner reports the four snap tabs are too loose to hold the servo; supplied four photographs show visible gaps. This is a failed V2 retention checkpoint, not a validated mount. V3 increases inward hook reach by 1.0mm each side and reduces ear clearance from 2.9 to 2.7mm. The body aperture, cable slot and beam dimensions are unchanged. Adjustments are prototype choices, not calibrated photo measurements. OpenSCAD export passed connected manifold mesh, winding, positive volume and 42 x 28 x 7mm bounds checks; preview reviewed and 270 documentation destinations checked. Longer overhang and greater release deflection need physical print and fit checks. No V3 print, retention, fatigue or powered test yet. Firmware and book unchanged.

## 2026-10-25 — V4 screw-retained cradle

Owner rejected snap retention as flimsy and requested screws. V4 preserves the 23 x 12.9mm aperture, removes tabs, uses a 4mm plate and moves the 6mm cable entry to a long edge. Two adjustable slots accept the selected M2 hardware. Computational STL checks cover closed manifold edges, winding, connected shell, positive volume and 44 x 30 x 4mm bounds. Physical cable routing, M2 passage, washer clearance, retention and load strength remain pending. No physical operation or book update performed. See checkpoint 4 for failure-mode review and acceptance checks.

## 2026-11-27 — owner report: V4 built; Leg V1 design

Owner reports the V4 cradle was built and the M2 screws fit. Created Leg V1 and a single-leg stand in `cad/leg-v1.scad`. OpenSCAD 2021.01 export passed closed-edge, winding, connected-shell, positive-volume and bounds checks: leg 14 x 70 x 8mm (816 triangles, 5,938mm3), stand 80 x 60 x 58mm (44 triangles, 42,274mm3). Previews reviewed. Added the `Leg` sketch (LESSON_KIND 7). Its pose logic and static assertions compiled with host g++ (gnu++17); the pinned ESP32 toolchain could not be downloaded in the cloud environment, so `robot.ps1 build -Sketch Leg` still needs to run on the Windows machine. `check_lessons.py` passed. No print, horn fit, upload or leg motion performed.

## 2026-11-27 — Leg V1 physical fit failure; Leg V2 from measured horn

Owner printed Leg V1: the double-arm horn did not fit. Owner photos on the new printed measuring sheet (1mm grid with corner reference squares) were measured at about 18–20 px/mm: horn length about 35.7mm (listing basis was 33mm), spline boss 7.2mm dia x 2.0mm, screw-side raised disc about 8.7mm dia x 1.0mm, arm 2.0mm thick, 6.0mm wide beside the hub tapering to 3.6mm, arm holes about 1.4mm at 2.5mm pitch from 5.9 to 15.9mm. Photo measurements, not calipers; about ±0.2mm. Leg V2 (`cad/leg-v2.scad`, 13 x 70 x 5mm, 3,271mm3) has a horn-outline pocket 2.0mm deep with 0.4mm total clearance, a 9.2mm hub recess 3.0mm deep, a 2.4mm centre hole for an M2 x 6 clamp screw into the servo shaft, and optional 1.0mm pilot holes at 13.4mm. Mesh checks passed. Added a printed horn gauge (85 x 36 x 3mm) and the measuring sheet. M2 thread compatibility with the servo shaft, pocket fit and clamp retention are untested.

## 2026-11-27: horn gauge result (owner report)

- Arm/disc thickness: fits the **2.0** slot. Leg V2 uses 2.0 (pocket depth = arm thickness). Matches.
- Hub: fits the **7.5** hole. Photos gave 7.2 for the boss. The leg's round recess is 9.2, so anything up to 9.2 drops in. No change to Leg V2.
- Evidence: owner's gauge reading, not calipers. Leg V2 fit not yet reported.

## 2026-11-27: sloped horn bump (Andrew's observation) and Leg V3

- Andrew noticed the spline side has a clean straight-sided boss, but the screw side has a bump with sloped sides.
- Two side-view photos (one on the 1mm grid sheet, about 63 px/mm). Grid photo: bump about 9.0mm across at the arm, about 5.0-5.5mm flat top, about 1.1mm tall. Second photo (no scale, sized by horn length) agrees on shape, about 0.9-1.0mm tall.
- Leg V2's straight recess was 1.0mm deep, so a 1.1mm bump could hold the horn about 0.1mm proud and it would not centre on the slope.
- Leg V3: bowl recess 9.6 -> 6.4mm over 1.3mm, leg 5.3mm thick, 2mm floor kept. Mesh checks pass. Not printed.
- Correction, same day: four close-up photos show the bump is a straight-sided disc with small ramps where it joins the arm, not a cone. The first V3 bowl (narrowing to 6.4mm at the bottom) would have blocked a straight 8.7mm disc, so V3 was reworked before printing: straight 9.4 x 1.3mm recess plus sloped ramp room inside the arm pocket. Mesh checks pass. Not printed.

## 2026-11-27: Leg V3 printed, too tight; Leg V4

- Owner printed Leg V3: horn did not fit, margins too tight, screw holes too small. No measurements of the print.
- Leg V4: per-side horn clearance 0.2 -> 0.5mm, disc recess 9.4 x 1.3 -> 10.0 x 1.5mm, pocket 2.0 -> 2.2mm, shaft-screw hole 2.4 -> 2.9mm, pilot holes 1.0 -> 1.6mm. Leg 14 x 70 x 5.8mm. Mesh checks pass. Not printed.

## 2026-11-27: Leg V5 screw plan (owner)

- Owner's plan: stock centre screw holds the horn on the motor; two smaller screws through the arm holes hold the leg to the horn. Leg V5 adds a 5.5mm centre access hole and two counterbored M2 side holes at the 4th horn holes. Recommended M2 x 4 (M2 x 5 at most) so tips do not poke out under the 2mm horn. Mesh checks pass. Not printed.

## 2026-11-27: servo-bag screws and Leg V6

- Owner photos of the servo-bag screws on the grid sheet (about 10 px/mm top-down): 2 large pointed screws about 8.7mm overall (head about 1.6 thick, 4.7 dia flange, thread about 2.2); 1 small screw about 5mm overall (head about 2.8 dia, thread about 2.0). +/-0.3mm.
- Leg V6: large screws up through horn 4th holes into 2.0mm blind pilot holes; small screw through a 6.0mm access hole holds horn on shaft. 14 x 70 x 8.5mm. Mesh checks pass. Not printed. Screw-head clearance to servo body unverified (guide Part C step 2 checks it).

## 2026-11-27: Leg V6 printed (owner)

- Owner report: "The Leg V6 is perfect." Horn fit accepted by owner. No measurements. Screw-head clearance to the servo, stand fit and motion not yet reported.
- Part A assembled (owner photos, 2026-11-27): horn seated in Leg V6 pocket, both large servo-bag screws driven through the 4th horn holes. From the grid photos: leg about 71 x 9mm (design 70 x 8.5), screw heads stand about 1mm above the horn face, spline boss about 2mm. Head clearance to the servo still to be checked on the motor (Part C step 2).

## 2026-11-27: first leg motion (owner)

- Owner report: Leg V6 on the servo, Leg program run. "The leg moved about 45° in each direction from centerline." Reading is approximate (not a per-HOLD protractor table yet).
- Implied: 1000 to 2000us is about 90°, about 9° per 100us. First physical evidence that the Leg sketch builds, uploads and moves channel 0.
- Earlier the same session: PCA9685 showed "not ready" because it did not answer at boot; scan then found 0x40; a USB power cycle fixed readiness.

## 2026-11-27: stand V1 too loose; stand V2

- Owner printed stand V1 and photographed it with Leg V6 on the servo: the mount "slides all around" in the slot and leans at a bad angle. Supply idle at 5.00V, 0.003A.
- Stand V2: 6.0mm slot, 4mm walls, two tapered end wedges (0.8 to 3.8mm) to clamp plates of unknown thickness. Mesh checks pass. Not printed.

## 2026-12-08: I2C bus and Integration on the bench (servo power unplugged)

- Board: XIAO ESP32C3 on COM3 (`ESP32 Family Device`). Servo power confirmed unplugged by the owner before each serial session.
- Scanner (labelled version): 0x3C, 0x40 and 0x68 acknowledged (owner screenshot). No magnetometer or barometer address seen.
- Display: owner saw faces on the OLED and changed them from the monitor (`sleep` worked).
- Accelerometer, sensor lying still: X 0.08 to 0.10, Y 0.23 to 0.25, Z -9.60 to -9.64 m/s2 (three reads). Z is negative, so the sensor's +Z pointed down as it sat.
- Integration: MPU6050, OLED and PCA9685 all `[OK]`; fresh scan 0x3C/0x40/0x68; `outputs` showed all 16 channels full-off; one row AX 0.01 AY 0.31 AZ -9.59, GX -2.87 GY 1.76 GZ -0.74 deg/s, chip 25.78 C. No servo moved (no servo power).
- Dog program: compiled with all static checks (438,048 bytes flash, 33%). Not yet run on the board.

## 2026-12-09: Dog program on the board (servo power unplugged)

- Uploaded Dog (commit bcf558b) to COM3 after the owner confirmed servo power unplugged.
- `status`: MPU6050 0x68, OLED 0x3C and PCA9685 0x40 all `[OK]`; motors OFF (all outputs full-off).
- `wifi`: hotspot `RobotDog` started on the board (password generated on the board; not recorded here).
- `cal`: defaults (center 1500us, dir +1, legs -40..+40, tail -30..+30); lie down blocked as designed.
- `state`: AZ -9.61 m/s2, chip 25.9 C. `happy` changed the mood; `stand` with motors off was refused as designed.
- The PC's Wi-Fi list did not show RobotDog right after boot (cached list or antenna; check from a phone). No servo moved.

## 2026-12-10: four-leg calibration on the phone page (owner)

- Owner calibrated all four legs on the Dog phone page (screenshot, 22:13 local) and saved:
  - 0 front-left: straight down 1720us, direction -1
  - 1 front-right: straight down 1355us, direction +1
  - 2 back-left: straight down 1875us, direction +1
  - 3 back-right: straight down 2000us, direction -1
- Back-right sits at the slider's 2000us maximum, so its true straight-down point may be beyond 2000us (not yet checked).
- Limits unchanged (-40..+40 deg); lie down still blocked. Pose behaviour after calibration not yet reported.

## 2026-12-10: wider calibration range uploaded; motion sensor dropped out

- Uploaded Dog with the 600-2400us straight-down range (commit 995913f). Saved calibration survived the upload (1720/-1, 1355/+1, 1875/+1, 2000/-1).
- After boot, the MPU6050 did not answer (scan found only 0x3C and 0x40). The owner reseated its wires; the next scan found 0x68 again. The sensor stays "not ready" until a restart, so the next build retries sensor setup every 2 seconds while it is missing.

## 2026-12-10: 3D-model poses, tricks and live 3D page uploaded (commit e88c9e9)

- Upload OK on COM3 with servo power unplugged. Boot status: MPU6050, OLED and PCA9685 all OK, motors off. Saved +/-40 limits were upgraded to +/-90 on load.
- Owner's recalibrated values: FL 1800/-1 (reach -63..+90), FR 1355/+1 (-77..+90), BL 1910/+1 (-90..+53), BR 2100/-1 (-36..+90). Sit is limited to +53 on both back legs by back-left. Poses, tricks and the 3D page are not yet observed on the robot.

## 2026-12-11: first real ground-station session; front left moved to connector 5

- Session 20261211-001431 (3.7 min, firmware "Dog Dec 11 2026 00:04:23"): all 42 commands reached the dog; poses started within ~0.2 s; no sensor faults; 5 single missed polls; heading drift ~7 deg/min while still.
- Sit sent back legs only to 34 deg (back right calibrated 2120 with direction +1, reach 34 forward). Sit/lie changed pitch by -0.1/+1.2 deg but rolled the body ~3.5 deg; owner saw back legs moving in opposite directions -> back right direction suspected wrong.
- Front left (connector 0) never moved. Owner moved its plug to PCA connector 5; firmware now maps FL to connector 5 (PCA_PIN). Not yet verified.
- Session 20261211-003017 (firmware "Dog Dec 11 2026 00:22:02", FL mapped to connector 5): owner reports front left still did not move on connector 5, so connector 0 is not the fault; the front-left servo or its cable is. FL mapped back to connector 0. In this session back right was still direction +1 (2120us, 34 deg forward reach); sit again rolled the body ~3.5 deg with ~0 pitch change, and bow changed pitch by ~0 deg. No sensor faults; 1 missed poll; mean reply 40 ms.
- Uploaded the connector-0 build (commit 1c5d12a) on COM3 with servo power unplugged; status: MPU6050, OLED, PCA9685 OK; motors off. Over serial: `cal 3 dir -1`, `cal save`. Saved calibration: FL 1480us dir -1; FR 1270 +1; BL 1910 +1 (reach -90..+53); BR 2120 -1 (reach -34..+90); all ends 500..2500us. Sit is now limited to about 53 deg by back left's reach.
- Owner observed afterwards: the back legs move in the right direction together. Full sweep did nothing on any leg. The page sends /calswing?full=1 (checked against the stand-in dog); the cause on the real dog is not yet known (it may be a refusal message). Next: repeat Full sweep with the ground station recording.
- 2026-12-31 (code review, not a physical test): the Dec 11 "Full sweep did nothing" report is explained by a timing bug. /calswing set swingStart=millis() after loop() had read `now`, so swingTick(now) computed now-swingStart as a wrapped huge number and ended the swing at once. A second bug meant the page's 4-second safety stop never engaged: /cmd compared the text with "motors on" after command() had split it with strtok. Both are fixed (webTick re-reads millis(); the comparison happens before command()). Built for the XIAO ESP32C3; not uploaded or tested on the dog.

## 2026-12-31: Dog program in the emulator (software only, not the dog)

- The unmodified Dog program was compiled for the browser and run with stand-in parts (`web/dog-package/page/test.mjs`). All checks passed on the updated program.
- The 11 December program (1c5d12a) shows the same Full sweep failure the owner saw, and keeps the motors on when the phone page is gone. The updated program does neither.
- With the design's estimated currents, walking first reports LOW at about 48% charge. The 3.3 V limit needs tuning from a real battery run.
