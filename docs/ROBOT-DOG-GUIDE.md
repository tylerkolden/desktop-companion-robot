# Build your robot dog: the hands-on guide

For Tyler and Andrew. You will try each idea on the simulated dog first, then do it on the real one.

**How each step works:** guess what will happen, do it, then check. Tick the box only when you have seen it work. Nothing here is a race.

**Where the real dog is today:** it stands on wall power, listens to your phone, and three legs move. The front-left motor does not. The tail has not been proven. The battery parts are designed but not bought or built.

> **Three rules that never change**
>
> 1. Unplug the motor power before you upload a program or open the monitor.
> 2. An adult solders, with no battery in the holder.
> 3. If something smells, buzzes or gets too hot to touch, switch off first and think second.

## Step 1. Meet your dog

A robot does three things over and over: **sense**, **think**, **act**. Every part does one of those jobs, or feeds power to one that does.

| Part | Its job | Like your... |
|---|---|---|
| Brain (XIAO ESP32C3) | Thinks. Runs the Dog program and makes the RobotDog Wi-Fi | brain |
| Motion sensor (MPU6050) | Senses tilting, turning and taps | inner ear |
| Five motors (SG90) | Act. One for each leg and one for the tail | muscles |
| Motor board (PCA9685) | Sends each motor its signal, 50 times a second | nerves |
| Screen (OLED) | Shows the face | face |
| Red block | Shares power and messages between the boards | spine |
| Battery and 5 V power board | Store energy, and lift it to a steady 5 volts | food and heart |

- [ ] **Do it:** open the package and choose **Play**. Press **X-ray**, then tap each part and say its job out loud.
- [ ] **Check:** can you find all five motors? Where is the motion sensor hiding?

**The big idea about messages.** The screen, sensor and motor board all hang on the same two wires. Each one has a number (its address) and answers only when it hears it. It is like a teacher calling names in a class.

## Step 2. Drive the simulated dog

The phone on the Play page is not a picture. It is the real page from your dog's real program, running inside the package. You can't break anything here.

- [ ] Press **Motors on**, then **stand**, **sit**, **bow** and **lie**.
- [ ] **Guess first:** what happens if you press **sit** without **Motors on**? Try it.
- [ ] Press each mood and watch the face. Then watch what the body does.
- [ ] Do all eight experiments under **Things to try**. The first two are real problems your real dog had.
- [ ] Type `status` in the monitor box. That is what you will see on the computer when you plug in the real dog.

**What you learned:** the program sends an angle. The motor turns to it. The motor never answers back, so the brain only *believes* the leg is there. That is why a dead motor is hard for the program to notice, and easy for you.

## Step 3. Put the updated program on the real dog

The update fixes Full sweep, fixes the stop that should happen when the phone goes away, and starts the motors one at a time. It has been built and tried in the emulator, but never on the real dog.

- [ ] **Unplug the wall supply from the wall.** The motors must have no power.
- [ ] Plug the USB cable from the computer into the brain.
- [ ] Open PowerShell in the `desktop-companion-robot` folder. Get the newest files:

```powershell
git fetch origin
git switch main
git pull
```

- [ ] Upload the program:

```powershell
.\robot.ps1 upload -Sketch Dog -Port COM3 -ServoPowerDisconnected
```

- [ ] Open the monitor and type `status`:

```powershell
.\robot.ps1 monitor -Port COM3 -ServoPowerDisconnected
```

- [ ] **Check:** the sensor, screen and motor board all say `[OK]`, and motors are OFF.
- [ ] Type `battery`. On wall power it should report no battery. If the dog says its battery is empty, type `battery ignore on`. Remember to turn it back `off` before you fit the battery.

Your saved leg numbers stay in the brain's memory through an upload.

## Step 4. Swap the front-left motor

You already proved the program and the motor board are fine: the motor stayed still on two different connectors. So the motor or its cable is the problem.

You need: a spare SG90 from your 12-pack, a small screwdriver, and 2 M2 x 6 screws.

- [ ] Unplug the wall supply and the USB cable.
- [ ] **Test the new motor before you fit it.** Plug it into connector 0 on the motor board and lay it on the table. Match the plug: brown or black to GND, red to V+, orange or yellow to signal.
- [ ] Put the horn on loosely.
- [ ] Power up in this order: USB cable to the computer first (it powers the brain), then the wall supply (it powers the motors).
- [ ] On the phone, press **Motors on**, then **stand**, then **sit**, then **bow**. Does it turn on **bow**? Then it is a good motor.
- [ ] Leave it at **stand** for a moment, then press **Motors off** and unplug the wall supply. The shaft is now near its middle.
- [ ] Take the leg and the old motor out. Fit the new motor from the inside with the 2 screws.
- [ ] Push the horn on so the leg points as near to **straight down** as the teeth allow. Screw it on.

**Why "near" is good enough:** the teeth on the shaft only fit in steps, so the leg is never perfectly straight. Step 5 fixes the rest with a number.

**The tail:** fit it the same way on connector 4, with its cable plugged in. Press **wag**. If it moves, write it in the test log, because nobody has seen it move yet.

## Step 5. Calibrate the legs

**Practise first:** on the Play page choose **New front-left motor** and calibrate the simulated leg.

A motor signal is a pulse, measured in microseconds (millionths of a second). About 11 microseconds moves the leg 1 degree. Every motor's "straight down" is a different number, so each leg keeps its own.

- [ ] Plug in the USB cable, then the wall supply. The brain needs USB the whole time.
- [ ] Hold the dog up so its legs hang in the air. Turn **Touch reactions** off if you hold it upside down.
- [ ] Join the **RobotDog** Wi-Fi. The page opens by itself, or go to `http://192.168.4.1`.
- [ ] Press **Motors on**, then **stand**. Open **Calibrate legs**.
- [ ] Move the front-left slider until the leg points **straight down**.
- [ ] Press **Swing fwd**. The foot should go toward the head. If it goes toward the tail, press **Flip**.
- [ ] Press **Full sweep**, legs in the air. Press **STOP** if the leg hits anything.
- [ ] Press **Save calibration**. Write the numbers down too.

| Leg | Straight down, 11 December | Direction | Your new number |
|---|---|---|---|
| Front left | 1480 (old motor) | - | |
| Front right | 1270 | + | |
| Back left | 1910 | + | |
| Back right | 2120 | - | |

- [ ] **Check the safety stop:** press **stand**, then close the phone page. The motors should turn off after about 4 seconds. On the old program they never did.

## Step 6. Measure before you buy

Every current number in the battery design is a careful guess. Your wall supply shows the real amps, so ask it. This costs nothing and takes 5 minutes.

- [ ] Hold the dog in the air, press **walk**, and read the amps.
- [ ] Put the dog on the floor, press **walk** again, and read the amps.
- [ ] Gently hold one paw still for **no more than 2 seconds** while it tries to move. How much did the amps go up?

| Reading | Buy the parts if it is | Stop and ask if it is | Yours |
|---|---|---|---|
| Walking on the floor | 2.0 A or less | more than 2.0 A | |
| Extra for one held leg | 0.7 A or less | more than 0.7 A | |

The display is slow and misses short jumps, so a pass is good evidence, not proof. Send Claude the numbers either way: they go into the simulator and make it more honest.

## Step 7. Buy the parts

You need part 2 of the [shopping list](../README.md#shopping-list), the battery parts. They were $62.32 before shipping and tax on 31 December 2026.

- [ ] Order from DigiKey and Illumn.
- [ ] When they arrive, lay every part on the list and tick it off. Read the numbers printed on each one.
- [ ] Check the battery for dents or torn wrap. Don't use a damaged one.

## Step 8. Print and test-fit

Print in this order. Each one proves something before you spend hours on the next.

- [ ] `battery-holder-fit-test`: does the holder click under the hooks and sit flat? **If not, stop and tell Claude.** The top plate needs a change.
- [ ] `dog-power-bracket-v3`: do the charger and switch fit?
- [ ] `dog-deck-v9`: the new top plate, in PETG.
- [ ] `dog-spot-v1`: the spot that hides the code-cable hole. Use the ear colour.
- [ ] `dog-shell-v5`: the cover. Print it **last**, after everything works.

Keep the body, legs, head, ears and tail you have. All the files are on the **Print** page.

**Brass inserts:** set the iron to the temperature on your insert kit's instructions. Let the insert sink in slowly, straight, until it is level. Practise on a failed print.

## Step 9. Solder the power wires

Have [drawing 1](wiring/images/dog-1-battery-power.svg) in front of you. An adult solders. Andrew reads out each connection and ticks it off.

![Drawing 1: battery power](wiring/images/dog-1-battery-power.svg)

**No battery in the holder.** Work on the table, not inside the dog. Cut each wire a little long, and slide the heat-shrink on **before** you solder.

**How to join wires to push-on pins:** the brain and the motor board's header have pins that jumper wires push onto. **Never solder to the pins.** Cut a spare jumper wire in half, push its plug onto the pin, and solder the cut end to your part. You need:

- 3 female halves: one for the motor board's header **V+**, one for the brain's **5V**, one for the brain's **D1**.
- 1 male half: it goes in the spare hole of the red block's **GND** row. The brain has only one GND pin, and it is already in use.

**The power board has two VIN holes and two GND holes.** Use one VIN and one GND for the thick wires. Use the other two for the 47 uF capacitor and the resistors.

- [ ] Holder **+** to one end of the **fuse**, as close to the holder as you can. Cover the fuse and both joints.
- [ ] Other end of the fuse to **charger BAT**, and to the switch's **middle** pin.
- [ ] Switch end **pin 1** to the power board's **VIN**. Cover pin 3; it stays empty.
- [ ] Holder **-** to **charger GND** and **power board GND**.
- [ ] **47 uF capacitor** across VIN and GND, right at the power board. The leg beside the stripe goes to **GND**.
- [ ] **VIN** to a 100k resistor, to the sense point, to the other 100k resistor, to **GND**.
- [ ] Sense point to the brain's **D1**, with a female half. Put the **0.1 uF capacitor** from D1 to **GND**, close to the brain. Its GND leg uses the male half.
- [ ] Power board **VOUT** and **GND** to the motor board's green block, **V+** and **GND**. Don't connect these yet: do Step 10 first.
- [ ] Motor board header **V+** through the **diode** to the brain's **5V**, with a female half at each end. The stripe points toward the brain.
- [ ] Bridge the charger's 500 mA jumper with solder. Leave the power board's **EN** empty.

**Why these little parts?**

- **Fuse:** a wire that melts on purpose. If two wires touch, it breaks before they get hot.
- **Capacitor:** a tiny bucket of electricity. It fills the gap when a motor takes a sudden gulp.
- **Diode:** a one-way door. Power goes to the brain and can't come back.
- **Two resistors:** they share the battery's voltage in half, because 4.2 volts is too much for the brain's pin.

## Step 10. Check it with a meter

- [ ] No battery. Meter on continuity (the beep). Touch holder **+** and holder **-**. It must **not** keep beeping, with the switch in both positions. A single short chirp is only the capacitor filling.
- [ ] **Take the wall supply away from the dog for good.** From here on it is never connected again.
- [ ] Meter on DC volts. Put the battery in, plus end toward the head. Switch on.
- [ ] **VOUT to GND: about 5 V.**
- [ ] **Sense point to GND: about half of the battery's voltage.** Measure the battery too, and divide by 2. Were you right?
- [ ] Switch off. VOUT falls to 0 V. Put a paint dot on the ON side.
- [ ] Take the battery out.
- [ ] **Read the big black capacitor on the motor board.** It has a number followed by uF. **470 or less:** carry on. **More than 470: stop and ask Claude.** A bigger one takes a bigger gulp at switch-on, and the power board's maker only tested "a few hundred".
- [ ] Now connect VOUT and GND to the green block.

## Step 11. Put it together

Have [drawing 4](wiring/images/dog-4-where-things-go.svg) in front of you.

![Drawing 4: where everything sits](wiring/images/dog-4-where-things-go.svg)

- [ ] Charger into the bracket, port down. Switch in from the front, slider down.
- [ ] Bracket under the top plate: 2 of M2 x 6.
- [ ] Bring all five motor cables up on the left, through the three slots.
- [ ] Top plate onto the body: 4 of M2 x 8. Two of these hide under the battery holder, so they go in now.
- [ ] Holder under its four hooks, on the right side.
- [ ] Motor board: 4 of M2 x 6. Its header points to the tail.
- [ ] Red block: 2 of M2 x 5 from underneath. Then the brain in its clip. Then the power board on its edge.
- [ ] Plug in motors 0, 1, 2, 3 and 4, and the four message wires ([drawing 2](wiring/images/dog-2-messages-motors.svg)).
- [ ] Look from every side. No wire is pinched, and none touches a paw.
- [ ] Battery in, last.

## Step 12. First run on battery

If you typed `battery ignore on` in Step 3, turn it off first: battery out, code cable in, type `battery ignore off`, then unplug the cable.

- [ ] Cover off. Dog on a clear floor. Switch on. The face appears.
- [ ] On the phone, read the battery line. Is it close to your meter?
- [ ] **Motors on**, then **stand**. Wait. Is anything warm?
- [ ] One mood, then one trick, then **walk**.
- [ ] Walk for 5 minutes in all. Every minute, feel the holder, fuse, switch, power board and battery. **Too hot to touch means stop.**
- [ ] Cover on: 3 of M2 x 6. Walk for 5 more minutes and feel it again. The closed cover has no air holes, so this is a real test.
- [ ] Press the spot in. Your dog is finished.
- [ ] Write what happened in the test log, the good and the bad.

**It will shuffle, not stride.** Walk swings opposite legs together, so the dog mostly stays put. Teaching it to go forward is your next program, and needs no new parts.

## Step 13. Look after it

**Charging:** switch off. Lay the dog on its side on a hard surface. Plug in the USB-C cable from underneath. Someone stays awake and nearby. It takes about 8 to 9 hours from empty.

**Changing the battery:** switch off. Take out the 3 cover screws and lift the cover straight up, with the head still on. Unplug the 4 screen wires. Swap the battery, plus end toward the head.

**Changing the program:** switch off **first**, then plug in the code cable.

**A leg jams:** switch off within a few seconds. The program can't always tell.

## When something goes wrong

Change one thing at a time. Ask three questions: does it have power, can the brain hear it, and is it being told to move?

| What you see | Look here first |
|---|---|
| Nothing lights up | Is the switch on? Is the battery charged? Then switch off, take the battery out, and check the fuse with the beep. |
| Face is on, no leg moves | Did you press Motors on? Read the message on the phone page: it says why it refused. |
| One leg never moves | Swap its plug with a leg that works. If the problem moves with the motor, it is the motor. If it stays on the connector, it is the board. |
| A leg goes the wrong way | Calibrate, **Flip**, then **Save**. |
| `Motion sensor not ready` | Switch off and push its four wires back in. This happened on 10 December. The program looks for it again every 2 seconds. |
| "Tipped over" while it is standing | Is the sensor loose? You can turn Touch reactions off for now. |
| It restarts when it moves | The power dipped. Charge the battery, then look for a loose power wire or a jammed leg. |
| It says LOW with charge left | The 3.3 V limit is a first guess. Write down the volts while walking, and tell Claude. |
| RobotDog Wi-Fi is missing | Wait 20 seconds. Forget the network on the phone and join again. Only 4 devices fit at once. |
| Upload can't find COM3 | Is it a data cable? Type `.\robot.ps1 ports`. Never guess a port. |

## What to invent next

- **Walk forward.** Lift, swing and push in a new order. Try it in the emulator before the dog.
- **A new trick.** Choose four leg angles. Can the dog balance on them?
- **A new mood.** Draw a face 128 dots wide and 64 dots tall.
- **Better numbers.** Your real amps and volts make the simulator more like your dog.
