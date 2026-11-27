# Routing — where the project is and how it moves

**Current stage:** `Stages/00-Sniffer` and `Stages/01-Panel-Bench` (both compile clean; stage 1 run and verified by eye on the bench 2026-09-22, sniffer flashed on an idle bus 2026-09-23; neither signed off, see each stage's Status)
**Written ahead:** `Stages/02-CAN-Truth` sketch exists but cannot be signed off until 00 and 01 are
**Blocked stage:** `Stages/03-Relays-Live`, blocked on bench test 2
**Bench tool, not a stage:** `Tools/Relay-Exerciser` (PRD and sketch written and run on the bench 2026-09-23; results in bench test 7; current sketch v0.7, silent with no buzzer, whose Park-closes-two-relays map (CH1+CH3) is a bench demo and not the car map). On the board since 2026-09-25, banner confirmed; the owner lets it stay there between bench sessions (decision condition 4 overruled). Clicks CH1–4 with the terminals empty. Does not lift the stage 3 gate; see `Shared/Decisions/2026-09-23-relay-exerciser-bench-only.md`.

## Stage sequence

| Stage | Folder | Adds | Relays | CAN | Enter when | Exit when |
| --- | --- | --- | --- | --- | --- | --- |
| 0 | `00-Sniffer` | Bus census, `0x2F0A000` decode, DG input states | Never touched | Listen-only | Board and transceiver wired to CAN3 | Bench tests 1 and 4 recorded |
| 1 | `01-Panel-Bench` | Buttons, LEDs, buzzer, simulated VCU | Never touched | None | Faceplate harness built | Every LED and buzzer pattern verified by eye |
| 2 | `02-CAN-Truth` | Real CAN truth replaces the sim (sim deleted) | Never touched | Listen-only | Stages 0 and 1 signed off | LEDs track the real VCU selector; stale and refuse paths verified |
| 3 | `03-Relays-Live` | Relays drive VCU gear inputs; OTA | CH1–5 live | Listen-only | **Bench test 2 answers "VCU holds gear"** and Tony has assigned VCU input pins | Wheels-up drive test signed off |

Stages 0 and 1 are independent and can run in parallel: 0 needs the bus and no faceplate, 1 needs the faceplate and no bus.

If bench test 2 answers "gear drops when the node dies", Stage 3 is replaced by keypad emulation (Blink PKP-2400 on CAN3, `0x18EFFF21` at 10 Hz) and the relay board becomes park-brake only. That is a new stage plan, not a patch to this one.

## How to advance

1. Open the current stage's `CONTEXT.md`. Do what **Process** says using what is in `References/` and `Shared/`.
2. Put the sketch and any test records in that stage's `Output/`.
3. Fill in **Status** at the bottom of the stage `CONTEXT.md`: what was built, what was verified, what was not.
4. A human reviews the output and writes **Signed off by / date** in Status. Only then update **Current stage** above.

## Where things are

- Rules: `CLAUDE.md`
- Source documents: `Shared/Handoff/`
- Decisions that override the source documents: `Shared/Decisions/` (one file per decision, dated)
- Hardware facts (pins, CAN decode, LED patterns, bench tests): `Shared/Hardware/`
- Range Rover reference code: `Shared/SKI-Reference/`
- Build settings: `Config/build.md`
- Open questions: `Setup/questionnaire.md`
