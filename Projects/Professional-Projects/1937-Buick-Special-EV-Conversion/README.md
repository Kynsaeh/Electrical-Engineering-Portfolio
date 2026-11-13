# 1937 Buick Special — EV Conversion

Electric conversion of a 1937 Buick Special. The original dash stays in the car,
and an ESP32 behind it drives the dash internals so it works as it did from the
factory.

**Status:** `01-Dash` is in design. The dash itself isn't built yet; CAN bench testing started on 2026-11-12.
- Faceplate drafts v1–v8 and their generator are in `01-Dash/Mechanical/Faceplate/`.
- A requirements draft (PRD v0.4) and the bench log of the original gauges are in `01-Dash/Docs/`.
- Five gear-indicator options went to the customer on 2026-11-06 (`01-Dash/Docs/gear-indicator-options.*`), also issued as Aozora Technical Sketch `AZR-BUICK-TS-001`. The customer chose option 1 on 2026-11-11: a small gauge, in Regen kW's place, becomes the gear gauge.
- Speedometer (owner, 2026-11-11): the original head stays, turned by a bought cable drive box (Dakota Digital ECD-200BT-1) from a speed pulse on our board. Our board also drives the four small gauges. Parts and BOM are in `01-Dash/Electrical/`. The earlier stepper-on-the-head drive (`AZR-BUICK-TS-002`) is superseded. Nothing ordered: gated on the coin torque test.
- CAN bench (2026-11-12): a fake VCU, an ESP32 with a CAN transceiver, sends the Dynam VCU+ dash messages on the bench (`01-Dash/Firmware/Fake-VCU/`).
- **Next:** validate the speed-pulse stage, then one small-gauge stepper (simulation first); run the coin torque test; settle the open questions in the PRD (section 9).

Drawings follow the Aozora numbering (`AZR-BUICK-TS-<NNN>`, one number per concept, sheets
`n OF m`); `01-Dash/README.md` lists them and the
[Aozora Brand Kit](../../Personal-Builds/01-Projects/Aozora/Brand/Brand-Kit.md) keeps the register.

---

## Directory Layout

```
└── 01-Dash/    # original dash with our own electronics behind it
```

Each subproject is numbered and uses the repository's standard folders: `Docs/`,
`Electrical/`, `Mechanical/`, `Firmware/`, `Manufacturing/` and `Media/`.

## Build Log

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
