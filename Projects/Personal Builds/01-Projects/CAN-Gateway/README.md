# CAN Gateway / Translator

An ESP32-based board that reads live CAN bus traffic, decodes specific messages, and re-transmits translated messages to another device or bus. Firmware in C/C++, decode and analysis tooling in Python.

<!-- HERO PHOTO: board wired to a live bus, serial monitor showing decoded traffic.
Replace with: ![CAN gateway](media/hero.jpg) -->

**Status:** Planned. Depends on ESP32 fundamentals (shared with the seat project's Stage 1–2).

---

## Overview

CAN (Controller Area Network) is the backbone bus in every modern vehicle — drive units, battery management, and body controllers all talk over it. In EV conversions, components from different vehicles frequently need to exchange data they weren't designed to share. This project is a configurable gateway: listen on one bus, decode the messages that matter, and emit translated messages a second device understands.

**Skills demonstrated:** embedded C/C++ (ESP32 TWAI/CAN peripheral), real-time bus handling, CAN/DBC message decoding, Python data tooling (`python-can`, `cantools`), and applied reverse-engineering of vehicle protocols.

## Scope — Read This First

"Translate any CAN message to anything else" is a product line, not a project. Translation is written **per message pair**, by hand, after both sides are understood. There is no universal auto-translate. This project is therefore scoped to **one real, specific translation** — chosen from an actual need at the shop — and built in stages that each stand alone as a working tool.

## Build Stages

### Stage 1 — Listen
- [ ] ESP32 + CAN transceiver reads live bus traffic
- [ ] Message IDs and payloads dumped over serial
- [ ] Bus timing / bitrate confirmed against the target vehicle

### Stage 2 — Interpret
- [ ] Target messages decoded against a DBC file (`cantools`, or hand-parsed on-device)
- [ ] Decoded signals (e.g. RPM, temperature, state) printed in engineering units
- [ ] Dynam Labs public DBC files used as reference definitions

### Stage 3 — Translate (gateway)
- [ ] Read message A on bus in, transmit message B on bus out
- [ ] One specific, real translation implemented end to end
- [ ] Timing and bus load verified — no dropped frames under live traffic

### Stage 4 — Configurable
- [ ] Translation rules moved out of hardcoded firmware into a config the Python side generates
- [ ] Second translation added to prove the pattern generalizes

## Hardware

| Item | Part | Notes |
|------|------|-------|
| MCU | ESP32 dev board | Built-in CAN controller (Espressif TWAI peripheral) |
| Transceiver | SN65HVD230 breakout ×1–2 | One per bus; two for a true gateway (bus in / bus out) |
| CAN source | Shop vehicles or bench drive unit | Something real to listen to |
| Termination | 120Ω resistors | CAN requires proper bus termination |

Approx. hardware cost: ~$10 plus the ESP32 already in hand.

## Repository Layout

```
├── firmware/     # ESP32 CAN firmware (PlatformIO, C/C++)
├── tools/        # Python decode/analysis (python-can, cantools)
├── dbc/          # CAN database files used for decoding
├── media/        # Bus captures, wiring photos
└── docs/         # Reverse-engineering notes per message
```

## Why This Project Matters

CAN is the most frequently listed bus skill in automotive and EV engineering postings. A working gateway demonstrates the full stack: real-time embedded firmware, protocol decoding, and the Python tooling used in validation and calibration work. It maps directly onto the retrofit problems solved in professional EV conversion.

## Build Log

| Date | Stage | Notes |
|------|-------|-------|
| 2026-08 | 0 | Scoped. Awaiting ESP32 fundamentals from the seat project |

## Lessons & Revisions

*Recorded as the work happens.*
