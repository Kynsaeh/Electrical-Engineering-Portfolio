# Eaton 32S-300-0 Dual ssDVEC fuse/relay box — working notes

## Sources

- `Eaton-32S-300-0-VEC-Pinout.xlsx`, from Eaton sales drawing 32S-300-0
  Rev 0 (ECO-111558, 2016-11-07). Not measured. The drawing's box view is
  embedded on the By Connector tab, below the table.
- Full drawing: linked on the workbook's README tab. Not copied into the
  repo (Eaton confidentiality notice).

## What is on the box

Eight connector positions plus four battery studs, as drawn:

- Six sockets: Connector 1 (Grey), 2 (Red), 4 (Orange), 9 (Blue),
  11 (Green), 12 (Brown). Each takes only its colour of 32006 plug.
- Two positions moulded **BLANK**: one on the left side (below C9), one on
  the right (below C4). No cavities.
- Four M8 studs under the BAT covers, labelled `8S`, `7S`, `6S`, `5S`.
  Stud 8 → F1–F4 → R1–R4, 7 → R5–R8, 6 → R9–R12, 5 → R13–R16.

## Connectors: device side vs mate

The drawing labels the 32006 plugs "MATING CONNECTOR", so they go on the
harness. The box's own sockets have no part number, so the Device uses
placeholders, one per colour (one shared part can't show which plug fits).

| Designator | On box (Device, placeholder) | Cavities | Mate (harness) sealed tangless / tanged |
|---|---|---|---|
| C1 | `Eaton VEC 8-way header Grey` | 1A–1H | 32006-B12 / 32006-B22 |
| C2 | `Eaton VEC 8-way header Red` | 2A–2H | 32006-F12 / 32006-F22 |
| C4 | `Eaton VEC 8-way header Orange` | 4A–4H | 32006-G12 / 32006-G22 |
| C9 | `Eaton VEC 8-way header Blue` | 9A–9H | 32006-D12 / 32006-D22 |
| C11 | `Eaton VEC 8-way header Green` | 11A–11H | 32006-C12 / 32006-C22 |
| C12 | `Eaton VEC 8-way header Brown` | 12A–12H | 32006-H12 / 32006-H22 |
| BLANK-L | `Eaton VEC blank position` | none | none |
| BLANK-R | `Eaton VEC blank position` | none | none |
| 5S–8S | Terminal Points (M8 studs) | — | ring terminals |

**Decided 2026-09-30: harness mates are the sealed tanged `x22` plugs**
(32006-B22, -F22, -G22, -D22, -C22, -H22).

Tanged (`x22`) takes Delphi Metri-Pack 280 female terminals. TPA
32006-TP2, CPA 32006-CP. Cavity letters follow the drawing (top row D C B A,
bottom row E F G H); check against the letters moulded on the housing
before crimping.

## Pins

All 48 cavities are used: each relay's 86, 87 and 87a, except R10's 87a
(not brought out), plus `4E`, the coil common (85) for all 16 relays.
Signals are named by relay pin until loads are assigned
(`VEC_R<n>_86` coil input, `_87` normally open, `_87A` normally closed).

| Relay | Fuse (A) | Stud | 86 | 87 | 87a |
|---|---|---|---|---|---|
| R1 | F1 (10) | 8S | 11E | 11F | 11C |
| R2 | F2 (15) | 8S | 9F | 9G | 9A |
| R3 | F3 (20) | 8S | 11G | 11H | 11A |
| R4 | F4 (30) | 8S | 9E | 9B | 9H |
| R5 | F5 (10) | 7S | 12D | 12F | 12C |
| R6 | F6 (15) | 7S | 11B | 11D | 12E |
| R7 | F7 (20) | 7S | 12G | 12H | 12A |
| R8 | F8 (30) | 7S | 9D | 9C | 12B |
| R9 | F9 (10) | 6S | 1E | 1F | 1C |
| R10 | F10 (15) | 6S | 1B | 1D | — |
| R11 | F11 (20) | 6S | 1G | 1H | 1A |
| R12 | F12 (30) | 6S | 2B | 2D | 4H |
| R13 | F13 (10) | 5S | 2E | 2F | 2C |
| R14 | F14 (15) | 5S | 4B | 4A | 4G |
| R15 | F15 (20) | 5S | 2G | 2H | 2A |
| R16 | F16 (30) | 5S | 4F | 4C | 4D |

`4E` = `VEC_COIL_COM`. Studs: `VEC_STUD5` … `VEC_STUD8`.

**Checked 2026-09-30 against Eaton's internal wiring drawing** (32S-300-0
SALES Rev 0, from the distributor link the user supplied, not copied into
the repo). Pin 85 of every relay, R1 to R16, taps one internal bus that ends
at cavity 4E. There are no separate coil commons. Every relay symbol shows a
resistor across the coil, and R10's 87a is marked "NOT USED". The coil
current of B120-7016J is still unverified: none of the three Eaton files
gives it.

Coil scheme is one choice for all 16 relays: ground 4E and drive the 86s
high-side, or feed 4E +12 V and drive them low-side. Not decided yet.

## RapidHarness plan

- Part Number `32S-300-0`, Manufacturer `Eaton`, Location `Carrera`.
- Connector parts (Location `Carrera`): the six colour headers above, 8
  cavities each, named as in the table; `Eaton VEC blank position` with no
  cavities, placed twice.
- Device: connectors C1, C2, C4, C9, C11, C12, BLANK-L, BLANK-R; Terminal
  Points 5S, 6S, 7S, 8S.
- Signals: `Eaton-VEC-ICD.csv` (52 rows, `Endpoint,Signal`, no header).
  The blanks have no rows.
- RapidHarness numbers placed connectors C1, C2, C3… in placement order.
  The first import matched only 12 of 52 rows until the designators were
  renamed to the drawing's numbers (done 2026-09-30, checked by screenshot).

## To do

- [x] Build the connector parts and Device, import `Eaton-VEC-ICD.csv`
      (six colour headers saved in `Carrera`; Device `32S-300-0`, colour
      cyan; 52 of 52 signals, rows 5S through C11.11B checked by
      screenshot 2026-09-30).
- [x] Save the Device in `Carrera` (user confirmed 2026-09-30).
- [ ] Check RapidHarness accepts a connector part with no cavities; if not,
      leave BLANK-L/BLANK-R off (the ICD doesn't change).
- [x] Pick the coil scheme. **Decided 2026-09-30: 4E = fused +12 V, the VCU
      switches every coil 86 to ground (low-side).** All 8 VCU HS outputs
      were already used, so all-high-side wasn't possible. Rev B CSV
      updated: K10 moved J3.12 → J3.22 (LS8), K11 moved J3.13 → J3.23 (LS9).
      J3.12, J3.13 and J3.26 are now spare. The 4E feed source and fuse are
      still TBD (see the permanent KL30 question). Check the B120-7016J coil
      current against the VCU's 1.5 A limit per output when a relay datasheet
      turns up.
- [ ] Assign loads and rename signals. Proposed 2026-09-30 (not yet
      confirmed): K13 pump 1 → R1, K14 pump 2 → R5, K15 pump 3 → R9 (10 A
      each); K12 vacuum pump → R3 (20 A).
      **Pumps confirmed by user 2026-09-30** (R1 / R5 / R9; coils 11E / 12D /
      1E from J3.18 / J3.20 / J3.21). Vacuum pump R3 not yet confirmed.
      **Superseded same day: pump section on stud 6S** (user asked for one
      relay section for pumps, then asked for the full 6S wire list):
      | VCU | Load | Relay | 86 | 87 → pump | Fuse |
      | J3.18 | CP1 (LDU loop) | R9 | 1E | 1F → CP1.1 | F9 10 A |
      | J3.20 | CP2 (FDU loop) | R10 | 1B | 1D → CP2.1 | F10 → 10 A |
      | J3.21 | CP3 (battery loop) | R11 | 1G | 1H → CP3.1 | F11 → 10 A |
      | J3.17 | VP vacuum pump | R12 | 2B | 2D → VP.1 | F12 → 20 A |
      Coils Grey 0.5 mm²; feeds Red 2.5 mm² (CP) / 3–4 mm² (VP); grounds
      Black, same size, to `SP-GND-R`. Fuse values are blade fuses fitted, not
      the slot labels. Stud 6S feed from the 12 V bus bar (PWR-10) TBD.
  - **Coil common 4E feed: R16** (user 2026-09-30, "it should be all in the
    EAT box"). Coil 4F never driven; 87a `4D` → loop wire → `4E`, both in the
    orange C4 mating plug. F16 fitted 5 A (slot label 30). Stud 5S.
  - **Radiator fans (K10):** the two side radiators (driver and passenger)
    and their fans are the OEM 997 parts, kept. The new harness splices
    into the OEM fan wiring. Open: whether the splice replaces the OEM fan
    power feed (then an Eaton relay and fuse carry the fans) or only drives
    the OEM fan control (then the OEM fuse and relay stay, and K10 may not
    need an Eaton relay). The fan current is unknown.
    - **Forum research 2026-09-30 (not a factory diagram, unverified).**
      The 997.1 has infinitely variable fan speed. Each fan has its own
      electronics, and the DME sends a PWM speed signal through a fan
      control box. Power: one **80 A fuse for both fans** plus a relay in
      the right front luggage compartment. The PWM wire is reported as
      **yellow/blue**. Cutting it makes both fans run at **full speed**
      (fail-safe). The fan power relay is fed via the DME relay, and the
      DME is gone in the EV, so something new has to switch it.
      One thread also names K4/K5 in the central electric unit (above the
      left footwell fuse box) as left/right "support relays". This
      conflicts; the factory diagram will settle it.
    - Implication: the fans' current is well beyond one Eaton relay (a
      30 A max output), so keep the OEM 80 A feed. The VCU either (a) switches
      the OEM fan relay coil and leaves PWM open (on = full speed), or
      (b) also drives the yellow/blue PWM for speed control.
    - Sources: renntech.org topics 40913 and 50228, and the Rennlist 997
      forum. Factory diagram: Porsche PIWIS / techinfo wiring diagrams.
  - **A/C compressor LV+ (CTL.1):** switched through an Eaton relay, 15 A
    placeholder (user, 2026-09-30). R2 (F2 15 A, stud 8) proposed. Coil
    output not chosen; J3.26 (spare LS12) is the last free low-side output.
  - **VCU logic KL30 (J1.34): R13** (2026-09-30, W42 drawn). Coil 2E never
    driven; load on 87a `2C` (NC = permanent fused 12 V). F13 10 A → 5 A.
  - **VCU high-side supply KL30 (J3.6 + J3.7): R14** (proposed 2026-09-30,
    after the user ruled "any relay or fuse should go through the Eaton box").
    Same trick as R13: coil 4B never driven; load on 87a `4G` (NC =
    permanent fused 12 V), F14 15 A, stud 5S. One cavity feeds both VCU pins
    through splice `SP-VCU-HS12V`. 87a contact rating of B120-7016J unverified.
    Alternative: R6 (87a 12E, F6 15 A, stud 7S).
  - **Condenser fan (K11) and BMS + IMD supply (K18):** waiting on the
    manufacturers for ratings. No relay assigned yet.
