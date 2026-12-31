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
| All 4 legs jammed | 2.95 A | about 4.5 A full, 6 A or more on a low cell |

Limits: boost 4 A for long periods, 4.5 A for several seconds; switch 6 A; cell 8 A. Walking stays inside all of them.
**A full jam does not**: the boost should overheat and stop boosting, and the brain may restart. Switch off within seconds. **Measure the real servo current on
the wall supply** if you can; these numbers are not measurements of this dog.

## Parts (USD, before shipping and tax)

Every page was opened live on 31 December 2026 and every part was in stock. DigiKey says a tariff may be added in the cart for
the switch, diode, resistors and capacitor. Lowest stock: red wire 34, black wire 69. Illumn does not take batteries back.

| Need | Part | Search for | Must say | Price | Store |
|---|---|---|---|---|---|
| 1 | Battery holder | `1042P` | Keystone, with the P (not 1042) | 5.94 | [DigiKey](https://www.digikey.com/en/products/detail/keystone-electronics/1042P/4286267) |
| 1 | 5 V boost converter | `Pololu 4012` | U3V40F5, 5 V output. Ships from Pololu; DigiKey may add a separate shipping fee | 9.95 | [DigiKey](https://www.digikey.com/en/products/detail/pololu/4012/16164503) |
| 1 | USB-C charger | `Adafruit 4410` | USB Type-C charger board | 5.95 | [DigiKey](https://www.digikey.com/en/products/detail/adafruit-industries-llc/4410/10673110) |
| 1 | On/off slide switch | `1101M2S3CQE2` | C&K, 6 A, black slider. The whole number must match | 7.12 | [DigiKey](https://www.digikey.com/en/products/detail/c-k/1101M2S3CQE2/67042) |
| 1 | Diode | `1N5819` | Taiwan Semiconductor, through hole | 0.32 | [DigiKey](https://www.digikey.com/en/products/detail/taiwan-semiconductor-corporation/1N5819/7357079) |
| 2 | 100k resistor | `MFR-25FRF52-100K` | YAGEO, 1/4 W, through hole. 0.10 each | 0.20 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/MFR-25FRF52-100K/14630) |
| 1 | 47 uF capacitor | `ECA-1EM470` | Panasonic, 25 V, radial, 5 mm wide | 0.25 | [DigiKey](https://www.digikey.com/en/products/detail/panasonic-industry/ECA-1EM470/245010) |
| 1 | Red wire, 22 AWG stranded | `PRT-08865` | SparkFun, 25 ft | 5.59 | [DigiKey](https://www.digikey.com/en/products/detail/sparkfun-electronics/08865/6833925) |
| 1 | Black wire, 22 AWG stranded | `PRT-08867` | SparkFun, 25 ft. Not 08022, which is solid | 5.59 | [DigiKey](https://www.digikey.com/en/products/detail/sparkfun-electronics/08867/6833930) |
| 1 | Heat-shrink kit | `Adafruit 4559` | 280-piece kit | 9.95 | [DigiKey](https://www.digikey.com/en/products/detail/adafruit-industries-llc/4559/12396896) |
| 1 | Protected 18650 cell | `LG MJ1 protected button top` | Protected, button top, 3500 mAh, about 69 mm long | 7.49 | [Illumn](https://illumn.com/18650-lg-mj1-inr18650-mj1-high-discharge-protected-button-top.html) |
| | **Total** | | | **58.35** | |

Skip the wire or heat-shrink if you already have some. A USB-C cable with a slim plug (12.5 x 7 mm or less), a soldering iron with solder, a multimeter, M2 x 4 inserts and M2 x 6 screws are also needed.

Do not buy: E-Switch toggle (replaced by the slide switch), DROK boost, TP4056 charger, JST battery plugs, 1000 uF capacitor, more servos.

Keystone does not publish a current rating for the 1042P. A reviewer's load test of the same family's 2-cell holder suggested
5 A continuous, 7 to 8 A briefly. Walking needs about 2 to 3 A. The cell (68.8 mm) suits the holder's longer 68.9 mm drawing size.

## Print

| File | Print |
|---|---|
| `dog-deck-v9.stl` | Flat, no supports, PETG. Print this first and try the empty holder in it |
| `dog-power-bracket-v3.stl` | As exported (ports down), no supports. Try the charger and switch in it |
| `dog-spot-v1.stl` | As exported (flat face down), no supports, in the ear colour |
| `dog-shell-v5.stl` | Open side down, tree supports, like Shell V3. Print it last, after the parts fit |

These replace Deck V7 and Shell V3. Body V9, legs, head, ears and tail stay as they are.
Dropped the same day: Deck V8, Shell V4, Switch bracket V1 (visible ports) and Power bracket V2 (metal toggle, too bulky).

## Where things go

- **Nothing electric shows from outside.** The charging port and the small black slider of the switch face down, in the gap between the body frame and the cover under the chest.
- **Side USB hole** (only for loading code): closed by the snap-in puppy spot.
- **Battery holder:** along the right side of the plate, under four hooks. The cell is 35 to 54 mm above the underside of the body.
- **PCA9685:** beside it, 7.9 mm further left than before. 6-pin header to the tail, servo plugs beside the battery, green block to the left.
- **All five servo cables** come up on the left side, through three slots. **Boost:** on edge at the front left.
- **Inserts:** M2 x 4 in the PCA posts, the red-block pad and the cover-screw blocks as in Deck V7 (cover blocks: now 2 left, 1 right), plus 2 in the power bracket.

Order: solder, slide the charger into the bracket (port down, parts forward), slide switch (wires already on) in from the front over the small lip, bracket under the plate
(2 M2 x 6), plate onto the body (4 deck screws), holder, PCA9685, red block, XIAO, boost, cell, cover, spot.
The holder covers two of the deck screws, so those come first. To change the cell later, take off the head, legs, tail and cover.

**To charge:** switch off, lay the dog on its side, plug in from underneath. The charger's lights are down there too.

Computer fit check: no overlap between the new prints, the parts, a 12.5 x 7 mm cable plug, Body V9 and the head, and the cover lowers
straight down without touching anything. Nearest gaps to the cover: cell and holder 1.7 mm, cable plug 2.0 mm, switch 2.5 mm.
The slider stops 2.0 mm above the floor when the dog lies flat. About 35 mm of clearance standing.
Estimated change in balance compared with a belly battery: the centre of mass is about 8 mm higher and 3 mm to the right. Watch the first walk.

## Wiring

| From | To |
|---|---|
| Holder + (front end) | Charger **BAT**, and the switch's **middle** pin |
| Switch end pin 1 (SW+). Pin 3 stays empty: cover it | Boost **VIN** |
| Holder - | Charger **GND** and boost **GND** |
| Boost **VIN** and **GND** | 47 uF capacitor across them, right at the boost. The striped leg goes to **GND** |
| SW+ | 100k, then the sense wire, then 100k to GND. Sense wire to XIAO **D1** |
| Boost **VOUT** / **GND** | PCA9685 green block **V+** / **GND** (22 AWG) |
| PCA9685 header V+ | 1N5819, stripe toward the XIAO, to XIAO **5V** |

An adult solders. Work on the harness with **no cell in the holder**. Close the charger's 500 mA jumper. Meter test before it
goes in the dog: about 5 V at the boost with the switch on, 0 V with it off. Mark which way is ON with a paint dot.
The boost has no short-circuit protection on its output.

Why the capacitor: Pololu warns that switching a battery on can make a short voltage spike at VIN, and this boost lets a high VIN
through to the motors and brain. Pololu suggests about 33 uF at the input. It lies just in front of the boost (checked: 1 mm or more clear all round).
Wired backwards it can burst, so check the stripe.

Why a full-current switch: the boost's own enable pin does not cut the battery off. When disabled, the battery voltage still passes
through to the motors. The slide switch opens the main wire, so when OFF only the charger board's and the cell's own safety circuit's
tiny leakage remains. The two sense resistors sit after the switch, so they draw nothing when OFF.

## Rules

- Keep every wire away from the cell's ends, and check none is pinched before lowering the cover.
- Charge with the switch off, on a hard surface, with someone awake nearby. About 8 to 9 hours from empty.
- Never use a cell with a torn wrap or a dent. Store loose cells in a plastic case.
- Switch off if a leg is jammed or anything is too hot to touch.

## What the computer cannot prove

- **Real servo current.** The amps above are typical SG90 figures. Measure one leg moving and one held still.
- **The holder's current limit.** Keystone publishes none. After 5 minutes of walking it should not be too hot to touch.
- **Real part sizes.** Everything was fitted from maker drawings. Test every part in its empty print before soldering.
- **Heat** inside the closed cover, with PETG close to the boost. Check after the first 5 minutes with the cover off.
- **Balance and walking** with the battery high up.

## Still to do

- The PCA9685 way round and the holder, charger and switch fits come from drawings. Check them on the real parts before printing the cover.
- The Dog program's low-battery guard is written (PR 5) but **not uploaded or tested with a battery**. It reads D1 through the
  two 100k resistors: below 3.5 V it refuses new moves, below 3.3 V it stops all motor outputs.
