# ModeReadout

The multi-function MODE window: one value, picked from the stacked legends.

**Provide:** the active item, its value and unit, and a MODE button input.

| Legend | Shows | Unit | Ghost | Caution (value turns `red`) |
| --- | --- | --- | --- | --- |
| RANGE | Estimated miles left | MI | 888 | under 30 |
| PACK | HV pack voltage | V | 888 | below the pack's low-voltage cutoff + 5% |
| CELL | Highest cell temperature | °F | 888 | 113 °F (45 °C) and above |
| MOTOR | Motor temperature | °F | 888 | the inverter's derate threshold |
| 12V | Auxiliary battery | V | 88.8 | under 12.0 |

- Value in `readout` (48px), `amber`, right-aligned x 660, baseline 246, over its ghost. Unit in `unit`, `amber-dim`.
- Legends right-aligned 12px inside the slanted edge every 26px (y 190–294). Active one gets a 6px `amber` pip.
- Thresholds above are placeholders: set them from the battery and inverter specs.

## RANGE — miles left

```
energy_left_kWh = SOC % ÷ 100 × usable_pack_kWh
wh_per_mile     = Wh used ÷ miles driven, over the last 25 mi   (regen already netted in)
miles_left      = energy_left_kWh × 1000 ÷ wh_per_mile − RESERVE_MI   (floor 0, round down)
```

- `usable_pack_kWh`: the pack's usable capacity, not nameplate. `RESERVE_MI` default 10.
- No energy-used channel from the BMS? Use a fixed `wh_per_mile` measured on a few drives.
- Smooth SOC over 30 s; let RANGE rise only when charging.
- Under 30 mi (48 km): `red`. Under 10 mi (16 km): `AlarmPage` with `LOW CHARGE` / `RANGE 9 MI`.

Worked example (40 kWh usable, 300 Wh/mi (186 Wh/km), reserve 10): at 78% → 31.2 kWh × 1000 ÷ 300 = 104 − 10 = **94 MI**.
