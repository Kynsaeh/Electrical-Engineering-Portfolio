# Idea 4: Fault codes on the needles

| | |
|---|---|
| Status | Proposed 2026-12-04, for the owner. Not in the PRD |
| Touches | PRD NFR-8, FR-34, 7.2 (USB service port) |
| Hardware | None. Firmware only |

## The idea

A hidden service mode in which the needles show what the lamp last flashed for, so the stored
warning can be read with the cluster in the car. A driver never sees it by accident.

## Why

The diagnostics log (NFR-8) and the reason the lamp is flashing (FR-34) are only on the USB
service port, which is reached with the cluster out (7.2). After a warning on the road, the
owner or a mechanic can't find out what it was without taking the cluster out. Every modern
car can be read without taking the dash apart.

## How it would work

- **Entry:** a sequence nobody does by accident, with the car parked: key on, gear P, motor at
  0 rpm, then the high beam switched on and off three times within 5 s (proposed). The
  high-beam input is already read (FR-25).
- **Showing a code:** each warning gets a number. The Charge needle points at it on a fixed
  scale (for example E = 1, ½ = 3, F = 5), or the gear needle steps out the number and returns
  to P, once per digit. Several stored warnings are shown one after another.
- **Exit:** any gear but P, the motor turning, key off, or after a minute. The needles then
  return to live readings.
- **Clearing:** read only. Clearing the log stays on the USB port.

## Conflicts with a decision

None. The USB port stays the full diagnostics path (NFR-8). This only reads the latest
warnings.

## Open

- The entry sequence, once the light switch and high-beam switch are known.
- How codes are shown: needle positions or counted steps.
- The code list: FR-35's four warnings, plus any from idea 3.
