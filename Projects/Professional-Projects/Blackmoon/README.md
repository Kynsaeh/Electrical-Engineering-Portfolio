# Black Moon — PRND Shifter Node (ESP32-S3-Relay-6CH)

Electric Supercar · Wingho Concordia II EV conversion · AEM VCU275

A gear selector for a direct-drive EV. Four buttons request P/R/N/D, relays hold +12 V onto the VCU's gear inputs, and the ESP32 lights the LED for whatever gear the VCU *confirms* over CAN3. **The shifter requests, the VCU decides.**

## Find what you need

| I want to… | Go to |
| --- | --- |
| Understand the whole project in 10 minutes | `shared/handoff/BlackMoon-Shifter-Engineering-Handoff-2026-09-22.md` |
| Look up a detail (part numbers, CAN IDs, decisions, why X was rejected) | `shared/handoff/BlackMoon-Project-Reference-2026-09-22.md` |
| Know what the firmware may and may not do | `CLAUDE.md` |
| Know which stage we are on and what gates the next one | `CONTEXT.md` |
| Flash or test the current code | `stages/<stage>/CONTEXT.md`, then that stage's `output/` |
| Wire the board, buttons, LEDs, relays | `shared/hardware/pin-map.md` |
| Decode the VCU CAN frame | `shared/hardware/can3-decode.md` |
| Know what each LED / buzzer pattern means | `shared/hardware/led-behavior.md` |
| Run or record a bench test | `shared/hardware/bench-tests.md` |
| Set up the Arduino IDE or arduino-cli | `_config/build.md`, then `setup/firmware-build.md` |
| Compile every sketch in one go | `setup/verify-all.ps1` |
| See the questions nobody has answered yet | `setup/questionnaire.md` |
| Borrow from the Range Rover (SKI) code | `shared/ski-reference/` |

## Folder structure

This project uses the Interpretable Context Methodology (Van Clief and McDermott, 2026): numbered folders are workflow stages in execution order. Each stage has a `CONTEXT.md` contract, a `references/` folder for its inputs, and an `output/` folder for what it produces. The output of one stage is the input of the next. Nothing moves to the next stage until a human has reviewed it and signed off in that stage's `CONTEXT.md`.

```
Blackmoon/
  README.md                 <- you are here (map)
  CLAUDE.md                 <- Layer 0: identity and non-negotiable rules
  CONTEXT.md                <- Layer 1: routing. Current stage, gates, how to advance
  stages/
    00-sniffer/             <- listen-only bus census, answers bench test 1
    01-panel-bench/         <- buttons, LEDs, buzzer with a simulated VCU
    02-can-truth/           <- real CAN truth replaces the simulation
    03-relays-live/         <- relays drive the VCU, OTA added (gated on bench test 2)
      CONTEXT.md            <- Layer 2: stage contract (inputs, process, outputs, gate, status)
      references/           <- Layer 3: inputs this stage needs
      output/               <- Layer 4: the sketch and test records this stage produces
  shared/                   <- Layer 3: cross-stage reference
    handoff/                <- the two source documents (copies; originals on the NAS)
    hardware/               <- pin map, CAN decode, LED behavior, bench tests
    ski-reference/          <- Range Rover code this project borrows from
  _config/                  <- build settings and house rules
  setup/
    questionnaire.md        <- open questions a human must answer
    firmware-build.md       <- arduino-cli toolchain, compile and upload commands
    verify-all.ps1          <- compiles every stage sketch, stops on first error
```

Arduino sketches live in `stages/<stage>/output/<sketch_name>/<sketch_name>.ino`. The folder name must match the file name or the Arduino IDE will not open it.

Originals of the handoff documents live on the NAS at `\\ESC-NAS\Electric Supercar Shared\Vehicles\Black Moon\01 - ESP32-S3-Relay-6CH (Code)\`.
