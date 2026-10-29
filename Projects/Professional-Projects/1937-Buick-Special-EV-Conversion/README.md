# 1937 Buick Special — EV Conversion

Electric conversion of a 1937 Buick Special. The original dash stays in the car,
and an ESP32 behind it drives the dash internals so it works as it did from the
factory.

**Status:** Project folder set up. No design work yet.

---

## Directory Layout

```
├── 01-High-Voltage-Battery-Pack/     # traction battery, enclosure, BMS
├── 02-Thermal-Management-System/     # battery, motor and inverter cooling
├── 03-VCU-and-Control-Electronics/   # vehicle control unit
├── 04-Powertrain-and-Subframes/      # motor, inverter, mounts and subframes
├── 05-Cabin-HVAC-Integration/        # cabin heat and ventilation
├── 06-DCDC-Converter-and-Charger/    # 12 V DC-DC, on-board charger and inlet
├── 07-Vehicle-Wiring-Harness/        # low-voltage harness
└── 08-Instrument-Cluster/            # original dash driven by an ESP32
```

Each subsystem uses the repository's standard folders: `Docs/`, `Electrical/`,
`Mechanical/`, `Firmware/`, `Manufacturing/` and `Media/`.

## Build Log

| Date | Notes |
|------|-------|
| 2026-10-29 | Project folder set up with eight subsystems |
