# Tesla Seat Gaming Chair

Converting a salvaged Tesla seat into a standalone powered gaming chair — custom base fabrication, 12 V power integration, and ESP32-based recline control with firmware written in C/C++.

<!-- HERO PHOTO: finished chair, or current build state. Replace this comment with:
![Tesla seat gaming chair](Media/hero.jpg) -->

**Status:** In progress — Stage 1 (toolchain bring-up). Build log below tracks progress.

---

## Overview

Tesla seats contain multiple 12 V DC motors (recline, slide, height, lumbar), normally driven by a body control module over LIN bus. This project removes the seat from that ecosystem entirely: a fabricated floor base replaces the car's floor pan mounts, a standalone 12 V supply replaces vehicle power, and an ESP32 running custom firmware replaces the OEM control module for recline actuation.

**Skills demonstrated:** embedded C/C++ (ESP32, PlatformIO), high-current DC motor control, automotive wiring harness analysis, mechanical fabrication, and (stretch) LIN bus protocol reverse-engineering.

## System architecture

| Subsystem | Approach |
|-----------|----------|
| Structure | Fabricated floor base adapting the seat's OEM floor-pan bolt pattern to a stable pedestal. Must resist tipping at full recline under load |
| Power | 12 V supply, fused at the source. *(Supply selection pending — wall PSU vs. battery; documented when decided)* |
| Control | ESP32 → BTS7960 H-bridge → seat recline motor. Momentary buttons with software travel limits |
| Firmware | C/C++, PlatformIO, version-controlled in `Firmware/` |

## Hardware

| Item | Part | Notes |
|------|------|-------|
| Seat | Salvaged Tesla seat | Harness intact with OEM connectors |
| MCU | ESP32 dev board | 3.3 V logic — control signals only, isolated from motor power |
| Motor driver | BTS7960 43 A H-bridge module | Seat motors draw 10–20 A+, stall currents higher |
| Power | 12 V supply, fused | Fuse sized to motor stall current |
| Controls | 2× momentary buttons | Recline forward / back |
| Base | Custom fabricated | Design documented in `Mechanical/` |

## Safety design

- Logic (3.3 V) and motor power (12 V high-current) are strictly separated; the ESP32 drives only the H-bridge control pins.
- All motor power fused at the source.
- Software travel limits prevent motor stall at end of travel.
- Short-circuit check with a multimeter before every first power-up.
- Base designed against tip-over at full recline with occupant load.

## Build stages

### Stage 1 — Toolchain bring-up
- [ ] VS Code + PlatformIO project builds and uploads to ESP32
- [ ] LED blink, button read verified over serial

### Stage 2 — Motor control at safe scale
- [ ] PWM speed and direction control on a small hobby motor
- [ ] Control logic validated before high-current hardware

### Stage 3 — Seat motor characterization
- [ ] Recline motor pins identified in the OEM harness (documented below)
- [ ] Motor driven via BTS7960 from bench supply
- [ ] Current draw measured under load

### Stage 4 — Standalone recline control
- [ ] Two-button control with software travel limits
- [ ] Permanent fused 12 V wiring
- [ ] Electronics mounted to seat frame

### Stage 5 — Base fabrication
- [ ] Base designed against seat bolt pattern and recline load path
- [ ] Fabricated, seat mounted, stability verified at full recline

### Stage 6 — Stretch goals
- [ ] LIN bus traffic captured and decoded; drive seat via OEM module
- [ ] Position feedback for preset recline positions
- [ ] Additional axes (slide, lumbar) under control

## Harness pinout

*Documented during Stage 3.*

| Connector | Pin | Wire colour | Function | Verified |
|-----------|-----|-----------|----------|----------|
| — | — | — | — | — |

## Repository layout

```
├── Docs/           # Harness notes, motor measurements
├── Electrical/     # Seat harness pinout, wiring diagram
├── Mechanical/     # Base CAD, mounting drawings
├── Firmware/       # ESP32 firmware (PlatformIO)
├── Manufacturing/  # Cut and print files for the base
└── Media/          # Build photos
```

## Build log

| Date | Stage | Notes |
|------|-------|-------|
| 2026-08 | 0 | Project scoped; seat acquired; parts list drafted |

## Lessons & revisions

*Errata and design changes recorded as they happen — every build has them.*
