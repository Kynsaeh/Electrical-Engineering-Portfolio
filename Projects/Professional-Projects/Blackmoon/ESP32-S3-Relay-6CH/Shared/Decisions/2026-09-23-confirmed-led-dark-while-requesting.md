# Decision: The confirmed gear's LED goes dark while another gear is requested

**Date:** 2026-09-23
**Decided by:** project owner, at the bench after stage 1 v0.6
**Status:** accepted, in firmware from stage 1 v0.7 and stage 2 v0.5 onward
**Supersedes:** the "one LED solid, one LED blinking" picture in `Shared/Hardware/led-behavior.md` and the stage 1 render rule from v0.1 to v0.6

## What was decided

When a gear button is pressed, the LED of the currently confirmed gear turns
off at once. The new gear's LED blinks from the press, through the hold, and
through the grace window, exactly as before. When the VCU confirms the new
gear, its LED goes solid. Exactly one LED is lit at a time during a normal
shift: the old one dark, the new one blinking, then the new one solid.

If the press is cancelled (second button, early release) or the request is
refused or expires, the confirmed gear's LED returns solid, after the hazard
flash where one applies. Pressing the gear that is already confirmed changes
nothing, as before.

## What the original design said

The confirmed gear stayed solid while the requested gear blinked beside it,
so the panel always showed the VCU's current gear even mid-shift.

## Why it was changed

The owner wants the panel to read as a single moving indicator: press, the old
gear disappears, the new gear blinks, the new gear settles. Two lit LEDs
during a shift read as ambiguous on the real faceplate.

## What it costs

For up to about 1.7 s (150 ms hold plus 1.5 s grace) the panel does not show
the gear the VCU is actually in. During that window the blinking LED still
says "not confirmed" and nothing is solid, so rule 2 (never solid unless
confirmed) holds. A refusal ends with the hazard flash and the real gear
back solid, so the driver is never left believing a shift happened.

## What it does not change

- Solid still means confirmed and nothing else ever looks solid.
- Stale truth still pulses all four. Faults still flash all four.
- The button model (arm on press, 150 ms held alone, second button cancels)
  is untouched. Only the render rule changed: `confirmedGear` is drawn dark
  whenever `armedGear` or `requestedGear` is set.

## How to reverse this decision

Remove the `!changing` condition from the confirmed-gear line in
`renderTask()` in both the stage 1 and stage 2 sketches, bump both versions,
and add a note here with the date and reason.
