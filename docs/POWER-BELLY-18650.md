# Round tummy: battery power with one 18650 cell

Status (2026-12-31): **proposed, waiting for the owner's battery choice. Not printed, not wired, not tested.**
Fit was checked on the computer only, using sizes from maker drawings.

Interactive version (3D model, live gauges, parts, build steps): ask for the "Robot dog battery lab" page.

## Why a new cell

The owned flat pack is rated 1.5 A. The Dog program moves 2 to 4 legs at once. Estimates, from typical SG90 figures:

| Doing | At 5 V | From the cell (3.9 V, 90% boost) |
|---|---|---|
| Standing | 0.55 A | 0.8 A |
| One leg moving | 0.75 A | 1.1 A |
| Walking, 4 legs moving | 1.35 A | 1.9 A |
| All 4 legs jammed | 2.95 A | 4.2 A (4.5 A or more on a low cell) |

The boost takes 4 A continuously and a bit more for a few seconds. The cell gives 8 A. **Measure the real servo current on
the wall supply** if you can; these numbers are not measurements of this dog.

## Parts (USD, before shipping and tax)

Store page copies dated 17 to 31 December 2026 where the copy had a date, all listed in stock. Check the cart price.

| Part | Price | Link |
|---|---|---|
| Protected 18650, LG MJ1 3500 mAh, **button top**, 68.8 x 18.7, 8 A | 7.49 | [Illumn](https://illumn.com/18650-lg-mj1-inr18650-mj1-high-discharge-protected-button-top.html) |
| Keystone **1042P** holder (P = polarized) | 5.94 | [DigiKey](https://www.digikey.com/en/products/detail/keystone-electronics/1042P/4286267) |
| Pololu U3V40F5 5 V boost | 9.95 | [Pololu](https://www.pololu.com/product/4012) |
| Adafruit 4410 USB-C charger | 5.95 | [Adafruit](https://www.adafruit.com/product/4410) |
| E-Switch 100SP1T1B1M1QEH toggle, 5 A | 3.08 | [DigiKey](https://www.digikey.com/en/products/detail/e-switch/100SP1T1B1M1QEH/378819) |
| 22 AWG silicone wire, red + black 5 ft | 2.95 | [Out of Darts](https://outofdarts.com/products/silicone-stranded-hobby-wire-red-black-pair) |
| 1N5819 diode | 0.32 | [DigiKey](https://www.digikey.com/en/products/detail/taiwan-semiconductor-corporation/1N5819/7357079) |
| 100k resistors, 25 pack (need 2) | 0.95 | [Adafruit](https://www.adafruit.com/product/2787) |
| Heat-shrink kit | 9.95 | [Adafruit](https://www.adafruit.com/product/4559) |
| **Total** | **46.58** | |

Do not buy: DROK boost, TP4056 charger, JST battery plugs, 1000 uF capacitor, more servos.

Keystone does not publish a current rating for the 1042P. A reviewer's load test of the same family's 2-cell holder suggested
5 A continuous, 7 to 8 A briefly. That is above what this dog needs.

## Print

| File | Print |
|---|---|
| `dog-battery-tub-v5-front-test.stl` | First. Checks the charger and switch fit for about a quarter of the plastic |
| `dog-battery-tub-v5.stl` | Open side up, no supports, PETG. No inserts. 4 x M2x5 into the body floor, as before |

Computer fit check: no overlap between tub, parts and Body V9; legs stay 10 mm outside the tub at every angle from -90 to +90;
14 mm under the belly standing, 12 mm while walking (was 23 standing). Sit and play bow rest on the belly. Lying flat, the paws hover about 20 mm
(before: about 11 mm).

## Wiring

| From | To |
|---|---|
| Holder + | Charger **BAT**, and toggle pin 1 |
| Toggle pin 2 (SW+) | Boost **VIN** |
| Holder - | Charger **GND** and boost **GND** |
| SW+ | 100k, then the sense wire, then 100k to GND. Sense wire to XIAO **D1** |
| Boost **VOUT** / **GND** | PCA9685 green block **V+** / **GND** (22 AWG) |
| PCA9685 header V+ | 1N5819, stripe toward the XIAO, to XIAO **5V** |

An adult solders. Work on the harness with **no cell in the holder**. Close the charger's 500 mA jumper. Meter test before it
goes in the dog: about 5 V at the boost with the switch on, 0 V with it off. The boost has no short-circuit protection on its output.

## Rules

- Charge with the switch off, on a hard surface, with someone awake nearby. About 8 to 9 hours from empty.
- Never use a cell with a torn wrap or a dent. Store loose cells in a plastic case.
- Switch off if a leg is jammed or anything is too hot to touch.

## Still to do

- The low-battery guard (`battery` command, thresholds) exists only in Companion. The **Dog program does not have it yet**.
