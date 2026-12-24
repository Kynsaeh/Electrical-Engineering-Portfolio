# 05 — Cabin HVAC Integration

Keeping cabin heating and air conditioning working after the engine-driven A/C
compressor is gone. The electric compressor needs its own mount in the
converted car, and that bracket is the first piece of this subsystem to be
designed.

**Status:** Compressor bracket modelled, 3D-printed for test fit, and flat
pattern exported for laser cutting. The compressor, a Benling DM34A1-G2901X, is
documented for the harness in [07](../07-Vehicle-Wiring-Harness/Benling-AC-Compressor/notes.md);
the refrigerant circuit is not yet documented.

---

## Directory layout

```
├── Docs/          # (empty) compressor datasheet, refrigerant loop notes
├── Electrical/    # (empty) compressor power and control wiring
├── Mechanical/
│   └── Compressor-Bracket/
│       ├── Compressor Bracket.SLDPRT                  # current sheet-metal bracket (2026-09-17)
│       ├── Compressor Bracket rev1 3d print.SLDPRT    # rev1 as prepared for the test print
│       └── OG Compressor Bracket rev1 3d print.SLDPRT # original rev1 before print edits
├── Firmware/      # (empty)
├── Manufacturing/ # (empty)
└── Media/         # (empty)
```

## Build log

| Date | Notes |
|------|-------|
| 2026-09-15 | Compressor bracket first modelled and sliced for a test print |
| 2026-09-16 | Test print revised; slice updated |
| 2026-09-17 | Bracket reworked as sheet metal; flat pattern DXF and xTool project created |
| 2026-12-23 | STEP export and Bambu slice removed (owner): SolidWorks, DXF and xTool files only |
| 2026-12-23 | DXF flat pattern and xTool project removed (owner): SolidWorks files and 3D scans only |
