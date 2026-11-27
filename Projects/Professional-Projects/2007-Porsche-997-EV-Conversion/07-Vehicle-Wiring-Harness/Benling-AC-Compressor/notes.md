# Benling DM34A1-G2901X A/C compressor — working notes

## Sources

- `Benling-DM34A1-G2901X-Pinout.xlsx`, from Benling assembly drawing
  335062E32901X version A (2021-09-01). Not measured.
- No image yet. The harness root's `AC Compressor.png` was a copy of the
  J1772 diagram, not the compressor; deleted 2026-11-26 (owner).

## Connectors: device side vs mate

| Connector | On compressor (Device) | Mate (harness) | Brand |
|---|---|---|---|
| Power (HV) | RT00122PN03 socket, gasket RTFD12B, 2 x SP12A1T | RT06122SNHEC03 plug, 2 x SS12A1T, 2 x blind AT13-204-2005 | Amphenol |
| Control (LV) | see below | 6189-1083 plug, 6 x 8100-3455, 6 x seal 7165-0796 | Sumitomo |

The drawing gives 6189-1083 for both the compressor side and the mating
plug. 6189-1083 is a plug housing, so it belongs on the harness. The
compressor's own 6-way header has no part number: the Device uses
`Sumitomo 6-way header` (a placeholder, like the FDU's TBD header).

Both ports are drawn looking at the pins on the compressor. Power: A right,
B left, 1 top, 2 bottom. Control: single row, 1-2-3 left, 4-5-6 right.

## Pins

Power positions 1 and 2 are undefined and take blinds, so they are cavities
on the connector part but have no signal (left out of the ICD).

| Designator | Pin | Function | Signal name (RH) |
|---|---|---|---|
| PWR | A | HV + (312 V, 220–425 V) | `ACC_HV_POS` |
| PWR | B | HV − | `ACC_HV_NEG` |
| CTL | 1 | LV + ("24V positive", 9–36 V) | `ACC_LV_POS` |
| CTL | 2 | STB start/stop, low = run | `ACC_STB` |
| CTL | 3 | PWM speed, 400 Hz, 0 % = 2000 rpm, 100 % = 6000 rpm | `ACC_PWM` |
| CTL | 4 | LV − ("24V negative") | `ACC_LV_NEG` |
| CTL | 5 | CAN H, feedback only, no terminator | `ACC_CAN_H` |
| CTL | 6 | CAN L | `ACC_CAN_L` |
| CASE | — | shell ground (drawing note 4) | `ACC_CASE_GND` |

The VCU+ pinout drives PWM from J1-1 (`AC_COMP_PWM`) and STB from J3-16
(`AC_COMP_STB`, low-side output, low = run).

## RapidHarness plan

- Part Number `DM34A1-G2901X`, Manufacturer `Benling`, Location `Carrera`.
- Connector parts: `RT00122PN03` (Amphenol, cavities A, B, 1, 2) and
  `Sumitomo 6-way header` (cavities 1–6; built without `TBD`).
- Device: connectors `PWR` and `CTL`, Terminal Point `CASE`.
- Signals: `ACC-ICD.csv`.

## Decisions

- **CTL.1 LV+ is switched through an Eaton relay** (user, 2026-09-30), so
  the compressor can't draw from the 12 V battery with the car off. 15 A
  fuse/relay as a placeholder until the current draw is known. Relay and VCU
  coil output: see `Eaton-Relay-Box/notes.md`.

## To do

- [x] Build the Device and import `ACC-ICD.csv` (Device `DM34A1-G2901X`,
      colour yellow; connectors `PWR` = RT00122PN03, `CTL` =
      `Sumitomo 6-way header`; Terminal Point `CASE`; 9 signals verified by
      screenshot 2026-09-30, PWR.1/PWR.2 blank as intended).
- [ ] Find the compressor's 6-way header part number.
- [ ] Get a real image of the compressor.
