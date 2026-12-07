# Idea 1: Speed without a GPS fix

| | |
|---|---|
| Status | **Decided by the owner, 2026-12-04:** motor speed is the backup while there is no GPS fix. Moved into PRD v0.27: FR-2, FR-36, FR-28, 7.1, NFR-7, M5. Whether a GPS loss still flashes the lamp is OQ-26 |
| Touches | PRD FR-2 (decided), FR-36, FR-35 (2), NFR-7 |
| Hardware | None. Firmware only |

## The idea

While the VCU+ has no GPS fix, drive the speedometer from motor speed instead of reading 0.
GPS stays the source whenever it has a fix. When the fix comes back, the needle eases from
the motor-speed reading to the GPS reading rather than jumping.

## Why

Under FR-36 the speed needle reads 0 while the car moves without a fix: after key-on until
the receiver finds satellites, pulling out of a garage and in tunnels
(FR-36, "Known limits"). Every modern car always shows speed, and a needle on 0 at 30 MPH (48 km/h)
looks like a fault. The odometer now works (FR-5), and it also stops counting while the
speed reads 0.

## How it would work

- **Source:** Dynam message 200 `DI_state`, signal `DI_rpm`, every 100 ms (DBC), already read
  for the standing-still check (FR-36).
- **Ratio learned from GPS, not entered:** while the fix is good and the car runs steadily,
  the firmware compares road speed with motor rpm and keeps a running ratio in data flash
  (NFR-7). That holds FR-2's point that there is no tyre or gear-ratio calibration to enter:
  the car measures it. Until a ratio is learned, a starting value from the drive unit's gear
  ratio and the tyre size is used (to set).
- **Reverse:** unchanged. The needle shows 0 in R (FR-36).
- **Standing still:** unchanged. 0 rpm shows 0.
- **Warning:** FR-35 (2) flashes the lamp when GPS is lost while the motor turns. With a
  fallback, losing GPS no longer leaves the driver without speed, so that warning could be
  dropped or kept only for a long loss (open).

## Conflicts with a decision

FR-2 (owner, 2026-12-03): "The motor speed (message 200) isn't used as the speed." This idea
uses it only while there is no fix. It needs the owner to reopen that line.

## Limits

- Motor speed reads high with wheelspin and low with locked wheels, which is why GPS was
  chosen. The fallback only covers the minutes without a fix.
- The ratio drifts with tyre wear and pressure; learning it continuously from GPS follows that.

## Open

- Whether the owner accepts motor speed as a fallback (FR-2).
- How long a GPS loss must last before the lamp flashes, if at all, with the fallback in place.
- The starting ratio: the drive unit's gear ratio and the tyre's rolling circumference.
