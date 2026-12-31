# Desktop Companion Robot: the robot dog

A small, cute robot dog with an OLED face, four legs, a wagging tail and a motion sensor. Tyler and Andrew are building it to learn robotics.

## Start here: the complete package

After you download or pull this repository, open **[`robot-dog-package/index.html`](robot-dog-package/index.html)** in Chrome or Edge. It works without internet and has everything in one place:

- **Play:** the real Dog program running without the dog (the emulator), driving a 3D dog made from the real parts (the simulator), with the real phone page.
- **Build guide** and **reference**, also as PDFs in [`robot-dog-package/guide`](robot-dog-package/guide).
- **Print:** every current STL file, in printing order.
- **Wiring:** four drawings and every connection as a table.
- **Parts:** the full shopping list, also [below](#shopping-list).
- **Code:** links to each part of the program.

On GitHub, read the [hands-on guide](docs/ROBOT-DOG-GUIDE.md) and the [reference](docs/ROBOT-DOG-REFERENCE.md).

## Where the dog is now (31 December 2026)

| Part | State |
|---|---|
| Brain, screen, motion sensor, motor board | Working on the real dog, on wall power |
| Legs | Three move. The front-left motor needs replacing |
| Tail | Not yet seen moving |
| Dog program | The 11 December version is on the dog. The update in this repository is built, not uploaded |
| Battery inside the body | Designed. Nothing bought, printed or wired. See [POWER-INSIDE-18650.md](docs/POWER-INSIDE-18650.md) |
| Walking forward | Not written yet. Today's walk is a shuffle on the spot |

![How the dog's boards connect](docs/wiring/images/dog-2-messages-motors.svg)

All four drawings: [battery power](docs/wiring/images/dog-1-battery-power.svg), [messages and motors](docs/wiring/images/dog-2-messages-motors.svg), [wall power](docs/wiring/images/dog-3-wall-power.svg), [where everything sits](docs/wiring/images/dog-4-where-things-go.svg).

## Shopping list

Everything one person needs to build this dog from nothing. **Already building with us?** You own the robot parts and tools. You only need the battery parts.

**How sure is each link?** ✅ means the page was opened and the part matched on 31 December 2026. ⚠️ means nobody has confirmed that the link still works. For those, search for the exact words in the "Must say" column and trust the words, not the link.

### 1. Robot parts (Amazon)

| Need | Part | Must say | Sold as | Link |
|---|---|---|---|---|
| 1 | Brain: Seeed Studio XIAO ESP32C3 | ESP32**C3**, **Pre-Soldered** | 1 | ✅ [B0DRNSV5CS](https://www.amazon.com/dp/B0DRNSV5CS), $10.99 |
| 1 | Motion sensor: AOICRIE GY-521 MPU6050 | GY-521, MPU6050, **Pre-Soldered** | 3, so 2 spares | ✅ [B0D2TJVMNY](https://www.amazon.com/dp/B0D2TJVMNY), $13.99 |
| 5 | Motor: WWZMDiB SG90 micro servo | SG90, **180 degree** (not continuous), 4.8 to 6 V, horns and screws included | 12, so 7 spares | ⚠️ [B0C7KPXPQV](https://www.amazon.com/dp/B0C7KPXPQV) |
| 1 | Motor board: Teyleten PCA9685 | PCA9685, 16-channel, I2C, green screw block and pins fitted | 2, so 1 spare | ⚠️ [B0CNVBWX2M](https://www.amazon.com/dp/B0CNVBWX2M) |
| 1 | Screen: 0.96 inch OLED | SSD1306, 128 x 64, **I2C, 4 pins**, pins fitted | check the page | ⚠️ [B0F5WPZJ92](https://www.amazon.com/dp/B0F5WPZJ92) |
| 1 | Red wiring block: mini breadboard | 25 holes (5 rows of 5), about 22 x 16.5 mm, two pegs underneath | a pack, so spares | ⚠️ [B0146MGBWI](https://www.amazon.com/dp/B0146MGBWI) |
| about 20 | Dupont jumper wires | female-female, male-female and male-male | a pack, so spares | ⚠️ [B01EV70C78](https://www.amazon.com/dp/B01EV70C78) |

The printed parts are shaped around these exact boards. A different brand can have its screw holes in other places, so compare sizes before you swap one.

### 2. Battery parts (DigiKey and Illumn): $62.32

Before shipping and tax. All in stock on 31 December 2026. **First [measure your motors](docs/ROBOT-DOG-GUIDE.md#step-6-measure-before-you-buy).** It's free, and some SG90 motors use more power than this design can give.

| Need | Part | Exact number | Link | Total |
|---|---|---|---|---|
| 1 | Battery holder | Keystone **1042P** (with the P) | ✅ [DigiKey](https://www.digikey.com/en/products/detail/keystone-electronics/1042P/4286267) | $5.94 |
| 1 | 5 V power board | Pololu **4012** (U3V40F5) | ✅ [DigiKey](https://www.digikey.com/en/products/detail/pololu/4012/16164503) | $9.95 |
| 1 | USB-C charger | Adafruit **4410** | ✅ [DigiKey](https://www.digikey.com/en/products/detail/adafruit-industries-llc/4410/10673110) | $5.95 |
| 1 | Slide switch, 6 A | C&K **1101M2S3CQE2** | ✅ [DigiKey](https://www.digikey.com/en/products/detail/c-k/1101M2S3CQE2/67042) | $7.12 |
| 1, buy 2 | Fuse, 5 A (one spare) | Littelfuse **0251005.MXL** | ✅ [DigiKey](https://www.digikey.com/en/products/detail/littelfuse-inc/0251005-MXL/700749) | $2.48 |
| 1 | 0.1 uF capacitor | KEMET **C320C104K5R5TA** | ✅ [DigiKey](https://www.digikey.com/en/products/detail/kemet/C320C104K5R5TA/818040) | $1.49 |
| 1 | 47 uF capacitor | Panasonic **ECA-1EM470** | ✅ [DigiKey](https://www.digikey.com/en/products/detail/panasonic-industry/ECA-1EM470/245010) | $0.25 |
| 1 | Diode | **1N5819** | ✅ [DigiKey](https://www.digikey.com/en/products/detail/taiwan-semiconductor-corporation/1N5819/7357079) | $0.32 |
| 2 | 100k resistor | YAGEO **MFR-25FRF52-100K** | ✅ [DigiKey](https://www.digikey.com/en/products/detail/yageo/MFR-25FRF52-100K/14630) | $0.20 |
| 1 | Red wire, 22 AWG **stranded**, 25 ft | SparkFun **08865** | ✅ [DigiKey](https://www.digikey.com/en/products/detail/sparkfun-electronics/08865/6833925) | $5.59 |
| 1 | Black wire, 22 AWG **stranded**, 25 ft | SparkFun **08867** | ✅ [DigiKey](https://www.digikey.com/en/products/detail/sparkfun-electronics/08867/6833930) | $5.59 |
| 1 | Heat-shrink kit | Adafruit **4559** | ✅ [DigiKey](https://www.digikey.com/en/products/detail/adafruit-industries-llc/4559/12396896) | $9.95 |
| 1 | Battery, 18650 | LG MJ1, **protected, button top**, 68.8 mm long | ✅ [Illumn](https://illumn.com/18650-lg-mj1-inr18650-mj1-high-discharge-protected-button-top.html) | $7.49 |

The wire and heat-shrink leave plenty over. Buy the battery only as **protected**: a bare cell has no safety circuit.

### 3. Screws, inserts and plastic

| Need | Part | Must say |
|---|---|---|
| 17 of M2 x 4, 2 of M2 x 3 | Brass heat-set inserts | M2, **3.2 mm** across the outside |
| 21 of M2 x 6, 4 of M2 x 8, 4 of M2 x 5, 4 of M2 x 10, 2 nuts | M2 machine screws | M2. Many kits skip the 5 mm length, so check |
| 1 roll | PETG, 1.75 mm, black or your choice | For the body and the top plate |
| 1 roll each | Caramel or gold, cream, dark brown, 1.75 mm | Cover, head and tail; legs; ears and spot. The colours are your choice |

One mixed kit covers this. The one used here has M2 screws in 5, 6, 7, 8 and 10 mm and M2 inserts in 2, 3, 4, 5 and 6 mm, **50 of each**. Match those sizes. The 2 nuts may come separately. We have no link on record for that kit. ⚠️ [B0FC1J7W9V](https://www.amazon.com/dp/B0FC1J7W9V) is one candidate nobody has checked. The whole dog is well under 1 kg of plastic. The motor bags hold the screws for the legs and tail.

### 4. Tools

| Tool | What to look for | Link |
|---|---|---|
| 3D printer | Any with a bed of about 200 mm. This dog was printed on a Bambu Lab A1 | ⚠️ [B0D17TMWFB](https://www.amazon.com/dp/B0D17TMWFB) |
| Wall supply for the bench | **5 V, 4 A**, with a plug-to-screw-terminal adapter. A display that shows amps makes the motor test possible | ⚠️ [B0D65GK31F](https://www.amazon.com/dp/B0D65GK31F) (no display) |
| Multimeter | DC volts and a continuity beep | ⚠️ [B01ISAMUA6](https://www.amazon.com/dp/B01ISAMUA6) |
| Soldering iron with a stand | Adjustable, about 60 W. Also presses in the inserts | ⚠️ [B09DY7CCW5](https://www.amazon.com/dp/B09DY7CCW5) |
| Solder | Rosin core, for electronics, 0.6 to 0.8 mm | |
| Wire stripper | Has a 22 AWG notch | ⚠️ [B073YG65N2](https://www.amazon.com/dp/B073YG65N2) |
| Small screwdrivers | To fit M2 and the motor screws, and a small flat one | ⚠️ [B07PV5D3VV](https://www.amazon.com/dp/B07PV5D3VV) |
| USB-C cable for code | A **data** cable that fits your computer | ⚠️ [B01GGKYKQM](https://www.amazon.com/dp/B01GGKYKQM) (USB-A end) |
| USB-C cable for charging | **Plug body no bigger than 12.5 x 7 mm**, or it won't fit the bracket. The code cable may do both jobs | |
| USB phone charger | 5 V, 1 A or more | |
| Safety glasses | For soldering and cutting wire | |

You also need a Windows computer for the upload tools, and a phone.

## Learn the basics first

**New to robotics? Start with [the beginner guide](docs/START-HERE.md), then follow [the hands-on lessons](lessons/README.md).** No previous coding experience is assumed. Work with an adult, predict what will happen, test one thing, and record the result.

Read [Andrew and the Tiny Robot with Big Ideas](docs/book/README.md) alongside the experiments. The book's first edition describes an Arduino IDE path; the current repository also provides a complete Windows terminal path. Codex and Arduino IDE are optional interfaces, not prerequisites for the terminal lessons.

## Run from this repository

From PowerShell in this folder, on Windows x64:

```powershell
.\robot.ps1 setup
.\robot.ps1 build -Sketch Basics
.\robot.ps1 ports
```

Setup downloads pinned tools into this checkout's ignored `.tools/` folder. No author-specific paths or global Arduino CLI installation are required. These three commands do not upload or move hardware. If your board may already be programmed, [inspect it first](docs/COMMANDS.md#check-an-existing-program).

- [Setup and prerequisites](docs/SETUP.md)
- [Command reference](docs/COMMANDS.md)
- [Troubleshooting](docs/TROUBLESHOOTING.md)
- [Codex teaching workflow](docs/CODEX-WORKFLOW.md)
- [Experiment template](templates/EXPERIMENT.md) and [contribution process](CONTRIBUTING.md)
- [Reproduce the book and CAD](docs/REPRODUCE.md)

The repository is currently private; new users need GitHub access or an authorized copy. Tool binaries are downloaded, not committed. 

## History

The first stage was a solder-free, corded bench robot: [shopping list](docs/SHOPPING-LIST.md), [staged build](docs/BUILD.md), [wiring for the lessons](docs/WIRING.md) and the [build checkpoints](docs/BUILD-CHECKPOINT-05.md). They still explain the lessons, but the dog has moved on. Where they differ, the hands-on guide wins.

## Repository layout

- `robot-dog-package/`: the finished package. Built by `scripts/build_package.py`; don't edit it by hand.
- `web/dog-package/`: source of the package's page, emulator and simulator.
- `lessons/`: the lessons, and the Dog program in `lessons/sketches/Dog`.
- `cad/`: editable OpenSCAD parts and every STL version. [Which ones are current](cad/README.md).
- `docs/`: guide, reference, power design, plan and test log.
- `web/ground-station/`: laptop dashboard and recorder for the dog.
- `firmware/`: the first bench programs.
- `scripts/`: checks and build tools.
- `robot.ps1` and `toolchain.psd1`: one command entry point and pinned dependencies.
- `templates/`: experiment records; keep personal drafts in ignored `notes/`.

## Development approach

Work on short feature branches and preserve a tested baseline. Separate display, sensing, servo calibration, behavior, and configuration. Every physical revision needs a documented fit test; every firmware release needs recorded board/library versions and a reproducible build command. Tag a V1 release only after the acceptance checklist passes.

## Attribution and reuse

Inspired by [tech-nickk/TN24](https://github.com/tech-nickk/TN24) and the [TN-24 V2 article](https://www.electromaker.io/project/view/tn-24-v20-cute-desktop-companion-robot). This is an independent personal project, not an official TN-24 release. No upstream source or product imagery is copied into this repository. No project-wide reuse license has been selected; decide that before a public release. The article's license label and the repository's missing license file are recorded in the upstream study.
