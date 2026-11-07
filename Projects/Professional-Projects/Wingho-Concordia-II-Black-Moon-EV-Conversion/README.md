# Wingho Concordia II "Black Moon" — EV Conversion

Electric Supercar's Wingho Concordia II EV conversion, built around an AEM
VCU275. This folder holds the parts of that program I am responsible for.

**Status:** One subsystem so far, the PRND shifter node. The stage 1 panel was
verified by eye on the bench through v0.5; v0.7 is flashed and banner-confirmed,
with its new LED rule still to check by eye. The stage 0 sniffer is flashed and
listening on an idle bus. Neither stage is signed off yet. A bench
relay exerciser (v0.7) clicks the relays with the terminals empty. Stage 3
(relays live) is gated on bench test 2.

---

## Directory Layout

```
└── ESP32-S3-Relay-6CH/    # PRND shifter node on a Waveshare ESP32-S3-Relay-6CH board
    ├── README.md          # map of the project and its staged workflow
    ├── CLAUDE.md          # firmware rules the node must never break
    ├── CONTEXT.md         # current stage and the gates between stages
    ├── Stages/            # 00-Sniffer, 01-Panel-Bench, 02-CAN-Truth, 03-Relays-Live
    ├── Shared/            # handoff documents, decisions, hardware references, SKI reference code
    ├── Handoffs/          # dated session handoffs
    ├── Config/            # build settings and house rules
    └── Setup/             # toolchain setup, compile-all script, open questions
```

The shifter folder does not use the repository's standard layout (`Docs/`,
`Electrical/`, `Mechanical/`, `Firmware/`). It is organized as numbered workflow stages, each with
its own `CONTEXT.md` contract, `References/` inputs and `Output/` sketch. Its
own `README.md` explains that layout. Arduino sketch folders inside `Output/`
keep the lowercase name of their `.ino` file, which the Arduino IDE requires.

## Build Log

| Date | Notes |
|------|-------|
| 2026-09-22 | Shifter node scaffolded. Sniffer v0.2, stage 1 v0.6 and stage 2 v0.4 compile clean. Reverse-hold decision recorded |
| 2026-09-23 | Transceiver wired; sniffer flashed and idle-bus clean. Stage 1 v0.7 flashed and confirmed by banner; stage 2 v0.5 compiles clean. Relay exerciser v0.1 to v0.7 run on the bench (bench test 7) |
