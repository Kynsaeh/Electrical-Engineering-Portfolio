# Library

Shared reference material the projects in this portfolio design around. Original
design work lives in [`Projects/`](../Projects). Anything shared goes here, not
inside a project, so each item exists in exactly one place.

```
├── Parts/          one folder per purchased part: its 3D model, datasheet, and footprint together
└── Design-Guides/  how every build is done: wiring colors, labeling, and other house rules
```

## Parts

Each part gets its own folder, named `<vendor part number>_<description>`.
Everything about that part goes inside it: the 3D model (`.SLDPRT`), the vendor
datasheet (`.pdf`), and any Altium symbol or footprint once one exists.

| Part | Files | Used by |
|------|-------|---------|
| [McMaster-Carr 91920A046, female-threaded hex standoff](Parts/91920A046_Female-Threaded-Hex-Standoff) | 3D model, datasheet | [06 — DC-DC Converter & Charger](../Projects/Professional-Projects/2007-Porsche-997-EV-Conversion/06-DCDC-Converter-and-Charger), Charger Enclosure assembly |
| [McMaster-Carr 91020A430, click-lock push-in rivet](Parts/91020A430_Click-Lock-Push-In-Rivet) | 3D model | [02 — Thermal Management System](../Projects/Professional-Projects/2007-Porsche-997-EV-Conversion/02-Thermal-Management-System), Hose Clip assemblies (`Mechanical/Hose-Clips/Hose Clip Assembly 1.SLDASM`, `Hose Clip Assembly 2.SLDASM`) |

**Path note.** SolidWorks resolves referenced parts by absolute path. These
parts moved from `Library\Mechanical` into their own folders under
`Library\Parts`. If an assembly reports a missing standoff or rivet, browse to
that part's folder when prompted and resave the assembly so the reference
updates.

## Design Guides

House rules every build follows, written here once instead of per project.

| File | Covers |
|------|--------|
| [`Low-Voltage-Wiring-Guide.md`](Design-Guides/Low-Voltage-Wiring-Guide.md) | 12 V harness wire colors, reserved HV and SRS colors, wire spec and gauge, labeling |
| [`High-Voltage-Wiring-Guide.md`](Design-Guides/High-Voltage-Wiring-Guide.md) | EV traction system: orange cable, polarity marking, cable spec, shielding, HVIL, isolation, warning labels |
