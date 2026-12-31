# Workshop command reference

Wiring reference: [full pinout atlas and verification limits](wiring/README.md). Use the stage matching your lesson; do not connect every pictured module at once.

Follow [one lesson at a time](../lessons/README.md). Commands below are for the new standalone course, not the archived Companion application.

## Your port: COM3

On Tyler's PC the XIAO showed up as **COM3** (`ESP32 Family Device`, checked 2026-12-08). Every command below uses COM3. Windows usually keeps the same number for the same board and USB socket, but a different socket, cable or PC can change it. If a command says the port is missing, run `.\robot.ps1 ports` and use the number next to `ESP32 Family Device`.

## Copy and paste: check every I2C part

Unplug servo power first. Open PowerShell in `C:\Users\tyler\desktop-companion-robot`. Run one line at a time.

1. Check the XIAO is on COM3:

```powershell
.\robot.ps1 ports
```

2. Put the Scanner on the board:

```powershell
.\robot.ps1 upload -Sketch Scanner -Port COM3 -ServoPowerDisconnected
```

3. Watch the scan. It repeats every 3 seconds. Ctrl+C closes it:

```powershell
.\robot.ps1 monitor -Port COM3 -ServoPowerDisconnected
```

Expected: `[OK]` for the servo driver (0x40), screen (0x3C or 0x3D) and motion sensor (0x68 or 0x69). A `--` means that part did not answer: unplug USB and check its VCC, GND, SDA (D4) and SCL (D5) wires. The scan only asks "are you there?"; it is not a full device test and never turns servo outputs on.

## Copy and paste: every sketch on COM3

Unplug servo power before any upload or monitor. Close any open monitor (Ctrl+C) first.

```powershell
.\robot.ps1 upload -Sketch Basics -Port COM3 -ServoPowerDisconnected
```
```powershell
.\robot.ps1 upload -Sketch Accelerometer -Port COM3 -ServoPowerDisconnected
```
```powershell
.\robot.ps1 upload -Sketch Gyroscope -Port COM3 -ServoPowerDisconnected
```
```powershell
.\robot.ps1 upload -Sketch Temperature -Port COM3 -ServoPowerDisconnected
```
```powershell
.\robot.ps1 upload -Sketch Display -Port COM3 -ServoPowerDisconnected
```
```powershell
.\robot.ps1 upload -Sketch Servo -Port COM3 -ServoPowerDisconnected
```
```powershell
.\robot.ps1 upload -Sketch Leg -Port COM3 -ServoPowerDisconnected
```
```powershell
.\robot.ps1 upload -Sketch Integration -Port COM3 -ServoPowerDisconnected
```
```powershell
.\robot.ps1 upload -Sketch Scanner -Port COM3 -ServoPowerDisconnected
```

After any upload, open the monitor to talk to the robot:

```powershell
.\robot.ps1 monitor -Port COM3 -ServoPowerDisconnected
```

Quick report from whatever program is already on the board (no upload):

```powershell
.\robot.ps1 status -Port COM3 -ServoPowerDisconnected
```

## Copy and paste: the whole dog (Dog program)

Dog runs everything at once: face moods, motion sensor reactions, four legs (connectors 0 FL, 1 FR, 2 BL, 3 BR) and the tail (connector 4). Upload with servo power unplugged:

```powershell
.\robot.ps1 upload -Sketch Dog -Port COM3 -ServoPowerDisconnected
```
```powershell
.\robot.ps1 monitor -Port COM3 -ServoPowerDisconnected
```

Robot commands (type in the monitor):

| Command | What it does |
|---|---|
| `awake` `happy` `sleepy` `curious` `surprised` `cool` `cheeky` | Mood: the face changes; while motors are on, the body follows (awake/surprised stand, happy stands and wags, sleepy lies flat, curious play-bows and wags, cool sits, cheeky shakes hands) |
| `motors on` | Arms the servos for 5 minutes, then they turn off by themselves. Nothing moves until a pose or mood |
| `stand` `sit` `bow` `lie` `wag` | Poses from the 3D model (sit: back legs +70, play bow: front legs -60, lie flat: all +90) and tail wag (motors on only). Each leg stops at what its calibration can reach; left and right are matched so the dog stays level |
| `shake` `scratch` `pee` `walk` | Tricks from the 3D model (untested on the real dog). Tummy rub is left out: the dog can't roll itself over |
| `heading zero` | Sets the current direction as heading 0. Heading comes from the gyro alone (no compass), so it drifts |
| `cal` / `cal <ch> center <us>` / `cal <ch> dir <1\|-1>` / `cal <ch> ends <lo> <hi>` / `cal save` | Show or change a leg's calibration (motors off). Ends are the shortest and longest pulse that leg may get, 400-2600us; wider ends give more reach if the servo has it. The phone page does the same with buttons |
| `stop` or `motors off` | All servo outputs off. Not a power switch: unplug servo power to be sure |
| `status` `state` `read` `start` `scan` | Reports. `state` prints one JSON line for a future remote |
| `battery` | Battery voltage and state. Shows no battery on wall power or USB, OK, LOW (under 3.3 V for 2 s: nothing new moves), or EMPTY (under 3.0 V for half a second: every output stops). Needs the battery sense wire on D1 from the battery design |
| `battery ignore on` / `off` | Turns the battery check off or back on, and saves the setting. Only for a dog with no sense wire whose pin reads a false voltage |
| `reactions on` / `reactions off` | Pat = happy (and wag), pick up/turn = surprised, tipped over = motors off, 2 minutes alone = sleepy |
| `cal` | Show each leg's center, direction and limits |
| `cal 2 center 1480` / `cal 2 dir -1` / `cal 2 limits -40 40` / `cal save` / `cal reset` | Set one channel's numbers (motors off), then save them |

### Phone control: the RobotDog hotspot

1. The `RobotDog` hotspot is open, with no password. Anyone in Wi-Fi range can join and press buttons. The motors still need **Motors on**, turn off by themselves after 5 minutes, and STOP works on every page.
2. On the phone, join the `RobotDog` Wi-Fi. Most phones then pop up "Sign in to network" and open the dog's control page by themselves. If yours doesn't, open http://192.168.4.1.
3. Open `http://192.168.4.1` (most phones open it by themselves). The page has a big STOP, Motors on/off, action buttons, mood buttons and live status.

Motors turned on from the phone stay on only while the page is open: if the phone leaves or the page closes for 4 seconds, every servo output turns off. Wi-Fi and battery-check changes work over USB only. Calibrate on the page under **Calibrate legs**, or with `cal` over USB.

The 11 December version has run on the real dog. The updated version is built but not uploaded yet. Try any command first on the [simulated dog](../robot-dog-package/index.html).

## PowerShell: talk to the computer

At the `PS ...>` prompt, from the repository root:

```powershell
.\robot.ps1 setup
.\robot.ps1 ports
.\robot.ps1 build -Sketch Accelerometer
.\robot.ps1 upload -Sketch Accelerometer -Port COM3 -ServoPowerDisconnected
.\robot.ps1 monitor -Port COM3 -ServoPowerDisconnected
```

Setup is needed once (and after intentional dependency changes); build does not open a port. Upload also builds, replaces the board's program and requires motor power physically disconnected. COM3 is the XIAO's port on Tyler's PC; on another PC use the port `ports` shows. Run each line separately. Close any monitor with Ctrl+C before upload or another port-opening command. The default build sketch is Basics. Run each line separately. Close any monitor with Ctrl+C before upload or another port-opening command. The default build sketch is Basics.

| Sketch | Standalone purpose |
|---|---|
| Basics | USB and controller |
| Accelerometer | Acceleration, m/s² |
| Gyroscope | Rotation rate, deg/s |
| Temperature | MPU6050 chip temperature, °C |
| Display | OLED expressions |
| Servo | Driver + one unloaded channel-0 motor |
| Leg | One-leg measuring program (Checkpoint 5) |
| Scanner | Lists every I2C address that answers (legacy, still useful) |
| Dog | Whole robot: moods, poses, tail, reactions |
| Integration | All verified functions together |

## Serial monitor: talk to the robot

After `Connecting to COM...`, stay in the same terminal and type one command followed by Enter. No `PS` prefix, no backticks. Startup messages can be missed: type help. Input is case-sensitive lowercase. No program starts a motor automatically.

| Command | All new lesson sketches |
|---|---|
| `help` | Redisplay this lesson's menu |
| `status` | Only this lesson's required devices and activity state |
| `scan` | Stop current activity, then list fresh I2C replies |
| `read` | One measurement/report; no motor start |
| `start` | Repeat measurements/reports every 100ms for 60 seconds; no motor start |
| `stop` | End streaming/test; motor sketches request outputs off |
| `test` | 60-second observation in lessons 1–5; preparation only in lessons 6–7 |
| `run` | Lessons 6–7 only: after test and adult preparation, one 60-second motor sequence |
| `outputs` | Lessons 6–7 only: stopped driver output-register check |
| `awake`, `happy`, `sleep`, `curious`, `surprised`, `cool`, `cheeky`, `clear` | Display and Integration only; [face gallery](faces/README.md) |

Motor preparation expires after 60 seconds; repeat test to prepare again. A run consumes preparation. stop/scan cancel it. Long/invalid commands never arm motion. The servo course uses a fixed wider practice range, with no calibration required. Use the [quick motor test](SERVO-RANGE.md). Read the exact lesson before powering any motor.

**What closes what?** stop is sent to the board. Ctrl+C closes the computer monitor and does not remove electrical power. Unplug motor power before closing/reopening a motor session, resets or wiring changes.

## Check an existing program

Do not upload merely to identify a board. With motor power disconnected and the port identified, `.\robot.ps1 status -Port COM3 -ServoPowerDisconnected` opens a short connection, sends help/status and saves a log in build/logs. Opening serial may reset the board. Silence does not prove it is blank. Do not run this while another monitor owns the port.

## Legacy commands

Hello, Scanner, Face, Motion and Companion remain available for historical work. Their interfaces differ. Commands such as motor/go, wiggle/wiggle start, show/show start, cal and demo belong to Companion; they are not used in the current course. See [archived lessons](../lessons/legacy.md) only if intentionally running that firmware.

## Data tables and timing

Current course sketches use a 60-second automatic deadline and 100ms scheduled rows for start/test/run as applicable. read is one snapshot. TIME_MS is board uptime; actual spacing can vary with I2C/serial work. There is no burst of catch-up rows. Headers print at the beginning of a run; units stay above the data instead of being repeated in every row.

Accelerometer and Gyroscope show TIME_MS, X, Y, Z in matching fixed-width columns. Temperature shows TEMP_C. Display shows the requested expression. Servo shows CHANNEL and PULSE_US; 0 indicates requested pulse-off. Integration puts AX/AY/AZ, GX/GY/GZ, TEMP_C and PULSE_US in one row. Requested motor values are not shaft-position measurements. The one-minute motor test repeats seven eight-second sweeps through the fixed 500–2500us practice range, then rests at center for four seconds.

The archived legacy sketches and Companion retain their historical timing. Use the named current lesson sketches for these one-minute tests.

Face commands animate eyes and mouth in four-second loops for up to 60 seconds; `stop` freezes the current frame and `clear` blanks the screen. Start readings with `start`, then select a face to animate alongside the 100ms sensor rows. Display `test` shows each routine for four seconds during its minute-long parade. Integration `test` still prepares the motor; only the separate `run` starts it. `cool` replaces the old `love` command.

## Ground station: the club's big screen

The ground station runs on a laptop. It shows all the dog's live readings, charts, an event log, and the same controls as the phone page. It also records everything to a CSV file.

**One click (Windows):** this joins the RobotDog Wi-Fi, starts the ground station and opens the dashboard:

```powershell
powershell -ExecutionPolicy Bypass -File web\ground-station\start-groundstation.ps1
```

The hotspot is open, so the script needs no password.

**By hand:**

1. Join the laptop to the **RobotDog** Wi-Fi (open, no password). The hotspot allows up to 4 devices.
2. In PowerShell, from the repository folder, type:

```powershell
python web\ground-station\groundstation.py
```

3. Open http://localhost:8080 on the laptop. Put it on the projector for the club.
4. Press Ctrl+C in PowerShell to stop it.

What it shows:
- the dog's own control page on the left, with the 3D dog, the face, actions, moods and calibration;
- tiles and 60-second charts on the right, for tilt, heading, acceleration, the leg angles being sent, chip temperature and reply time;
- an event log of every change and command.

**Modes** (top right; the dashboard remembers your choice on that computer):
- **Kid:** the dog's face, one plain sentence about how the dog is doing, and big picture buttons.
- **High school:** the control page, plus live readings and charts, each with a short note explaining it.
- **College:** everything above, plus:
  - raw readings;
  - a session analysis: how each pose really tilted the body, how long each command took to start and finish, sensor and link faults, and how far the heading drifts;
  - the calibration on the dog;
  - downloads;
  - a **Make report** button.

**Session recordings:** each run makes a folder `build\telemetry\<date-time>\` that holds:
- `session.json`: when the session ran, and which dog and firmware;
- `telemetry.csv`: every reading;
- `events.jsonl`: commands, changes and link drops;
- `calibration.jsonl`: the calibration history;
- `report.md`: written when you press Ctrl+C or **Make report**.

To have Claude study a session, ask: "analyze the latest ground-station session".

Extra options:
- `--share` lets other computers on the laptop's other network (for example its wired network) view the dashboard. They can't move the dog.
- `--share-control` lets those computers control the dog as well.

It needs Python 3 and nothing else. The dog's safety limits still apply:
- Motors switch off by themselves after 5 minutes.
- STOP works from the page.
- If the control page closes, the motors stop within 4 seconds. The ground station's own telemetry polling doesn't keep the motors alive.
