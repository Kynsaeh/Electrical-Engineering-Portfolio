# Dash: owner's ideas and wishes

Things the owner wants kept in mind for the dash that aren't requirements yet. Each entry
records the wish in the owner's words, what it would touch, and what is still open. When
one is decided it moves into `PRD.md` (as a requirement or an open question) and the entry
here says where it went.

Dash features proposed on 2026-12-04, as opposed to the owner's own wishes, are in
[`Feature-Ideas/`](Feature-Ideas/README.md), one document each.

## Gear selector: keep the old, springy feel (owner, 2026-11-19)

**The wish.** The owner: "I would like to make the gear selector more springy so it retains
that feel, or some sort of mechanism that makes it feel old as it changes gear." The gear
selector is the lever the driver moves. In the converted car it only has to tell the VCU
which gear is wanted, so nothing in the drivetrain gives it any feel of its own. The feel has
to be built in on purpose.

**What it touches.**
- The selector is an input to the Dynam VCU+, not to the dash board. The VCU+ accepts a
  shifter as digital inputs (push buttons or switches), a CAN keypad, a generic CAN shifter
  as defined in its DBC (message 101 `VCU_shift`, signal `VCU_gearRequest`), or a custom
  one through a plugin calling `requestGear(gear)` (Quick Start Guide, "Shifter"; Plugin
  Reference Manual, `requestGear`). The VCU also inhibits gear engagement while a charging
  plug is detected and needs the brake switch for its shift lockout (Quick Start Guide).
- The dash board only shows the gear the VCU confirms (`VCU_gearActual`, PRD FR-23,
  FR-24). The selector's electronics stay off the dash board (owner, 2026-12-04; PRD
  section 2, non-goals); its harness connector has no free pin anyway.
- The feel itself is mechanical: a lever with a detent gate and a spring-loaded ball or
  roller gives the classic "click into each gear" feel; a return spring gives a springy
  lever; a short, deliberate throw with some weight makes it feel period. The position is
  then read by switches or a Hall sensor at each gate position and sent to the VCU.

**Open.**
- The owner's message ended mid-sentence ("... as it changes gear and"). Whatever follows
  goes here.
- Which lever: the car's original lever and linkage, cut down to a detent gate, or a new
  lever made to look original.
- Where the selector's electronics live, now that they're off the dash board: a small board
  of their own at the lever, or switches wired straight to the VCU+'s inputs.
- Whether this becomes its own numbered subproject once the dash is further along.

**Status.** Wish recorded. Decided so far: the electronics stay off the dash board (PRD
v0.31, non-goals). Nothing designed.
