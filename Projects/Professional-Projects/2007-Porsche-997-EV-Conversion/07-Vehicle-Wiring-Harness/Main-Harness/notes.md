# Main harness (RapidHarness)

## Decisions (2026-09-30)

- **One main harness**, not one per area of the car.
- **Lay out VCU J1 first** (user, 2026-09-30): wires not on J1 are deleted
  from the drawing so J1's branches can be laid out neatly; J2/J3 are re-added
  after. J1 has 15 used pins: 8 drawn (W4, W6, W7, W11–W13, W29, W34), 7 to
  add (J1.8, 9, 22, 23, 24, 27, 34), plus J1.17 if it feeds the park button (VCU-5).
  Done 2026-09-30 (screenshot): 8 connections left. Deleted: W1, W2, W5,
  W8, W9, W14–W19, W21–W27, W30–W32, W35, and W20 (front ground lead).
  Front lead re-added as **W10** `SP-GND-F` → `GND-F`, TXL-20-BLK placeholder
  (screenshot). J1772 group: W37 J1.8 → `SP-J1772-PP`, W38 J1.9 →
  `SP-J1772-CP`, Tan 20 AWG, box `J1772-TAP` (screenshot). Placeholder
  splices extended to non-OEM far ends (J1772, K5, BMS, fuse box) for the
  rough draft.
  Battery box: W39 `BATT-BOX.1` → J1.23, W33 `BATT-BOX.4` → J1.22, Blue
  20 AWG. Stalk: splice `SP-STALK-PARK` placed, W40 J1.24 → `SP-STALK-PARK`
  Blue 20 AWG. **14 of 14 connections** (screenshot 2026-09-30, tab `*`).
  J1.34 VCU logic KL30 from the Eaton box (user: "we have the Eaton box for
  a reason"): R13's NC contact 87a, coil never driven, so it is a permanent
  fused feed (F13, stud 5S). W42 J1.34 → `EAT-C2.2C`, Red 20 AWG placeholder
  (CSV target 1.0 mm² / 18 AWG). **15 of 15** (screenshot 2026-09-30, tab `*`).
  Left: J1.27 KL15 wake. **Decided (user, 2026-09-30):** splice into the
  existing 997 ignition switch KL15 wire, which the user says is fused; no
  inline fuse (looks ugly). Splice `SP-IGNITION-SW` placed and renamed (screenshot 2026-09-30; planned as `SP-FB3-KL15`, then `SP-KL15`),
  TXL-20-RED-WHT. Check: the OEM fuse on that circuit must be 10 A or less
  for 20 AWG (else 18 AWG); fuse and wire not yet identified (PWR-8).
  W45 J1.27 → `SP-IGNITION-SW`, Red-White 20 AWG. **J1 wiring complete:
  16 of 16 connections** (screenshot 2026-09-30, save not seen). Next:
  cavity plugs (TE 4-1437284-3) on J1 2–7, 11–13, 16–21, 26, 29, 32 (J1.10 now used, stalk ground)
  (**deferred by the user, 2026-09-30**; do all three plugs together later);
  J1.17 and J1.32 may be unplugged later (VCU-5, VCU-6).
  **J2 re-add started.** Pedal group re-added (cropped screenshot
  2026-09-30): W30 `SP-PEDAL-SIG1` → J2.18 Brown, W31 `SP-PEDAL-SIG2` →
  J2.19 Brown, W32 `SP-PEDAL-GND` → J2.28 Black-White, 20 AWG. The W30/W31
  numbers are swapped from the original drawing (no effect). Expect 19
  connections; count and save not seen.
  CAN2 BMS (screenshot 2026-09-30): W46 J2.31 → `BATT-BOX.2` Yellow, W9
  J2.32 → `BATT-BOX.3` Green, 0.5 mm² (the other J2 wires show 20 AWG), contact
  3-1447221-4. Cavities are the proposed battery box pinout (INV-1). Twist not
  confirmed in the panel. 21 of 21 (full screenshot, tab `*`).
  CAN1 LDU (screenshot 2026-09-30): W8 J2.29 → `LDU.4` Yellow, W47 J2.30 →
  `LDU.5` Green, 0.5 mm². Twist icon shows on W8 and W9 rows only (read as
  one marker per pair; not confirmed in Edit Twisted Wires). **23 of 23**,
  tab `*`, save not seen.
  Gear ladder placeholder (screenshot 2026-09-30): stray copy
  `SP-IGNITION-SW1` renamed `SP-STALK-LADDER`; W48 J2.13 → `SP-STALK-LADDER`
  Brown 20 AWG. Pin may move to J2.20 (Ain3) per Dynam (VCU-1, email drafted).
  **24 of 24.**
  Park wire redrawn as **W49** J1.24 → `SP-STALK-PARK` Blue 20 AWG (was drawn
  to J2.24 by mistake, which is DNC; fixed, screenshot 2026-09-30). W40 no
  longer shows on that splice. Checked (full screenshot 2026-09-30): 24 rows,
  J1 16 + J2 8 (13, 18, 19, 28–32), one J1.24 row (W49); W40 is gone.
  Search box read "25 of 24" (display glitch). Tab `*`, save not seen.
  HVAC blower placeholder (screenshot 2026-09-30): splice `SP-HVAC-BLOWER`,
  W50 J2.17 → `SP-HVAC-BLOWER` Blue 20 AWG. OEM blower wire not identified.
  Expect 25 connections. Ready J2 groups done; the rest need answers first
  (INV-8, VCU-4, Ethernet, DU-1).
  Stalk ground (DU-8, decided by user 2026-09-30): **J1.10** spare analog
  ground → `SP-STALK-GND`, Black-White 20 AWG. Drawn as **W51** J1.10 → `SP-STALK-GND`
  (screenshot 2026-09-30), in `STALK-TAP` with LADDER and PARK. Expect 26. J1.10 comes off the J1 cavity-plug
  list. Valid only if the stalk is isolated from the column (VCU-9).
  `SP-STALK-PARK` moved into the `STALK-TAP` box with `SP-STALK-LADDER`.
  Checked (full screenshot 2026-09-30): **26 of 26**, J1 17 + J2 9. Tab `*`.
  J3 grounds (screenshot 2026-09-30): **W52** J3.1, **W53** J3.8, **W54**
  J3.9 → `SP-GND-F`, TXL-20-BLK (RapidHarness numbered them; old W14–W16 not
  reused). Size swap owed: CSV says 16, 16, 18 AWG. **29 connections**, tab
  `*`, save not seen.
  Drive unit wake (cropped screenshot 2026-09-30): **W55** J3.5 → `LDU.1`,
  **W56** J3.11 → `FDU.10`, Violet (TXL-18-VIO asked; size not visible in
  crop). **31 of 31.** Save not seen.
  A/C + EPB (full screenshot 2026-09-30): **W57** J3.16 → `ACC-CTL.2` Gray,
  **W58** J3.24 → `SP-EPB-SW` Gray. **33 of 33. Saved** (no `*`, Save greyed).
  Battery box coils (cropped screenshot 2026-09-30, proposed pinout INV-1):
  **W63** J3.19 → `BATT-BOX.14` Violet, **W64** J3.14 → `.17` Gray, **W65**
  J3.15 → `.19` Gray. **W60** J3.2 → `.12`, **W61** J3.3 → `.8`, **W62**
  J3.4 → `.10`, Violet. **39 of 39** (cropped screenshot); no stray row, W59
  unused (likely added and deleted). Violet part (TXL-20-VIO vs TXL-18-VIO)
  not confirmed; save not seen since 33.
  **Rule (user, 2026-09-30): every new relay and fuse goes through the Eaton
  box; the harness also taps OEM 997 circuits, which keep their OEM fuse/relay**
  (e.g. J1.27 → ignition KL15 wire, radiator fans' 80 A feed).
  J3.6/J3.7 VCU_HS_12V (PWR-9): proposed Eaton **R14 87a `EAT-C4.4G`**
  (F14 15 A, permanent) → splice `SP-VCU-HS12V` → J3.6 and J3.7, Red 20 AWG
  placeholders; size swap owed (CSV 18 / 16 AWG at the plug, 2.5 mm² trunk).
  Drawn (cropped screenshot 2026-09-30): **W69** `EAT-C4.4G` → `SP-VCU-HS12V`,
  **W67** → J3.6, **W68** → J3.7, Red 20 AWG. Expect 42 (count not in crop;
  W66 unused). Save not seen. Eaton drawing (user screenshot) confirms 4G =
  R14-87a, F14 15 A, stud 5S.
  Pump section coils (cropped screenshot 2026-09-30, Eaton stud 6S plan):
  **W70** J3.18 → `EAT-C1.1E` (R9), **W71** J3.20 → `EAT-C1.1B` (R10),
  **W72** J3.21 → `EAT-C1.1G` (R11), **W73** J3.17 → `EAT-C2.2B` (R12), Gray.
  **46 of 46.** **Problem:** the J3.24 → `SP-EPB-SW` row is now **W66 Red**;
  W58 Gray no longer shows (W66 likely created from the leftover form values,
  then W58 removed). Fix: W66 conductor → TXL-20-GRY. Save not seen.
  Pump feeds (cropped screenshot 2026-09-30, connector table at EAT-C1):
  **W74** `EAT-C1.1F` → `CP1.1`, **W75** `1D` → `CP2.1`, Red 20 AWG
  placeholders (CSV 2.5 mm²; size swap owed). `1H` → `CP3.1` row shows **no
  conductor** (Unspecified); needs Red. EPB W66 fix not yet seen.
  Check (full screenshot 2026-09-30): EPB row back to **W58 Gray** (W66
  gone). Search box "48 of 49". C1 table still shows `1H` → `CP3.1` with no
  conductor; VP.1 feed not visible. Tab `*`, not saved.
  Fixed (cropped screenshot 2026-09-30): **W76** `EAT-C1.1H` → `CP3.1` Red
  20 AWG. Grey plug C1 done (1A, 1C = R9/R11 87a, unused → cavity plugs).
  Full list checked (screenshots 2026-09-30): **49 of 49** = VCU 42 (J1 16,
  J2 9, J3 17) + EAT-C1.1D/1F/1H + C4.4G + W10 + SP-VCU-HS12V ×2.
  **VP.1 feed (`EAT-C2.2D`) not drawn yet**; pump grounds not drawn yet.
  Done (cropped screenshots 2026-09-30): **W77** `EAT-C2.2D` → `VP.1` Red;
  **W78–W80** `CP1.2`/`CP2.2`/`CP3.2` → `SP-GND-R`, **W81** `VP.2` →
  `SP-GND-R`, Black 20 AWG. **Pump section (stud 6S) drawn: 54 connections**
  (count box not in crop). Size swaps owed: feeds 2.5 mm² (CP) / 3 mm² (VP),
  grounds same. Save not seen. Left on J3: 22, 23, 25 (fans, BMS/IMD).
  Still undrawn: 4E coil-common feed, stud 6S feed (PWR-10).
- **Connections come from** `03-VCU-and-Control-Electronics/Docs/997EV_VCUplus_Pinout_RevB.csv`
  (the "Far end" column). It was built from schedule Rev AB, so any row that
  disagrees with a built Device gets fixed here, and the Device wins.
- **Eaton mates are the `x22` plugs** (sealed, tanged Metri-Pack 280). See
  `Eaton-Relay-Box/notes.md`.
- **Chassis ground: a few spliced leads, one ring each (now two studs, see below)**
  (user's call). Grounds are spliced by group into 2–3 heavier leads rather
  than ~15 rings stacked on the stud. Groups, studs and sizes are settled below.
  Grouping goes by area, not device type (user, 2026-09-30):
  - Front: VCU, FDU, charger. Grounds: J1.14, J1.15, J1.33, J3.1, J3.8,
    J3.9, FDU.19, FDU.18, CHG-SIG.4G (9 wires).
  - Rear: LDU, CP1–CP3, A/C compressor, vacuum pump. Grounds: LDU.11,
    CP1/2/3.2, ACC-CTL.4, VP.2 (6 wires).
  - **Two studs, one front and one rear** (user's call, 2026-09-30). The
    front lead goes to the front stud, the rear lead to the rear stud: two
    splices, two rings. This replaces the CSV's single point. Watch for a
    ground offset between the two studs: the VCU drives rear devices (LDU
    KL15, compressor PWM, pump signals), so the front–rear bond (body, or a
    dedicated strap) needs to be solid.
  - **Both studs M8** (user, 2026-09-30). The charger's supplied 25 mm² LV−
    cable is only 250 mm, RNB22-8 (M8) at the charger but **RNBL22-6 (M6) at the vehicle end**; it won't fit an M8 stud as supplied (pinout xlsx).
  - Device ground sizes (agreed 2026-09-30, Black): FDU.19 2.5, LDU.11 2.5,
    FDU.18 0.5, CP1/2/3.2 2.5 (match 2.5 mm² feeds), VP.2 4 (matches L-25;
    check the Yazaki cavity takes it), CHG-SIG.4G 0.5, ACC-CTL.4 0.75
    (**placeholder**, compressor control feed size unknown). VCU grounds as
    in the Rev B CSV (J1.14/15/33 0.75, J3.1/8 1.25, J3.9 0.75).
  - Main leads (splice → ring): 10 mm² ≈ 8 AWG (GXL-8-BLK) suggested, not
    confirmed.
  - **Placeholder wire: 20 AWG for most things until the whole layout is
    worked out** (user, 2026-09-30). Ground wires go in as `TXL-20-BLK`; the
    sizes above are the targets to swap in later.
  - Ring terminals `GND-F` and `GND-R` placed with No Design (placeholder),
    renamed (screenshot 2026-09-30). Splices `SP-GND-F` and `SP-GND-R`
    placed with No Design, renamed (screenshot 2026-09-30). Splice part waits
    on final sizes: ~19 mm² total front, ~25 mm² rear, likely two crimp
    splices or a welded/soldered joint each.
  - Front grounds in (screenshot 2026-09-30), all TXL-20-BLK → `SP-GND-F`,
    No Cavity: W11 J1.14, W12 J1.15, W13 J1.33, W14 J3.1, W15 J3.8,
    W16 J3.9, W17 FDU.19, W18 FDU.18, W19 CHG-SIG.4G. (No W10.)
    Front lead W20 `SP-GND-F` → `GND-F`, TXL-20-BLK (screenshot 2026-09-30).
  - Rear grounds in (screenshot 2026-09-30), all TXL-20-BLK → `SP-GND-R`:
    W21 LDU.11, W22 CP1.2, W23 CP3.2, W24 CP2.2, W25 ACC-CTL.4, W26 VP.2.
    Rear lead W27 `SP-GND-R` → `GND-R`. 25 connections in total.
  - Still open on grounds: swap placeholders for final sizes; ring and splice
    part numbers; ACC CASE ground, IVT-S X1.1 and the charger's 25 mm² LV−
    (not in the harness yet).
  - "Z4" is only a zone label from the old schedule (the vacuum pump, in the
    rear, is also Z4); the user doesn't know it, so don't treat it as a
    known place.
  The Library has no ring terminal yet (Insert → Ring Terminal, screenshot).
  Harness save confirmed by screenshot (no `*`, Save greyed).
- **Eaton coil scheme is deferred.** The first pass leaves out the relay
  coil wires (K10–K18) and every load fed from an Eaton relay.

## Still to draw (as of 54 connections, 2026-09-30)

**Deferred by user 2026-09-30:** printing the 54-connection rough draft
(FedEx) first; pick this list up after.

**VCU J3: mostly complete, not done.** 19 of 22 used pins drawn. Left:
J3.22 radiator fans (OEM fan relay?), J3.23 condenser fan (rating), J3.25
BMS + IMD relay (rating). J3.10, 12, 13, 26 → cavity plugs (with J1/J2).

Ready now (no open question):
- Eaton coil feed loop `EAT-C4.4D` → `EAT-C4.4E` (R16, F16 5 A).
- Front device grounds → `SP-GND-F`: `FDU.19`, `FDU.18`, `CHG-SIG.4G`.
- Rear device grounds → `SP-GND-R`: `LDU.11`, `ACC-CTL.4`; rear lead
  `SP-GND-R` → `GND-R`.

Needs an Eaton relay/fuse picked (rule: new circuits through Eaton):
- Always-on 12 V: `LDU.23` KL30, `FDU.13` KL30, `CHG-SIG.1H` KL30 (CHG-3),
  `IVT.X1.4` VCC.
- Switched: A/C LV+ `ACC-CTL.1` (R2 proposed; coil on J3.26, last spare LS),
  BMS + IMD `BATT-BOX.20` (K18 / J3.25).
- Battery box contactor coil feeds `BATT-BOX.16` (K5), `.18` (K6).
- Stud feeds 5S / 6S (and 7S / 8S if used) from the 12 V bus bar (PWR-10).

Waiting on answers:
- CAN: LDU 19/20 → FDU 2/1 or terminate; charger `CHG-SIG.4A/4B`, IVT
  `X1.2/X1.3` on CAN2 or CAN3; cluster J2.33/34; A/C `CTL.5/6` (Dynam,
  CAN-1/2, INV-8).
- Battery box coil returns `.9/.11/.13/.15`, BMS ground `.21`, IVT ground
  `X1.1`: which ground splice (depends on battery box location).
- J2.14–16 trinary (VCU-4), J2.1–4 Ethernet, J2.7–9 → LDU accel (DU-1),
  J1.17 park button 12 V (VCU-5), LDU brake `LDU.2/3`, LDU encoder (DU-2),
  battery box HVIL `.22/.23` (LAY-3).
- J1772: harness ends at `SP-J1772-PP/-CP` (inlet flying leads); add a build
  note; CHG-1 (VCU owns pilot, leaning yes) and CHG-2 (splice vs plug) open.

## RapidHarness design

- Part Number `997EV-MAIN-HARNESS`, Manufacturer `Electric Supercar`,
  Location `Carrera`, template `Electric Supercar Template`. Created and
  saved 2026-09-30 (checked by screenshot: tab shows no `*`).
- 64319-3211 cavities fixed to 1A…4H (a typed range like `1A-1H` makes one cavity
  with that literal name; list them comma-separated). Eaton parts fixed the same way (1A…12H), 2026-09-30.
- Wire parts created 2026-09-30 (Manufacturer `Generic`): TXL-18-VIO, TXL-20-GRY,
  TXL-20-VIO-WHT, TXL-20-PNK, TXL-20-GRN, TXL-20-YEL, TXL-20-BLK (ground
  placeholder, user said "done", not checked by screenshot).
- Create New Connection panel (seen 2026-09-30): `From*`, `To*`, conductor
  dropdown (default "Unspecified Conductor"), Connection Notes, Add Connection.
- Wires go in on the Connections tab: Create New Connection, then From/To
  endpoints, then Add Connection. Matings to the Devices are made later in a
  System, by dragging one endpoint onto another.
- Rename harness connectors to their designators before adding wires.
- Connectors are placed with Insert → Connector (picked from the Library),
  then renamed in the tree under Connectors.
- Labels show a bracket list after each designator (`VCU-J1 [1, 2, 3]`,
  `VCU-J2 [2, 4]`, `VCU-J3 [2, 3, 5]`). Meaning not confirmed; not cavity
  counts. Ignored for now.
- **All 17 harness plugs placed, renamed and saved (screenshot 2026-09-30).**
- **Order agreed with the user: place every harness plug first, then add
  wires cavity to cavity.** No placeholder Loose Wire Ends.
- **Rough draft (user, 2026-09-30):** OEM taps are drawn now as placeholder
  splices (`SP-…`, No Design, like `SP-GND-F`/`SP-GND-R`) even though the
  car-side wires aren't identified. Accelerator pedal: four placeholder splices
  (No Design): `SP-PEDAL-5V` (3-way), `SP-PEDAL-SIG1`, `SP-PEDAL-SIG2`
  (2-way), `SP-PEDAL-GND` (3-way). Drawn (screenshot 2026-09-30), 20 AWG,
  Unspecified Conductor in the panel but colours show: W29 J1.28 → 5V White,
  W31 J2.18 → SIG1 Brown, W30 J2.19 → SIG2 Brown, W32 J2.28 → GND
  Black-White (checked against Dynam QSG p.11). No W28. 29 connections.
  The four splices are grouped on the drawing by a drawn box labelled
  `APP-TAP` (drawing only, not a part). `PEDAL-TAP` connector not visible in
  the crop (screenshot 2026-09-30); save not confirmed.
  Electric parking brake (proposed 2026-09-30, from the Rev B CSV): splices
  `SP-EPB-IND` (J1.25 EPB_ENGAGED_FB, S-31, Blue, TXL-20-BLU new part) and
  `SP-EPB-SW` (J3.24 EPB_SWITCH_CMD, S-30, Grey, TXL-20-GRY), boxed and
  labelled `EPB-TAP`. Module power/ground stays open (INV-7b).
  Drawn (screenshot 2026-09-30): W34 J1.25 → SP-EPB-IND Blue 20 AWG;
  J3.24 → SP-EPB-SW first went in as W36 Gray 0.5 mm² (another grey wire
  part); the user fixed it, now W35 Gray 20 AWG (screenshot 2026-09-30).
  `PEDAL-TAP` connector confirmed gone from the tree (screenshot
  2026-09-30). Title bar now reads **RapidHarness Standard** (was Free).
  Checked by screenshot 2026-09-30: **31 of 31 connections**, no VCU-J2.31
  row, W35 = TXL-20-GRY 20 AWG. Save not yet confirmed (tab showed `*`).
  A grouped placeholder connector `PEDAL-TAP` (part `APP-TAP`) was placed
  first; the user switched to four splices (2026-09-30).

## Harness plugs

| Designator | Part | Mates with | In Library | Placed |
|---|---|---|---|---|
| `VCU-J1` | TE 4-1437290-1 (34) | VCU+ J1 | yes | yes (screenshot 2026-09-30) |
| `VCU-J2` | TE 4-1437290-0 (34) | VCU+ J2 | yes | yes (screenshot 2026-09-30) |
| `VCU-J3` | TE 3-1437290-7 (26) | VCU+ J3 | yes | yes (screenshot 2026-09-30) |
| `FDU` | Molex 33472-2001 | Tesla FDU logic | yes | yes (screenshot 2026-09-30, part number fixed to 33472-2001) |
| `CP1`–`CP3` | Sumitomo 6189-1105 (×3) | Coolant pumps (LDU, FDU, battery loops) | yes | yes (screenshot 2026-09-30); image `Tesla-Coolant-Pump/CP Pump View.png` (pump side) |
| `LDU` | TE 770680-1 (23-way AMPSEAL) | Tesla LDU logic | yes | yes (screenshot 2026-09-30); image `Tesla-LDU/LDU Face View.png` |
| `ACC-CTL` | Sumitomo 6189-1083 | A/C compressor control | created 2026-09-30 | yes (screenshot 2026-09-30); image `Benling-AC-Compressor/ACC Control Port View.png` |
| `CHG-SIG` | Molex 64319-3211 | Charger signal (cavities named by grid, `4C` etc.) | created 2026-09-30 | yes (screenshot 2026-09-30); image `TC-Charger-CD-LWK02/CHG-SIG Plug Face View.png` |
| `VP` | Yazaki 7282-5575-10 | Vacuum pump (Library has 7283-, the pump side) | created 2026-09-30 | yes (screenshot 2026-09-30); image `Hella-UP28-Vacuum-Pump/VP Face View.png` |
| `EAT-C1`…`EAT-C12` | Eaton 32006-B22/F22/G22/D22/C22/H22 | Eaton box C1, C2, C4, C9, C11, C12 | created 2026-09-30 (part numbers carry `: Colour`) | yes (screenshot 2026-09-30, renamed by colour); image `Eaton-Relay-Box/EAT Plug Face View.png` |

Left off for now: J1772 inlet (splice vs inline plug undecided), LDU
encoder plug (pinout unknown), charger LVP/LVN rings, HV and AC plugs
(not LV harness).

Plug face-view images: `Dynam-Labs-VCU/VCU J1.png`, `VCU J2.png`,
`VCU J3.png` (J2/J3 pasted into RapidHarness by the user 2026-09-30).

## Wireable now: both ends are on built Devices

| # | VCU+ endpoint | CSV net | Far end | Far-end signal |
|---|---|---|---|---|
| 1 | J1.1 | AC_COMP_PWM | Benling CTL.3 | `ACC_PWM` — **added 2026-09-30 as W4, TXL-20-VIO-WHT** |
| 2 | J3.16 | AC_COMP_STB | Benling CTL.2 | `ACC_STB` — **added 2026-09-30 as W5, TXL-20-GRY** |
| 3 | J1.8 | J1772_PP | J1772 LW5 | `J1772_PP` |
| 4 | J1.9 | J1772_CP | J1772 LW4 | `J1772_CP` |
| 5 | J1.30 | HVIL_OUT | Charger SIG.4C | `CHG_HVIL_IN` — **added 2026-09-30 as W6, TXL-20-PNK** |
| 6 | J1.31 | HVIL_RTN | Charger SIG.4D | `CHG_HVIL_OUT` — **added 2026-09-30 as W7, TXL-20-PNK** |
| 7 | J2.29 | CAN1_H | LDU.4 | `LDU_CAN_IN_H` — **added 2026-09-30 as W8, TXL-20-YEL, twisted with W9** (stays valid whatever Dynam answers: the LDU is on CAN1 either way) |
| 8 | J2.30 | CAN1_L | LDU.5 | `LDU_CAN_IN_L` — **added 2026-09-30 as W9, TXL-20-GRN, twisted with W8** |
| 9 | J3.5 | LDU_KL15 | LDU.1 | `LDU_KL15` — **added 2026-09-30 as W1, TXL-18-VIO** |
| 10 | J3.11 | FDU_KL15 | FDU.10 | `FDU_KL15` — **added 2026-09-30 as W2, TXL-18-VIO** |

## Waiting on something

| Waiting on | VCU+ rows |
|---|---|
| K→R mapping (coil scheme decided 2026-09-30: 4E = +12 V, all low-side; K10/K11 moved to J3.22/J3.23) | J3.17, 18, 20, 21, 22, 23, 25 (K10–K15, K18) |
| Fuse box feeds (FB-1/2/3), which may be Eaton fuses | J1.27, J1.34, J3.6, J3.7 |
| Throttle pedal Device | J1.28, J2.18, J2.19, J2.28 |
| Battery box stage (K1–K6 contactors) | J1.22, J3.2, 3, 4, 14, 15, 19 |
| Sonal BMS (no pinout) | J1.23, J2.31, J2.32 |
| OEM car wiring (stalk, HVAC, cluster) | J1.24, J2.13, J2.17, J2.33, J2.34 |
| Unmodelled parts (E-Stopp, SW4001C trinary switch, RJ-45) | J1.25, J3.24; J2.14–16; J2.1–4 |

## Open questions (not in the CSV)

1. **Pilot ownership.** The CSV sends J1772 CP/PP to the VCU only, but the
   charger has its own CC/CP (SIG.3A/3B). Only one device should apply
   the vehicle-side CP load. Which one?
2. **CAN bus assignment. Waiting on Dynam.** (Corrected 2026-09-30: the
   CSV does assign buses. Rev B puts the FDU on CAN1, chained LDU 19/20 →
   FDU 2/1 with 120 Ω at the FDU. It puts the BMS, charger, IVT-S and IMD
   on CAN2. Only the A/C compressor CAN (CTL.5/6) has no bus.)
   - Plugin Reference Manual p.31: "CAN2 (free for general use, but is
     automatically reserved for the secondary inverter when one is
     configured)". CAN3 is "general-purpose".
   - Quick Start Guide p.8 lists dual motor (LDU + FDU) but has no
     dual-motor diagram. Its single-motor diagrams (p.11–13) put the drive
     unit on CAN1 (J2.29/30) and the Orion BMS on CAN2 (J2.31/32). LDU
     19/20 "CAN out" gets a 120 Ω resistor.
   - If dual motor forces the FDU onto CAN2: FDU alone on CAN2; BMS,
     charger, IVT-S and IMD move to CAN3 (YEL-WHT/GRN-WHT); the LDU→FDU
     chain goes away and LDU 19/20 gets 120 Ω.
   - Ask Dynam: (a) must the FDU be on CAN2 in a dual-motor setup, or can
     it share CAN1 with the LDU? (b) Can a built-in BMS type (not Custom
     Plugin) be read on CAN3? No CAN wires are drawn until they answer.
3. **Supply and ground for the loads.** The CSV only lists VCU pins. KL30,
   VBAT and ground for the LDU, FDU, coolant pump, UP28, compressor LV and
   charger come from the Eaton box and ground points, so they wait on the
   relay assignments.
4. `J2.13` is `GEARSEL_LADDER` in the CSV, but the Device names that cavity
   `VCU_TEMP4`. Check that a temperature input can read the stalk ladder.
