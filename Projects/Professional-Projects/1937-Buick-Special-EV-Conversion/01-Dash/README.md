# Dash

The original 1937 dash stays in the car, with our own electronics behind it so it
works as it did from the factory.

**Status:** design. The dash board isn't built yet; its processor is the Renesas RL78/D1A (chosen in the product requirements document, PRD v0.16; current draft v0.42). On the bench, two ESP32s stand in for the car and the dash: the two-board CAN (Controller Area Network) test passed on 2026-11-19, and one X27 gauge motor has followed the gear since 2026-11-20.
- **Speedometer (owner, 2026-11-11):** the original head stays, turned by a bought cable drive box (Dakota Digital ECD-200BT-1) from a speed pulse on our board. Our board also drives the four small-gauge steppers. Nothing ordered: gated on the coin torque test. The box's printed mount is its own subproject, [`03-ECD-Mount`](../03-ECD-Mount/README.md).
- **Gear indicator (customer, 2026-11-11):** option 1. A small gauge, bottom right in Regen kW's place, becomes the gear gauge.
- **CAN bench (2026-11-12):** `Firmware/Fake-VCU/` is an ESP32 program that pretends to be the Dynam VCU+, the car's vehicle control unit (VCU). It sends the VCU's dash messages, plus our own battery message (ID 310), through a TJA1050 CAN transceiver. On the bench it runs in self-test mode, with 0 errors. `Electrical/Dash-Bench-Test-BOM.xlsx` lists the bench test parts.
- **Dash Brain (2026-11-13):** `Firmware/Dash-Brain/` runs on a second ESP32. It receives and decodes those messages and works out where each needle should point. Since 2026-11-17 it has driven one X27 on the bench through a DRV8908-Q1EVM (PRD milestone M1); `Firmware/X27-SPI-Test/` is the bench program that first proved that SPI (Serial Peripheral Interface) link. On 2026-11-19 it ran on one bus with the Fake VCU, with 0 receive and 0 bus errors, so the decoding is proven. Since 2026-11-20 the X27 has followed the gear from power-up.

- `Docs/PRD.md` is the requirements draft (v0.42) for the electronics behind the faceplate. Its section 3 names the processor, the Renesas RL78/D1A R5F10DMJCLFB#12, which also drives the four gauge motors itself, and ends with the board's parts listed by maker. v0.18 was rewritten to the current design only; the chips considered on the way (ESP32-S3, TI MSPM0G3519-Q1, Renesas RL78/F24 and RL78/F15) are in the file's git history.
- `Docs/Original-Gauges.md` is the bench log characterizing the original instruments. The owner repaired the speedometer head's odometer and trip meter on 2026-12-04; the box's cable turns them with the needle.
- `Docs/Ideas.md` holds the owner's wishes that aren't requirements yet. First entry (2026-11-19): the gear selector should keep an old, springy feel as it changes gear.
- `Docs/Feature-Ideas/` holds five dash features proposed on 2026-12-04 that keep the original look, one document each, for the owner to review: speed without a GPS fix, ready to drive shown by the needles, warning flash patterns, fault codes on the needles, and the Charge needle while charging. Ideas 1 (motor speed as the backup without GPS) and 3 (a flash pattern per kind of warning) were decided on 2026-12-04 and are in PRD v0.27; the other three are still proposals.
- `Docs/gear-indicator-options.svg` and `.docx` are the five gear-indicator options proposed to the customer: the drawing and the scope of each. Kept at Rev A, as issued.
- `Electrical/Dash-Board-Circuit-Design.md` is the dash board's circuit design, draft v0.13, with the owner's decisions on its proposals (2026-12-03 and 2026-12-04: three panel lamps, the gear selector off this board, a board-temperature thermistor and a humidity sensor), the buck's low-side MOSFET and inductor (2026-12-04), and the part numbers of the power input and the buck (5.1 and 5.2, v0.9 and v0.10), the processor (5.3, v0.11) and CAN (5.5, v0.12). It is the basis for the Altium schematic: power, processor pins, gauges, CAN, inputs, outputs (the turn arrows and clicker included), USB, board sensors and the harness connector, which v0.13 (2026-12-10) lays over four A3 sheets instead of nine.
- `Electrical/1937-Buick-Instrument-Cluster/` is the Altium Designer 26 project, started on 2026-12-10 from the Altium 365 workspace's default PCB project template: schematic `AZR-E02-261210-001`, Rev A, four A3 sheets, metric with a 2.54 mm grid. Sheet 1, `1937-Buick-Instrument-Cluster-Power.SchDoc`, is set up and still empty; sheets 2 to 4 are to be added; the board, BOM and output jobs are the template's defaults. Altium's `History/` and `__Previews/` caches are git-ignored.
- `Electrical/Speedometer-Drive-All-In-One-Parts-List.md` and `Speedometer-Drive-All-In-One-BOM.xlsx` list the chosen speedometer drive: the Dakota box, its cable and the speed-pulse stage on our board.
- **Superseded (2026-11-11), kept as the rejected alternative:** the make-our-own speedometer drive, a stepper on the head: `Docs/Speedometer-Drive-Recommendation.md`, `Electrical/Speedometer-Drive-Parts-List.md`, `Electrical/Speedometer-Drive-DigiKey-BOM.xlsx`. Its drawing, `AZR-BUICK-TS-002`, was withdrawn and deleted on 2026-12-03 (in the git history).
- `Mechanical/Faceplate/` holds the faceplate drafts v1–v10, as SVGs for a 250 × 137.5 mm plate. Every draft is kept. It also holds `gen_faceplate.py`, which builds the newest draft. v10 (2026-12-04) is the plate as chosen: option 1 with the original look, opening onto the speedometer head's own dial, SAFETY FIRST printed red, and the gear gauge reading P, R, N, D from the top, as a shift lever does (owner, PRD FR-23). v9 (2026-12-03) is the same plate with the gear scale the other way up, P at the bottom. Drawing `AZR-BUICK-TS-003` Rev B shows v10 at full size.
- `Docs/Vendor-Docs/` holds the Dynam Labs VCU+ Quick Start Guide, Plugin Reference Manual and CAN database (`dynam-VCU+.dbc`, version 1.0, from Dynam's public [vcu-dbc](https://github.com/dynamlabs/vcu-dbc) repository, 2026-11-12). The car uses this VCU, and the dash reads its CAN data.
- `Mechanical/3D-Scans/` holds 3D scans (STL) of the cluster case and the speedometer head; `Mechanical/SolidWorks/` holds SolidWorks models of both, `DASH-ASSEMBLY.SLDASM`, and the PCB plate part `PCB-Plate.SLDPRT` (2026-12-08). The PCB baseplate's exports of 2026-11-26 lay flat at about 240 × 120 × 5 mm, with a Ø135 mm half-circle notch for the speedometer head and R5 corners, and no mounting holes (read 2026-12-03); its 2026-12-11 save changed shape, so those sizes need reading again from the SolidWorks model. The board outline and its fixings are still to be set from it.
- `Docs/Service-Manual/` holds two photos of the wiring behind the cluster (2026-11-26).
- `Media/` holds photos of the original dash, cluster and speedometer head.
- **Next:** pull the CAN wires on the bench and check the needles fall back (P within 500 ms expected); validate the speed-pulse stage, then one small-gauge stepper (simulation first); the coin torque test on the speedometer head; the open items in `Docs/Original-Gauges.md` and the open questions in the PRD (section 9).

## Drawings

Concept work is drawn on the Aozora Technical Sketch sheet (ISO A3). One drawing number per
concept, sheets `n OF m`; the numbering rules and the register of issued numbers are in the
Aozora Brand Kit, in the company's private `Aozora-EE/Aozora-Internal` repo. Since 2026-12-10 a
number reads `AZR-<department><stage>-<yymmdd>-<serial>`; the schematic below is the first, and the
sketches, issued earlier, keep their `AZR-BUICK-TS-<nnn>` numbers. Each set sits beside its source files and
is regenerated by the script next to it.

| Drawing | Sheets | Title | Where | Source and script |
|---|---|---|---|---|
| `AZR-BUICK-TS-001` | 2 | Gear indicator options: the five options with details and notes (1), what each option is and entails (2). The customer chose option 1 (2026-11-11) | `Docs/` | `gear-indicator-options.svg`, `.docx`; `make_gear_indicator_sheets.py` |
| `AZR-BUICK-TS-003` | 1 | Dash face as chosen, Rev B (2026-12-04): faceplate v10 at full size in an indicative cluster case, with the green turn arrows beside Charge and Battery °C; details of Motor °C, Charge, Battery °C, Gear (P R N D from the top) and the left arrow. Rev A (2026-12-03) drew v9 | `Mechanical/Faceplate/` | `gen_faceplate.py` (v10); `make_faceplate_sheet.py` |
| `AZR-E02-261210-001` | 4 | Instrument cluster schematic, Rev A, in capture since 2026-12-10: Power and Harness Connector (1); Processor, CAN and Gauges (2); Inputs and Outputs (3); USB Service Port and Sensors (4) | `Electrical/1937-Buick-Instrument-Cluster/` | Altium Designer 26, from `Dash-Board-Circuit-Design.md` v0.13 |

`AZR-BUICK-TS-002` (speedometer drive, stepper on the head; superseded 2026-11-11) was withdrawn and its files deleted on 2026-12-03 at the owner's request. It is in the git history; its number is not reused.

Each sheet is kept as PDF (print), PNG (300 dpi) and SVG (master).
