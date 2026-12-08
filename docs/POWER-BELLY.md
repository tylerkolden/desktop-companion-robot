# Power belly: running the dog on its own battery (2S version)

Status (2026-12-08): **designed, not built or tested yet.** The CAD passes its fit checks on the computer and
the firmware passes its build-time logic tests. Nothing here has touched real parts yet.

This replaces the first power-belly design (one 3.7V JLJLUP pack + USB-C charger + boost, Tub V3 + Tray V1).
That pack can only give about 1.5A, so the dog could move just one leg at a time. Tyler asked for all legs at
once, so the belly now holds a **2-cell (2S) 7.4V LiPo** and a **5V 5A UBEC** (a step-down converter).

![Power belly wiring, functional diagram](wiring/images/power-belly.png)

## 1. The big idea (read this with Andrew first)

- **Two cells in a row add up.** One LiPo cell is 3.7V. Two in a row ("2S") make 7.4V (8.4V full, 6.0V empty).
- **Now we step DOWN.** 7.4V is too much for the servos (they want 5V). A **buck converter** steps voltage down,
  like water running downhill. The RC name for a strong one is **UBEC**. Ours gives 5V and up to 5 amps.
- **Going down is cheap.** To give 3 amps at 5V, the UBEC pulls only about 2.2 amps from the 7.4V battery.
  (The old boost design had to pull about 4.5 amps from a battery that could give 1.5.) That is why all four legs
  can now move together.
- **The balance plug** (small white 3-pin plug) lets the charger fill both cells evenly. You charge through it.
- **The switch** is the dog's ON/OFF. OFF really disconnects everything from the battery.
- **The diode** is a one-way valve: 5V flows into the XIAO, but not back out of it into the motors when the XIAO
  is plugged into the computer.
- **The divider** is four equal resistors: 3 on top, 1 at the bottom. The middle sees a quarter of the battery
  voltage (8.4V -> 2.1V), safe for the XIAO to measure on pin D1.
- **This battery has no safety circuit inside.** The dog's firmware and a little buzzer watch it instead (section 8).

**Prediction question for Andrew:** each moving leg needs about 0.5 amps at 5V. The UBEC gives 5 amps.
How many legs could move at once? (Answer in section 8.)

## 2. What to buy

See the whole-project list: [SHOPPING-LIST-COMPLETE.md](SHOPPING-LIST-COMPLETE.md). New power parts:
2S 1000mAh battery (2-pack), 2S USB balance charger, 5V 5A UBEC (2-pack), toggle switches, JST power plug
pigtails, 1N5819 diodes, 100k resistors, 22AWG silicone wire, heat-shrink, LiPo alarm, LiPo safe bag.

**Measure when they arrive** (grid sheet): the battery (designed for 71 x 35 x 12, pocket 73 x 37.3 x 14) and
the UBEC (designed for 43 x 21 x 8, pocket 44.5 x 22.5). If the UBEC is bigger, change `ubec=[...]` in
`cad/dog-power2-common.scad` and reprint only the 15-minute tray.

## 3. Printing

| File | Count | Print | Fasteners |
|---|---|---|---|
| `dog-battery-tub-v4.stl` | 1 | open side up, no supports | 2 x M2x4 inserts in the bay posts; 4 x M2x5 up into the body floor (same as V2/V3) |
| `dog-power-tray-v2.stl` | 1 | floor down, no supports | 2 x M2x5 down into the bay posts |

Body V9, Deck V7 and everything else stay the same; the 4 screw tabs are exactly where V2/V3 had them.
Tub V4 is 137.5 long (x -60 to +77.5), 40.5 wide, 15.6 tall (3mm taller than V3). It sticks out 17.5mm in front of
the body under the chest, below the round body cover.

Computer fit check (2026-12-08): tub and tray don't touch the body or each other; no leg touches the tub at any
angle from -90 to +90 (every 15 degrees, 10mm+ gap); 20.4mm under the belly standing; lying flat, the dog rests
on its belly with the thighs 14.6mm up (3mm more than before).

## 4. Wiring table

| From | To | Wire |
|---|---|---|
| Battery red JST power plug | matching JST pigtail half | pigtail |
| Pigtail **+** (the wire that reads + on the meter) | Toggle switch, pin 1 | pigtail red |
| Toggle switch, pin 2 ("SW+") | UBEC **IN+** (red input wire) | 22AWG red, 5cm |
| Pigtail **-** | UBEC **IN-** (black input wire) | pigtail black |
| SW+ | 100k -> 100k -> 100k -> middle -> 100k -> UBEC IN- (GND) | resistors, heat-shrink |
| Divider middle | XIAO **D1** | thin wire, ~25cm, female Dupont end, up through the floor hole |
| UBEC **OUT+** (red) | PCA9685 green block **V+** | ~25cm, up through the floor hole |
| UBEC **OUT-** (black or brown) | PCA9685 green block **GND** | ~25cm, up through the floor hole |
| PCA9685 header **V+** pin | 1N5819 diode (band toward the XIAO) -> XIAO **5V** pin | female Dupont each end |
| Battery white balance plug | parks behind the charge window | nothing |

If the UBEC's output ends in a 3-pin servo plug, cut the plug off, strip the red and the black/brown wire, and put
them in the green block. The middle signal wire (if any) is not used: cut it short and heat-shrink it.

The 4 logic wires (XIAO 3V3/GND/D4/D5 to PCA VCC/GND/SDA/SCL and the other boards) **do not change**.
They already join the grounds, so the UBEC, the PCA and the XIAO share one ground.

**PCA9685 "jumpers":** none to set. Leave the address pads (A0-A5) open (address 0x40). VCC (logic, from XIAO 3V3)
and V+ (motor power, from the UBEC) stay separate, exactly like the wall-supply setup. Leave OE as it is.

## 5. Adult prep: build the power harness (soldering)

**An adult solders about 8 joints.** Andrew's steps after this are screws and plugs. Heat-proof mat; battery
unplugged and away from the iron.

1. **Find +.** Plug a JST pigtail half into the battery's red plug. Meter on DC volts: red probe on the pigtail's
   red wire, black probe on its black wire. Expect **+7.4 to +8.4V**. A minus sign means the colours are swapped:
   tape-mark the wire that reads +. Unplug the battery.
2. Pigtail + to toggle pin 1. 22AWG red from toggle pin 2 to UBEC IN+ (red). Pigtail - to UBEC IN- (black).
   Slide heat-shrink on before each joint.
3. Divider: three 100k in a row from toggle pin 2 to a junction; one 100k from the junction to UBEC IN-.
   Solder the thin sense wire to the junction. Heat-shrink the whole divider.
4. Give the UBEC output 25cm leads if they are shorter (red to OUT+, black to OUT-). Leave the far ends bare for the PCA screw terminal.
5. One-way jumper: cut a female-female Dupont jumper, solder the 1N5819 in the middle, **band toward the XIAO end**.
   Heat-shrink, write "XIAO 5V" on the band end.
6. **Bench test before it goes in the dog** (switch OFF, plug in the battery):
   - Switch ON. Meter on UBEC OUT+ / OUT-: expect **5.0 to 5.5V** (the seller says 5.25V).
   - Sense wire to GND: expect **a quarter** of the battery (about 1.9-2.1V for a full pack).
   - Switch OFF: output drops to 0V and the sense wire reads 0V. Unplug the battery.

## 6. Andrew's steps: put the power belly together

**Starting state:** the dog is built with Body V9 and Deck V7, wired to the wall supply.
**Ending state:** the dog runs from its belly battery; the wall supply is put away.

1. **Inserts.** Melt two M2x4 inserts into the two round posts at the front of the bay (adult helps with the iron).
2. **Switch.** Unscrew the switch's outer nut. Push the switch through the small round hole in the front wall from
   the inside. Screw the nut back on outside. Mark the ON side (you found it in the bench test).
3. **UBEC into the tray.** Press the UBEC into the long pocket until the side lips click over it.
4. **Tray into the tub.** Slide the tray's back tongue into the slot at the bottom of the middle wall, lower the
   front onto the posts, two M2x5 screws.
5. **Battery.** Lay the battery in the long pocket, wires toward the middle wall. Lift both plugs over the notch.
   Plug the red power plug into the harness. Tuck the white balance plug into the space beside the UBEC, behind the
   oval window in the side wall.
6. **Wires up.** Feed red, black and the sense wire up through the hole in the body floor (between the front legs).
7. **Close the belly.** Hold the tub under the body, 4 M2x5 screws, like before.
8. **Top plate.** Take the wall supply's wires out of the PCA green block. UBEC **red in V+**, **black in GND**.
   Tighten. Tug each wire gently: it must not move.
9. Sense wire's Dupont end onto **XIAO D1**. One-way jumper: plain end on the PCA header's **V+** pin, band end on **XIAO 5V**.

**Prediction:** what will the dog do when you flip the switch ON? (Face appears, NO movement until you type a command.)

## 7. First power-on with the battery

1. Switch OFF. Plug the XIAO into the computer. Upload Companion as usual with `robot.ps1`.
2. Open the monitor, type `battery`, Enter. Expect `not switched on`.
3. Close the monitor. Unplug USB from the XIAO. Switch ON. The face should appear.
4. Plug USB back in (the diode keeps the two 5V sources apart), open the monitor, type `battery`.
   Expect about 7400-8400 mV and `OK`. Write the number in the test log.
5. Type `status`. The `Battery` line should match.

Evidence to record: the meter readings from section 5, the `battery` reading, whether the face came on.

## 8. Rules for using the battery

- **Charging:** switch **OFF**. Pull the white balance plug out through the side window, plug it into the USB 2S
  balance charger, plug the charger into a phone USB charger. Light changes when full (about 1 to 1.5 hours from
  empty). Charge in the LiPo safe bag, on a hard surface where you can see it, never overnight. Stop if the
  battery is hot or puffy. Tuck the plug back in afterwards.
- **Uploading code:** switch OFF first, like always.
- **The answer:** about 10 legs' worth on paper, but we only have 4 legs and a tail. **All four legs may move at
  once** now. The only thing that can get near the 5A limit is several servos pushing against something hard (stalled, ~0.7A each).
- **Low battery:** under 7.0V (3.5V per cell, measured while working) no new moves start and the face looks
  worried. Under 6.6V everything stops. **Switch off right away and charge.** This pack has no safety circuit: a
  2S LiPo left switched on while empty can be ruined.
- **LiPo alarm:** for the first tests, plug the LiPo checker onto the balance plug (white, outside the window).
  It shows each cell's voltage and beeps when a cell is low. Set it to 3.5V if it has a setting.
- **Storage:** if the dog won't be used for a week, leave the battery about half full (about 7.6V) and unplugged.
- Runtime guesses (not measured): about 1.5-2 hours standing, about 40 minutes of walking.

## 9. Firmware changes (Companion)

- `battery` command and the `status` line show the battery voltage and state.
- Every command that starts motion (`go`, `test`, `cal`, `wiggle start`, `show start`, `hunt start`, `demo`) is refused when
  the battery is LOW or EMPTY. If it reaches EMPTY during motion, all pulses stop.
- No battery switched on (wall supply or USB only) reads "not switched on" and works exactly as before.
- `Logic.h`: divider ratio 4 (`batteryMv = pin x 4`), LOW 7000mV, EMPTY 6600mV, 300mV hysteresis.
  `MAX_LEGS_MOVING = 4` (was 1): walking code may move all four legs together. Build-time tests in `LogicTests.h`.
  Thresholds are first guesses; tune after a real runtime test.
- Pin: D1 (GPIO3). Not D0/A0 (GPIO2), a boot pin on the ESP32-C3.
- Not compiled for the ESP32 yet (cloud can't download the toolchain): compile on the PC with `robot.ps1`.
