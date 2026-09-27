# CAN Gateway / Translator

An ESP32-based module that reads a vehicle's CAN bus, loads the correct decode profile for that car, and re-transmits translated messages to an aftermarket controller. Firmware in C/C++, decode tooling and profile generation in Python.

<!-- HERO PHOTO: module wired to a live bus, serial monitor showing decoded traffic.
Replace with: ![CAN gateway](Media/hero.jpg) -->

**Status:** Planned. Depends on ESP32 fundamentals — shared with the seat project's Stage 1–2.

---

## Overview

CAN is the backbone bus in every modern vehicle. In EV conversions, components from different vehicles routinely need to exchange data they were never designed to share — a salvaged drive unit talking to an aftermarket VCU, for example. This module bridges that gap: read the source bus, decode the messages that matter, emit what the target device expects.

**Skills demonstrated:** embedded C/C++ (ESP32 TWAI/CAN peripheral), real-time bus handling, CAN/DBC message decoding, protocol reverse-engineering, Python tooling (`python-can`, `cantools`), VIN decoding via the NHTSA vPIC API.

## Architecture — Profile Library

The device is plug-and-play for the **user**, because the decoding work happens **beforehand**, once per vehicle, and is stored as a reusable profile.

```
VIN entered / scanned
   → NHTSA vPIC lookup → make / model / year
      → matching decode profile (DBC) loaded
         → live CAN read, decoded to engineering units
            → re-encoded and transmitted to the target device (e.g. AEM VCU)
```

**Why it works this way:** a CAN frame carries an ID and eight bytes and nothing that states what those bytes mean. Manufacturer definitions are proprietary and unpublished, so meaning cannot be inferred from the bus — it has to be established once, by hand, per vehicle. Once established, translation is fully deterministic and automatic.

**The profile library is the value.** The hardware is commodity; the accumulated decode profiles are not. Each new vehicle supported is a new profile file, not a firmware rewrite.

## Design Principles

- **Decode lives in config, not code.** Adding a vehicle is a profile drop. Hardcoding message definitions in firmware is what makes gateways unmaintainable.
- **Deterministic translation only.** A device transmitting onto a live vehicle bus commands real actuators. Every emitted frame comes from a defined mapping — never a guess or an inference.
- **Public sources first.** OpenDBC and vendor-published DBC files (e.g. Dynam Labs) cover some vehicles already. Hand reverse-engineering is for what isn't published.
- **One vehicle proves the architecture.** Support starts at one target pair and grows.

## Build Stages

### Stage 1 — Listen
- [ ] ESP32 + CAN transceiver reads live bus traffic
- [ ] Message IDs and payloads dumped over serial
- [ ] Bitrate and termination confirmed against the target vehicle

### Stage 2 — Interpret
- [ ] Target messages decoded against a DBC (`cantools` on the Python side)
- [ ] Decoded signals printed in engineering units
- [ ] Public DBC sources used where available

### Stage 3 — Reverse-engineer what isn't published
- [ ] Bench procedure: actuate a known input, capture, correlate changing bytes
- [ ] Candidate signal confirmed by prediction against a known value
- [ ] Findings documented per message in `Docs/` and written into a profile

### Stage 4 — Translate
- [ ] Read source message, transmit target message (first pair: Tesla drive unit → AEM VCU)
- [ ] Timing and bus load verified — no dropped frames under live traffic

### Stage 5 — Profile system
- [ ] Profiles loaded from config rather than compiled in
- [ ] VIN → vPIC → profile selection implemented
- [ ] Second vehicle or second target added as a file, proving the pattern generalizes

### Stage 6 — Product form
- [ ] Custom PCB in Altium Designer — ESP32 module, transceivers, connectors, enclosure
- [ ] Field-flashable profiles

## Hardware

| Item | Part | Notes |
|------|------|-------|
| MCU | ESP32 dev board | Built-in CAN controller (Espressif TWAI peripheral) |
| Transceiver | SN65HVD230 breakout ×1–2 | One per bus; two for source-in / target-out |
| Termination | 120Ω resistors | CAN requires proper bus termination |
| CAN source | Shop vehicles or bench drive unit | Something real to listen to |

Approx. hardware cost: ~$10 plus the ESP32 already in hand. Custom PCB at Stage 6.

## Repository Layout

```
├── Docs/           # Reverse-engineering notes, per message
├── Electrical/     # Altium PCB design (Stage 6)
├── Mechanical/     # Enclosure
├── Firmware/       # ESP32 CAN firmware (PlatformIO, C/C++)
├── Manufacturing/  # PCB fabrication and enclosure print files
├── Media/          # Bus captures, wiring photos
├── Profiles/       # Per-vehicle decode profiles (DBC)
└── Tools/          # Python decode/analysis, VIN lookup, profile generation
```

## Why This Project Matters

CAN is the most frequently listed bus skill in automotive and EV engineering postings. This project demonstrates the full stack: real-time embedded firmware, protocol reverse-engineering, Python tooling, and a maintainable architecture that separates data from code. It addresses a real problem in professional EV conversion work — making salvaged OEM components talk to aftermarket controllers.

## Build Log

| Date | Stage | Notes |
|------|-------|-------|
| 2026-08 | 0 | Scoped. Profile-library architecture defined. Awaiting ESP32 fundamentals |

## Lessons & Revisions

*Recorded as the work happens.*
