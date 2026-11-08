# AlarmPage

The full-screen alarm that replaces the strip for an EV fault, keeping the panel's silhouette.

**Provide:** the fault (system + reading), what the car is doing about it, and the MODE button to acknowledge.

- Strip outline filled `red-deep`, stroked `red` at `stroke-trim`.
- `WARNING` (or `CRITICAL` for isolation faults) in `alarm-title`, `red`.
- Line 1 in `alarm-body`, `hot`: `CELL TEMP 131 °F`, `ISOLATION FAULT`, `MOTOR TEMP 302 °F`, `LOW CHARGE · RANGE 9 MI`, `12V LOW 11.2 V`.
- Line 2 in `amber`: the consequence, e.g. `POWER LIMITED · PULL OVER SAFELY`.
- Below the strip: speed and `PRESS MODE TO ACKNOWLEDGE` in `unit`, `amber-dim`.
- Flash the fill at 2 Hz for 3 s, then hold.
