# Complete shopping list: the whole robot dog (2026-12-08)

One list for everything the cordless dog needs: brains, motors, sensors, power, fasteners, wire and tools.
Amazon only. **How the links were checked:** Claude cannot open Amazon product pages (Amazon blocks it), so
each link below was matched by its Amazon search-result title on 2026-12-08, and sizes/ratings were taken from
the seller spec copies noted in the last column. Before you click Buy, glance at the page for the size,
connector and pack count. Prices are not listed (they change).

Status legend: **HAVE** = already in the project list / on the bench. **BUY** = new for the 2S power belly.
**IF NEEDED** = only if you don't have one.

## 1. Brains, motors and sensors

| Status | Part | Qty used | Amazon | Check on arrival |
|---|---|---:|---|---|
| HAVE | Seeed XIAO ESP32C3, pre-soldered headers | 1 | [B0DRNSV5CS](https://www.amazon.com/dp/B0DRNSV5CS) | C3 model, antenna included |
| HAVE | SG90 positional servos | 5 (4 legs + tail) + 1 spare | [B0C7KPXPQV](https://www.amazon.com/dp/B0C7KPXPQV) | 180-degree, not continuous; horn bags |
| HAVE | Teyleten PCA9685 16-ch servo driver (2-pack) | 1 | [B0CNVBWX2M](https://www.amazon.com/dp/B0CNVBWX2M) | header + green screw block installed |
| HAVE | SSD1306 128x64 I2C OLED (the face) | 1 | [B0F5WPZJ92](https://www.amazon.com/dp/B0F5WPZJ92) | 4-pin header |
| HAVE | Motion sensor (GY-521 MPU6050 / 10DOF board) | 1 | [B0D2TJVMNY](https://www.amazon.com/dp/B0D2TJVMNY) | header installed |
| HAVE | Mini breadboards (red 25-hole = I2C bus) | 1 in the dog | [B0146MGBWI](https://www.amazon.com/dp/B0146MGBWI) | |
| HAVE | Dupont jumper assortment (M-F, F-F, M-M) | ~20 | [B01EV70C78](https://www.amazon.com/dp/B01EV70C78) | |

## 2. Power belly (2S) - BUY

| Status | Part | Qty used | Amazon | Spec used in the design |
|---|---|---:|---|---|
| BUY | **OVONIC 2S 7.4V 1000mAh 50C LiPo, JST plug (2-pack)** | 1 in the dog + 1 spare | [B07CVBJ3SL](https://www.amazon.com/dp/B07CVBJ3SL) | 71 x 35 x 12mm, 57g, JST (red) power plug + JST-XH balance plug ([seller spec copy](https://ampow.com/ovonic-50c-1000mah-2s1p-jst-2pcs-lipo-battery.html)). Seller allows a few mm of size difference: measure it. |
| BUY | **Blomiky 2S 7.4V USB balance charger, 1A, XH-3P (2-in-1)** | 1 | [B0BDRKYZPS](https://www.amazon.com/dp/B0BDRKYZPS) | plugs into the white balance plug; powered by any USB phone charger |
| BUY | **SoloGood 5V 5A UBEC (2-pack)** | 1 + 1 spare | [B0C3GVGYDS](https://www.amazon.com/dp/B0C3GVGYDS) | in 2-7S (5.5-35V), out 5.25V 5A (6A for 20s), 43 x 21 x 8mm, 18g ([seller spec copy](https://www.desertcart.co.uk/products/538294537-sologood-2pcs-rc-bec-ubec-5v-5a-step-down-ubec.md)). Output connector not stated: section 4 of the guide covers a servo plug. |
| BUY | Taiss MTS-101 mini toggle switch, SPST ON/OFF (10-pack) | 1 | [B09KPFJWTW](https://www.amazon.com/dp/B09KPFJWTW) | 6mm bushing, 6A |
| BUY | YXQ JST 2-pin (RCY) male+female pigtails, 22AWG, 150mm (10 pairs) | 1 pair | [B01HHY9ZRA](https://www.amazon.com/dp/B01HHY9ZRA) | matches the battery's red JST plug; check + with the meter first |
| BUY | 1N5819 Schottky diodes (10-pack) | 1 | [B07BZW6Y75](https://www.amazon.com/dp/B07BZW6Y75) | 1A 40V, DO-41 (through-hole) |
| BUY | 100k ohm 1/4W metal film resistors (100-pack) | 4 | [B07DHGY3VG](https://www.amazon.com/dp/B07DHGY3VG) | battery-sense divider (3 on top, 1 to GND) |
| BUY | BNTECHGO 22AWG silicone wire, red + black, 10ft each | ~60cm each | [B01MFEV8SG](https://www.amazon.com/dp/B01MFEV8SG) | power harness |
| BUY | Heat-shrink tubing kit, 2:1, 70 pcs | ~10 pieces | [B07D28N1FY](https://www.amazon.com/dp/B07D28N1FY) | every solder joint |
| BUY | Readytosky LiPo checker / low-voltage buzzer, 1-8S (4-pack) | 1 | [B01FHIMU0M](https://www.amazon.com/dp/B01FHIMU0M) | plugs on the balance plug; shows each cell, beeps when low |
| BUY | Zeee LiPo safe bag (2-pack) | 1 | [B08X2MSWBW](https://www.amazon.com/dp/B08X2MSWBW) | charge and store the packs in it |

**Not needed any more** (from the first power design): JLJLUP 1S pack for the dog, TP4056 USB-C charger,
DROK boost converter, JST 1.25mm pigtails. Don't order them; if already ordered, they can be returned or kept for other projects.

## 3. Printed parts, fasteners and filament

| Status | Part | Qty | Amazon | Notes |
|---|---|---:|---|---|
| HAVE | Your "2A" M2 brass heat-set insert kit (3.2mm OD; 2-6mm long) | see below | (already owned, no ASIN recorded) | power belly adds 2 x M2x4 inserts |
| HAVE | VGBUY M2 screw/nut/washer assortment | see below | [B0FJ1XLMJT](https://www.amazon.com/dp/B0FJ1XLMJT) | power belly: 4 x M2x5 (tub) + 2 x M2x5 (tray) |
| IF NEEDED | M2 insert + screw kit, if you run low | 1 | [B0FC1J7W9V](https://www.amazon.com/dp/B0FC1J7W9V) | 830 M2 screws + 200 M2 inserts |
| HAVE | Black PETG (1.75mm) for the body; your printer (Bambu A1, [B0D17TMWFB](https://www.amazon.com/dp/B0D17TMWFB)) | ~1 roll total | - | whole dog is well under 1kg of plastic |

New prints for the power belly: `dog-battery-tub-v4.stl` and `dog-power-tray-v2.stl` (guide section 3).

## 4. Tools

| Status | Tool | Amazon | Why |
|---|---|---|---|
| HAVE | AstroAI digital multimeter | [B01ISAMUA6](https://www.amazon.com/dp/B01ISAMUA6) | polarity and voltage checks (required before first power-on) |
| HAVE | WGGE wire stripper/cutter | [B073YG65N2](https://www.amazon.com/dp/B073YG65N2) | |
| HAVE | Precision screwdriver set | [B07PV5D3VV](https://www.amazon.com/dp/B07PV5D3VV) | |
| HAVE | USB-A to USB-C data cable | [B01GGKYKQM](https://www.amazon.com/dp/B01GGKYKQM) | programming the XIAO |
| HAVE | 5V 4A wall supply + barrel adapter | [B0D65GK31F](https://www.amazon.com/dp/B0D65GK31F) | bench power (keep it for lessons) |
| IF NEEDED | 60W adjustable soldering iron kit (stand, tips, solder) | [B09DY7CCW5](https://www.amazon.com/dp/B09DY7CCW5) | adult-only power harness (about 8 joints); also melts the heat-set inserts |
| IF NEEDED | USB phone charger, 5V 2A USB-A | any you have | powers the balance charger |

## 5. Quantity check for the whole dog (power belly part)

Battery 1, UBEC 1, switch 1, JST pigtail pair 1, diode 1, 100k resistor 4, 22AWG red ~60cm, black ~60cm,
heat-shrink ~10, M2x4 inserts 2, M2x5 screws 6, balance charger 1, LiPo alarm 1, safe bag 1.

Full wiring and assembly: [POWER-BELLY.md](POWER-BELLY.md). Bench-stage items and older notes: [SHOPPING-LIST.md](SHOPPING-LIST.md).
