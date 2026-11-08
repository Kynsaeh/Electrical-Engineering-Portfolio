# 1937 Buick Special — EV Conversion

Electric conversion of a 1937 Buick Special. The original dash stays in the car,
and an ESP32 behind it drives the dash internals so it works as it did from the
factory.

**Status:** `01-Dash` is in design. Nothing is built yet.
- Faceplate drafts v1–v8 and their generator are in `01-Dash/Mechanical/Faceplate/`.
- A requirements draft (PRD v0.2) is in `01-Dash/Docs/`.
- **Next:** characterise the original gauges, then choose between driving them and a new stepper-driven cluster.

---

## Directory Layout

```
└── 01-Dash/    # original dash with our own electronics behind it
```

Each subproject is numbered and uses the repository's standard folders: `Docs/`,
`Electrical/`, `Mechanical/`, `Firmware/`, `Manufacturing/` and `Media/`.

## Build Log

| Date | Notes |
|------|-------|
| 2026-10-29 | Project folder set up |
| 2026-10-29 | Subsystem folders replaced with `01-Dash/` |
| 2026-10-29 | Faceplate drafts v1–v8 and `gen_faceplate.py` |
| 2026-10-29 | Dash requirements draft, `01-Dash/Docs/PRD.md` v0.2 |
