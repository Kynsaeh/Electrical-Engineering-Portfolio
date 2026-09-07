# Electrical Engineering Portfolio

Hardware engineering work spanning EV powertrain systems, PCB design, mechanical
CAD, and embedded firmware — from full-vehicle conversion subsystems down to
board-level bring-up.

**Toolchain:** Altium Designer (ECAD) · SolidWorks (MCAD) · ESP32 / PlatformIO
(C/C++) · Python (schematic generation)

---

## How This Repository Is Organized

```
├── Global Assets/                            # parts, standards, and templates shared by every project
└── Projects/
    ├── Professional Projects/
    │   └── 2007-Porsche-997-EV-Conversion/   # one program, split into 6 numbered subsystems
    ├── Personal Builds/
    │   ├── 00-Sandbox/                       # tool setup and first-time exercises
    │   ├── 01-Projects/                      # personal builds, finished and in progress
    │   ├── 02-Resources/                     # datasheets, part libraries, reusable code
    │   ├── 03-Templates/                     # blank starting points for new projects
    │   ├── 04-Archive/                       # retired work
    │   └── Certifications/                   # earned course and training certificates
    └── Academic Work/                        # CSWA practice parts
```

**Projects/** is split first by context — professional, personal, and
academic — and then by project. `Global Assets/` sits beside `Projects/` at the
repository root and holds parts, standards, and templates that any project can
draw on.
Numbered prefixes fix the reading order: the professional program's subsystems
run `01` through `06`, and the personal folders run from `00-Sandbox`
(practice) through `04-Archive` (retired), so scratch work never sits beside
finished builds.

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

---

## Certifications

Certificates are stored in [`Projects/Personal Builds/Certifications/`](Projects/Personal%20Builds/Certifications). Coursera
entries are individual course certificates, not full professional
certificates.

| Certification | Issuer | Completed |
|---------------|--------|-----------|
| [NFPA 70E 2024: Standard for Electrical Safety in the Workplace](Projects/Personal%20Builds/Certifications/NFPA%2070E%202024.pdf) | 360training OSHAcampus | Sep 2026 |
| [Systems Engineering](Projects/Personal%20Builds/Certifications/Mathworks/Systems%20Engineering%20Certificate.pdf) | MathWorks, via Coursera | Apr 2026 |
| [Foundations of Cybersecurity](Projects/Personal%20Builds/Certifications/Google%20Cybersecurity/Foundations%20of%20Cybersecurity.pdf) | Google, via Coursera | Apr 2026 |
| [Play It Safe: Manage Security Risks](Projects/Personal%20Builds/Certifications/Google%20Cybersecurity/Manage%20Security%20Risks.pdf) | Google, via Coursera | Apr 2026 |
| [Claude Code in Action](Projects/Personal%20Builds/Certifications/Anthropic/Claude%20Code%20in%20Action.pdf) | Anthropic Education | May 2026 |
| [Introduction to Agent Skills](Projects/Personal%20Builds/Certifications/Anthropic/Introduction%20to%20Agent%20Skills.pdf) | Anthropic Education | May 2026 |
| [Introduction to Subagents](Projects/Personal%20Builds/Certifications/Anthropic/Introduction%20to%20Subagents.pdf) | Anthropic Education | May 2026 |
| [AI Fluency for Students](Projects/Personal%20Builds/Certifications/Anthropic/AI%20Fluency%20for%20Students.pdf) | Anthropic Education | Apr 2026 |

<!-- TODO: add name, contact, and LinkedIn/resume links here -->
