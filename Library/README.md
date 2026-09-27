# Library

Parts other people made that the projects in this portfolio design around:
purchased hardware models, connector and component models, and vendor
datasheets. Nothing here is original design work; that lives in
[`Projects/`](../Projects). Anything downloaded goes here, not inside a
project, so each part exists in exactly one place.

```
├── Mechanical/    3D models of purchased hardware: fasteners, connectors, motors, modules
├── Electrical/    Altium symbols and footprints, connector pinouts (empty)
└── Datasheets/    vendor PDFs, named to match their model
```

**Naming.** Every file is named `<vendor part number>_<description>`, so the
model, the datasheet, and the order all match. A part's datasheet uses the same
name as its model, with `.pdf`.

## Mechanical

| File | Part | Used by |
|------|------|---------|
| `91920A046_Female Threaded Hex Standoff.SLDPRT` | McMaster-Carr 91920A046, female-threaded hex standoff | [06 — DC-DC Converter & Charger](../Projects/Professional-Projects/2007-Porsche-997-EV-Conversion/06-DCDC-Converter-and-Charger), Charger Enclosure assembly. Datasheet: `Datasheets/91920A046_Female Threaded Hex Standoff.pdf`. |
| `91020A430_Click-Lock Shank Push-In Rivets.SLDPRT` | McMaster-Carr 91020A430, click-lock shank push-in rivet | [02 — Thermal Management System](../Projects/Professional-Projects/2007-Porsche-997-EV-Conversion/02-Thermal-Management-System), Hose Clip assemblies (`Cad/Hose-Clips/SolidWorks/Hose Clip Assembly 1.SLDASM`, `Hose Clip Assembly 2.SLDASM`). |

**Path note.** SolidWorks resolves referenced parts by absolute path. These
parts moved from `Global-Assets\Libraries` to `Library\Mechanical`. If an
assembly reports a missing standoff or rivet, browse to `Library\Mechanical`
when prompted and resave the assembly so the reference updates.

## Electrical

Empty. Altium component libraries (`.SchLib`, `.PcbLib`, `.IntLib`) and
connector pinout references go here as boards and harnesses are designed.

## Datasheets

Vendor PDFs for parts in this library or used by more than one project. A
datasheet used by only one project can stay in that project's `Docs/`.
