# Electrical Engineering Portfolio

Hardware engineering work spanning EV powertrain systems, PCB design, mechanical
CAD, and embedded firmware, from full-vehicle conversion subsystems down to
board-level bring-up.

| Discipline | Tools |
|------------|-------|
| ECAD | Altium Designer |
| MCAD | SolidWorks |
| Firmware | ESP32 · Renesas RA · Arduino · PlatformIO (C/C++) |
| Scripting | Python (schematic generation) |

---

## Repository layout

```
├── Certifications/                           # course and training certificates
├── Library/                                  # shared parts, datasheets, design guides, and CAN message files
└── Projects/
    ├── Professional-Projects/
    │   ├── 1937-Buick-Special-EV-Conversion/ # EV conversion, original dash with our own electronics behind it; strut bracket, ECD mount, pedal mount
    │   ├── 1966-Chevrolet-C10-EV-Conversion/ # EV conversion, bed bracket, cowl vent and headlight CAD
    │   ├── 1993-Land-Rover-Defender-EV-Conversion/  # EV conversion, folder set up
    │   ├── 2007-Porsche-997-EV-Conversion/   # one program, 7 numbered subsystems
    │   └── Wingho-Concordia-II-Black-Moon-EV-Conversion/  # EV supercar conversion: ESP32 PRND shifter node, AEM CD-7 dash design
    ├── Personal-Builds/
    │   ├── 00-Sandbox/                       # tool setup and practice: Altium, ESP32-Blink, Qt, Renesas, SolidWorks
    │   ├── 01-Projects/                      # personal builds: CAN-Gateway, Harness-Formboard-Kit, Tesla-Seat-Gaming-Chair, Rubiks-Cube, Mirror-Bracket
    │   └── 02-Archive/                       # retired work
    └── Academic-Work/
        ├── CSWP-Practice/                    # SolidWorks CSWP practice parts
        └── IEEE-PCB-Workshop/                # IEEE workshop: NFC luggage tag PCB in Altium
```

- **`Projects/`** is grouped by context (professional, personal, academic), then by project.
- **`Library/`** holds a folder per purchased part (its datasheet, plus a 3D model where there is one), the design guides every build follows, and the shared CAN message files (DBC).
- **Numbered prefixes** set the reading order: subsystems `01`–`07`, personal folders `00-Sandbox` → `02-Archive`.

### Inside each project

Every project has a **`README.md`** covering what it is, what's built, and what's planned.
Folders are created ahead of the work, so the README is the source of truth for what's finished.

| Folder | Contents |
|--------|----------|
| `Docs/` | Notes, calculations, decisions, BOMs, test results |
| `Electrical/` | Schematics, harnesses, PCBs (Altium) |
| `Mechanical/` | SolidWorks parts, assemblies and drawings, and 3D scans (STL, PLY); STEP, 3MF, DXF and other CAD exports are not kept |
| `Firmware/` | Microcontroller code |
| `Manufacturing/` | Gerbers and other board fabrication files |
| `Media/` | Photos, renders, screenshots |

Each board, harness, or part gets its own subfolder, such as `Mechanical/Hose-Clips/`.

Concept sketches, option boards and trade studies are drawn on the **Aozora Technical
Sketch** sheet (ISO A3). Each concept gets one drawing number, `AZR-<PROJECT>-TS-<NNN>`,
with several sheets as `SHEET n OF m`; the sheets live beside their source files in the
subsystem folder, with the script that draws them next to them. The template, the
numbering rules and the register of issued numbers are in the Aozora Brand Kit, which
lives in the company's private `Aozora-EE/Aozora-Internal` repo.

> **Exception:** Black Moon's shifter firmware is organized as workflow stages
> (`Stages/00-Sniffer` → `Stages/03-Relays-Live`), each with its own `CONTEXT.md`.

### Folder naming

- Hyphens between words, no spaces or underscores: `Personal-Builds`, `Hose-Clips`
- Capitalized words (`Docs`, not `DOCS`); short joining words stay lowercase: `04-Powertrain-and-Subframes`
- Acronyms and brand names keep their spelling: `CAN-Gateway`, `SolidWorks`
- Tool-dictated names are exempt: `src` (PlatformIO), Arduino sketch folders like `blackmoon_sniffer_v0_2`,
  the Qt Creator project under `00-Sandbox/Qt/`, the Renesas FSP projects under `00-Sandbox/Renesas/`,
  and the IEEE workshop's `Component_Library/Altium/NFC_Luggage_Tag/`, which the Altium project resolves by name
- Applies to folders only; files keep their tool or part-number names

### Units

- Metric (SI) everywhere, no matter what: drawings, docs, scripts, BOMs and calculations.
- Imperial values are always converted to metric when recorded, whether they come from a measurement, a vendor or an old reference.

---

## Certifications

Stored in [`Certifications/`](Certifications). Coursera entries are individual courses, not full professional certificates.

| Certification | Issuer | Completed |
|---------------|--------|-----------|
| [Basic Embedded Systems Design](Certifications/Altium/Basic%20Embedded%20Systems%20Design.pdf) | Altium Certification & Training | Dec 2026 |
| [Snap-on 504 Multimeter Certification](Certifications/NC3/Snap-on%20504%20Multimeter.pdf) | NC3 (Snap-on program), via Salt Lake Community College | Dec 2026 |
| [IPC-A-610J: Acceptability of Electronic Assemblies, Certified IPC Specialist](Certifications/IPC/IPC-A-610J.pdf) | IPC, via Salt Lake Community College | Dec 2026 |
| [Basic Printed Circuit Board Design](Certifications/Altium/Basic%20Printed%20Circuit%20Board%20Design.pdf) | Altium Certification & Training | Nov 2026 |
| [NFPA 70E 2024: Standard for Electrical Safety in the Workplace](Certifications/360training/NFPA%2070E%202024.pdf) | 360training OSHAcampus | Sep 2026 |
| [Claude Code in Action](Certifications/Anthropic/Claude%20Code%20in%20Action.pdf) | Anthropic Education | May 2026 |
| [Introduction to Agent Skills](Certifications/Anthropic/Introduction%20to%20Agent%20Skills.pdf) | Anthropic Education | May 2026 |
| [Introduction to Subagents](Certifications/Anthropic/Introduction%20to%20Subagents.pdf) | Anthropic Education | May 2026 |
| [Systems Engineering](Certifications/MathWorks/Systems%20Engineering%20Certificate.pdf) | MathWorks, via Coursera | Apr 2026 |
| [Foundations of Cybersecurity](Certifications/Google-Cybersecurity/Foundations%20of%20Cybersecurity.pdf) | Google, via Coursera | Apr 2026 |
| [Play It Safe: Manage Security Risks](Certifications/Google-Cybersecurity/Manage%20Security%20Risks.pdf) | Google, via Coursera | Apr 2026 |
| [AI Fluency for Students](Certifications/Anthropic/AI%20Fluency%20for%20Students.pdf) | Anthropic Education | Apr 2026 |

<!-- TODO: add name, contact, and LinkedIn/resume links here -->
