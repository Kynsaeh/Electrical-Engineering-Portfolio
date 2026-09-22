# Decision: Reverse uses the same press hold as P, N and D

**Date:** 2026-09-22
**Decided by:** project owner, on the bench during stage 1 button tests
**Status:** accepted, in firmware from stage 1 v0.5 onward
**Supersedes:** rule 8 as originally written ("Reverse requires a 600 ms hold") and the
`REVERSE_HOLD_MS = 600` values in `shared/handoff/`

## What was decided

Every gear button, including R, sends its request after the same short hold
(`PRESS_HOLD_MS`, 150 ms at the time of writing). There is no longer a separate,
longer hold for reverse. `REVERSE_HOLD_MS` is set equal to `PRESS_HOLD_MS` and
stays as a named constant so the two can be split again with a one-line change.

## What the original design said

The engineering handoff listed "Reverse is harder to request than the other
gears (hold-to-engage)" as a design principle, with a 600 ms hold and a note to
tune the value by feel on the faceplate. The reasoning was that reverse is the
gear where an accidental press does the most damage, so it should take a
deliberate act, the way a manual car makes you lift a collar for reverse.

## Why it was changed

1. **The driver expects every button to respond the same way.** On the bench,
   R feeling different from P, N and D read as inconsistent, not as a safety
   feature. The owner wants one behaviour for the whole panel.
2. **The VCU is the authority anyway** (rule 1). The AEM VCU275 decides whether
   to accept a reverse request and can refuse it on speed or state. The node's
   hold was a second guard in front of the real one, not the real one.
3. **The v0.4 button model already provides a deliberate act.** Every press is
   armed on contact and only sent if it is held alone for the hold time; a
   second button or an early release cancels it. That removes the "brushed
   the button" case for every gear, which was the case the 600 ms hold was
   meant to catch for R.

## What still protects reverse

- Rule 1: the VCU may refuse the request. Nothing the node does is authoritative.
- Rule 7: any speed gate in the node fails safe when speed is unknown.
- The arm-and-hold press model: a request needs a single button held alone for
  the full hold time.
- Rule 2: the R LED never lights solid until the VCU confirms R.

## What it does not change

- Rule 8 still exists, reworded: reverse is requested the same way as the other
  gears, and this file is the record of why.
- The handoff documents in `shared/handoff/` keep their original text. They are
  the source record; this decision overrides them on this one point.

## How to reverse this decision

Set `REVERSE_HOLD_MS` back to a larger value in the current stage sketch, bump
the version, restore the wording of rule 8 in `CLAUDE.md`, and add a note here
with the date and reason.
