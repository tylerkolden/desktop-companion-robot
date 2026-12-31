# Power belly: running the dog on its own battery (replaced)

> **2026-12-31: do not print or order from this page.** The charger and boost chosen since then do not fit Tub V3 / Tray V1.
> The chosen replacement is [POWER-INSIDE-18650.md](POWER-INSIDE-18650.md). Sections 1, 7 and 9 here still apply.

Status (2026-12-08): **designed, not built or tested yet.** The CAD passes its fit checks on the computer
and the firmware passes its build-time logic tests. Nothing here has touched real parts yet.

The belly tub under the dog becomes a "power belly": the battery at the back, and at the front a
charger, a 5V boost converter and an ON/OFF switch. A USB-C port and the switch sit under the chin.

![Power belly wiring, functional diagram](wiring/images/power-belly.png)

Whole-dog schematic (every board, I2C bus, servo channels and the power belly): [puppy-schematic.png](wiring/images/puppy-schematic.png)

## 1. The big idea (read this with Andrew first)

- **The battery is too low for the motors.** It gives 3.0 to 4.2 volts (3.7V is the middle). The servos and
  the servo driver want 5 volts.
- **A buck converter steps voltage DOWN** (like water running downhill). We need to go **UP**, from 3.7V to 5V,
  so we need a **boost converter** (like a pump pushing water uphill). Pumping costs extra: to give 1 amp at
  5V, the boost pulls about 1.5 amps from the battery.
- **The charger** fills the battery from a USB-C cable and stops when it is full (4.2V).
- **The switch** is the dog's ON/OFF. OFF really disconnects everything from the battery.
- **The diode** is a one-way valve. It lets 5V flow into the XIAO, but not back out of the XIAO into the
  motors when you plug the XIAO into the computer.
- **The divider** is two equal resistors. They cut the battery voltage in half so the XIAO can safely
  measure it on pin D1 and say "I'm tired, charge me".

**Prediction question for Andrew:** if the battery can give at most 1.5 amps, and each moving leg needs about
0.5 amps at 5V, how many legs can move at the same time? (Answer in section 8.)

## 2. What to buy (Amazon)

Whole-project list (brains, servos, power, fasteners, tools): [SHOPPING-LIST-COMPLETE.md](SHOPPING-LIST-COMPLETE.md).

| Part | Link | What I designed for | Notes |
|---|---|---|---|
| USB-C charger board, TP4056 (3 pack) | [HiLetgo B07PKND8KG](https://www.amazon.com/dp/B07PKND8KG) | 28 x 17 mm board, USB-C at one short end | Pads B+ B- (battery) and OUT+ OUT- (not used). Charges at up to 1A. These USB-C boards need a **USB-A to USB-C cable**; a USB-C to USB-C charger may give no power. |
| 5V 3A boost converter | [DROK 200085 B015F88D32](https://www.amazon.com/dp/B015F88D32) | **Unknown size**: the tray assumes it fits in 32 x 18 mm | Input 3-5V, output 5V, rated 3A. Measure it on the grid sheet when it arrives: if it is bigger, only the 15-minute tray reprints. |
| Mini toggle switch, SPST ON/OFF (10 pack) | [Taiss MTS-101 B09KPFJWTW](https://www.amazon.com/dp/B09KPFJWTW) | 6mm bushing, about 13 x 8 x 10 mm body | Rated 6A. Plenty for this dog. |
| JST 1.25mm 2-pin plug pairs, red/black wires (10 pairs) | [B0F27YHVMT](https://www.amazon.com/dp/B0F27YHVMT) | matches the battery's 1.25mm plug | Lets the battery unplug from the belly. **Check polarity with the meter before soldering** (section 5). |
| 1N5819 Schottky diode | [B07BZW6Y75](https://www.amazon.com/dp/B07BZW6Y75) | any 1N5819 (1A, 40V) | One needed. |
| 100k resistors, 1/4W | [B07DHGY3VG](https://www.amazon.com/dp/B07DHGY3VG) | any 100k | Two needed. |
| 1000uF 16V capacitor | [B00J0EBFBK](https://www.amazon.com/dp/B00J0EBFBK) | any 1000uF, 10V or more | Only if the can already on your PCA9685 says less than 470uF. |
| 22AWG silicone wire, red + black | [B01MFEV8SG](https://www.amazon.com/dp/B01MFEV8SG) | 22AWG stranded | About 40cm of each colour. Heat-shrink tube for every joint. |

You already have: the JLJLUP battery ([B0FH9XHXRT](https://www.amazon.com/dp/B0FH9XHXRT): 3.7V 3000mAh,
built-in protection circuit, 1.25mm plug), M2 inserts and screws, the meter, female Dupont jumper wires.

Links were checked against Amazon's search listings on 2026-12-08 (title and specs). Claude could not open the
Amazon pages themselves, so read the size on the page before you buy the boost converter.

## 3. Printing

| File | Count | Print | Fasteners |
|---|---|---|---|
| `dog-battery-tub-v3.stl` | 1 | open side up, no supports | 2 x M2x4 inserts in the bay posts; 4 x M2x5 up into the body floor (same as V2) |
| `dog-power-tray-v1.stl` | 1 | floor down, no supports | 2 x M2x5 down into the bay posts |

Body V9, Deck V7 and everything else stay the same. The tub's 4 screw tabs are in exactly the same place as V2.
The tub is longer (126mm, under the whole body) because the battery moved back to make room for the bay.
Fit check on the computer: no leg touches it at any angle from -90 to +90 degrees, there are 23mm under the
belly when standing, and lying flat is the same as before (it lies on the belly, thighs 11.6mm up).

## 4. Wiring table

| From | To | Wire |
|---|---|---|
| Battery plug | JST 1.25 pigtail -> charger **B+** (red) and **B-** (black) | pigtail wires |
| Charger **B+** | Toggle switch, pin 1 | 22AWG red, 5cm |
| Toggle switch, pin 2 ("SW+") | Boost **IN+** | 22AWG red, 5cm |
| Charger **B-** | Boost **IN-** | 22AWG black, 5cm |
| Toggle pin 2 (SW+) | 100k -> middle -> 100k -> Charger **B-** | resistors, heat-shrink |
| Divider middle | XIAO **D1** | thin wire, ~25cm, female Dupont end, up through the floor hole |
| Boost **OUT+** | PCA9685 green block **V+** | 22AWG red, ~25cm, up through the floor hole |
| Boost **OUT-** | PCA9685 green block **GND** | 22AWG black, ~25cm, up through the floor hole |
| PCA9685 header **V+** pin | 1N5819 diode (band toward the XIAO) -> XIAO **5V** pin | female Dupont each end |
| Charger OUT+ / OUT- | nothing | leave empty |

The 4 logic wires (XIAO 3V3/GND/D4/D5 to PCA VCC/GND/SDA/SCL and the other boards) **do not change**.
They already connect the grounds together, so the boost, the PCA and the XIAO all share one ground.

**PCA9685 "jumpers":** there is no jumper to set. Leave the six address pads (A0-A5) unsoldered, so the
board stays at address 0x40. VCC (logic, from the XIAO 3V3) and V+ (motor power, from the boost) stay
separate, exactly like the wall-supply setup; the boost simply takes the wall supply's place at the green block.
Leave OE as it is now.

## 5. Adult prep: build the power harness (soldering)

The cheap charger and boost boards only have solder pads, so **an adult solders 7 joints**. Andrew's steps after
this are all screws and plugs. Work on a heat-proof mat. Keep the battery unplugged and away from the iron.

1. **Find the battery's + wire.** Plug one JST 1.25 pigtail into the battery. Meter on DC volts: red probe on the
   pigtail's red wire, black probe on its black wire. Expect about **+3.7 to +4.2V**. If you see a minus sign,
   the pigtail colours are swapped: mark the wire that reads + with tape. Unplug the battery.
2. Solder the pigtail's + wire to charger **B+**, the other to **B-**.
3. 22AWG red: charger **B+** to toggle pin 1. 22AWG red: toggle pin 2 to boost **IN+**.
4. 22AWG black: charger **B-** to boost **IN-**.
5. Divider: 100k from toggle pin 2 to a junction; 100k from the junction to charger **B-** (or boost IN-).
   Solder the thin sense wire to the junction. Heat-shrink everything.
6. 25cm 22AWG red on boost **OUT+**, 25cm 22AWG black on boost **OUT-**. Leave the far ends bare for the
   PCA screw terminal.
7. The one-way jumper: cut a female-female Dupont jumper, solder the 1N5819 in the middle, **band (stripe)
   toward the end that goes to the XIAO**. Heat-shrink it and write "XIAO 5V" on the band end.
8. **Bench test before it goes in the dog** (switch OFF, plug in the battery):
   - Switch ON. Meter on boost OUT+ / OUT-: expect **4.9 to 5.3V**. If the board has a little screw (trim pot),
     set it to 5.1V.
   - Meter from the sense wire to B-: expect **half** the battery voltage (about 1.8-2.1V).
   - Switch OFF: boost output drops to 0V (after a second) and the sense wire reads 0V.
   - Unplug the battery.

## 6. Andrew's steps: put the power belly together

**Starting state:** the dog is built with Body V9 and Deck V7, wired to the wall supply. **Ending state:** the dog
runs from its belly battery; the wall supply is put away.

1. **Inserts.** Melt two M2x4 inserts into the two round posts in the front bay of the tub (adult helps with the iron).
2. **Switch.** Unscrew the switch's outer nut. Push the switch through the small round hole in the front wall
   from the inside, lever pointing out. Screw the nut back on from the outside. Turn it so the lever flips up and down. In section 5's bench test you found which way is ON: put a dot of paint or a sticker on that side.
3. **Boards into the tray.** Press the charger into the front pocket, USB-C socket toward the open end, until the
   side lips click over it. Press the boost into the back pocket the same way.
4. **Tray into the tub.** Slide the tray's back tongue into the slot at the bottom of the middle wall, then lower
   the front. The charger's USB-C should show through the front opening. Two M2x5 screws down into the posts.
5. **Battery.** Lay the battery in the long pocket, plug toward the middle wall. Run the plug over the notch and
   plug it into the harness.
6. **Wires up.** Feed the red, black and sense wires up through the hole in the body floor (between the front legs).
7. **Close the belly.** Hold the tub under the body and put in the 4 M2x5 screws, like before.
8. **Top plate.** Take the wall supply's wires out of the PCA green block. Put the boost's **red in V+** and
   **black in GND**. Tighten. Tug each wire gently: it must not move.
9. Push the sense wire's Dupont end onto **XIAO D1**. Push the one-way jumper: plain end on the PCA header's
   **V+** pin, band end on **XIAO 5V**.

**Prediction:** what will the dog do when you flip the switch ON? (It should show its face and NOT move.
Nothing moves until you type a command.)

## 7. First power-on with the battery

1. Switch OFF. Plug the XIAO into the computer. Upload Companion as usual (servo power is off because the switch is off).
2. Open the monitor. Type `battery` and press Enter. Expect `Battery: 0 mV | not switched on`.
3. Close the monitor. Unplug USB from the XIAO. Switch ON. The face should appear.
4. Plug USB back in (the diode keeps the two 5V sources apart), open the monitor, type `battery`.
   Expect about 3700-4200 mV and `OK`. Write the number in the test log.
5. Type `status`. The new line `[OK] Battery ... mV` should match.

Evidence to record: the meter readings from section 5, the `battery` reading, and whether the face came on.

## 8. Rules for using the battery

- **Charging:** switch **OFF**, then plug a USB-A to USB-C cable into the belly. Red light = charging, blue/green =
  full. From empty: about 3 to 6 hours. Charge on a hard surface where you can see it, never overnight, and stop if
  the battery is hot or puffy.
- **Uploading code:** switch OFF first, like always.
- **The battery limit:** the listing says about **1.5A maximum**. Standing still (four legs holding) uses about
  1A from the battery. One moving leg adds about 0.5A. So **one leg moves at a time** (that's the answer to the
  prediction). Two at once can make the battery's safety circuit cut the power, and the dog resets.
- **The plug:** the battery's 1.25mm plug is rated about 1A. If it ever feels warm, stop and tell an adult.
- **Low battery:** under 3.5V (measured while working) no new moves start and the face looks worried; under
  3.3V everything stops. Switch off and charge.
- Runtime guesses (not measured yet): about 2 hours standing, about 1 hour of slow walking.

If walking turns out weak or the dog resets when it moves, the fix is a stronger 1S battery of the same size.
The charger, boost, switch, tub and firmware all stay the same.

## 9. Firmware changes (Companion)

- New command `battery`: shows the battery voltage and state. `status` shows it too.
- Every command that starts motion (`go`, `test`, `cal`, `wiggle start`, `show start`, `hunt start`, `demo`) is refused
  when the battery is LOW or EMPTY. If the battery reaches EMPTY during motion, all pulses stop.
- With no battery switched on (wall supply or USB only), it reads "not switched on" and works exactly as before.
- `Logic.h` adds `MAX_LEGS_MOVING = 1` and `mayStartMove()` for the walking code to use, with build-time tests in
  `LogicTests.h`. Thresholds are first guesses; tune them after a real runtime test.
- Pin: D1 (GPIO3). Not D0/A0 (GPIO2), because GPIO2 is a boot pin on the ESP32-C3.
