# Black Moon shifter â€” firmware build

As of 2026-09-23. All four sketches below (three stages and one bench tool) compile clean with the settings here.

## Toolchain

| Item | Value |
| --- | --- |
| Core | arduino-esp32 **3.3.10** (TWAI v2 handle API, `ledcAttachChannel`, `rgbLedWrite`) |
| Board | *ESP32S3 Dev Module* |
| USB CDC On Boot | **Enabled** (serial is native USB, not UART0) |
| FQBN | `esp32:esp32:esp32s3:CDCOnBoot=cdc` |
| arduino-cli | `%USERPROFILE%\arduino-cli\arduino-cli.exe` (1.5.2), data in `%LOCALAPPDATA%\Arduino15` |

No external libraries. Everything is in the core.

One-time setup, if `Arduino15` is ever wiped:

```powershell
$cli = "$env:USERPROFILE\arduino-cli\arduino-cli.exe"
& $cli config add board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
& $cli core update-index
& $cli core install esp32:esp32@3.3.10
```

## Compile

`verify-all.ps1` in this folder compiles every stage sketch and the bench tool, and stops on the first error. For one sketch:

```powershell
& "$env:USERPROFILE\arduino-cli\arduino-cli.exe" compile --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc --warnings more `
  "Projects\Professional-Projects\Wingho-Concordia-II-Black-Moon-EV-Conversion\ESP32-S3-Relay-6CH\Stages\00-Sniffer\Output\blackmoon_sniffer_v0_2"
```

Upload (board on native USB, port name from `arduino-cli board list`):

```powershell
& "$env:USERPROFILE\arduino-cli\arduino-cli.exe" upload -p COM7 --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc `
  "Projects\Professional-Projects\Wingho-Concordia-II-Black-Moon-EV-Conversion\ESP32-S3-Relay-6CH\Stages\00-Sniffer\Output\blackmoon_sniffer_v0_2"
```

Confirm which firmware is on the board by its boot banner, not the filename. Every sketch prints its name, version, and a stage line that says what it will never do.

## Stages

| Stage | Sketch | Relays | CAN | Adds | Status |
| --- | --- | --- | --- | --- | --- |
| 0 | `Stages/00-Sniffer/Output/blackmoon_sniffer_v0_2` | untouched | listen-only | Bus census, `0x2F0A000` decode with change log, DG1â€“8 from `0x2F0A048`. Answers bench tests 1 and 4. | compiles |
| 1 | `Stages/01-Panel-Bench/Output/blackmoon_shifter_stage1_v0_7` | untouched | none | Buttons (arm on press, send after 150 ms held alone, second button cancels), four LEDs (no fault LED; fault = all four flash), buzzer, request/grace/confirm state machine against a **serial-driven simulated VCU**, plus a **WiFi test page** (`web_page.h`) that presses gears through the real button path and shows the physical inputs live. Confirmed gear LED goes dark while another gear is armed or requested (v0.7). Bench fixture only. RGB is magenta, never green. | compiles |
| 2 | `Stages/02-CAN-Truth/Output/blackmoon_shifter_stage2_v0_5` | untouched | listen-only | Same panel, truth from real CAN3. The stage-1 sim is deleted, not disabled. Button presses are logged as requests and go nowhere. | compiles |
| 3 | `Stages/03-Relays-Live/` | CH1â€“5 live | listen-only | Relays hold the VCU gear inputs, OTA. **Not written. Gated on bench test 2** (does the VCU hold gear when the node dies?). | not started |

## Bench tools (not stages)

| Tool | Sketch | Relays | CAN | What it is for | Status |
| --- | --- | --- | --- | --- | --- |
| Relay exerciser | `Tools/Relay-Exerciser/Output/blackmoon_relay_exerciser_v0_7` | **CH1-4 clicked, terminals must be empty** | none | Press a gear button, hear the relay click, see the relay LED and the faceplate LED. Proves relay GPIOs, active-high polarity, 25 ms break-before-make and USB supply before stage 3 meets them on the car. No VCU, no sim, no WiFi. RGB is blue. v0.2: the relay closes on the press edge, no 150 ms hold (owner request; not the stage button model). v0.3: every press logs settle time and bounce count, every release logs held time. v0.4: **Park closes CH1 and CH2 together** (owner request, bench demo only; in the car those are the VCU Park and Reverse inputs, so stage 3 does not take this map). v0.5: diagnostics-only fix, release chatter no longer corrupts the next settle-time log. v0.6: **Park closes CH1 and CH3 (the Neutral relay) together** instead of CH1 and CH2 (owner correction, bench demo only; stage 3 does not take this map). v0.7: **silent**, the chirp on relay close and the `b` command are removed and GPIO 21 is held LOW (owner request). Spec `Tools/Relay-Exerciser/PRD.md`, governed by `Shared/Decisions/2026-09-23-relay-exerciser-bench-only.md`. Flash stage 1 v0.7 back when done. | v0.1 ran on the bench 2026-09-23 (bench test 7); v0.7 on the board 2026-09-25, banner confirmed |

Rules carried by every sketch: the shifter requests and the VCU decides; a gear LED is solid only when `Drive_Mode_State` confirms it; no `0x2F0A000` for 3 s means unknown (all four pulse), never last-known; TWAI is `LISTEN_ONLY`; gear numbering is VCU native 0=P 1=R 2=N 3=D.

## Serial commands

Sniffer: `b` bus census and load, `g` gear census (P vs N answer), `d` raw bit dump, `c` clear, `p` toggle periodic status, `h` help.

Stage 1: `r` refuse next, `s` toggle Start_Safe, `t` toggle truth alive, `l` cycle latency 100/400/1200, `P R N D` force sim gear, `1 2 3 4` inject request, `b` buzzer, `?` state, `h` help. The same letters work from the web page.

## Stage 1 WiFi test page

The stage 1 sketch brings up an access point, SSID `BlackMoon-Shifter`, password `blackmoon`, and serves one page at `http://192.168.4.1`. No internet, no external assets. Endpoints: `/` page, `/state` JSON, `/log?since=N` JSON, `/press?g=P&ms=300` (`g=ND` for two gears together), `/cmd?c=r`. A press from the page holds the input "down" for the given time inside `pollButtons()`, so it passes through the same debounce, hold and cancel logic as a real switch and logs as `web button`. The page polls `/state` four times a second. The module is an ESP32-S3-WROOM-1U: **fit the external antenna** or the access point reaches centimetres. The page is a bench fixture like the sim and does not exist in stage 2.

Stage 2: `d` raw bit dump, `b` buzzer, `?` state, `h` help.

Relay exerciser: `?` help, `s` status (written and read-back level per relay pin), `x` release all, `1 2 3 4` close CH1-4 through break-before-make, `c` cycle P R N D release at one second each. No `b` since v0.7 (the tool is silent).

## Things to check on first hardware run

- Buzzer on GPIO 21 is driven as plain PWM at 2 kHz, 50% duty. If it is an active buzzer it will still sound. If the tone is wrong, change `PWM_FREQ` (it is shared by the LED channels on purpose so no attach re-times another channel).
- `LED_ON_DUTY` 255 and `LED_PULSE_MAX_DUTY` 80: bench test 5 gave 12.75 mA direct, so 255 is fine; tune the pulse by eye.
- `PRESS_HOLD_MS` 150 and `REVERSE_HOLD_MS` 150 (same by decision, see `Shared/Decisions/2026-09-22-reverse-hold-same-as-other-gears.md`), `BLINK_FAST_MS` 150, `PULSE_PERIOD_MS` 600: chosen by feel on the real faceplate 2026-09-22.
- `GATE_ON_START_SAFE` 1 refuses a D or R press locally when the VCU reports `Start_Safe` = 0. Set to 0 to always forward the request and let the VCU refuse.

## Design notes that are not in the handoff

- LED and buzzer rendering runs in a FreeRTOS task from stage 1 onward, not `loop()`, so adding OTA later cannot freeze a blink into a fake solid.
- Truth is written only by the CAN task (stage 2) or the sim (stage 1), and read by logic under a spinlock. The state machine above it is byte-for-byte identical between the two stages, which is the point of stage 1.
- Stage 2 keeps no request-injection command. Requests come from the physical buttons only, so nothing in that file needs deleting before it becomes the base for stage 3.
