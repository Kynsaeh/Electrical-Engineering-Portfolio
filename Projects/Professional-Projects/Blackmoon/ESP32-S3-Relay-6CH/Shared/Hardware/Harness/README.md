# Gear selector harness, Rev A (RapidHarness)

Written 2026-09-24 after bench test 7 closed: buttons, LEDs, relays and the transceiver are all proven on the bench, so this is the car harness. Same method as the Porsche 997 harness: one RapidHarness Device per unit, signals imported from a header-less ICD CSV (`J1.<cavity>,SIGNAL`), and a wire list that is the source of truth for what gets drawn.

Sources, in order of authority: `../pin-map.md` and `../board-header-pinout.md` (board side, bench-verified), `../../../Stages/00-Sniffer/References/transceiver-wiring.md` (CAN side), `../../../Stages/01-Panel-Bench/References/bench-breadboard-v2.md` (inline parts), and the AEM VCU275 manual (`\\ESC-NAS\Electric Supercar Shared\Company Documents\Diagrams, pinouts, spec sheets\VCU 275.pdf`, Hardware Pinout p.13 to 18, Hardware Input Selection p.79 to 80, PRND p.85).

Every pin and part claim below is tagged **VERIFIED** (read from a document or measured on the bench) or **INFERRED** (my choice, needs a design review).

## Files

| File | RapidHarness Device | Connectors |
| --- | --- | --- |
| `BM_Faceplate_ICD_RevA.csv` | `BM-FACEPLATE` | J1, 12-way console connector |
| `BM_RelayBoard_ICD_RevA.csv` | `BM-RELAY-BOARD` | J1 40-pin Pico header (cavity = Pico position), J2 relay terminal 18-way, J3 DC input 2-way, J4 RS485 3-way (all DNC) |
| `BM_CANxcvr_ICD_RevA.csv` | `BM-CAN-XCVR` | J1 4-pin header, J2 CANH/CANL 2-way |
| `BM_VCU275_ICD_RevA.csv` | `BM-VCU275` | A and B, only the eight cavities this harness touches |
| `BM_Fuse_ICD_RevA.csv` | `BM-FUSE` | J1 inline fuse holder, 2 cavities |
| `BM_Shifter_WireList_RevA.csv` | the harness | 28 wires, one splice (SP1) |
| `DTM06-12S-console-pinout.md` | (reference) | The 12-way console connector cavity by cavity, board header photo locations, plug vs receptacle side |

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

**Recommendation for the design review (INFERRED):** ask Tony to put all four gear switches on digital inputs with 12 V = on. Then all four relay commons collapse onto `NODE_12V_F`, the VCU sensor rails stay out of the shifter node, and a dead node asserts nothing on every gear. That is a Rev B: W25 and W27 disappear, W20/W21 gain two branches, and the four VCU far ends change. Nothing on the console side moves.

## Design, unit by unit

### BM-FACEPLATE, J1 (12-way)

Ten conductors plus two spares, buttons on cavities 1 to 5 and LEDs on 7 to 11 so the two returns never sit next to each other. Connector not chosen yet (handoff said Deutsch DT or Molex MX150). INFERRED suggestion: Deutsch DT 12-way, receptacle `DT04-12P` on the faceplate side and plug `DT06-12S` on the harness, with the 20 to 22 AWG size 16 contacts, confirm the contact part numbers against the TE catalogue before buying. In RapidHarness pick the library connector, or a generic 12-cavity connector, and import the CSV.

- Buttons are momentary SPST, one leg to the GPIO wire, the other to `BTN_RTN`, commoned at the faceplate (VERIFIED, bench).
- LEDs: P red and R yellow carry a sealed inline resistor, N white and D green are bare (owner, 2026-09-22). All four cathodes commoned to `LED_RTN` at the faceplate.

### BM-RELAY-BOARD

**J1, 40-pin Pico HAT socket.** Cavity number = Pico position from `board-header-pinout.md` (VERIFIED against the Waveshare diagram). Wire by the silkscreen label, the position only says which row. Grounds are named by function: 28 `BTN_RTN`, 18 `LED_RTN`, 8 `CAN_GND`, the rest `SPARE_GND`. Do-not-use pins are `DNC_`.

The socket is a 2.54 mm female header, which is fine on the bench and not fine in a car. INFERRED recommendation: the board end of the console harness lands on a Pico-footprint proto HAT that plugs into the socket and carries the inline parts below plus the SN65HVD230, with the 12-way connector on it. The CSV does not change: the HAT's 40-pin cavities are the same positions.

**Inline parts at the board end** (bench-breadboard-v2.md, VERIFIED values):

| Net | Part |
| --- | --- |
| `BTN_P`, `BTN_R`, `BTN_N`, `BTN_D` | 1 kΩ series, plus a clamp diode to 3V3 (INFERRED part: BAT54S or similar), harness-side of the GPIO |
| `LED_N`, `LED_D` | 47 Ω series |
| `LED_P`, `LED_R` | none, the LED has its own resistor |

RapidHarness Free has no inline passive on the wire as far as I know; record them in the wire note (already in the wire list) and place them physically on the HAT or as heat-shrunk inline splices.

**J2, relay terminal (18-way).** Cavities 1 to 18 numbered per channel in the order NC, COM, NO (INFERRED: read the silkscreen on the green terminal before crimping and renumber the CSV if the order differs). Gear relays use NO so a dead node asserts nothing (VERIFIED rule, handoff). CH5 (park brake) and CH6 stay `SPARE_` in Rev A: the park brake feed, its interlock and whether it stays on this board are all open in `Setup/questionnaire.md`.

**J3, DC input.** `NODE_12V_F` on VIN, `GND_PWR` on GND. Board buck accepts 7 to 36 V (VERIFIED). The board's power ground is the logic ground (non-isolated buck, VERIFIED from the schematic), so W22 also gives the CAN transceiver its common-mode reference to the car. Relay coils run from the isolated B0505S, so coil current never flows in this wire.

**TVS.** Across J3.1 / J3.2 at the terminal. Standoff about 24 V, clamp under the buck's 36 V at the expected pulse; pick the exact part (SMBJ24A class) at the review (INFERRED). Fuse 3 A in `BM-FUSE` (INFERRED size; the board plus six coils is well under 1 A).

### BM-CAN-XCVR (SN65HVD230 breakout)

J1 pin order VCC, GND, CTX, CRX is the common breakout layout (INFERRED, wire by label). J2 is CANH, CANL. The breakout's own 120 Ω must be removed before it meets CAN3 (VERIFIED, transceiver-wiring.md, CAN3 is terminated at the VCU and the CCU). CAN3+ / CAN3− are VCU275 A-92 / A-93 (VERIFIED, manual p.16). Twisted pair, stub under 30 cm; land at whichever end of CAN3 is nearer, the VCU connector or the CCU pair, the ICD names the VCU end.

### BM-VCU275

Only the eight cavities the shifter touches are in the CSV; the device is a partial model, not the full VCU pinout. Connector designators `A` and `B` follow the manual.

### Power source

`MRIGN_12V` is the main-relay-switched 12 V bus, downstream of the main relay the VCU controls, so the gear inputs and the node are only live when the VCU is up. The exact distribution point is **?** (INFERRED). Never permanent battery: a stuck relay would hold a gear input live with the car off (VERIFIED rule, handoff).

## Net names

Nets are by function; the same name is the same net everywhere. `SPARE_` = unused cavity (cavity plug), `DNC_` = do not connect (board function that must stay untouched). `VCU_*SW` are the four request lines. `NODE_12V_F` is the one fused feed. `BTN_RTN` and `LED_RTN` are both ground at the board and must stay separate wires all the way to the faceplate (VERIFIED, phantom-press rule in pin-map.md).

## RapidHarness steps

Same procedure as the 997 VCU+ Device, folder `Home > Black Moon`:

1. **Devices.** New Device `BM-FACEPLATE`; add connector J1 (library part or generic 12-cavity); Electrical Interface > Import ICD > `BM_Faceplate_ICD_RevA.csv`. Repeat for `BM-RELAY-BOARD` (J1 generic 40-cavity, J2 generic 18-cavity screw terminal, J3 2-cavity, J4 3-cavity), `BM-CAN-XCVR` (J1 4, J2 2), `BM-VCU275` (connectors named `A` and `B`, use the AEM 105-way library parts if present, otherwise generic), `BM-FUSE` (J1 2).
2. **Harness.** New harness `BM-SHIFTER-HARNESS-REVA`. Place one instance of each Device. Add splice `SP1`.
3. **Wires.** Draw the 28 rows of `BM_Shifter_WireList_RevA.csv` in order, wire number as the label, gauge and colour from the list, twist W15 with W16. Put the inline part text in the wire note.
4. **Check.** Every cavity named `SPARE_` gets a cavity plug; every `DNC_` cavity stays empty; `BTN_RTN` and `LED_RTN` are two wires; nothing lands on J1.39 or J1.40.
5. Export the wire list from RapidHarness and diff it against the CSV before anything is cut.

## Open before Rev B

- Tony: `PrkSw/RevSw/NtrlSw/DrvSw_InputSelect` assignments and `DGx_SW_Polarity` (see `Setup/questionnaire.md`). Decides whether Rev B collapses the commons.
- 12-way connector family and contact part numbers.
- Relay terminal NC/COM/NO order off the silkscreen.
- Main-relay-switched 12 V take-off point and the chassis ground stud.
- Park brake (CH5): feed, interlock, and whether it belongs on this node.
- Bench test 2 still gates stage 3. The harness can be built and the console side used with stage 1 and 2 firmware; W23 to W28 stay disconnected at the VCU until stage 3 is signed off.
