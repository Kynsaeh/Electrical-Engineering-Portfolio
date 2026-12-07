# Stage 1 bench build — faceplate buttons and LEDs on the relay board

What this covers: getting the board on the bench, powering it, and wiring the four PRND buttons and four gear LEDs so the stage 1 sketch can be exercised. No CAN, no relays, no 12 V anywhere on the bench.

Read first: `Shared/Hardware/board-header-pinout.md` (which socket position is which GPIO) and `Shared/Hardware/pin-map.md` (the harness table).

**Rebuilding the bench?** `bench-breadboard-v2.md` replaces sections 3 to 5 below with a layout that puts a resistor position in every LED channel (the prewired LEDs are a mixed batch, some with a sealed inline resistor and some without), measures every LED, and lands the stranded LED leads on screw terminals so they stop working loose. The firmware walk-through in sections 4 and 5 still applies.

## 1. Get to know the board (5 minutes, unpowered)

Find these on the board (numbered photo: `Shared/Hardware/ESP32-S3-Relay-6CH-board-callouts.png`, legend alongside it):

- **USB-C**: bench power and the serial console. Native USB, so the port only appears once the firmware is running with USB CDC On Boot.
- **DC terminal (2-pin screw, VIN/GND)**: 7–36 V in. Leave it empty on the bench; USB is enough.
- **Six relays**, each with a 3-way screw terminal: COM, NO, NC. Leave every relay terminal empty. Nothing in stage 1 drives them.
- **RS485 terminal (A, B, GND)**: not used on this car. Leave empty.
- **40-pin female socket**: the Pico HAT header. Everything for the faceplate lands here. One end has TXD0/RXD0 on one side and 5V/VSYS on the other; that is the "top" in the pinout table.
- **BOOT button** (GPIO 0): only needed if a flash ever fails.
- **RGB LED** (GPIO 38): stage 1 shows magenta when the sim VCU is alive, red when it is stale. Never green in stage 1.
- **Buzzer**: onboard, GPIO 21. Nothing to wire.
- **Six red relay LEDs**: one per channel, lit when that relay is energized. All must stay dark through stage 1 and stage 2.

## 2. Power and flash before wiring anything

1. Plug in USB-C. The board's power LED comes on. Relay LEDs stay dark.
2. Flash the current stage 1 sketch named in `CONTEXT.md` (`Output/blackmoon_shifter_stage1_v0_7/` at the time of writing) per `Setup/firmware-build.md`.
3. Open the serial monitor at 115200. Confirm the banner says `blackmoon_shifter_stage1` and `SIMULATED VCU. BENCH FIXTURE`. The RGB should be magenta within about a second.
4. Type `?`. Expect `truth: gear P`, `frames` counting up, `fresh`.

If the port does not appear, hold BOOT, tap reset (or re-plug), release BOOT, and flash again.

## 3. Bench test 5: LED current (do this before any LED touches a GPIO)

The prewired LEDs have a sealed resistor sized for "3 V". At 3.3 V the current can be higher than the resistor was chosen for, and an ESP32-S3 pin should stay under about 20 mA.

1. Meter in series: header pin 36 (3V3), meter on mA, LED red lead. LED black lead to header pin 38 (GND).
2. Read the current.
3. Under 15 mA: wire the LEDs straight to the GPIOs. Over 25 mA: add a 150 Ω resistor in series with each LED at the board end. Between: 100 Ω is a reasonable middle.
4. Record the number in `Shared/Hardware/bench-tests.md`, test 5.

Do this with one LED from the same batch. They will all be within a milliamp of each other.

## 4. Wire the LEDs

All four cathodes (black leads) join on one return wire to **header GND, position 18**. Anodes (red leads) go to their GPIO. If test 5 said a resistor is needed, it goes between the header pin and the anode.

| LED | Anode to header pos | GPIO |
| --- | --- | --- |
| P | 34 | 9 |
| R | 35 | 10 |
| N | 19 | 11 |
| D | 20 | 12 |
| all four cathodes | 18 | GND |

Verify as you go, one LED at a time, from the serial monitor:

- After boot the sim is in P, so **P should be solid** and the other three dark.
- `R`, `N`, `D`, `P` (capital) force the sim gear. The matching LED goes solid, the old one goes out.
- `s` clears Start_Safe. **RGB goes amber**, panel unchanged. `s` again clears it.
- `t` kills the sim truth. After 3 s **all four gear LEDs pulse dimly together, RGB goes red.** `t` again recovers it.
- `r` then `4`. D fast-blinks for 1.5 s, then **all four flash hard together for 2 s (hazards)** and the confirmed gear comes back solid.

If an LED is dark when it should be lit, it is almost always reversed. Red lead is the anode.

## 5. Wire the buttons

Momentary SPST. One leg to the GPIO, the other leg to the button common. The common is a **separate wire** from the LED return, landing on **header GND, position 28**. Do not share position 18 with the LEDs.

| Button | Leg 1 to header pos | GPIO |
| --- | --- | --- |
| P | 26 | 4 |
| R | 27 | 5 |
| N | 29 | 6 |
| D | 31 | 7 |
| all four leg 2 | 28 | GND |

The firmware enables the internal pull-up, so no external resistor is required for the bench. For the car harness a small series resistor (about 1 kΩ) and a clamp at the board end are planned; the pull-up is roughly 45 kΩ so 1 kΩ in series does not affect the read and can go in now if the parts are handy.

Verify, watching both the panel and the serial log:

- Tap **N**. The confirmed gear's LED goes dark and N blinks the instant it is pressed; after 150 ms held alone, one chirp and the request goes out; N keeps blinking for about 400 ms (sim latency), then goes solid. Log shows `sent` then `CONFIRMED`.
- Tap **D**. Same.
- Tap **R**. Same as N and D: one chirp, R blinks, then solid. R used to need a 600 ms hold; see `Shared/Decisions/2026-09-22-reverse-hold-same-as-other-gears.md`.
- Tap any gear very briefly (under 150 ms). Its LED flickers, no chirp, log says `released ... before the 150 ms hold: nothing sent`.
- Tap the gear you are already in. Log says `already confirmed, ignored`, no chirp.
- Press two buttons at once. Nothing happens. Log says `more than one button down: press cancelled`.
- Type `r`, then tap **D**. One chirp, D fast-blinks, then after 1.5 s: two chirps, all four flash hard for 2 s (hazards), then the previous gear is solid again. Log shows `EXPIRED`.
- Type `s` (Start_Safe off), tap **D**. Two chirps immediately, all four flash hard for 2 s, nothing sent. Tap **N**: still allowed (only D and R are gated).
- Type `t`, wait 3 s, tap anything. Two chirps, `NOT SENT, truth stale`.

Every row of `Shared/Hardware/led-behavior.md` should now have been seen by eye. Tick them off in `Output/panel-checklist-<date>.md`.

## 6. Testing from a phone (stage 1 v0.6 onward)

Join Wi-Fi `BlackMoon-Shifter` (password `blackmoon`) and open `http://192.168.4.1`. The page is the faceplate: P on the left, R / N / D stacked, with an LED dot on each key that mirrors the real LED (solid, blink, all four blink, all four pulse). Fit the board's external antenna first; the module has no PCB antenna.

- **Hold 300 ms** (default): tapping a key presses that gear through the real button path. Expect the same chirp, blink and log line as the physical switch, with `web button` as the source.
- **Tap 80 ms**: must send nothing and log `released ... before the 150 ms hold`.
- **N + D together**: must log `press cancelled`.
- **Physical switch inputs** tiles read the pins directly. Press a real switch: its tile turns green while held and its count goes up. If the page press works and the tile never changes, the fault is between the header and the switch, not in the firmware.
- The sim buttons are the serial letters. The log panel shows the same lines as the serial monitor.

## 7. Things that bite

- **Two grounds.** Button return on 28, LED return on 18, joined only inside the board. Sharing one wire is the classic phantom-press generator once PWM is running.
- **Nothing above 3.3 V near the header.** The 5V and VSYS pins (39, 40) are right next to 3V3 (36, 37). Count twice before landing the meter lead in step 3.
- **Relay LEDs lighting** in stage 1 or 2 means the wrong sketch is loaded. Check the boot banner, not the filename.
- **GPIO 3 is at position 22, next to the buzzer pin at 21.** Nothing of ours goes there.
- **The sim starts alive.** Stage 1 only shows the "boot to unknown" pulse for a fraction of a second because the sim answers immediately. Use `t` to see the stale pattern properly. Stage 2 on a dead bus shows it for real.
- Leads on the prewired LEDs are about 20 cm. For the bench, a small screw-terminal block or a breadboard at the faceplate end saves re-crimping them for the car.
