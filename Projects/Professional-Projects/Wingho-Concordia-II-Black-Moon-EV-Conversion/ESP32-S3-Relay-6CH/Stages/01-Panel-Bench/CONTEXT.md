# Stage 1 — Faceplate on the bench (buttons, LEDs, buzzer, simulated VCU)

**Purpose:** Prove the human interface without a car. Debounce, reverse hold, every LED and buzzer pattern, grace and stale timers. A simulated VCU driven from the serial monitor stands in for CAN.

**This sketch is a bench fixture. It never goes in the vehicle.**

## Inputs
- `Shared/Hardware/pin-map.md`: buttons 4/5/6/7, LEDs 9/10/11/12, buzzer 21, RGB 38 (no fault LED, GPIO 13 spare)
- `Shared/Hardware/board-header-pinout.md`: which socket position each GPIO is on
- `References/bench-wiring-guide.md`: step-by-step bench build and the sim walk-through
- `Shared/Hardware/led-behavior.md`: the pattern table this stage must reproduce exactly
- Faceplate harness, 10 conductors, two separate grounds

## Process
1. Build `Output/blackmoon_shifter_stage1_v0_7/` per `Config/build.md` (the `.ino` plus `web_page.h` beside it).
2. Wire the faceplate. Measure LED current first (**bench test 5**): under 15 mA wire direct, over 25 mA add a 150 Ω resistor at the board end.
3. Confirm the boot banner. The panel must pulse "unknown" at power-on until the sim VCU is told to answer.
4. Walk the sim commands: `r` refuse next, `s` toggle Start_Safe, `t` toggle truth alive, `l` cycle latency 100/400/1200 ms, `P R N D` force sim gear, `1 2 3 4` inject a request, `b` buzzer, `?` state, `h` help.
5. Anyone without a serial cable joins the board's Wi-Fi `BlackMoon-Shifter` (password `blackmoon`) and opens `http://192.168.4.1`: a gear selector laid out like the faceplate whose presses run through the real button path, the live state of the four physical inputs, the sim commands as buttons, and the log. A page press that works while the switch does not points at the bench wiring. The module is a WROOM-1U, so the external antenna must be fitted.
6. Verify by eye every row of `led-behavior.md`. Verify every button blinks on press, sends after the hold, and that a second button cancels. R behaves like the others (`Shared/Decisions/2026-09-22-reverse-hold-same-as-other-gears.md`).
7. Tune blink rates and hold time by feel on the real faceplate and record the chosen values.

## Outputs
- `Output/blackmoon_shifter_stage1_v0_7/blackmoon_shifter_stage1_v0_7.ino` and `web_page.h` (exist, compile)
- `Output/panel-checklist-<date>.md`: every pattern row ticked, tuned timing values
- Bench test 5 recorded in `Shared/Hardware/bench-tests.md`

## Rules that bite here
- Relay pins untouched. No CAN at all in this stage.
- The simulated VCU is a bench fixture. It is **deleted** in Stage 2, not disabled, and never gets a build flag.
- The Wi-Fi test page is a bench fixture too, deleted in Stage 2 the same way. Its only footprint in the button code is two lines marked `[web fixture]` in `pollButtons()` and `handleButtons()`; stage 2 keeps the plain `digitalRead` and `"button"` source.
- LEDs render from a FreeRTOS task, not `loop()`, so a stalled loop cannot freeze a blink into a fake "confirmed".

## Gate to Stage 2
Every pattern verified. Bench test 5 recorded. Human sign-off below.

## Status
- Sketch: v0.1 compiled and ran on the board 2026-09-22. v0.2 (same day) drops the fault LED: the faceplate has four LEDs, so a fault is all four flashing together, and Start_Safe = 0 shows only on the RGB (amber). See `Shared/Hardware/led-behavior.md`.
- Flashed to the board on COM7 on 2026-09-22 and confirmed by boot banner (`blackmoon_shifter_stage1 v0.1`, `SIMULATED VCU. BENCH FIXTURE`). Factory Waveshare demo backed up first to `%USERPROFILE%\arduino-cli\flash-backups\waveshare-relay6ch-factory-2026-09-22.bin`.
- State machine verified over serial with nothing wired (`Output/serial-capture-2026-09-22.txt`): boots to P fresh; request confirms after sim latency (465 ms at 400, 1278 ms at 1200); refused request expires at the 1500 ms grace with truth unchanged; D refused locally with Start_Safe = 0; truth dead goes STALE after 3 s with confirmed cleared, and a request while stale is not sent; recovery returns to fresh with the 2 s hazard flash still showing. Buttons read released with the header empty.
- Verified by eye on the wired faceplate, 2026-09-22, v0.2 (LEDs: P red, R yellow, N white, D green, no resistors): boot to P solid; forced R/N/D each solid alone; injected request gives one chirp, fast blink on the requested LED for the sim latency, then solid; refused request gives fast blink for 1.5 s, two chirps, then all four flash together for 2 s (hazards) and the confirmed gear returns solid; D/R press with Start_Safe 0 gives two chirps and the hazard flash with nothing sent; truth dead gives all four pulsing dimly after 3 s and recovers. Buzzer audible on both chirp counts.
- RGB colour order was wrong in v0.2 (pure red showed green). v0.3 swaps R and G in an `rgbWrite()` wrapper. Verified by eye 2026-09-22 on v0.3: magenta at rest, amber with Start_Safe 0, red when stale, each run three times. Buzzer alone (`b`) gives one chirp with no LED change, three times. Every LED and RGB row of `led-behavior.md` is now verified on v0.3.
- Gear inputs confirmed as momentary push-buttons (user, 2026-09-22), so `handleButtons()` stands as written.
- Buttons wired 2026-09-22 (IO4/5/6/7, common on position 28, momentary SPST on a breadboard). Verified by eye and serial log on v0.3: N and D taps each give one chirp, fast blink for the sim latency (405-490 ms at 400), then solid; a quick R tap does nothing and a held R sends after 600 ms and confirms; a press for the gear already confirmed is ignored with no chirp.
- **Simultaneous-press rejection FAILED on v0.3** (2026-09-22): N and D pressed together three times sent N, then D. P/N/D fire on the debounced press edge, so the first contact to settle is requested before the second is even seen; the `pressed > 1` check only blocks the second while both are held. To be rejected, both contacts would have to settle within one loop pass. Fix planned for v0.4: every gear arms on press (blink immediately) and the request goes out only after its hold time (short for P/N/D, 600 ms for R) if it is still the only button down.
- v0.4 (2026-09-22): arm-on-press button model. Every press blinks its LED at once and sends only after being held alone for the hold time; a second button cancels, early release sends nothing. Verified on hardware: R hold blinked immediately and sent at 600 ms; quick R taps logged `released before the hold, nothing sent`; a true two-finger press logged `press cancelled`. An 80 ms P/N/D hold still let a loosely-timed pair through, so the hold was raised to 150 ms.
- v0.5 (2026-09-22): reverse hold removed at the owner's decision, R uses the same 150 ms hold as P/N/D. Record and reasoning: `Shared/Decisions/2026-09-22-reverse-hold-same-as-other-gears.md`.
- Refused request from a physical button verified 2026-09-22 (`r` then D tap, board in N): sent, REFUSED, EXPIRED at 1500 ms, truth unchanged, hazard flash and two chirps.
- Not verified yet: not-ready and stale paths from a physical button, brightness of white and green versus red and yellow.
- Bench test 5: 12.75 mA on 3V3 (2026-09-22). Wire direct, no series resistors. (A first attempt put the meter between 3V3 and IO10 with no LED; IO10 sank ~31 mA briefly. Confirm the R LED lights before trusting that pin.)
- Tuned values: fast blink 150 ms, slow pulse 600 ms, press hold 150 ms for every gear including R (2026-09-22).
- v0.6 (2026-09-22, written, compiles clean, **not yet flashed**: the board was off USB at the time): Wi-Fi access point `BlackMoon-Shifter` and a gear selector page at `http://192.168.4.1` (`web_page.h`). Page presses hold the input "down" for 300 ms (or 80 ms in tap mode, which must send nothing) through the same debounce / hold / cancel path as a physical button and log as `web button`; N+D together from the page exercises the cancel. The page shows the raw state, press count and last press length of each physical input, the truth / panel / sim state, the sim commands as buttons, and the last 40 log lines. Per-gear `LED_ON_DUTY[4]` added for brightness balance, all 255 until the brightness question is answered. Button state machine otherwise unchanged from v0.5.
- v0.7 (2026-09-23, compiles clean, **flashed to COM7 and confirmed by banner `blackmoon_shifter_stage1 v0.7`, `[boot] AP up`**; serial-injected R request showed `confirmed P requested R` for the grace window then `confirmed R` at 493 ms; the dark-old-LED rule itself still needs a by-eye check on the faceplate): owner decision, the confirmed gear's LED goes dark the moment another gear is armed or requested, so exactly one LED is lit during a shift (old dark, new blinking, new solid). Returns solid on cancel or refusal. Render rule only; button model unchanged. Web page LED dots mirror it. Record: `Shared/Decisions/2026-09-23-confirmed-led-dark-while-requesting.md`. v0.6 was never flashed, so the board went straight from v0.5 to v0.7; verify the Wi-Fi page from a phone and the new LED rule by eye.
- 2026-09-23, physical switches on v0.7: owner sees N and D switch with a delay P and R do not have. Capture in `Output/serial-capture-2026-09-23-switches.txt` shows identical firmware timing for all four (415-460 ms to confirm, clean single sends). Diagnosis and next steps recorded as bench test 6 in `Shared/Hardware/bench-tests.md`: meter the two bare LEDs, do the white/red swap test, resistor only if over 20 mA. Open until that is done.
- 2026-09-25: the board now holds the bench relay exerciser v0.7, not this stage's sketch (root `CONTEXT.md`, `Tools/Relay-Exerciser/PRD.md`). Flash stage 1 v0.7 back and confirm the banner before the open by-eye checks above.
- Signed off by / date: —
