# Electrical Engineering Portfolio

Hardware engineering work spanning EV powertrain systems, PCB design, mechanical
CAD, and embedded firmware — from full-vehicle conversion subsystems down to
board-level bring-up.

**Toolchain:** Altium Designer (ECAD) · SolidWorks (MCAD) · ESP32 / PlatformIO
(C/C++) · Python (schematic generation)

---

## How This Repository Is Organized

```
├── Projects/
│   ├── Professional Projects/
│   │   └── 2007-Porsche-997-EV-Conversion/   # Porsche 911 converted to electric drive, in 6 numbered subsystems
│   ├── Personal Builds/
│   │   ├── 00-Sandbox/                       # tool setup and first-time exercises
│   │   ├── 01-Projects/                      # personal builds, finished and in progress
│   │   ├── 02-Resources/                     # datasheets, part libraries, reusable code
│   │   ├── 03-Templates/                     # blank starting points for new projects
│   │   └── 04-Archive/                       # retired work
│   └── Academic Work/                        # university coursework
├── Global Assets/                            # parts, standards, and templates shared by every project
└── Certifications/                           # certificates as PDFs, listed below
```

**Projects/** is where the engineering work lives, split into professional,
personal, and academic. The professional folder holds one large program:
converting a 2007 Porsche 911 from a gasoline engine to a battery-electric
drivetrain. It is broken into six numbered subsystems — battery pack, cooling,
vehicle control electronics, motor mounting, cabin heating and A/C, and the
charger — so each can be read on its own. Personal builds are numbered so that
practice work in `00-Sandbox` stays separate from real builds in `01-Projects`.

**Every project folder has its own `README.md`** explaining what the project is,
what has been built so far, and what is still planned. Inside, files are sorted
by type so the same kind of file is always in the same place:

| Folder | What it contains |
|--------|------------------|
| `schematics/` | Electrical drawings (Altium Designer) |
| `cad/` | 3D mechanical models (SolidWorks, exported to STEP) |
| `docs/` | Notes, calculations, and bills of materials |
| `firmware/` or `src/` | Microcontroller and software source code |

Folders are created ahead of the work they will hold, so a project's `README.md`
is the reliable guide to what is actually finished.

**Where to start:** the
[Thermal Management System](Projects/Professional%20Projects/2007-Porsche-997-EV-Conversion/02_Thermal_Management_System)
is the most complete subsystem and shows the full workflow — system diagrams,
electrical schematics, a mechanical bracket, and a costed parts list.

---

## Certifications

Certificates are stored in [`Certifications/`](Certifications). Coursera
entries are individual course certificates, not full professional
certificates. NFPA 70E is a training certificate of completion, valid through
September 2029.

| Certification | Issuer | Completed | Verify |
|---------------|--------|-----------|--------|
| [NFPA 70E 2024: Standard for Electrical Safety in the Workplace](Certifications/NFPA%2070E%202024.pdf) | 360training OSHAcampus | Sep 2026 | Cert. #000042913065 |
| [Systems Engineering](Certifications/Mathworks/Systems%20Engineering%20Certificate.pdf) | MathWorks, via Coursera | Apr 2026 | [coursera.org/verify/J9UCMMGIZV6I](https://coursera.org/verify/J9UCMMGIZV6I) |
| [Foundations of Cybersecurity](Certifications/Google%20Cybersecurity/Foundations%20of%20Cybersecurity.pdf) | Google, via Coursera | Apr 2026 | [coursera.org/verify/UNZ4R533LOE8](https://coursera.org/verify/UNZ4R533LOE8) |
| [Play It Safe: Manage Security Risks](Certifications/Google%20Cybersecurity/Manage%20Security%20Risks.pdf) | Google, via Coursera | Apr 2026 | [coursera.org/verify/TC624JQD4BCX](https://coursera.org/verify/TC624JQD4BCX) |
| [Claude Code in Action](Certifications/Anthropic/Claude%20Code%20in%20Action.pdf) | Anthropic Education | May 2026 | [verify.skilljar.com/c/jhh6fhrijiag](https://verify.skilljar.com/c/jhh6fhrijiag) |
| [Introduction to Agent Skills](Certifications/Anthropic/Introduction%20to%20Agent%20Skills.pdf) | Anthropic Education | May 2026 | — |
| [Introduction to Subagents](Certifications/Anthropic/Introduction%20to%20Subagents.pdf) | Anthropic Education | — | — |
| [AI Fluency for Students](Certifications/Anthropic/AI%20Fluency%20for%20Students.pdf) | Anthropic Education | — | — |

<!-- TODO: add name, contact, and LinkedIn/resume links here -->
