# Stage 0 bench build — SN65HVD230 transceiver on the relay board

What this covers: putting the CAN transceiver between the relay board and CAN3 so the sniffer can hear the VCU. Six wires. No relays, no faceplate, no 12 V into the board.

Read first: `shared/hardware/board-header-pinout.md` (socket position per GPIO), `shared/hardware/can3-decode.md` (bus speed, what to expect), `shared/hardware/bench-tests.md` (tests 1 and 4 are what this stage delivers).

## 1. Prepare the breakout (unpowered, before it touches anything)

The SN65HVD230 breakout ships with a 120 Ω terminator across CANH and CANL. CAN3 already has its two terminators (VCU at one end, the CCU charger at the other per `shared/hardware/aem-pin-to-pin-2026-03-09.txt`). A third one causes intermittent, temperature-dependent errors that look like firmware bugs.

1. Meter across CANH and CANL on the bare breakout. About 120 Ω means the terminator is fitted.
2. Remove it: on most breakouts it is a labelled 0805 resistor next to the screw terminal, on some a solder jumper. Desolder or cut the jumper.
3. Meter again. Open circuit (or well over 10 kΩ) means it is gone.
4. Keep the removed resistor, or any leaded 120 Ω, for the bench-only bus in section 4.

The transceiver is a 3.3 V part. Its VCC pin goes to 3V3, never to 5V or VSYS.

## 2. Six wires

| Breakout pin | Board end | Socket position | Notes |
| --- | --- | --- | --- |
| VCC (3V3) | 3V3 | 30, 36 or 37 | LDO output. 36 sits next to the R LED pin, 30 next to the buttons |
| GND | GND | 8 | Adjacent to IO15/IO16 on the same row |
| CTX (D, driver input) | GPIO 15 | 6 | Silkscreen IO15 |
| CRX (R, receiver output) | GPIO 16 | 7 | Silkscreen IO16 |
| CANH | CAN3 High | — | Twisted pair to the bus |
| CANL | CAN3 Low | — | Twisted pair to the bus |

On the board the upper row of the socket reads TXD RXD GND IO13 IO14 IO15 IO16 GND left to right, so IO15, IO16 and a GND are three neighbouring pins. Keep the four board-side wires short; the transceiver can sit right beside the socket.

If the breakout has an RS (slope control) pin, leave it as shipped. Most breakouts tie it low through a resistor for high-speed mode, which is what 500 kbps needs.

## 3. Bus side

- Twisted pair, stub as short as practical (under 30 cm). Tap CAN3 at whichever connector is easiest to reach: the VCU275 CAN3 pair or the CCU charger's CAN pair. The VCU275 connector pin numbers for CAN3 High/Low are not recorded in this repo; read them off the AEM VCU275 pinout or the harness drawing and write them into `shared/hardware/pin-map.md`.
- Ground reference: the transceiver needs a ground in common with the bus. When the board runs from a laptop USB, run one wire from a board GND pin to the car's chassis or the VCU ground so CANH/CANL stay inside the transceiver's common-mode range. Do not rely on the USB cable for this.
- Pi dash HAT termination DIP stays OFF if the Pi is on the bus at the same time.

## 4. Bench-only bus without the car

PEAK CAN and the CANdapter are on hand. Either one plus the transceiver makes a two-node bus for proving the wiring before going near the car:

1. Put a 120 Ω across CANH and CANL at the breakout (the one removed in section 1 is fine) and, if the USB adapter has no termination of its own, a second one at its end. Two terminators total.
2. Send any frame at 500 kbps. The sniffer's `b` census should list its ID within a second.
3. Take the breakout's 120 Ω back out before connecting to CAN3.

## 5. Power up and confirm

1. Flash `output/blackmoon_sniffer_v0_2/` per `setup/firmware-build.md`. This replaces whatever stage 1 build is on the board. Stage 0 and stage 1 are independent, so the order is the operator's call.
2. Serial at 115200. The banner must say `CAN3 500000 bps on TX=15 RX=16, mode LISTEN_ONLY`.
3. Press `?`. `TWAI: state` should be 1 (running) with `bus_err` staying at 0 while frames arrive. A rising `bus_err` with no frames means swapped CANH/CANL, wrong bitrate on the far end, or a termination problem. Zero frames and zero errors means the transceiver is not seeing the bus at all (check VCC, GND reference, and that CRX is on IO16).
4. Then run bench tests 1 and 4 per `CONTEXT.md` and record them in `shared/hardware/bench-tests.md`.

## 6. Things that bite

- Listen-only means the node never drives the bus, but the transceiver's D input still has to be defined. The sketch parks GPIO 15 high (recessive) before installing the driver; leave that in.
- CANH and CANL swapped gives no frames and a climbing error count, not a dead board. Check with a scope or by swapping.
- The 3V3 LDO also feeds the LEDs in stage 1. The transceiver draws under 20 mA, so it is fine to leave connected when stage 1 comes back onto the board.
- Do not feed 5V or VSYS from the bench; the board is USB powered here.
