# Phoenix CHARX J1772 inlet — working notes

## Sources

- `Phoenix-CHARX-T1HCI12-1AC48-Pinout.xlsx`, from the Phoenix Contact
  datasheet for item 1271960 (manufacturer document, 2021-08-23).
- `Charge Port J1772.png`: inlet face.
- Wire schedule Rev AC: H-40 (AC), S-26 (PP), S-27 (CP).

## No connector: flying leads

The inlet has leads crimped in at the factory ("cannot be disconnected"): a
3 x 6 mm² AC cable (2 m) and 0.5 mm² signal leads (1 m). So the Device has
**Loose Wire Ends**, one per lead, not a connector. The harness joins them
with its own Loose Wire Ends or Terminal Points (splices, a connector we add
at the end of the pigtail, or the charger's REM II plug for the AC).

## Leads and wire schedule

| Lead | Colour | Function | Schedule | Signal name (RH) |
|---|---|---|---|---|
| L1 | not given | AC line | H-40 → CD-LWK02 REM II 1 | `J1772_L1` |
| L2/N | not given | AC line / neutral | H-40 → REM II 3 | `J1772_L2N` |
| PE | not given | protective earth | H-40 → REM II 2 | `J1772_PE` |
| CP | White | control pilot | S-27 → VCU+ J1-9 | `J1772_CP` |
| PP/CS | Black | proximity, 2.7 kΩ to PE inside | S-26 → VCU+ J1-8 | `J1772_PP` |
| BU/RD | Blue/red | lock motor + | not wired | `J1772_LOCK_M+` |
| BU/BN | Blue/brown | lock motor − | not wired | `J1772_LOCK_M-` |
| BU/GN | Blue/green | lock detect (1 kΩ unlocked, 11 kΩ locked) | not wired | `J1772_LOCK_DET` |
| BU/YE | Blue/yellow | lock detect return | not wired | `J1772_LOCK_RTN` |
| BN | Brown | PTC temp chain | not wired | `J1772_TEMP_A` |
| GY | Grey | PTC temp chain | not wired | `J1772_TEMP_B` |

- The schedule says "J1772 native — no lock motor": lock and temperature
  leads are not used. Insulate and stow them, or wire the PTC to a spare VCU
  input later.
- The schedule's H-40 colours (Brn/Blu/GnYe) are the harness side; the
  datasheet does not give the inlet's AC core colours.

## RapidHarness plan

- Part Number `1271960`, Manufacturer `Phoenix Contact`, Location `Carrera`.
- Description `CHARX T1HCI12-1AC48-2,0M1 J1772 inlet, 48 A, flying leads.
  Pinout from Phoenix datasheet.`
- 11 Loose Wire Ends, designators as in the Lead column (`L1`, `L2N`, `PE`,
  `CP`, `PP`, `BU-RD`, `BU-BN`, `BU-GN`, `BU-YE`, `BN`, `GY`).
- Signals: `J1772-ICD.csv`. RapidHarness names a Loose Wire End endpoint by
  its designator alone (no `.cavity`), defaulting to `LW1`…`LW11` (seen in
  Electrical Interface, 2026-09-29). The Device kept the defaults, so the
  ICD maps them in Lead-table order: LW1 L1, LW2 L2/N, LW3 PE, LW4 CP,
  LW5 PP, LW6 BU/RD, LW7 BU/BN, LW8 BU/GN, LW9 BU/YE, LW10 BN, LW11 GY.

## To do

- [x] Build the J1772 Device (part number `1271960 (J1772)`, colour black,
      LW1–LW11, 11 signals from `J1772-ICD.csv`; verified by screenshot and
      saved 2026-09-29; Location `Carrera` confirmed by user).
- [ ] Decide whether to use the PTC temperature leads.
