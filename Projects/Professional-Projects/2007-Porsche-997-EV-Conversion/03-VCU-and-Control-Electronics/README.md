# 03 — VCU & Control Electronics

The vehicle control unit (VCU) and the low-voltage electronics around it: the
Dynam Labs VCU+, its connector pinouts, and the plate it mounts on.

**Status:** VCU+ pinout documented to Rev B with connector cavity maps. Mounting
plate modeled, test-fit piece printed, and flat pattern exported for laser
cutting. Firmware and schematics not started.

---

## Directory Layout

```
├── Cad/
│   └── VCU-Bracket/
│       ├── VCU Plate.SLDPRT                 # mounting plate (2026-09-17)
│       ├── VCU Plate.STEP                   # neutral export of the plate
│       ├── VCU Plate.DXF                    # flat profile for laser cutting
│       ├── Final Test Piece.STEP            # test-fit piece as printed
│       ├── Bambu-Files/Vaccum Pump Piece.3mf  # Bambu Studio slice of VCU Plate.STEP (file name kept as saved by the slicer)
│       └── xTool-Files/VCU-xTool.xs         # xTool Studio laser-cut project
├── Docs/
│   ├── 997EV_VCUplus_ICD_RevA.csv           # interface control document, Rev A
│   ├── Dynam_Labs_VCU_Quick_Start_Guide.pdf
│   ├── Dynam_Labs_VCU_Plugin_Reference_Manual.pdf
│   ├── Connector-Face-Views/                # TE 1437290-series connector face drawings
│   └── Pinouts/                             # Rev B pinout sheet (csv/html/pdf), cavity maps, and the scripts that generate them
├── Firmware/      # (empty)
└── Schematics/    # (empty)
```

`Bambu-Files/` holds slicer projects for 3D-printed test fits. `xTool-Files/`
holds xTool Studio projects for the laser-cut plate. The folder name keeps the
brand's own lowercase `x`, the same way `src` keeps the spelling its tool
dictates.

## Build Log

| Date | Notes |
|------|-------|
| 2026-09-16 | VCU plate modeled and sliced for a test print |
| 2026-09-17 | Plate revised; DXF flat pattern and xTool project created |
| 2026-09-18 | VCU+ pinout Rev B and connector cavity maps generated |
