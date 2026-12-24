# 1937 Buick Special — EV Conversion

Electric conversion of a 1937 Buick Special. The original dash stays in the car,
and a custom board behind it, built around a Renesas RL78/D1A, drives the dash
internals so it works as it did from the factory.

**Status:** `01-Dash` is in design. The dash board isn't built yet; on the bench, two ESP32s stand in for the car and the dash, and the two-board CAN (Controller Area Network) test passed on 2026-11-19.
- Faceplate drafts v1–v10 and their generator are in `01-Dash/Mechanical/Faceplate/`. v10 is the plate as chosen, with the gear scale reading P, R, N, D from the top, drawn at full size with the green turn arrows on `AZR-BUICK-TS-003` Rev B (2026-12-04).
- The product requirements document (PRD, draft v0.42) and the bench log of the original gauges are in `01-Dash/Docs/`. The processor is the Renesas RL78/D1A R5F10DMJCLFB#12, which also drives the four gauge motors (owner, 2026-11-26). The dash board's circuit design, the basis for the Altium schematic, is at draft v0.13 in `01-Dash/Electrical/`; the schematic itself, `AZR-E02-261210-001` (four sheets), was started in Altium Designer 26 on 2026-12-10 in `01-Dash/Electrical/1937-Buick-Instrument-Cluster/`.
- Five gear-indicator options went to the customer on 2026-11-06 (`01-Dash/Docs/gear-indicator-options.*`), also issued as Aozora Technical Sketch `AZR-BUICK-TS-001`. The customer chose option 1 on 2026-11-11: a small gauge, in Regen kW's place, becomes the gear gauge.
- Speedometer (owner, 2026-11-11): the original head stays, turned by a bought cable drive box (Dakota Digital ECD-200BT-1) from a speed pulse on our board. Our board also drives the four small gauges. Parts and BOM (bill of materials) are in `01-Dash/Electrical/`. The earlier stepper-on-the-head drive is superseded; its drawing, `AZR-BUICK-TS-002`, was withdrawn and deleted on 2026-12-03. Nothing ordered: gated on the coin torque test.
- CAN bench (2026-11-12): a fake vehicle control unit (VCU), an ESP32 with a CAN transceiver, sends the Dynam VCU+ dash messages on the bench (`01-Dash/Firmware/Fake-VCU/`). A second ESP32, the Dash Brain (`01-Dash/Firmware/Dash-Brain/`), decodes them with 0 errors (2026-11-19) and moves one X27 gauge motor to follow the gear (2026-11-20).
- `02-Upper-Strut-Bracket` (2026-12-04): the upper strut bracket and a right-hand one, as SolidWorks parts, with a 3D scan of the strut. The part is down to 14 MB from 192 MB, so it is now in the repository.
- `03-ECD-Mount` (2026-12-02): a printed mount for the Dakota ECD-200BT-1 drive box, as a SolidWorks part.
- `04-Pedal-Mount` (2026-12-22): a pedal mount, as SolidWorks parts, with the 3D scan it was modelled from.
- **Next:** pull the CAN wires on the bench and check the needles fall back; validate the speed-pulse stage, then one small-gauge stepper (simulation first); run the coin torque test; settle the open questions in the PRD (section 9).

Documents carry Aozora numbers: since 2026-12-10, `AZR-<department><stage>-<yymmdd>-<serial>`
(the schematic is `AZR-E02-261210-001`); the three earlier sketches keep their `AZR-BUICK-TS-<nnn>`
numbers as issued. One number per concept, sheets `n OF m`. `01-Dash/README.md` lists them and
the Aozora Brand Kit, in the company's private `Aozora-EE/Aozora-Internal` repo, keeps the rules
and the register.

---

## Directory layout

```
├── 01-Dash/                 # original dash with our own electronics behind it
├── 02-Upper-Strut-Bracket/  # upper strut bracket and its right-hand version
├── 03-ECD-Mount/            # printed mount for the Dakota ECD-200BT-1 speedometer drive box
└── 04-Pedal-Mount/          # pedal mount
```

Each subproject is numbered and uses the repository's standard folders: `Docs/`,
`Electrical/`, `Mechanical/`, `Firmware/`, `Manufacturing/` and `Media/`.

## Build log

| Date | Notes |
|------|-------|
| 2026-10-29 | Project folder set up |
| 2026-10-29 | Subsystem folders replaced with `01-Dash/` |
| 2026-10-29 | Faceplate drafts v1–v8 and `gen_faceplate.py` |
| 2026-10-29 | Dash requirements draft, `01-Dash/Docs/PRD.md` v0.2 |
| 2026-11-05 | Cluster out of the car; bench log of the original gauges started (`01-Dash/Docs/Original-Gauges.md`) |
| 2026-11-06 | Gear indicator options, first issue for customer review. Speedometer drive parts list and DigiKey BOM |
| 2026-11-08 | Gear indicator options and the speedometer drive issued on the Aozora Technical Sketch sheet: `AZR-BUICK-TS-001` (2 sheets) and `AZR-BUICK-TS-002` (2 sheets). Speedometer drive recommendation saved to `01-Dash/Docs/` |
| 2026-11-11 | Hybrid speedometer chosen: the Dakota cable drive box turns the original head. Customer chose gear-indicator option 1. PRD v0.4. Dakota parts list and BOM; the make-our-own drive (parts list, BOM, recommendation, `AZR-BUICK-TS-002`) marked superseded |
| 2026-11-12 | Dynam VCU+ CAN database filed in `01-Dash/Docs/Vendor-Docs/`; bench test BOM. Fake VCU firmware (`01-Dash/Firmware/Fake-VCU/`) sends the dash messages and our battery message (ID 310); runs on the bench in self-test mode with 0 errors. X27, DRV8908-Q1 and R-78E datasheets filed in the Library |
| 2026-11-13 | Dash Brain firmware (`01-Dash/Firmware/Dash-Brain/`) on a second ESP32 receives and decodes the dash messages |
| 2026-11-17 | PRD v0.5 (the BRIGHT LIGHTS lamp flashes for warnings) and v0.6 (every open question closed). `01-Dash/Firmware/X27-SPI-Test/` drives an X27 from an ESP32 through the DRV8908-Q1EVM; the Dash Brain drives one X27 (PRD milestone M1) |
| 2026-11-18 | PRD v0.7–v0.11: wake wires stay hard-wired, 12-pin Amphenol ATM harness connector, processor review; TI MSPM0G3519-Q1 chosen under the owner's AEC-Q100 rule |
| 2026-11-19 | Two-board CAN test passed: the Fake VCU's gear buttons reach the Dash Brain with 0 receive and 0 bus errors |
| 2026-11-20 | Bench X27 follows the gear from power-up. 3D scans and SolidWorks models of the cluster case and speedometer head (`01-Dash/Mechanical/`) |
| 2026-11-23 | PRD v0.12: two processor candidates, the Renesas RL78/F24 and the TI MSPM0G3519-Q1 |
| 2026-11-24 | PRD v0.13 (IPC Class 3 build, NFR-9) and v0.14 (TI MSPM0G3519-Q1 chosen, two gauge drivers) |
| 2026-11-26 | PRD v0.15–v0.18: processor moved to Renesas, the RL78/D1A R5F10DMJCLFB#12, which drives the four X27s itself; one 5 V rail from an always-on buck. The processor review and its notes removed from the repository |
| 2026-11-26 | Cluster case and dash assembly models refreshed; PCB baseplate (STEP and print slice) added in `01-Dash/Mechanical/SolidWorks/`; two photos of the wiring behind the cluster in `01-Dash/Docs/Service-Manual/` |
| 2026-12-02 | `02-Upper-Strut-Bracket/` and `03-ECD-Mount/` set up as separate subprojects. ECD mount: SolidWorks part, three STEP exports and the test-print slice. Strut bracket: README only, its 192 MB SolidWorks part stays outside the repository until a STEP export is added |
| 2026-12-03 | PRD v0.19–v0.23: the speedometer follows the VCU+'s GPS ground speed and reads 0 in reverse (owner); turn-signal arrows in the cluster case and a relay clicker, run straight from the front turn-signal wires (FR-37, FR-38); OQ-24, where the hazard switch goes; stale and duplicate lines cleaned up. Dash board circuit design draft v0.4 (`01-Dash/Electrical/`), its proposals decided by the owner: the harness connector is full at 12 wires with the speed-pulse return, and the high beam wakes the board so its lamp lights with the key off |
| 2026-12-03 | Dash face as chosen drawn: faceplate v9 (option 1 with the original look: the plate opens onto the speedometer head's own dial, SAFETY FIRST printed red, gear gauge P at the bottom to D at the top) and drawing `AZR-BUICK-TS-003` at full size, with the turn arrows green, in the upper corners beside Charge and Battery °C (owner; PRD v0.24, circuit design v0.5). `AZR-BUICK-TS-002`, the superseded stepper-on-the-head speedometer drive, withdrawn and deleted (owner) |
| 2026-12-04 | The owner repaired the speedometer head's odometer and trip meter, and both work; the drive box's cable turns them with the needle. PRD v0.25: FR-5 rewritten, FR-3 no longer bends the pulse rate freely, OQ-25 added. Turns per mile can now be counted on the bench |
| 2026-12-04 | Five dash feature ideas that keep the original look, one document each in `01-Dash/Docs/Feature-Ideas/`, for the owner's review: speed without a GPS fix, ready shown by the needles, warning flash patterns, fault codes on the needles, Charge needle while charging |
| 2026-12-04 | PRD v0.26: the hazards get a separate button, made to match the car's original cream knobs (owner, OQ-24). Where it goes and the switch behind it stay open |
| 2026-12-04 | PRD v0.27, the owner's decisions on dash feature ideas 1 and 3: motor speed is the speedometer's backup while there is no GPS fix (FR-2), and the BRIGHT LIGHTS lamp flashes a different pattern for each kind of warning (FR-34). OQ-26 and OQ-27 added |
| 2026-12-04 | PRD v0.28: the gear scale turned over (owner), P at the top, where the needle rests, and D at the bottom (FR-23). PRD v0.29: from the top it reads P, R, N, D, as a shift lever does (owner, OQ-28 answered). Faceplate v9 and `AZR-BUICK-TS-003` are to be redrawn |
| 2026-12-04 | Faceplate v10 and `AZR-BUICK-TS-003` Rev B: the gear scale reads P, R, N, D from the top. The Dash Brain bench firmware runs the same order (it compiles; not yet flashed). PRD v0.30 points at v10 |
| 2026-12-04 | Owner's answers before the Altium schematic: three panel lamps; the gear selector's electronics stay off the dash board; the box's speed input is proved on the bench. PRD v0.31, circuit design v0.6 |
| 2026-12-04 | PRD v0.32: RECOM's buck modules checked against the ISL78201 and left off (owner), since their current at rest breaks the dash board's 1 mA sleep limit |
| 2026-12-04 | Circuit design v0.7, PRD v0.33: the buck's low-side MOSFET (Diodes DMTH6016LFDFWQ-7R) and inductor (Bourns SRP4020TA-100M, stocked by DigiKey). Their datasheets and the ISL78201's are filed in the Library |
| 2026-12-04 | PRD v0.34: the RL78/D1A firmware is written, built and debugged in VS Code with Renesas' extensions, not e² studio (owner). The compiler is still open (OQ-22) |
| 2026-12-04 | Circuit design v0.8, PRD v0.35: board sensors (owner), a thermistor beside the processor (Vishay NTCS0603E3103FLT) and a humidity and air-temperature sensor (TI HDC3021QDEHRQ1, since Renesas' humidity sensors are all obsolete), so the dash records its own highest temperatures and humidity. Both datasheets filed in the Library. PRD v0.36: the owner accepted the TI sensor |
| 2026-12-04 | Circuit design v0.9, PRD v0.37: part numbers for the Altium schematic's sheet 1, the power input (Bourns SMBJ24CA-Q TVS, TI BZX84C15VDBZRQ1 gate clamp, π filter and bulk capacitor), and net names for the 12 V rails and the harness connector. TVS and Zener datasheets filed in the Library |
| 2026-12-04 | Circuit design v0.10, PRD v0.38: the power circuit drafted in full. Part numbers for sheet 2, the buck; checking its loop at our load found the compensation resistor R3 copied as 20 kΩ from a datasheet typo, corrected to 2.0 kΩ (phase margin about 78° instead of 33°, calculated); five output capacitors instead of four. The owner's suggestion for diagnosing the rest of the car (a CAN plug per bus and the VCU+'s Ethernet port, not the dash) kept in the PRD, not decided |
| 2026-12-04 | PRD v0.39: the hazard switch is a chrome toggle under the dash lip, beside the car's existing under-dash toggles, like a period accessory (owner, OQ-24) |
| 2026-12-04 | PRD v0.40: the hazard switch is a push button that looks like it belongs in the original car, instead of the toggle (owner, OQ-24). The car's own knobs all stay in use (owner). Proposed: a reproduction 1937 Buick knob under the dash lip, with a hidden step relay so one push turns the hazards on and the next turns them off |
| 2026-12-05 | Circuit design v0.11, PRD v0.41: part numbers for the Altium schematic's sheet 3, the processor: its decoupling, REGC and crystal capacitors, pull-ups, a red status LED (Rohm CSL0901VT1C, rated to 110 °C) and the E2 Lite header J3 (3M N2514-6002-RB), whose pins now come from Renesas' RL78 connection notes, R20UT1994 |
| 2026-12-05 | Circuit design v0.12, PRD v0.42: part numbers for sheet 5, CAN: TI's ESD2CAN24DBZRQ1 ESD diode, a footprint for TDK's ACT45B choke with 0 Ω straps fitted in its place, the split termination in 1206 for bus faults (still not fitted), and a 10 kΩ pull-up holding the transceiver in standby. Transceiver and ESD diode datasheets filed in the Library |
| 2026-12-10 | Altium Designer 26 project set up in `01-Dash/Electrical/1937-Buick-Instrument-Cluster/` (metric, 2.54 mm grid). The schematic takes Aozora number `AZR-E02-261210-001`, the first under the firm's numbering of that day, and is laid over four A3 sheets instead of the nine planned (circuit design v0.13): Power and Harness Connector; Processor, CAN and Gauges; Inputs and Outputs; USB Service Port and Sensors. Sheet 1 named and empty; sheets 2 to 4 still to add |
| 2026-12-23 | CAD sync, SolidWorks files only. `01-Dash/Mechanical/SolidWorks/`: cluster case, speedometer and dash assembly updated to the 2026-12-10 and 12-11 saves; PCB plate part `PCB-Plate.SLDPRT` added. `02-Upper-Strut-Bracket/`: the SolidWorks part (now 14 MB) and a right-hand bracket. `04-Pedal-Mount/` set up with its two SolidWorks parts |
| 2026-12-23 | STEP exports and 3MF print slices removed from every subproject (owner): SolidWorks files only. `01-Dash`: the PCB baseplate's STEP and slice; `03-ECD-Mount`: three STEP exports and the slice |
| 2026-12-23 | 3D scans added beside the SolidWorks parts (owner: scans are kept): `02-Upper-Strut-Bracket/Mechanical/3D-Scans/Strut-Scan.ply` and `04-Pedal-Mount/Mechanical/3D-Scans/Pedal-Scan.ply` |
