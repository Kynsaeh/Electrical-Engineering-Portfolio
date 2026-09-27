# Gear selector harness, Rev B (RapidHarness)

Rev A written 2026-09-24 after bench test 7 closed: buttons, LEDs, relays and the transceiver are all proven on the bench, so this is the car harness. **Rev B (2026-09-25, owner decisions):** the 12-way console connector is a Deutsch DTM (`DTM06-12S` plug on the node pigtail, `DTM04-12P` receptacle on the car side), it is the node's single disconnect, the CAN3 pair runs through it on cavities 6 and 7, and the LEDs sit on 8 to 12. Cavity table in `DTM06-12S-console-pinout.md`. The VCU side is unchanged from Rev A. Same method as the Porsche 997 harness: one RapidHarness Device per unit, signals imported from a header-less ICD CSV (`J1.<cavity>,SIGNAL`), and a wire list that is the source of truth for what gets drawn.

Sources, in order of authority: `../pin-map.md` and `../board-header-pinout.md` (board side, bench-verified), `../../../Stages/00-Sniffer/References/transceiver-wiring.md` (CAN side), `../../../Stages/01-Panel-Bench/References/bench-breadboard-v2.md` (inline parts), and the AEM VCU275 manual (`\\ESC-NAS\Electric Supercar Shared\Company Documents\Diagrams, pinouts, spec sheets\VCU 275.pdf`, Hardware Pinout p.13 to 18, Hardware Input Selection p.79 to 80, PRND p.85).

Every pin and part claim below is tagged **VERIFIED** (read from a document or measured on the bench) or **INFERRED** (my choice, needs a design review).

## Files

| File | RapidHarness Device | Connectors |
| --- | --- | --- |
| `BM_DTM12_ICD_RevB.csv` | `BM-DTM12` | The console link: P1 = DTM06-12S plug (node pigtail, sockets), J1 = DTM04-12P receptacle (car side, pins). Same 12 signals on both, cavity n mates cavity n |
| `BM_Faceplate_ICD_RevB.csv` | `BM-FACEPLATE` | J1, generic 12-position termination numbered to match the DTM cavities; 6 and 7 unused (CAN never reaches the faceplate) |
| `BM_RelayBoard_ICD_RevB.csv` | `BM-RELAY-BOARD` | J1 40-pin Pico header (cavity = Pico position), J2 relay terminal 18-way, J3 DC input 2-way, J4 RS485 3-way (all DNC) |
| `BM_CANxcvr_ICD_RevB.csv` | `BM-CAN-XCVR` | J1 4-pin header, J2 CANH/CANL 2-way |
| `BM_VCU275_ICD_RevB.csv` | `BM-VCU275` | A and B, only the eight cavities this harness touches |
| `BM_Fuse_ICD_RevB.csv` | `BM-FUSE` | J1 inline fuse holder, 2 cavities |
| `BM_Shifter_WireList_RevB.csv` | the harness | 40 wires, one splice (SP1). W01 to W16 node pigtail and board-local, W17 to W28 power and VCU (unchanged from Rev A), W29 to W40 car side of the DTM |
| `DTM06-12S-console-pinout.md` | (reference) | The DTM cavity by cavity, board header photo locations, plug vs receptacle side |

## The finding that shapes Rev A: the VCU275 default gear pins are not all "12 V = on"

Every project document so far says the four gear relays put switched +12 V onto the VCU's discrete gear inputs, and left the pin numbers as **?** for Tony. The VCU275 manual answers the default assignment, and two of the four defaults are analog pins that must never see 12 V (manual p.79, tip 5: "Do not connect 12 volts to any analog input pin").

| VCU function | Default pin | Conditioning (manual) | What the relay must switch onto it |
| --- | --- | --- | --- |
| `DrvSw` | **B-19** | Digital, 3.3k PD, 12 V = On | +12 V (CH4 NO) |
| `RevSw` | **A-38** (DG7) | Digital, 3.3k PD / 3.3k PU to 12 V, polarity selectable | +12 V (CH2 NO), with `DG7_SW_Polarity` set for 12 V = on |
| `NtrlSw` | **B-43** | **Analog**, 470k PD | VCU **sensor power 5 V** from A-28 (CH3 COM), per p.79 tip 4 |
| `PrkSw` | **B-45** | **Analog**, 220k PU to 5 V | VCU **sensor ground** from A-22 (CH1 COM), per p.79 tip 3 |

All VERIFIED from the manual. Tony can move any of them with `PrkSw_InputSelect` etc. (p.80). The spare digital inputs that take 12 V = on are DG2 B-20, DG3 B-18, DG4 B-17, DG5 A-71, DG6 A-51, DG8 A-53 (p.79). (B-17 and B-18 default to the heater and A/C switches, so check they are free before asking for them.)

**Rev A follows the manual defaults**, because that is the only assignment with evidence. Consequence: each relay common is its own feed (CH1 COM = sensor ground, CH3 COM = sensor 5 V, CH2 and CH4 COM = fused 12 V), and the harness carries two extra wires to the VCU (A-22, A-28).

**Recommendation for the design review (INFERRED):** ask Tony to put all four gear switches on digital inputs with 12 V = on. Then all four relay commons collapse onto `NODE_12V_F`, the VCU sensor rails stay out of the shifter node, and a dead node asserts nothing on every gear. That is a later revision (Rev C candidate): W25 and W27 disappear, W20/W21 gain two branches, and the four VCU far ends change. Nothing on the console side moves.

## Design, unit by unit

### BM-DTM12, the console link (Rev B)

Deutsch DTM 12-way, chosen by the owner 2026-09-25. `P1` = `DTM06-12S` plug with size 20 socket contacts and wedge `WM-12S`, on the pigtail from the board (the side that sources voltage). `J1` = `DTM04-12P` receptacle with size 20 pin contacts and wedge `WM-12P`, on the car harness. Contacts take 16 to 22 AWG; confirm contact part numbers against the TE catalogue before buying (INFERRED until then). Cavity layout by block: buttons 1 to 5, CAN3 pair 6 and 7, LEDs 8 to 12, so the two returns sit on 5 and 12 and the twisted pair is adjacent. No spares remain.

RapidHarness has no native inline connector in the Free tier as far as I know, so `BM-DTM12` is modelled as a Device with two connectors, P1 and J1, importing the same CSV; cavity n on P1 is cavity n on J1 and nothing is drawn between them. The node pigtail wires end on P1, the car wires start on J1.

### BM-FACEPLATE, J1

A generic 12-position termination whose numbers match the DTM cavities so a builder reads one number end to end. The physical termination at the switches and LEDs is TBD (solder or spade, INFERRED). Cavities 6 and 7 are `SPARE_` because the CAN pair leaves the DTM receptacle for the VCU and never reaches the faceplate.

- Buttons are momentary SPST, one leg to the GPIO wire, the other to `BTN_RTN`, commoned at the faceplate (VERIFIED, bench).
- LEDs: P red and R yellow carry a sealed inline resistor, N white and D green are bare (owner, 2026-09-22). All four cathodes commoned to `LED_RTN` at the faceplate.

### BM-RELAY-BOARD

**J1, 40-pin Pico HAT socket.** Cavity number = Pico position from `board-header-pinout.md` (VERIFIED against the Waveshare diagram). Wire by the silkscreen label, the position only says which row. Grounds are named by function: 28 `BTN_RTN`, 18 `LED_RTN`, 8 `CAN_GND`, the rest `SPARE_GND`. Do-not-use pins are `DNC_`.

The socket is a 2.54 mm female header, which is fine on the bench and not fine in a car. INFERRED recommendation: the board end of the node pigtail lands on a Pico-footprint proto HAT that plugs into the socket and carries the inline parts below plus the SN65HVD230, with the DTM06-12S pigtail leaving it. The CSV does not change: the HAT's 40-pin cavities are the same positions.

**Inline parts at the board end** (bench-breadboard-v2.md, VERIFIED values):

| Net | Part |
| --- | --- |
| `BTN_P`, `BTN_R`, `BTN_N`, `BTN_D` | 1 kΩ series, plus a clamp diode to 3V3 (INFERRED part: BAT54S or similar), harness-side of the GPIO |
| `LED_N`, `LED_D` | 47 Ω series |
| `LED_P`, `LED_R` | none, the LED has its own resistor |

RapidHarness Free has no inline passive on the wire as far as I know; record them in the wire note (already in the wire list) and place them physically on the HAT or as heat-shrunk inline splices.

**J2, relay terminal (18-way).** Cavities 1 to 18 numbered per channel in the order NC, COM, NO (INFERRED: read the silkscreen on the green terminal before crimping and renumber the CSV if the order differs). Gear relays use NO so a dead node asserts nothing (VERIFIED rule, handoff). CH5 (park brake) and CH6 stay `SPARE_` in Rev A and Rev B: the park brake feed, its interlock and whether it stays on this board are all open in `Setup/questionnaire.md`.

**J3, DC input.** `NODE_12V_F` on VIN, `GND_PWR` on GND. Board buck accepts 7 to 36 V (VERIFIED). The board's power ground is the logic ground (non-isolated buck, VERIFIED from the schematic), so W22 also gives the CAN transceiver its common-mode reference to the car. Relay coils run from the isolated B0505S, so coil current never flows in this wire.

**TVS.** Across J3.1 / J3.2 at the terminal. Standoff about 24 V, clamp under the buck's 36 V at the expected pulse; pick the exact part (SMBJ24A class) at the review (INFERRED). Fuse 3 A in `BM-FUSE` (INFERRED size; the board plus six coils is well under 1 A).

### BM-CAN-XCVR (SN65HVD230 breakout)

J1 pin order VCC, GND, CTX, CRX is the common breakout layout (INFERRED, wire by label). J2 is CANH, CANL. The breakout's own 120 Ω must be removed before it meets CAN3 (VERIFIED, transceiver-wiring.md, CAN3 is terminated at the VCU and the CCU). CAN3+ / CAN3− are VCU275 A-92 / A-93 (VERIFIED, manual p.16). Twisted pair through DTM cavities 6 and 7 (W15/W16 on the node side, W39/W40 on the car side); the whole stub from the bus tap to the transceiver, connector included, stays under 30 cm. Land at whichever end of CAN3 is nearer, the VCU connector or the CCU pair; the ICD names the VCU end.

### BM-VCU275

Only the eight cavities the shifter touches are in the CSV; the device is a partial model, not the full VCU pinout. Connector designators `A` and `B` follow the manual.

### Power source

`MRIGN_12V` is the main-relay-switched 12 V bus, downstream of the main relay the VCU controls, so the gear inputs and the node are only live when the VCU is up. The exact distribution point is **?** (INFERRED). Never permanent battery: a stuck relay would hold a gear input live with the car off (VERIFIED rule, handoff).

## Net names

Nets are by function; the same name is the same net everywhere. `SPARE_` = unused cavity (cavity plug), `DNC_` = do not connect (board function that must stay untouched). `VCU_*SW` are the four request lines. `NODE_12V_F` is the one fused feed. `BTN_RTN` and `LED_RTN` are both ground at the board and must stay separate wires all the way to the faceplate (VERIFIED, phantom-press rule in pin-map.md).

## RapidHarness steps

Same procedure as the 997 VCU+ Device, folder `Home > Black Moon`:

1. **Devices.** New Device `BM-DTM12`; add connectors P1 (library DTM06-12S if present, else generic 12-cavity) and J1 (DTM04-12P or generic); Electrical Interface > Import ICD > `BM_DTM12_ICD_RevB.csv`. New Device `BM-FACEPLATE`, J1 generic 12-cavity, import `BM_Faceplate_ICD_RevB.csv`. Repeat for `BM-RELAY-BOARD` (J1 generic 40-cavity, J2 generic 18-cavity screw terminal, J3 2-cavity, J4 3-cavity), `BM-CAN-XCVR` (J1 4, J2 2), `BM-VCU275` (connectors named `A` and `B`, use the AEM 105-way library parts if present, otherwise generic), `BM-FUSE` (J1 2).
2. **Harness.** New harness `BM-SHIFTER-HARNESS-REVB`. Place one instance of each Device. Add splice `SP1`.
3. **Wires.** Draw the 40 rows of `BM_Shifter_WireList_RevB.csv` in order, wire number as the label, gauge and colour from the list, twist W15 with W16 and W39 with W40. Put the inline part text in the wire note.
4. **Check.** Every cavity named `SPARE_` gets a cavity plug; every `DNC_` cavity stays empty; `BTN_RTN` and `LED_RTN` are two wires on both sides of the DTM; every DTM cavity has exactly one wire on P1 and one on J1; nothing lands on the relay board J1.39 or J1.40.
5. Export the wire list from RapidHarness and diff it against the CSV before anything is cut.

## Open before the next revision

- Tony: `PrkSw/RevSw/NtrlSw/DrvSw_InputSelect` assignments and `DGx_SW_Polarity` (see `Setup/questionnaire.md`). Decides whether the relay commons collapse onto one fused feed.
- DTM contact and wedge part numbers, and the panel-mount or pigtail form of the DTM04-12P receptacle.
- Faceplate termination at the switches and LEDs (solder or spade).
- Relay terminal NC/COM/NO order off the silkscreen.
- Main-relay-switched 12 V take-off point and the chassis ground stud.
- Park brake (CH5): feed, interlock, and whether it belongs on this node.
- Bench test 2 still gates stage 3. The harness can be built and the console side used with stage 1 and 2 firmware; W23 to W28 stay disconnected at the VCU until stage 3 is signed off.
