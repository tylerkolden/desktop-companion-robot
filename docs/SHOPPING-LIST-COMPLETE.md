# Complete shopping list: the whole robot dog (2026-12-08)

> **31 December 2026: don't order power parts from this page.** The battery, charger and power board changed. Use [the README](../README.md#shopping-list).

One list for everything the cordless dog needs: brains, motors, sensors, power, fasteners, wire and tools.
Amazon only. **Link check (2026-12-08, 3:15 PM):** every link below is a direct product link (amazon.com/dp/...),
and each one was found live in Amazon's own search results with the product title shown here. There are no
search-page links left. Amazon blocks Claude from opening the product pages themselves, so stock, price and
the exact pack variant were not visible: glance at each page before you click Buy.

Status legend: **HAVE** = already in the project list / on the bench. **BUY** = new for the power belly.
**IF NEEDED** = only if you don't have one.

## 1. Brains, motors and sensors

| Status | Part | Qty used | Amazon | Check on arrival |
|---|---|---:|---|---|
| HAVE | Seeed XIAO ESP32C3, pre-soldered headers | 1 | [B0DRNSV5CS](https://www.amazon.com/dp/B0DRNSV5CS) | C3 model, antenna included |
| HAVE | WWZMDiB SG90 positional servos (12-pack) | 5 (4 legs + tail) + spares | [B0C7KPXPQV](https://www.amazon.com/dp/B0C7KPXPQV) | 180-degree, not continuous; horn bags |
| HAVE | Teyleten PCA9685 16-ch servo driver (2-pack) | 1 | [B0CNVBWX2M](https://www.amazon.com/dp/B0CNVBWX2M) | header + green screw block installed |
| HAVE | SSD1306 128x64 I2C OLED (the face) | 1 | [B0F5WPZJ92](https://www.amazon.com/dp/B0F5WPZJ92) | 4-pin header |
| HAVE | Motion sensor (GY-521 MPU6050 / 10DOF board) | 1 | [B0D2TJVMNY](https://www.amazon.com/dp/B0D2TJVMNY) | header installed |
| HAVE | Mini breadboards (red 25-hole = I2C bus) | 1 in the dog | [B0146MGBWI](https://www.amazon.com/dp/B0146MGBWI) | |
| HAVE | Dupont jumper assortment (M-F, F-F, M-M) | ~20 | [B01EV70C78](https://www.amazon.com/dp/B01EV70C78) | |

## 2. Power belly (1S boost design) - BUY

Moves **one leg at a time** (the battery listing says about 1.5A maximum). Full guide: [POWER-BELLY.md](POWER-BELLY.md).

| Status | Part | Qty used | Amazon | Spec used in the design |
|---|---|---:|---|---|
| HAVE | JLJLUP 3.7V 3000mAh LiPo, built-in protection, JST 1.25mm plug | 1 | [B0FH9XHXRT](https://www.amazon.com/dp/B0FH9XHXRT) | ~65 x 36 x 10mm, 49g (your grid photos); listing says max ~1.5A |
| BUY | HiLetgo TP4056 USB-C charger board (3-pack) | 1 | [B07PKND8KG](https://www.amazon.com/dp/B07PKND8KG) | 28 x 17mm, USB-C at one end, charges at up to 1A. Use a USB-A to USB-C cable. |
| BUY | DROK 200085 5V 3A boost converter | 1 | [B015F88D32](https://www.amazon.com/dp/B015F88D32) | in 3-5V, out 5V 3A. **Size not on the listing:** tray assumes 32 x 18mm or smaller. Measure on arrival. |
| BUY | Taiss MTS-101 mini toggle switch, SPST ON/OFF (10-pack) | 1 | [B09KPFJWTW](https://www.amazon.com/dp/B09KPFJWTW) | 6mm bushing, 6A |
| BUY | JST 1.25mm 2-pin plug pairs, red/black (10 pairs) | 1 pair | [B0F27YHVMT](https://www.amazon.com/dp/B0F27YHVMT) | matches the battery plug; check + with the meter first |
| BUY | 1N5819 Schottky diodes (10-pack) | 1 | [B07BZW6Y75](https://www.amazon.com/dp/B07BZW6Y75) | 1A 40V, through-hole |
| BUY | 100k ohm 1/4W metal film resistors (100-pack) | 2 | [B07DHGY3VG](https://www.amazon.com/dp/B07DHGY3VG) | battery-sense divider (halves the voltage) |
| BUY | BNTECHGO 22AWG silicone wire, red + black, 10ft each | ~40cm each | [B01MFEV8SG](https://www.amazon.com/dp/B01MFEV8SG) | power harness |
| BUY | Heat-shrink tubing kit, 2:1, 70 pcs | ~10 pieces | [B07D28N1FY](https://www.amazon.com/dp/B07D28N1FY) | every solder joint |
| IF NEEDED | Nichicon 1000uF 16V capacitors (10-pack) | 1 | [B00J0EBFBK](https://www.amazon.com/dp/B00J0EBFBK) | only if the can on your PCA9685 says less than 470uF |
| RECOMMENDED | Zeee LiPo safe bag (2-pack) | 1 | [B08X2MSWBW](https://www.amazon.com/dp/B08X2MSWBW) | charge the pack in it |

## 3. Printed parts, fasteners and filament

| Status | Part | Qty | Amazon | Notes |
|---|---|---:|---|---|
| HAVE | Your "2A" M2 brass heat-set insert kit (3.2mm OD; 2-6mm long) | see below | (already owned, no ASIN recorded) | power belly adds 2 x M2x4 inserts |
| HAVE | VGBUY 840-pc M2 screw/nut/washer kit (4/6/8/10/12/16/20mm) | see below | [B0D472CPMY](https://www.amazon.com/dp/B0D472CPMY) | the M2x5 screws for the power belly (4 tub + 2 tray) come from your 2A insert kit, which has 5mm |
| IF NEEDED | M2 insert + screw kit, if you run low | 1 | [B0FC1J7W9V](https://www.amazon.com/dp/B0FC1J7W9V) | 830 M2 screws + 200 M2 inserts |
| HAVE | Black PETG (1.75mm) for the body; your printer (Bambu A1, [B0D17TMWFB](https://www.amazon.com/dp/B0D17TMWFB)) | ~1 roll total | - | whole dog is well under 1kg of plastic |

New prints for the power belly: `dog-battery-tub-v3.stl` and `dog-power-tray-v1.stl` (guide section 3).

## 4. Tools

| Status | Tool | Amazon | Why |
|---|---|---|---|
| HAVE | AstroAI digital multimeter | [B01ISAMUA6](https://www.amazon.com/dp/B01ISAMUA6) | polarity and voltage checks (required before first power-on) |
| HAVE | WGGE wire stripper/cutter | [B073YG65N2](https://www.amazon.com/dp/B073YG65N2) | |
| HAVE | Precision screwdriver set | [B07PV5D3VV](https://www.amazon.com/dp/B07PV5D3VV) | |
| HAVE | USB-A to USB-C data cable | [B01GGKYKQM](https://www.amazon.com/dp/B01GGKYKQM) | programming the XIAO |
| HAVE | 5V 4A wall supply + barrel adapter | [B0D65GK31F](https://www.amazon.com/dp/B0D65GK31F) | bench power (keep it for lessons) |
| IF NEEDED | 60W adjustable soldering iron kit (stand, tips, solder) | [B09DY7CCW5](https://www.amazon.com/dp/B09DY7CCW5) | adult-only power harness (7 joints); also melts the heat-set inserts |
| IF NEEDED | USB phone charger, 5V 2A USB-A | any you have | charges the belly through the TP4056 (USB-A to USB-C cable) |

## 5. Quantity check for the power belly

Charger board 1, boost 1, switch 1, JST 1.25 pigtail pair 1, diode 1, 100k resistor 2, 22AWG red ~40cm, black ~40cm,
heat-shrink ~10, M2x4 inserts 2, M2x5 screws 6 (4 tub + 2 tray).

Full wiring and assembly: [POWER-BELLY.md](POWER-BELLY.md). Bench-stage items and older notes: [SHOPPING-LIST.md](SHOPPING-LIST.md).
