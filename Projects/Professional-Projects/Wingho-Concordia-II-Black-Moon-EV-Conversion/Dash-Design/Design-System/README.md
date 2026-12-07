# Black Moon dash design system

Graphics for the dash of the Black Moon car **converted to an electric drivetrain**, recreating its original instrument panel on an **AEM CD-7 / CD-7L** (7-inch, 178 mm diagonal, 800 × 480). The panel keeps its 1986 look — matte black face, **yellow outlined windows**, **red-orange legends**, amber segment readouts — but every window now shows what an EV driver needs: speed and gear, power and regen, state of charge, HV ready, and range. The strip is letterboxed on black.

## The panel, left to right

| Window | Shape | Printed legend | What lights inside |
| --- | --- | --- | --- |
| MPH | Full height; left end slanted "/" | `MPH` top-left | Speed (three digits) and the gear selector `P R N D` top-right |
| Power | Long pill, two pinched waists, round right cap | `0` at the left end, `kW` in the cap | 31-segment bar: drive power in amber, regen in cyan, power limit in red |
| Charge | Under the power bar | `CHARGE` top-left | 10-step state-of-charge bar and the percent |
| HV | Small box under the cap | `HV` | `READY` when the high-voltage system is live |
| MODE | Full height; right end slanted "\" | `MODE` + button; `RANGE`, `PACK`, `CELL`, `MOTOR`, `12V` stacked down the edge | One value chosen by MODE |

## Principles

- **Print is static, light is live.** Outlines (`trim-yellow`) and legends (`legend-red`) never move or glow. Only readings light.
- **Amber drives, cyan charges, red demands.** `amber` for power going out and normal readings; `cyan` for energy coming in (regen, charging) and READY; `red` for limits and faults only.
- **Black is the panel.** The strip sits at y 160–320; above and below stay `void`.
- **Same outline everywhere.** `stroke-trim` 4px, `radius-window` corners, round joins.

## Content fundamentals

- Legends UPPERCASE, short: `CHARGE`, `HV`, `RANGE`, `PACK`, `CELL`, `MOTOR`, `12V`.
- Units after values in `unit`, `amber-dim`: `78 %`, `186 MI`, `352 V`, `88 °F`, `13.8 V`.
- Alarm text names the system, then the reading: `CELL TEMP 131 °F`, `ISOLATION FAULT`, `12V LOW 11.2 V`. Then the instruction: `POWER LIMITED · PULL OVER SAFELY`.

## Readouts

- **Speed:** `speed-strip`, `amber` over a `888` ghost. **Gear:** `prnd`, active letter `amber`, others `amber-ghost`. In `R`, the speed stays visible.
- **Power bar:** each segment is a share of the motor's peak kW. Driving fills from the left in `amber`, leading segment `hot`. Regen fills from the left in `cyan` instead (scaled to peak regen kW). The last five segments light `red` above the continuous-power rating; when the controller derates, every lit segment goes `red`.
- **Charge:** 10 segments (10% each) plus the percent in `readout-sm`. Both turn `red` under 20%. While plugged in and charging, the lit segments are `cyan`.
- **HV READY:** `status`, `cyan` with `glow-cyan` when the contactors are closed and the car will move; `amber-ghost` otherwise.
- **MODE:** RANGE (MI), PACK (V), CELL (highest cell temp, °F), MOTOR (°F), 12V (V). Active legend gets an `amber` pip. Full rules in `ModeReadout`.

## Colour

| Role | Token |
| --- | --- |
| Panel face / screen | `void` |
| Printed outlines, scale | `trim-yellow` |
| Printed legends | `legend-red` |
| Lit reading, drive power | `amber` |
| Lit unit | `amber-dim` |
| Unlit segment / ghost | `amber-ghost` |
| Regen, charging, READY | `cyan` |
| Limit, low, fault | `red` / `red-deep` |
| Leading segment, alarm text | `hot` |

Contrast on `void`: `trim-yellow` 11.0:1, `legend-red` 6.8:1, `amber` 11.5:1, `cyan` 13.4:1, `red` 5.9:1, `amber-dim` 5.8:1. Amber vs cyan differ in hue and the bar's direction of meaning is also carried by the READY/charging state, so drive and regen stay distinguishable.

## Geometry on the 800 × 480 canvas (strip at y 160–320)

| Window | x | y | Notes |
| --- | --- | --- | --- |
| MPH | 28–204 | 164–316 | Left edge slants (28, 316) → (68, 164). PRND letters centred at x 154/166/178/190, baseline 188. |
| Power | 214–543 | 164–226 | Pinches at x 324, 430; cap `radius-cap`. 31 segments × 6px, 3px gaps, x 234–510, y 175–215. |
| Charge | 214–474 | 236–316 | SOC segments 10 × 10px, 3px gaps, x 226–353, y 276–296; percent right-aligned x 428, baseline 304. |
| HV | 484–543 | 262–316 | `READY` centred x 513, baseline 303. |
| MODE | 553–772 | 164–316 | Right edge slants (732, 164) → (772, 316). Value right-aligned x 660, baseline 246. |

## Building it in AEM DashDesign

**Fonts.** DashDesign can't use custom fonts, so **all lettering is baked into PNG images** with the exporter file `black-moon-dash-art.html`, opened in Chrome or Edge on the Windows PC. It draws with fonts already installed there:

- Labels (`display`): **Bahnschrift** — built into Windows 10/11, a squared DIN-style face close to the panel's print. Michroma is the wider web alternative.
- Numbers (`mono`): **Consolas** — on every Windows PC, fixed-width digits so ghosts line up. **OCR A Extended** (ships with Microsoft Office) gives a stronger 1980s look.

The exporter checks the chosen fonts are installed and won't export with substitutes. Image sets it produces:

- One `background.png` with all print, outlines, ghosts and unlit segments.
- Image sets switched by channel value: speed 0–199, power 0–31 segments, regen 1–31, limit 1–31, SOC 0–100, gear P/R/N/D, READY on, MODE pips and units.
- The MODE value is the only DashDesign numeric field (formats differ per mode): use the closest library font, `amber`, right-aligned at x 660.
- Channels typically come over CAN from the EV's VCU / BMS / inverter: vehicle speed, motor power (kW, negative = regen), SOC %, HV ready, gear, pack voltage, max cell temp, motor temp, 12 V.
- Map the CD-7's seven housing LEDs to the top seven power segments as a power-limit warning, or leave them off.

## Iconography

Words only, as on the original panel. AEM's stock SAE icons (battery, temperature) only on the Alarm page.

## Logo

None. Don't add one.
