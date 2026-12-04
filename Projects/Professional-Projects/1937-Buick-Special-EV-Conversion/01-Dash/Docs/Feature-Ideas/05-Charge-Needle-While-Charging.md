# Idea 5: Charge needle while charging

| | |
|---|---|
| Status | Proposed 2026-12-04, for the owner. Not in the PRD |
| Touches | PRD goal 2, FR-26, FR-9, FR-24 |
| Hardware | None. Firmware only |

## The idea

While the car charges with the key off, the Charge needle shows the pack's usable charge and
rises as it fills. The other needles stay at rest, the gear needle on P (FR-24).

## Why

Modern EVs show charge progress without the key on. Today the board is awake while charging,
woken by the charge-wake wire (FR-26), but it parks every needle at rest, so the owner has to
turn the key to see how full the pack is.

## How it would work

- **Signal:** charging is message 102 `VCU_vehicleState` = 4 (charging, DBC) or the charge-wake
  input with the key off. Usable charge is message 310, byte 0 (FR-9).
- **Needle:** follows the charge at the Charge gauge's damping (FR-30).
- **End:** when charging stops, the needle eases back to rest before the board sleeps (FR-26).
- **12 V draw:** none beyond today's. The board is already awake while charging. Whether the
  X27 needs current to hold its needle between moves is to check on the bench; if it holds
  unpowered, the coils can be switched off between steps.

## Conflicts with a decision

- Goal 2: "With the car off, the dash looks original. The needles rest." A needle off its rest
  with the key off breaks that while the car charges.
- FR-26: with the key off the board parks every needle at rest.

The owner decides whether charging counts as "the car off".

## Open

- Whether the owner wants it, against goal 2.
- Whether Motor °C or Battery °C should also show while charging (pack temperature matters
  when fast charging in the cold).
- Whether the X27 holds its position unpowered, measured on the bench.
