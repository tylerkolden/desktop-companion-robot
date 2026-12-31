# Robot dog reference

Look things up here. To build, use [the hands-on guide](ROBOT-DOG-GUIDE.md). The power design and its reasons are in [POWER-INSIDE-18650.md](POWER-INSIDE-18650.md).

## What is proven and what is not

| Seen on the real dog (wall power, by 11 December 2026) | Only calculated or tried in software |
|---|---|
| Brain, screen, motion sensor and motor board all answer | The whole battery design: nothing bought, printed or wired |
| It takes commands from the phone and the computer | The updated Dog program: built, never uploaded |
| Front right, back left and back right legs move | Tricks and tail |
| Leg V6 hip fits its motor horn | Every current, run time and temperature |
| Back legs swing the right way together | Balance and walking with the battery up high |

## Parts to buy

The full list for the whole dog, with links, is the [shopping list](../README.md#shopping-list). The battery parts alone were $62.32 before shipping and tax on 31 December 2026.

## Screws and inserts

| Where | Brass inserts | Screws |
|---|---|---|
| Top plate to body | 4 of M2 x 4, in the body | 4 of M2 x 8 |
| Motor board | 4 of M2 x 4 | 4 of M2 x 6 |
| Power bracket | 2 of M2 x 4 | 2 of M2 x 6 |
| Cover | 3 of M2 x 4 | 3 of M2 x 6 |
| Red block | none | 2 of M2 x 5 |
| Head mount | 2 of M2 x 3 | 2 of M2 x 5 |
| Ears | 2 of M2 x 4 | 2 of M2 x 10 |
| Face plate | 2 of M2 x 4 | 2 of M2 x 6 |
| Tail motor | none | 2 of M2 x 6 |
| Each leg motor | none | 2 of M2 x 6 |
| Motion sensor | none | 2 of M2 x 10, with 2 nuts underneath |
| Leg or tail to its horn | none | The 2 large screws from the motor's bag, and its small centre screw |

For the whole dog: 17 inserts of M2 x 4, 2 inserts of M2 x 3, and 21 of M2 x 6, 4 of M2 x 8, 4 of M2 x 5, 4 of M2 x 10 and 2 nuts.

## Wiring

These are maps of connections, not of where pins sit. Left and right are the dog's.

![Drawing 1: battery power](wiring/images/dog-1-battery-power.svg)

![Drawing 2: messages and motors](wiring/images/dog-2-messages-motors.svg)

![Drawing 3: wall power](wiring/images/dog-3-wall-power.svg)

![Drawing 4: where everything sits](wiring/images/dog-4-where-things-go.svg)

| From | To |
|---|---|
| Holder + | 5 A fuse, close to the holder |
| Other end of the fuse | Charger BAT, and switch middle pin |
| Switch pin 1 | Power board VIN |
| Holder - | Charger GND, power board GND |
| Power board VIN and GND | 47 uF capacitor, striped leg to GND |
| Power board VIN | 100k, sense point, 100k, GND |
| Sense point | Brain D1, with 0.1 uF from D1 to GND |
| Power board VOUT, GND | Motor board green block V+, GND |
| Motor board header V+ | 1N5819, stripe toward the brain, to brain 5V |
| Brain 3V3, GND, D4, D5 | Red block: 3.3 V, GND, SDA, SCL for the three boards |

### Brain pins

| Pin | Chip name | Use |
|---|---|---|
| D1 | GPIO3 | Battery sense, half the battery voltage |
| D4 | GPIO6 | SDA |
| D5 | GPIO7 | SCL |
| 5V | | From the diode on battery. Empty on wall power |
| 3V3 | | Feeds the boards' logic. Never the motors |

### Addresses and connectors

| Board | Address | | Connector | Motor |
|---|---|---|---|---|
| Motor board PCA9685 | 0x40 | | 0 | Front left |
| Screen SSD1306 | 0x3C | | 1 | Front right |
| Motion sensor MPU6050 | 0x68 | | 2 | Back left |
| | | | 3 | Back right |
| | | | 4 | Tail |

## Current and battery

Estimates, using typical SG90 motors and 0.14 ohm in the battery path. The simulator uses the same numbers.

| Doing | Battery nearly full | Half full |
|---|---|---|
| Standing | 0.8 A | 0.9 A |
| Walking | 2.0 A | 2.3 A |
| Four legs jammed | 4.8 A | 5.9 A |

The power board is good for 4 A for long periods, and the fuse is 5 A. The battery is rated 8 A.

| Battery reading | What the program does |
|---|---|
| Under 3.3 V for 2 seconds | LOW. No new move starts |
| Under 3.0 V for half a second | EMPTY. All motors stop |

**Expect to tune the 3.3 V limit.** In the simulator, walking first triggers LOW at about 48% charge. That rests on the estimates above, so measure on the real dog before changing it.

## Program

| Pose | Front left, front right, back left, back right (degrees, + is forward) |
|---|---|
| stand | 0, 0, 0, 0 |
| sit | 0, 0, 70, 70 |
| bow | -60, -60, 0, 0 |
| lie | 90, 90, 90, 90 |

A leg stops at what its calibration can reach. On 11 December, back left reached 53 forward, so sit is shallower than the plan.

| Trick | What it does | Time |
|---|---|---|
| shake | Sits, lifts the front-left paw and waves | 5 s |
| scratch | Sits, kicks the back-left leg fast | 4 s |
| pee | Leans, lifts the back-left leg behind | 4 s |
| walk | Opposite legs swing together, 22 degrees each way | 12 s |

| Mood | Body, when motors are on |
|---|---|
| awake, surprised | stands |
| happy | stands and wags |
| sleepy | lies flat |
| curious | bows and wags |
| cool | sits |
| cheeky | shakes hands |

### Commands

Type these in the monitor. The phone buttons send the same words.

| Command | What it does |
|---|---|
| `help` | Lists the commands |
| `motors on` / `motors off` / `stop` | Allows moves for 5 minutes / all motor signals off |
| `stand` `sit` `bow` `lie` `wag` | Poses, and a tail wag |
| `shake` `scratch` `pee` `walk` | Tricks |
| `awake` `happy` `sleepy` `curious` `surprised` `cool` `cheeky` | Moods |
| `status` | Which parts answer |
| `scan` | Every address that answers. Motors go off |
| `read` / `start` | One sensor row / 60 seconds of rows |
| `state` | One line of data for a computer |
| `battery` | Volts and state |
| `battery ignore on` / `off` | Battery check off or on, saved. USB only |
| `reactions on` / `off` | Reacting to pats, turns and tipping |
| `heading zero` | This direction is now 0 |
| `wifi` | Hotspot name and address |
| `cal` | Shows every leg's numbers |
| `cal 0 center 1480` | Leg 0's straight-down pulse. Motors off first |
| `cal 0 dir -1` | Leg 0's direction, 1 or -1 |
| `cal 0 ends 500 2500` | Shortest and longest pulse, 400 to 2600 |
| `cal save` / `cal reset` | Keep the numbers / go back to defaults |

### Safety built into the program

- Motors are off after every start. **Motors on** lasts 5 minutes.
- Phone page gone for 4 seconds: motors off. Fixed in the update.
- Tipped over for 0.4 seconds: motors off, unless touch reactions are off.
- Motor board stops answering: motors off, then it looks again every 2 seconds.
- The first move starts the motors 0.15 seconds apart. New in the update.

**Stop is not a power switch.** Unplug the supply, or slide the switch off, to be sure.

### Saved calibration, 11 December 2026

| Leg | Straight down | Direction | Reach |
|---|---|---|---|
| 0 front left (old motor) | 1480 | -1 | -90 to +88 |
| 1 front right | 1270 | +1 | -69 to +90 |
| 2 back left | 1910 | +1 | -90 to +53 |
| 3 back right | 2120 | -1 | -34 to +90 |

## Computer commands

Unplug motor power (or switch the dog off) first.

```powershell
.\robot.ps1 ports
.\robot.ps1 build -Sketch Dog
.\robot.ps1 upload -Sketch Dog -Port COM3 -ServoPowerDisconnected
.\robot.ps1 monitor -Port COM3 -ServoPowerDisconnected
```

The big-screen dashboard, on a laptop near the dog:

```powershell
powershell -ExecutionPolicy Bypass -File web\ground-station\start-groundstation.ps1
```

## How honest is the simulator?

| It really does this | It only approximates this |
|---|---|
| Runs your actual Dog program, compiled for the browser, unchanged | Motor speed (400 degrees a second) and current |
| Serves the actual phone page | Battery voltage curve and wire resistance |
| Draws the actual screen, dot for dot | When the power board overheats: a plain guess |
| Uses the actual STL shapes | How the body rests. It has no real falling, sliding or bouncing |
| Remembers saved calibration until you reset or reload | Heat, wire snags, loose screws: not there at all |

Walking is shown on the spot. The real dog may creep, turn or slip.

## Files

| Where | What |
|---|---|
| `lessons/sketches/Dog/Dog.ino` | The Dog program |
| `lessons/sketches/Dog/Web.ino` | The phone page and Wi-Fi |
| `lessons/lib/RobotLessons/src/DogLogic.h` | Poses, tricks, moods and limits, with build-time checks |
| `cad/*.scad` and `cad/stl/` | Editable parts, and their STL files |
| `docs/wiring/images/dog-*.svg` | The four drawings |
| `web/ground-station/` | Laptop dashboard and recorder |
| `web/dog-package/` | Emulator, simulator and this package's page |
| `scripts/build_package.py` | Builds the package |
| `docs/TEST-LOG.md` | What has really been seen |
