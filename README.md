# Electrical Engineering Portfolio

Hardware engineering work spanning EV powertrain systems, PCB design, mechanical
CAD, and embedded firmware — from full-vehicle conversion subsystems down to
board-level bring-up.

**Toolchain:** Altium Designer (ECAD) · SolidWorks (MCAD) · ESP32 / PlatformIO
(C/C++) · Python (schematic generation)

---

## Featured — 2007 Porsche 997 EV Conversion

A production internal-combustion 911 converted to battery-electric drive, broken
into six engineering subsystems. Each is developed as its own documented package
of schematics, CAD, and bill of materials.

| # | Subsystem | Scope | Status |
|---|-----------|-------|--------|
| 01 | [High Voltage Battery Pack](Projects/Professional%20Projects/2007-Porsche-997-EV-Conversion/01_High_Voltage_Battery_Pack) | Pack architecture, enclosure, HV distribution | Scaffolded |
| 02 | [Thermal Management System](Projects/Professional%20Projects/2007-Porsche-997-EV-Conversion/02_Thermal_Management_System) | Dual coolant loops, relay-driven pumps and fans, mounting hardware | **Design artifacts published** |
| 03 | [VCU & Control Electronics](Projects/Professional%20Projects/2007-Porsche-997-EV-Conversion/03_VCU_and_Control_Electronics) | Vehicle control unit, low-voltage control, firmware | Scaffolded |
| 04 | [Powertrain & Subframes](Projects/Professional%20Projects/2007-Porsche-997-EV-Conversion/04_Powertrain_and_Subframes) | Motor mounting, subframe adaptation | Scaffolded |
| 05 | [Cabin HVAC Integration](Projects/Professional%20Projects/2007-Porsche-997-EV-Conversion/05_Cabin_HVAC_Integration) | Cabin heating and A/C without engine waste heat | Scaffolded |
| 06 | [DC-DC Converter & Charger](Projects/Professional%20Projects/2007-Porsche-997-EV-Conversion/06_DCDC_Converter_and_Charger) | Combined onboard charger and HV-to-12V converter in one unit | Scoping — measurements in progress |

### Thermal Management System — what's there now

The most developed subsystem to date. Current artifacts:

- **System diagrams** — OEM factory cooling baseline, dual-loop TMS overview,
  and the powertrain and battery coolant loops as separate drawings
- **Electrical schematics** — VCU-driven relay control for the electric water
  pump, battery fan, and motor fan. Drawn to DIN 72552 relay pin numbering
  (30 / 85 / 86 / 87) with coil suppression diodes, fusing at the battery, and
  per-load ground gauges called out
- **Schematic generation** — schematics are produced programmatically from
  [`gen_harness_v2.py`](Projects/Professional%20Projects/2007-Porsche-997-EV-Conversion/02_Thermal_Management_System/00-Diagrams/Electrical%20Diagram/gen_harness_v2.py)
  (Python + `schemdraw`), so revisions are diffable in version control rather
  than redrawn by hand
- **Mechanical** — electric water pump mounting bracket, modeled in SolidWorks
  and exported to STEP
- **Bill of materials** — costed parts list

---

## Personal Builds

| Project | Description | Status |
|---------|-------------|--------|
| [Tesla Seat Gaming Chair](Projects/Personal%20Builds/01-Projects/Tesla-Seat-Gaming-Chair) | Salvaged Tesla seat converted to a standalone powered chair — fabricated base, fused 12V supply, and ESP32 + BTS7960 H-bridge recline control replacing the OEM LIN-bus body module | In progress — see its [build log](Projects/Personal%20Builds/01-Projects/Tesla-Seat-Gaming-Chair/README.md) |
| [RubicsCube](Projects/Personal%20Builds/01-Projects/RubicsCube) | — | Planned |

### Sandbox

Toolchain bring-up and learning exercises, kept deliberately separate from
finished work:

- **[ESP32-Blink](Projects/Personal%20Builds/00-Sandbox/ESP32-Blink)** — PlatformIO
  project targeting an ESP32 DevKit (WROOM-32). Drives an RGB LED via the LEDC
  PWM peripheral or a WS2812 via `neopixelWrite`, selectable at compile time,
  with common-anode/cathode handling and an independent onboard heartbeat LED.
  Deliberately avoids ESP32 strapping pins (0, 2, 12, 15) for the RGB outputs.
- **Altium / SolidWorks** — first-project files for each tool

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

---

## Repository Layout

```
├── Projects/
│   ├── Professional Projects/
│   │   └── 2007-Porsche-997-EV-Conversion/   # 6 subsystems, see above
│   ├── Personal Builds/
│   │   ├── 00-Sandbox/                       # toolchain bring-up
│   │   ├── 01-Projects/                      # active builds
│   │   ├── 02-Resources/                     # datasheets, component libraries
│   │   ├── 03-Templates/                     # project scaffolds
│   │   └── 04-Archive/
│   └── Academic Work/                        # coursework
├── Global Assets/                            # shared libraries, standards, templates
└── Certifications/                           # course and training certificates (PDF)
```

Each project directory follows a consistent structure — `schematics/`, `cad/`,
`docs/`, `firmware/` or `src/` — so files sit in predictable places regardless
of which project you open.

---

## A note on status

This portfolio is actively under construction. Directory scaffolding is committed
ahead of the work it will hold, so a folder existing does not mean it is
populated. Anything marked **Scaffolded** above is structure only; sections
describing specific artifacts list what is actually in the repository today.

<!-- TODO: add name, contact, and LinkedIn/resume links here -->
