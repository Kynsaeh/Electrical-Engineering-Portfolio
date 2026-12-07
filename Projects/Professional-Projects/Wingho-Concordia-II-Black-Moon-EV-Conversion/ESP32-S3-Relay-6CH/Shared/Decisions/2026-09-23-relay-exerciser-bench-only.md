# Decision: A bench-only relay exerciser may energize CH1 to CH4 before stage 3

**Date:** 2026-09-23
**Decided by:** project owner, at the bench, after being told the relays may be programmed
**Status:** accepted for the bench tool only. Sketch v0.1 written, compiled and run on the bench 2026-09-23 (bench test 7); stage 1 v0.7 flashed back afterwards per condition 4. See the PRD.
**Narrows:** rule 6 in `CLAUDE.md` ("Relays are untouched until Stage 3, and Stage 3 is not written until bench test 2 has an answer")
**Spec:** `Tools/Relay-Exerciser/PRD.md`

## What was decided

A separate sketch, `blackmoon_relay_exerciser`, living under `Tools/Relay-Exerciser/`
and not under any stage, may drive the four gear relays CH1 to CH4 from the
faceplate buttons on the bench, **with every relay screw terminal empty**. It
proves the relay pins, the active-high polarity, break-before-make, USB supply
behaviour, and the button-to-click feel. It has no CAN, no VCU (real or
simulated), no Wi-Fi, no grace or confirm logic, and never touches CH5 or CH6.

## What rule 6 still means

- Stage 3 is still not written until bench test 2 has an answer and the calibration lead has
  assigned the VCU input pins. This tool does not lift that gate.
- No stage sketch (0, 1, 2) gains any relay code. Stage 2 stays "relays untouched".
- The exerciser is not a draft of stage 3 and is not copied into it. Stage 3
  starts from its own `CONTEXT.md` and the Build A reference, and takes only the
  measured facts (pin map, polarity, BBM) from this tool.

## Why it was accepted

- With nothing on the terminals, a relay closure is a click and an LED. The
  hazard rule 6 guards against is 12 V reaching a VCU gear input from
  unreviewed firmware, and that cannot happen with the terminals empty.
- Stages 0 and 1 are waiting on hardware the bench does not have today (a CAN
  adapter, the car). The relay pins, polarity and supply questions can be
  answered now and would otherwise be met for the first time on the car.
- The owner asked for it: press a switch, hear the click, see the relay LED
  and the faceplate LED.

## What it costs

- Rule 6 now has an exception that a future reader has to know about. This
  file and a pointer in `CLAUDE.md` are that knowledge.
- The exerciser lights a faceplate LED solid when its relay is energized, with
  no VCU to confirm anything. Inside the tool that is honest (the sketch knows
  its own pin level) but it is not the rule 2 meaning of "solid". The banner
  says so.

## Conditions

1. Relay terminals empty whenever this sketch is on the board. Written in the
   banner and the file header.
2. CH5 and CH6 never configured.
3. Not listed as current firmware in any stage `CONTEXT.md`.
4. ~~After the acceptance tests, stage 1 v0.7 is flashed back so the board does
   not sit on a relay-driving sketch.~~ **Overruled by the owner 2026-09-23** after
   the tests passed: the exerciser may stay on the board between bench sessions
   so the relays can be clicked on demand. Condition 1 (terminals empty) carries
   the whole safety case while it is there. Flash a stage sketch back before any
   stage work, and confirm by banner which one is running before wiring anything
   to a relay terminal.

## How to reverse this decision

Delete `Tools/Relay-Exerciser/`, remove its line from `Setup/verify-all.ps1`
and `Setup/firmware-build.md`, remove the pointer from rule 6 in `CLAUDE.md`,
and add a note here with the date and reason.
