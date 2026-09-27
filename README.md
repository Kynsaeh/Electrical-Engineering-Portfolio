# Electrical Engineering Portfolio

Hardware engineering work spanning EV powertrain systems, PCB design, mechanical
CAD, and embedded firmware — from full-vehicle conversion subsystems down to
board-level bring-up.

**Toolchain:** Altium Designer (ECAD) · SolidWorks (MCAD) · ESP32 / PlatformIO
(C/C++) · Python (schematic generation)

---

## How This Repository Is Organized

```
├── Certifications/                           # earned course and training certificates
├── Library/                                  # shared parts, datasheets, and design guides the projects design around
└── Projects/
    ├── Professional-Projects/
    │   ├── 2007-Porsche-997-EV-Conversion/   # one program, split into 6 numbered subsystems
    │   └── Blackmoon/                        # Electric Supercar EV conversion: ESP32 PRND shifter node
    ├── Personal-Builds/
    │   ├── 00-Sandbox/                       # tool setup and first-time exercises
    │   ├── 01-Projects/                      # personal builds, finished and in progress
    │   └── 02-Archive/                       # retired work
    └── Academic-Work/
        └── CSWP-Practice/                    # SolidWorks CSWP certification practice parts
```

**Projects/** is split first by context — professional, personal, and
academic — and then by project. `Library/` and `Certifications/` sit beside `Projects/` at the
repository root: `Library/` holds shared reference material that any project can
draw on — a folder per purchased part (3D model and datasheet together) and
the design guides every build follows.
Numbered prefixes fix the reading order: the professional program's subsystems
run `01` through `06`, and the personal folders run from `00-Sandbox`
(practice) through `02-Archive` (retired), so scratch work never sits beside
finished builds.

**Every project folder has its own `README.md`** explaining what the project is,
what has been built so far, and what is still planned. Inside, every project
uses the same six folders, so the same kind of file is always in the same place:

| Folder | What it contains |
|--------|------------------|
| `Docs/` | Anything written or calculated: notes, calculations, decisions, bills of materials, test results |
| `Electrical/` | Schematics, wiring harnesses, and PCBs (Altium Designer) |
| `Mechanical/` | 3D models (SolidWorks), with a STEP export beside each part |
| `Firmware/` | Code that runs on the microcontroller |
| `Manufacturing/` | Files sent out to get something made: print slices, laser and flat-pattern files, Gerbers |
| `Media/` | Photos, renders, and screenshots |

Inside `Electrical/`, `Mechanical/`, and `Manufacturing/`, each board, harness,
or part gets its own subfolder, such as `Mechanical/Hose-Clips/` and
`Manufacturing/Hose-Clips/`.

Folders are created ahead of the work they will hold, so a project's `README.md`
is the reliable guide to what is actually finished.

The Blackmoon shifter firmware is the one exception to this layout. It is
organized as numbered workflow stages (`Stages/00-Sniffer` through
`Stages/03-Relays-Live`), each with its own `CONTEXT.md`, and its `README.md`
explains that layout.

**Folder naming.** Every folder name uses hyphens between words and never a
space or underscore: `Personal-Builds`, `Hose-Clips`, `01-High-Voltage-Battery-Pack`.
Each word starts with a capital letter and continues in lowercase, so `Docs` and
`Media`, never `DOCS` or `MEDIA`. A short joining word such as `and` stays lowercase, as in
`04-Powertrain-and-Subframes`. A real acronym inside a longer name keeps its
capitals, as in `CAN-Gateway` or `05-Cabin-HVAC-Integration`, and a brand name
keeps its own spelling, as in `SolidWorks`, `MathWorks`, or `xTool-Files`. The only other
exceptions are folders a tool dictates: `src` (PlatformIO) and Arduino sketch
folders such as `blackmoon_sniffer_v0_2` (the folder must match the `.ino` file name).
These rules apply to folders only; file names keep whatever the authoring tool
or the part number gives them.

---

## Certifications

Certificates are stored in [`Certifications/`](Certifications). Coursera
entries are individual course certificates, not full professional
certificates.

| Certification | Issuer | Completed |
|---------------|--------|-----------|
| [NFPA 70E 2024: Standard for Electrical Safety in the Workplace](Certifications/360training/NFPA%2070E%202024.pdf) | 360training OSHAcampus | Sep 2026 |
| [Claude Code in Action](Certifications/Anthropic/Claude%20Code%20in%20Action.pdf) | Anthropic Education | May 2026 |
| [Introduction to Agent Skills](Certifications/Anthropic/Introduction%20to%20Agent%20Skills.pdf) | Anthropic Education | May 2026 |
| [Introduction to Subagents](Certifications/Anthropic/Introduction%20to%20Subagents.pdf) | Anthropic Education | May 2026 |
| [Systems Engineering](Certifications/MathWorks/Systems%20Engineering%20Certificate.pdf) | MathWorks, via Coursera | Apr 2026 |
| [Foundations of Cybersecurity](Certifications/Google-Cybersecurity/Foundations%20of%20Cybersecurity.pdf) | Google, via Coursera | Apr 2026 |
| [Play It Safe: Manage Security Risks](Certifications/Google-Cybersecurity/Manage%20Security%20Risks.pdf) | Google, via Coursera | Apr 2026 |
| [AI Fluency for Students](Certifications/Anthropic/AI%20Fluency%20for%20Students.pdf) | Anthropic Education | Apr 2026 |

<!-- TODO: add name, contact, and LinkedIn/resume links here -->
