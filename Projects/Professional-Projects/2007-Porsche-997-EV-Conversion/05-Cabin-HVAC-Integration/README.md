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
│       ├── Compressor Bracket.STEP                    # neutral export of the current part
│       ├── Compressor Bracket rev1 3d print.SLDPRT    # rev1 as prepared for the test print
│       └── OG Compressor Bracket rev1 3d print.SLDPRT # original rev1 before print edits
├── Firmware/      # (empty)
├── Manufacturing/
│   └── Compressor-Bracket/
│       ├── Flat pattern - Compressor Bracket.DXF      # unfolded profile for laser cutting
│       ├── Bambu-Files/Compressor Bracket.3mf         # Bambu Studio slice of the test print
│       └── xTool-Files/AC Compressor.xs               # xTool Studio laser-cut project
└── Media/         # (empty)
```

`Bambu-Files/` holds slicer projects for 3D-printed test fits. `xTool-Files/`
holds xTool Studio projects for the laser-cut sheet-metal part. The folder
name keeps the brand's own lowercase `x`, the same way `src` keeps the spelling
its tool dictates.

## Build log

| Date | Notes |
|------|-------|
| 2026-09-15 | Compressor bracket first modelled and sliced for a test print |
| 2026-09-16 | Test print revised; slice updated |
| 2026-09-17 | Bracket reworked as sheet metal; flat pattern DXF and xTool project created |
