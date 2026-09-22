# Stage 0 — CAN3 sniffer

**Purpose:** Prove the node can hear the VCU, and answer the bench-test questions that decide the rest of the design. The node only listens.

## Inputs
- `shared/hardware/pin-map.md`: CAN TX/RX on GPIO 15/16
- `shared/hardware/can3-decode.md`: `0x2F0A000` bit table, `0x2F0A048` digital inputs
- `shared/ski-reference/`: SKI TWAI init pattern in `aem_node`, for comparison only

## Process
1. Build `output/blackmoon_sniffer_v0_1/` per `_config/build.md`. This sketch was written without a compiler; expect to fix something on first build.
2. Wire the SN65HVD230 to CAN3 with its 120 Ω termination removed. Power the board over USB.
3. Confirm the boot banner over serial at 115200. Press `h` for commands.
4. **Bench test 1:** cycle the VCU selector through P, R, N, D and press `g`. Record whether `Drive_Mode_State` shows both 0 and 2. Press `d` to confirm `Start_Safe` is `d[3] & 0x80`.
5. **Bench test 4:** press `b`, record the per-ID census and load estimate.
6. Write results into `shared/hardware/bench-tests.md` and save the raw serial capture into `output/`.

## Outputs
- `output/blackmoon_sniffer_v0_1/blackmoon_sniffer_v0_1.ino` (exists)
- `output/serial-capture-<date>.txt`: raw serial log from the bench
- Bench tests 1 and 4 recorded in `shared/hardware/bench-tests.md`

## Rules that bite here
- TWAI `LISTEN_ONLY`. Relay GPIOs stay high-impedance. No WiFi, no OTA. Serial only, so nothing can stall the receive loop.
- Gear numbering is VCU native 0=P 1=R 2=N 3=D.

## Gate to Stage 2
Bench test 1 answered. Bench test 4 recorded. Human sign-off below.

## Status
- Sketch: `blackmoon_sniffer_v0_1.ino` compiles clean with arduino-cli (2026-09-22, `setup/verify-all.ps1`). Not yet run on the bus.
- Bench test 1: **?**
- Bench test 4: **?**
- Signed off by / date: —
