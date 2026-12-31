# Robot dog: final hardened design

31 December 2026. This replaces the earlier parts lists and build guide. Nothing here has been bought, printed, wired or uploaded yet.

## What changed, and why

| Change | Why |
|---|---|
| **Added a 5 A fuse** at the battery holder | The wire to the charger is live even with the switch off. Until now only the circuit inside the battery protected it. |
| **Added a small 0.1 uF capacitor** at D1 | Steadies the battery reading, so noise can't stop the dog. |
| **Measure the motors before ordering** | Every current figure is an estimate. Some SG90 copies draw twice as much, and this power board could not feed them. |
| **Print a small holder test piece first** | Keystone changed the holder's base on 28 September 2026. The top plate was drawn from the older drawing. |
| **Two bugs in the Dog program** | Full sweep ended the instant it started. The stop that should turn the motors off when the phone page closes never worked. |
| **Motors start one at a time** | All starting together on a half-full battery could pull about 8 A and restart the dog. |
| **New low-battery limits: 3.3 V and 3.0 V** | Walking pulls the reading down by about 0.3 V. The old 3.5 V would have refused to move with roughly half the charge left. |
| **Battery changes are easier than the guide said** | The cover lifts off with the head, legs and tail still on. |

The holder, power board, charger, switch, diode, resistors, 47 uF capacitor and battery stay the same. So do the top plate, bracket, cover and spot files.

## Before you order: a free 5-minute test

On the wall supply, with the front-left motor replaced (a spare is in your 12-pack):

1. Hold the dog in the air, press **Walk**, and read the amps on the supply.
2. Put the dog on the floor, press **Walk** again, and read the amps.
3. Hold one paw still for no more than 2 seconds while it tries to move. See how much the amps rise.

| Reading | Order | Stop and ask |
|---|---|---|
| Walking on the floor | 2.0 A or less | more than 2.0 A |
| Extra for one held leg | 0.7 A or less | more than 0.7 A |

A supply display is slow and misses short peaks, so a pass is good evidence, not proof.

## Parts list: $62.32 before shipping and tax

Every page was opened on 31 December 2026, and every part was in stock.

**DigiKey, $54.83**

| Qty | Part | Exact number | Total |
|---|---|---|---|
| 1 | Battery holder | [1042P](https://www.digikey.com/en/products/detail/keystone-electronics/1042P/4286267) (Keystone, with the P) | $5.94 |
| 1 | 5 V power board | [4012](https://www.digikey.com/en/products/detail/pololu/4012/16164503) (Pololu U3V40F5) | $9.95 |
| 1 | USB-C charger | [4410](https://www.digikey.com/en/products/detail/adafruit-industries-llc/4410/10673110) (Adafruit) | $5.95 |
| 1 | Slide switch, 6 A | [1101M2S3CQE2](https://www.digikey.com/en/products/detail/c-k/1101M2S3CQE2/67042) (C&K) | $7.12 |
| **2** | **Fuse, 5 A (new; one is a spare)** | [0251005.MXL](https://www.digikey.com/en/products/detail/littelfuse-inc/0251005-MXL/700749) (Littelfuse) | $2.48 |
| **1** | **0.1 uF capacitor (new)** | [C320C104K5R5TA](https://www.digikey.com/en/products/detail/kemet/C320C104K5R5TA/818040) (KEMET) | $1.49 |
| 1 | 47 uF capacitor | [ECA-1EM470](https://www.digikey.com/en/products/detail/panasonic-industry/ECA-1EM470/245010) (Panasonic) | $0.25 |
| 1 | Diode | [1N5819](https://www.digikey.com/en/products/detail/taiwan-semiconductor-corporation/1N5819/7357079) (Taiwan Semiconductor) | $0.32 |
| 2 | 100k resistor | [MFR-25FRF52-100K](https://www.digikey.com/en/products/detail/yageo/MFR-25FRF52-100K/14630) (YAGEO) | $0.20 |
| 1 | Red wire, 22 AWG stranded, 25 ft | [08865](https://www.digikey.com/en/products/detail/sparkfun-electronics/08865/6833925) (SparkFun; 34 left) | $5.59 |
| 1 | Black wire, 22 AWG stranded, 25 ft | [08867](https://www.digikey.com/en/products/detail/sparkfun-electronics/08867/6833930) (SparkFun; 69 left) | $5.59 |
| 1 | Heat-shrink kit | [4559](https://www.digikey.com/en/products/detail/adafruit-industries-llc/4559/12396896) (Adafruit) | $9.95 |

**Illumn, $7.49:** 1 [LG MJ1 18650, protected, button top](https://illumn.com/18650-lg-mj1-inr18650-mj1-high-discharge-protected-button-top.html). No returns unless it arrives faulty.

- **Already ordered the last list?** Nothing on it is wrong. Add only the 2 fuses and the 0.1 uF capacitor ($3.97). Any 0.1 uF ceramic capacitor marked 104 works.
- Skip the wire or heat-shrink if you have some. The wire must be 22 AWG **stranded**.
- DigiKey may add shipping for the Pololu board, and tariffs on some small parts.
- Also needed: soldering iron, solder, multimeter, and a USB-C cable with a plug no bigger than 12.5 x 7 mm.

**Screws and inserts, from the M2 kits you own.** These cover the new top plate, bracket and cover, plus Head V4 and the tail motor.

| Where | Brass inserts | Screws |
|---|---|---|
| Top plate to body | 4 of M2 x 4 (in the body) | 4 of M2 x 8 |
| Motor board | 4 of M2 x 4 | 4 of M2 x 6 |
| Bracket | 2 of M2 x 4 | 2 of M2 x 6 |
| Cover | 3 of M2 x 4 | 3 of M2 x 6 |
| Red wiring block | none | 2 of M2 x 5 |
| Head mount | 2 of M2 x 3 | 2 of M2 x 5 |
| Ears | 2 of M2 x 4 | 2 of M2 x 10 |
| Face plate | 2 of M2 x 4 | 2 of M2 x 6 |
| Tail motor | none | 2 of M2 x 6 |
| **Total** | **17 of M2 x 4, 2 of M2 x 3** | **13 of M2 x 6, 4 of M2 x 8, 4 of M2 x 5, 2 of M2 x 10** |

Leg motors use 2 of M2 x 6 each. You only need those for the motor you replace.

## Print

Print in this order, and only after the holder has arrived:

1. `battery-holder-fit-test.stl` (flat, no supports). The holder should click under the hooks and sit flat. If it doesn't, stop: the top plate needs a change.
2. `dog-power-bracket-v3.stl`. Try the charger and switch in it.
3. `dog-deck-v9.stl` in PETG, flat, no supports.
4. `dog-spot-v1.stl`, in the ear colour.
5. `dog-shell-v5.stl`, open side down, tree supports. Print it last, after everything fits and works.

Keep the body, legs, head, ears and tail. Don't print Deck V7, Shell V3, Power tray V1 or any belly tub.

## Wiring

An adult solders, with **no battery in the holder**.

| From | To |
|---|---|
| Holder + (front end) | **5 A fuse**, as close to the holder as you can. Heat-shrink the fuse and both joints |
| Other end of the fuse | Charger **BAT**, and the switch's **middle** pin |
| Switch end pin 1 | Power board **VIN**. Cover the unused pin 3 |
| Holder - | Charger **GND** and power board **GND** |
| Power board **VIN** and **GND** | 47 uF capacitor across them, right at the board. **Striped leg to GND** |
| Power board **VIN** | 100k resistor, then the sense point, then 100k resistor to **GND** |
| Sense point | XIAO **D1**, with the 0.1 uF capacitor from D1 to **GND**, close to the XIAO |
| Power board **VOUT** and **GND** | Motor board green block **V+** and **GND** |
| Motor board header **V+** | 1N5819 diode, stripe toward the XIAO, to XIAO **5V** |
| XIAO **3V3**, **GND**, **D4**, **D5** | Red block, as now: 3.3 V, ground, SDA, SCL for the motor board, screen and sensor |
| Motor board 0, 1, 2, 3, 4 | Front left, front right, back left, back right, tail |

**Joining to pins:** the brain and the motor board's header have push-on pins. For header **V+**, brain **5V** and **D1**, cut spare female jumper wires in half and solder the cut ends to the diode, the sense point and the 0.1 uF capacitor. The brain has only one GND pin and it is already in use, so give the capacitor's **GND** leg half of a male jumper and push it into the spare hole in the red block's GND row. Don't solder to the pins themselves.

The power board has two **VIN** holes and two **GND** holes. Use one pair for the thick wires and the other for the 47 uF capacitor and the resistors.

Bridge the charger's 500 mA jumper with solder. Leave the power board's **EN** pin empty.

## Where things go

- **Battery holder:** along the right side of the plate, under four hooks. It covers two of the plate screws, so those go in first.
- **Motor board (PCA9685):** beside it. 6-pin header toward the tail, motor plugs beside the battery, green block to the left.
- **All five motor cables** come up on the left side, through three slots.
- **Power board:** on its edge at the front left. The 47 uF capacitor lies just in front of it.
- **Charger:** in the bracket, port down, parts facing forward. **Switch:** beside it, slider down.
- **To charge:** lay the dog on its side and plug in from underneath.

## Build order

1. On wall power, replace the front-left motor, attach the tail, calibrate, and do the current test above.
2. Update the Dog program (see below). Check Full sweep, and check that closing the phone page stops the motors in about 4 seconds.
3. Disconnect the wall supply **for good** before the battery wiring goes in.
4. Print and test-fit, as above.
5. Solder the wiring outside the dog. With a meter and no battery, check that holder + and holder - are not joined, with the switch in both positions.
6. Fit the battery. Switch on: about 5 V at VOUT, and about half the battery voltage at the sense point. Switch off: VOUT falls to 0 V. Mark ON with a paint dot, then take the battery out.
7. Charger into the bracket, switch in from the front, bracket under the plate, plate onto the body, holder, motor board, red block, XIAO, power board, battery.
8. Run it with the cover off: stand, then one leg, then walk for 5 minutes. Feel the holder, fuse, switch, power board and battery. Stop if anything is too hot to touch.
9. Cover on, repeat the 5 minutes, then the spot.

**To change the battery:** remove the 3 cover screws, lift the cover straight up with the head still on, and unplug the 4 screen wires. The computer model shows nothing in the way.

## Rules

- **Switch off before plugging in the code cable.** With both on, the dog can push power back into the computer.
- **Never connect the wall supply and the battery board together.**
- **Charge with the switch off**, on a hard surface, with someone awake nearby. About 8 to 9 hours from empty.
- **Switch off within seconds** if the legs jam. The program can catch a jam on a part-empty battery, but not on a full one.
- Don't use a battery with a dent or torn wrap.

## Dog program

The fixes are in [PR 5](https://github.com/tylerkolden/desktop-companion-robot/pull/5) (commit `9ea8eea`). **The dog must have them before its first run on battery.** They build for the XIAO, and they worked when the program's real code ran on a PC with stand-in parts. They are not on the dog yet, and nothing below has been tried on it. The two voltage limits are first guesses to adjust after the first battery runs.

- Full sweep moves the leg through its whole range.
- Closing the phone page stops the motors after 4 seconds.
- Motors start 0.15 seconds apart.
- Under 3.3 V for 2 seconds, no new move starts. Under 3.0 V for half a second, all motors stop.
- On wall power with nothing on D1, the battery check should switch itself off. This is untested on the real chip. If the dog says its battery is empty on wall power, send `battery ignore on` over the USB cable.
- The open hotspot can no longer turn the battery check off.
- If the motor board drops out, the program finds it again and turns every motor off first.

**Walking:** the present Walk swings diagonal legs evenly, so expect a shuffle more or less on the spot. Going forward needs a new walking pattern, which is program work and no new parts.

## How sure this is

**Seen on the real dog (wall power, by 11 December):** it takes commands, the screen, sensor and motor board answer, and three legs move. The front-left motor needs replacing. The tail has not been proven.

**Checked against makers' pages:** every part number, price, stock and rating above. The battery is 68.8 mm long and rated 8 A. The switch is rated 6 A. The power board takes 4 A for long periods and 4.5 A for several seconds.

**Only calculated:**

| Doing | Battery current, nearly full | Half full |
|---|---|---|
| Standing | 0.8 A | 0.9 A |
| Walking | 2.0 A | 2.3 A |
| Four legs jammed | 4.8 A | 5.9 A |

- These assume typical SG90 motors and about 0.14 ohm in the battery, holder, fuse, switch and wire.
- A jam is over the power board's long-term limit, so it may overheat and stop.
- The prints and parts don't overlap in the model. The tightest gap is about 0.7 mm, at the bottom corner of the holder.
- The dog weighs about 300 g, and its balance point stays well inside its paws.

**Only real parts can show:**

- Your motors' real current.
- Whether the power board starts cleanly into the big black capacitor on your motor board. Pololu tested "a few hundred" uF. Yours looks like 470 to 1000 uF in your photo, so read the number printed on it before you connect VOUT. If it says more than 470, ask first.
- The new holder's shape, and whether it stays cool. Keystone gives no current limit.
- Heat under the closed cover, which has no vents.
- Whether the wires fit without pinching.
- Walking and balance with the battery up high.
- How long a charge lasts.
