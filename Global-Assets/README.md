# Global Assets

Parts, standards, and templates that more than one project draws on. Anything
that belongs to a single project stays inside that project; anything shared
lives here so it exists in exactly one place.

```
├── Libraries/     # purchased hardware modeled once and referenced by assemblies
├── Standards/     # design rules and reference specs that apply repo-wide (empty)
├── Templates/     # blank starting files for new parts, boards, and documents (empty)
└── Portfolio.code-workspace   # VS Code multi-root workspace for the whole repo
```

## Libraries

Every part is a McMaster-Carr item, and the file is named by its McMaster part
number so the datasheet, the order, and the model all match. Keep the catalog
number in the filename when adding a part.

| File | Part | Used by |
|------|------|---------|
| `91920A046_Female Threaded Hex Standoff.SLDPRT` | McMaster 91920A046, female-threaded hex standoff | [06 — DC-DC Converter & Charger](../Projects/Professional-Projects/2007-Porsche-997-EV-Conversion/06-DCDC-Converter-and-Charger), Charger Enclosure assembly. Datasheet filed in that subsystem's `Docs/`. |
| `91020A430_Click-Lock Shank Push-In Rivets.SLDPRT` | McMaster 91020A430, click-lock shank push-in rivet | [02 — Thermal Management System](../Projects/Professional-Projects/2007-Porsche-997-EV-Conversion/02-Thermal-Management-System), Hose Clip assemblies (`Cad/Hose-Clips/Solidworks/Assem1.SLDASM`, `Assem2.SLDASM`). |

**Path note.** SolidWorks resolves referenced parts by absolute path. The
library used to live under `Projects\Global-Assets\Libraries`; it now lives at
the repo root. If an assembly reports a missing standoff or rivet, browse to
this folder when prompted and resave the assembly so the reference updates.

## Standards

Empty. Intended for repo-wide rules such as wire gauge tables, fastener torque
references, and the folder conventions in the root README.

## Templates

Empty. Blank starting points for new work. Project-scaffolding templates
currently sit in
[`Projects/Personal-Builds/03-Templates`](../Projects/Personal-Builds/03-Templates).

## Portfolio.code-workspace

The one tracked VS Code workspace. It lists the repo root and the ESP32
PlatformIO project as separate folders so PlatformIO and the C/C++ extension
resolve their configs.
Open this file rather than the folder when working in VS Code.
