# PowerBar

The 31-segment power and regen bar inside the long pill window (the original tach window).

**Provide:** motor power in kW (negative = regen), peak drive kW, peak regen kW, continuous kW rating, and a derate flag.

- Drive: lit segments = power ÷ peak drive kW × 31, in `amber` with `glow-amber`; leading segment `hot`.
- Regen: lit segments = |power| ÷ peak regen kW × 31, in `cyan` with `glow-cyan`, filling from the left.
- Segments 27–31 are above the continuous rating: `red-deep` unlit, `red` lit.
- Derate (controller limiting power): every lit segment `red`.
- Print: `0` at the left end and `kW` in the cap, `numeral`, `trim-yellow`.

**In DashDesign:** three image sets on the same spot — `power_00…31`, `regen_01…31`, `limit_01…31` — chosen by the sign of power and the derate flag.
