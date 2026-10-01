# Hella UP28 vacuum pump — working notes

Notes for building the vacuum pump in RapidHarness and the harness that plugs
into it. Source of truth for pins: `Hella-UP28-Vacuum-Pump-Pinout.xlsx`,
transcribed from Hella Brief Information J02083/07.23 (not in this repo).

## Connector

- Pump side: **Yazaki 7283-5575-10** (YESC 2.8 series, 2-way, keyed). Harness
  side: **7282-5575-10**. From the wire schedule Rev AC, Connector Drawings tab.
- The Yazaki drawing has no legible cavity numbers. Hella's face view does not
  say which side it shows. Check + and − on the real plug before crimping.
- Octopart calls 7283-5575-10 a "Female" housing. Check the Yazaki drawing
  before setting contact gender.
- The pump-label part number has not been checked. The relay-box variant
  (8TG 008 570-021) has a different 3-pin plug.

## RapidHarness Device (UP28 8TG 009 428-081)

- Part Number `UP28 8TG 009 428-081`, Manufacturer `Hella`, Location `Carrera`.
- The Library part `7283557510` came from Octopart with no cavities. Cavities
  `1-2` were added in its connector editor (Assembly → "Type to add cavities").
  There are also duplicate `7283-5575-10` and unnamed connectors in the Library.
  Don't pick those.
- Designator `VP`, so the endpoints are `VP.1` and `VP.2`.
- Signals: `VP.1` `VAC_PUMP_+`, `VP.2` `VAC_PUMP_-`. `UP28-ICD.csv` holds the
  same two lines for Import ICD (no header row, LF line endings).

## Wire schedule Rev AC (`Porsche-997-EV-Wire-Schedule_8.xlsx`, OneDrive)

| Item | Value |
|---|---|
| Relay | K12, SPST NO, 30 A, in the fuse box |
| Relay coil | S-18, 0.5 mm², VCU J3-17 (LS 4) sinks it; coil fed +12 V in the box |
| Feed | L-25, fuse box via K12 → pump pin 1 ("Yazaki 1"), 4 mm², Red, SEG-B |
| Fuse | FB-11, 20 A mini |
| Zone | Z4 |

- Pump pin 2 has **no ground wire** in the schedule, although the Connector
  Index says 2 circuits.
- Colour for the pump circuit (`Low-Voltage-Wiring-Guide.md`): Dark blue/Yellow.
  The schedule has L-25 as Red.

## To do

- [x] Enter the two signal names (typed or Import ICD) and save.
- [ ] Add a drawing Note: connector P/Ns, polarity check, label P/N not checked.
- [ ] Check the pump label part number.
- [ ] Harness: add the pin-2 ground wire; settle Red vs Dark blue/Yellow for L-25.
