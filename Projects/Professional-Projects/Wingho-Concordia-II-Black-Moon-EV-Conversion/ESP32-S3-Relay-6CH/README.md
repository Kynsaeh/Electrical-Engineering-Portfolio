# Black Moon — PRND Shifter Node (ESP32-S3-Relay-6CH)

Electric Supercar · Wingho Concordia II EV conversion · AEM VCU275

A gear selector for a direct-drive EV. Four buttons request P/R/N/D, relays hold +12 V onto the VCU's gear inputs, and the ESP32 lights the LED for whatever gear the VCU *confirms* over CAN3. **The shifter requests, the VCU decides.**

**Status:** on the bench; no stage is signed off yet. Stage 1 (panel) is at v0.7, flashed and banner-confirmed 2026-09-23; the stage 0 sniffer listened on an idle bus; stage 3 (relays live) waits on bench test 2. Since 2026-09-25 the board holds the relay exerciser v0.7 (silent, terminals empty), and the car harness is at Rev B (`Shared/Hardware/Harness/`). `CONTEXT.md` has the details and the gates.

## Find what you need

| I want to… | Go to |
| --- | --- |
| Understand the whole project in 10 minutes | `Shared/Handoff/BlackMoon-Shifter-Engineering-Handoff-2026-09-22.md` |
| Look up a detail (part numbers, CAN IDs, decisions, why X was rejected) | `Shared/Handoff/BlackMoon-Project-Reference-2026-09-22.md` |
| Know what the firmware may and may not do | `CLAUDE.md` |
| Know why a behaviour differs from the handoff documents | `Shared/Decisions/` (one dated file per decision) |
| Know which stage we are on and what gates the next one | `CONTEXT.md` |
| Flash or test the current code | `Stages/<stage>/CONTEXT.md`, then that stage's `Output/` |
| Wire the board, buttons, LEDs, relays | `Shared/Hardware/pin-map.md` |
| Find a header pin on the physical board | `Shared/Hardware/board-header-pinout.md` and the three `ESP32-S3-Relay-6CH-*.png` images beside it |
| Build the car harness in RapidHarness | `Shared/Hardware/Harness/README.md`, one ICD CSV per Device plus the wire list |
| Test the panel from a phone without the switches | stage 1 sketch, `web_page.h`; join WiFi `BlackMoon-Shifter`, open `http://192.168.4.1` (see `Setup/firmware-build.md`) |
| Build the stage 1 bench (faceplate on a breadboard) | `Stages/01-Panel-Bench/References/bench-wiring-guide.md`, then `bench-breadboard-v2.md` beside it for the rebuilt layout |
| Pick up where the last session stopped | `Handoffs/` (one dated file per session, newest wins) |
| Click the relays on the bench with nothing on the terminals | `Tools/Relay-Exerciser/PRD.md` (spec) and `Tools/Relay-Exerciser/Output/blackmoon_relay_exerciser_v0_7/` (sketch; v0.1 ran 2026-09-23, bench test 7; v0.2 fires on the press edge; v0.3 adds switch diagnostics; v0.4 Park closes CH1+CH2, bench demo only; v0.5 diagnostics fix; v0.6 Park closes CH1+CH3, the Neutral relay, bench demo only; v0.7 silent, no buzzer), governed by `Shared/Decisions/2026-09-23-relay-exerciser-bench-only.md` |
| Decode the VCU CAN frame | `Shared/Hardware/can3-decode.md` |
| Know what each LED / buzzer pattern means | `Shared/Hardware/led-behavior.md` |
| Run or record a bench test | `Shared/Hardware/bench-tests.md` |
| Set up the Arduino IDE or arduino-cli | `Config/build.md`, then `Setup/firmware-build.md` |
| Compile every sketch in one go | `Setup/verify-all.ps1` |
| See the questions nobody has answered yet | `Setup/questionnaire.md` |
| Borrow from the Range Rover (SKI) code | `Shared/SKI-Reference/` |

## Folder structure

This project uses the Interpretable Context Methodology (Van Clief and McDermott, 2026): numbered folders are workflow stages in execution order. Each stage has a `CONTEXT.md` contract, a `References/` folder for its inputs, and an `Output/` folder for what it produces. The output of one stage is the input of the next. Nothing moves to the next stage until a human has reviewed it and signed off in that stage's `CONTEXT.md`.

```
ESP32-S3-Relay-6CH/
  README.md                 <- you are here (map)
  CLAUDE.md                 <- Layer 0: identity and non-negotiable rules
  CONTEXT.md                <- Layer 1: routing. Current stage, gates, how to advance
  Stages/
    00-Sniffer/             <- listen-only bus census, answers bench test 1
    01-Panel-Bench/         <- buttons, LEDs, buzzer with a simulated VCU
    02-CAN-Truth/           <- real CAN truth replaces the simulation
    03-Relays-Live/         <- relays drive the VCU, OTA added (gated on bench test 2)
      CONTEXT.md            <- Layer 2: stage contract (inputs, process, outputs, gate, status)
      References/           <- Layer 3: inputs this stage needs
      Output/               <- Layer 4: the sketch and test records this stage produces
  Handoffs/                 <- dated session handoffs: bench state, what is done, where to pick up
  Tools/                    <- bench tools that are not stages (Relay-Exerciser: PRD and its sketch under Output/)
  Shared/                   <- Layer 3: cross-stage reference
    Handoff/                <- the two source documents (copies; originals on the NAS)
    Decisions/              <- dated records of decisions that override the handoff documents
    Hardware/               <- pin map, header pinout + board images, schematic, CAN decode, LED behavior, bench tests, RapidHarness ICDs in Harness/
    SKI-Reference/          <- Range Rover code this project borrows from
  Config/                   <- build settings and house rules
  Setup/
    questionnaire.md        <- open questions a human must answer
    firmware-build.md       <- arduino-cli toolchain, compile and upload commands
    verify-all.ps1          <- compiles every stage sketch, stops on first error
```

Arduino sketches live in `Stages/<stage>/Output/<sketch_name>/<sketch_name>.ino`. The folder name must match the file name or the Arduino IDE will not open it. A sketch folder may carry a header beside the `.ino` (stage 1 has `web_page.h` for the WiFi test page); arduino-cli compiles it in.

## Working on the code

- **One current sketch per stage.** Each new version is a complete file in a new folder (`_v0_5` -> `_v0_6`), with the version bumped in the filename and in the `FW_VERSION` banner together. Once a version is committed, the older folder is deleted; git history keeps it. A stage's `CONTEXT.md` names the current folder.
- **Confirm what is on the board by its boot banner** over serial at 115200, never by the folder you think you flashed.
- **Stage 1 and stage 2 share the panel logic.** A change to buttons, LEDs, buzzer, or the request state machine is made in both sketches in the same session, so they never drift. Stage 2 is stage 1 with the simulated VCU deleted and CAN truth in its place.
- **Before changing a behaviour, check `Shared/Decisions/`.** If a decision covers it, the change is a new decision file, not a silent edit.
- **Record results, not intentions.** What was verified on hardware goes in the stage `CONTEXT.md` Status block, dated. What could not be verified is listed there too.
- Compile everything with `Setup/verify-all.ps1` before flashing; upload steps are in `Setup/firmware-build.md`.

Originals of the handoff documents live on the NAS at `\\ESC-NAS\Electric Supercar Shared\Vehicles\Black Moon\01 - ESP32-S3-Relay-6CH (Code)\`.
