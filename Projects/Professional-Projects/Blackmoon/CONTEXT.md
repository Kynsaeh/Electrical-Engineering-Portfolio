# Routing — where the project is and how it moves

**Current stage:** `stages/00-sniffer` and `stages/01-panel-bench` (both sketches compile clean as of 2026-09-22, neither run on hardware yet)
**Written ahead:** `stages/02-can-truth` sketch exists but cannot be signed off until 00 and 01 are
**Blocked stage:** `stages/03-relays-live`, blocked on bench test 2

## Stage sequence

| Stage | Folder | Adds | Relays | CAN | Enter when | Exit when |
| --- | --- | --- | --- | --- | --- | --- |
| 0 | `00-sniffer` | Bus census, `0x2F0A000` decode, DG input states | Never touched | Listen-only | Board and transceiver wired to CAN3 | Bench tests 1 and 4 recorded |
| 1 | `01-panel-bench` | Buttons, LEDs, buzzer, simulated VCU | Never touched | None | Faceplate harness built | Every LED and buzzer pattern verified by eye |
| 2 | `02-can-truth` | Real CAN truth replaces the sim (sim deleted) | Never touched | Listen-only | Stages 0 and 1 signed off | LEDs track the real VCU selector; stale and refuse paths verified |
| 3 | `03-relays-live` | Relays drive VCU gear inputs; OTA | CH1–5 live | Listen-only | **Bench test 2 answers "VCU holds gear"** and Tony has assigned VCU input pins | Wheels-up drive test signed off |

Stages 0 and 1 are independent and can run in parallel: 0 needs the bus and no faceplate, 1 needs the faceplate and no bus.

If bench test 2 answers "gear drops when the node dies", Stage 3 is replaced by keypad emulation (Blink PKP-2400 on CAN3, `0x18EFFF21` at 10 Hz) and the relay board becomes park-brake only. That is a new stage plan, not a patch to this one.

## How to advance

1. Open the current stage's `CONTEXT.md`. Do what **Process** says using what is in `references/` and `shared/`.
2. Put the sketch and any test records in that stage's `output/`.
3. Fill in **Status** at the bottom of the stage `CONTEXT.md`: what was built, what was verified, what was not.
4. A human reviews the output and writes **Signed off by / date** in Status. Only then update **Current stage** above.

## Where things are

- Rules: `CLAUDE.md`
- Source documents: `shared/handoff/`
- Decisions that override the source documents: `shared/decisions/` (one file per decision, dated)
- Hardware facts (pins, CAN decode, LED patterns, bench tests): `shared/hardware/`
- Range Rover reference code: `shared/ski-reference/`
- Build settings: `_config/build.md`
- Open questions: `setup/questionnaire.md`
