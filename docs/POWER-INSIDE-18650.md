# Battery inside: power from one 18650 cell

Status (2026-12-31): **the battery sits inside the body, above the top plate** (owner: "the battery is too low. make it higher and inside the dog").
The belly tubs are all dropped. **Not printed, not wired, not tested.**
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

| Need | Part | Search for | Listing must say | Price | Store that has it |
|---|---|---|---|---|---|
| 1 | Protected 18650 cell | `LG MJ1 18650 protected button top` | LG MJ1, **protected**, **button top**, 3500 mAh, about 69 mm long | 7.49 | [Illumn](https://illumn.com/18650-lg-mj1-inr18650-mj1-high-discharge-protected-button-top.html) |
| 1 | Battery holder | `Keystone 1042P` | Exactly **1042P**, with the P (not 1042) | 5.94 | [DigiKey](https://www.digikey.com/en/products/detail/keystone-electronics/1042P/4286267) |
| 1 | 5 V boost converter | `Pololu U3V40F5` | U3V40**F5**, fixed 5 V, item 4012 | 9.95 | [Pololu](https://www.pololu.com/product/4012) |
| 1 | USB-C charger | `Adafruit 4410` | Product ID 4410, USB **Type C** | 5.95 | [Adafruit](https://www.adafruit.com/product/4410) |
| 1 | On/off switch | `E-Switch 100SP1T1B1M1QEH` | The whole part number must match | 3.08 | [DigiKey](https://www.digikey.com/en/products/detail/e-switch/100SP1T1B1M1QEH/378819) |
| 1 | Wire, red + black, 5 ft | `22 AWG silicone wire red black` | **22 AWG**, silicone, stranded copper | 2.95 | [Out of Darts](https://outofdarts.com/products/silicone-stranded-hobby-wire-red-black-pair) |
| 1 | Diode | `1N5819 diode` | **1N5819**, Schottky, with wire legs. A pack is fine | 0.32 | [DigiKey](https://www.digikey.com/en/products/detail/taiwan-semiconductor-corporation/1N5819/7357079) |
| 2 | 100k resistors (pack) | `100k ohm resistor 1/4W` | **100k** ohm, 1/4 W, with wire legs | 0.95 | [Adafruit](https://www.adafruit.com/product/2787) |
| 1 kit | Heat-shrink tube | `heat shrink tubing kit` | Small sizes, 1.5 to 6 mm | 9.95 | [Adafruit](https://www.adafruit.com/product/4559) |
| | **Total** | | | **46.58** | |

Skip the wire or heat-shrink if you already have some. A USB-C cable with a slim plug (12.5 x 7 mm or less) is also needed.

Do not buy: DROK boost, TP4056 charger, JST battery plugs, 1000 uF capacitor, more servos.

Keystone does not publish a current rating for the 1042P. A reviewer's load test of the same family's 2-cell holder suggested
5 A continuous, 7 to 8 A briefly. That is above what this dog needs.

## Print

| File | Print |
|---|---|
| `dog-deck-v9.stl` | Flat, no supports, PETG. Print this first and try the empty holder in it |
| `dog-power-bracket-v2.stl` | As exported (upside down), no supports. Try the charger and switch in it |
| `dog-spot-v1.stl` | As exported (flat face down), no supports, in the ear colour |
| `dog-shell-v5.stl` | Open side down, tree supports, like Shell V3. Print it last, after the parts fit |

These replace Deck V7 and Shell V3. Body V9, legs, head, ears and tail stay as they are.
Deck V8, Shell V4 and Switch bracket V1 (same day) are dropped: the owner wanted fewer visible ports.

## Where things go

- **Nothing electric shows from outside.** The charging port and the switch lever face down, in the gap between the body frame and the cover under the chest.
- **Side USB hole** (only for loading code): closed by the snap-in puppy spot.
- **Battery holder:** along the right side of the plate, under four hooks. The cell is 35 to 54 mm above the underside of the body.
- **PCA9685:** beside it, 7.9 mm further left than before. 6-pin header to the tail, servo plugs beside the battery, green block to the left.
- **All five servo cables** come up on the left side, through three slots. **Boost:** on edge at the front left.
- **Inserts:** M2 x 4 in the PCA posts, the red-block pad and the cover-screw blocks as in Deck V7 (cover blocks: now 2 left, 1 right), plus 2 in the power bracket.

Order: solder, slide the charger into the bracket (port down, parts forward), switch beside it (nut from below), bracket under the plate
(2 M2 x 6), plate onto the body (4 deck screws), holder, PCA9685, red block, XIAO, boost, cell, cover, spot.
The holder covers two of the deck screws, so those come first. To change the cell later, take off the head, legs, tail and cover.

**To charge:** switch off, lay the dog on its side, plug in from underneath. The charger's lights are down there too.

Computer fit check: no overlap between the new prints, the parts, a 12.5 x 7 mm cable plug, Body V9 and the head, and the cover lowers
straight down without touching anything. Nearest gaps to the cover: switch 1.6 mm, cell and holder 1.7 mm, cable plug 2.0 mm.
The switch lever stops 1.2 mm above the floor when the dog lies flat. About 35 mm of clearance standing.
Estimated change in balance compared with a belly battery: the centre of mass is about 8 mm higher and 3 mm to the right. Watch the first walk.

## Wiring

| From | To |
|---|---|
| Holder + (front end) | Charger **BAT**, and toggle pin 1 |
| Toggle pin 2 (SW+) | Boost **VIN** |
| Holder - | Charger **GND** and boost **GND** |
| SW+ | 100k, then the sense wire, then 100k to GND. Sense wire to XIAO **D1** |
| Boost **VOUT** / **GND** | PCA9685 green block **V+** / **GND** (22 AWG) |
| PCA9685 header V+ | 1N5819, stripe toward the XIAO, to XIAO **5V** |

An adult solders. Work on the harness with **no cell in the holder**. Close the charger's 500 mA jumper. Meter test before it
goes in the dog: about 5 V at the boost with the switch on, 0 V with it off. The boost has no short-circuit protection on its output.

## Rules

- Keep every wire away from the cell's ends, and check none is pinched before lowering the cover.
- Charge with the switch off, on a hard surface, with someone awake nearby. About 8 to 9 hours from empty.
- Never use a cell with a torn wrap or a dent. Store loose cells in a plastic case.
- Switch off if a leg is jammed or anything is too hot to touch.

## Still to do

- The PCA9685 way round and the holder, charger and switch fits come from drawings. Check them on the real parts before printing the cover.
- The low-battery guard (`battery` command, thresholds) exists only in Companion. The **Dog program does not have it yet**.
