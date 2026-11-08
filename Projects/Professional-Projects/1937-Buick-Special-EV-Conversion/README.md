# 1937 Buick Special — EV Conversion

Electric conversion of a 1937 Buick Special. The original dash stays in the car,
and an ESP32 behind it drives the dash internals so it works as it did from the
factory.

**Status:** `01-Dash` is in design. Nothing is built yet.
- Faceplate drafts v1–v8 and their generator are in `01-Dash/Mechanical/Faceplate/`.
- A requirements draft (PRD v0.3) and the bench log of the original gauges are in `01-Dash/Docs/`.
- Five gear-indicator options went to the customer on 2026-11-06 (`01-Dash/Docs/gear-indicator-options.*`), now also issued as Aozora Technical Sketch `AZR-BUICK-TS-001`.
- The speedometer drive (a stepper on the original head) is specified in `01-Dash/Docs/` and `01-Dash/Electrical/`, drawn as `AZR-BUICK-TS-002`. Nothing ordered: gated on the coin torque test.
- **Next:** finish characterising the original gauges, run the coin torque test, and get the customer's pick of gear-indicator option.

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
