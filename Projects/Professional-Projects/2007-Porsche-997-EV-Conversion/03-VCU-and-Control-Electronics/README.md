# 03 — VCU & Control Electronics

The vehicle control unit (VCU) and the low-voltage electronics around it: the
Dynam Labs VCU+, its connector pinouts, and the plate it mounts on.

**Status:** VCU+ interface control document at Rev A and pinout at Rev B.
Mounting plate modelled, test-fit piece printed, and flat pattern exported for
laser cutting. Firmware and schematics not started.

---

## Directory layout

```
├── Docs/
│   ├── 997EV_VCUplus_ICD_RevA.csv           # interface control document, Rev A (pin to signal name)
│   ├── 997EV_VCUplus_Pinout_RevB.csv        # full pinout sheet, Rev B
│   └── Vendor-Docs/                         # Dynam Labs VCU+ quick start guide and plugin reference manual
├── Electrical/    # (empty)
├── Mechanical/
│   └── VCU-Bracket/
│       ├── VCU Plate.SLDPRT                 # mounting plate (2026-09-17)
│       ├── VCU Plate.STEP                   # neutral export of the plate
│       └── Final Test Piece.STEP            # test-fit piece as printed
├── Firmware/      # (empty)
├── Manufacturing/
│   └── VCU-Bracket/
│       ├── VCU Plate.DXF                    # flat profile for laser cutting
│       ├── Bambu-Files/Vacuum Pump Piece.3mf  # Bambu Studio slice of VCU Plate.STEP
│       └── xTool-Files/VCU-xTool.xs         # xTool Studio laser-cut project
└── Media/         # (empty)
```

`Bambu-Files/` holds slicer projects for 3D-printed test fits. `xTool-Files/`
holds xTool Studio projects for the laser-cut plate. The folder name keeps the
brand's own lowercase `x`, the same way `src` keeps the spelling its tool
dictates.

## Build log

| Date | Notes |
|------|-------|
| 2026-09-16 | VCU plate modelled and sliced for a test print |
| 2026-09-17 | Plate revised; DXF flat pattern and xTool project created |
| 2026-09-18 | VCU+ pinout Rev B completed |
| 2026-09-30 | Pinout Rev B updated: radiator and condenser fan relay coils (K10, K11) moved to low-side outputs J3.22 and J3.23 |
