# Fake VCU

PlatformIO program for the dash bench: an ESP32 that pretends to be the Dynam VCU+ and
sends its CAN messages, so the dash side can be tested without the car.

It sends five messages:

- **102 `VCU_state`** every 50 ms: pedal, gear, vehicle state (Dynam DBC).
- **200 `DI_state`** every 100 ms: motor rpm, torque, voltage (Dynam DBC).
- **202 `DI_temperature`** every 100 ms: four inverter and motor temperatures (Dynam DBC).
- **300 `BMS_info`** every 100 ms: pack voltage, lowest and highest cell voltage,
  pre-charge state (Dynam DBC). The dash doesn't use it, but the real VCU+ sends it. The
  values are test values, not tied to a real cell count.
- **310 `Buick_battery`** every 100 ms: ours, not Dynam's. In the car a VCU+ plugin
  sends it. Layout chosen by the owner on 2026-11-12:
  - byte 0: usable charge %, scale 0.5 (raw 0–200 = 0–100 %);
  - byte 1: hottest cell °C, scale 1, offset −40.

Dynam's layouts are copied by hand from
[`../../Docs/Vendor-Docs/dynam-VCU+.dbc`](../../Docs/Vendor-Docs/dynam-VCU+.dbc). All
signals are Intel byte order.

**Test pattern.** The values follow a 40 s drive cycle: park, reverse (negative rpm),
neutral, drive up to 16000 rpm and regen back down, charging, then 4 s with the gear
signal invalid. The temperatures and the battery sweep separately, a little past each
gauge's ends:

- stator −10 to 130 °C (gauge 0–120);
- charge 0 to 100 %;
- hottest cell −30 to 70 °C (gauge −20 to 60).

**Gear buttons.** With `GEAR_FROM_BUTTONS = true` in `src/main.cpp` (the current
setting), four momentary push buttons set the gear instead of the drive cycle: one button
each for P, R, N and D. The last button pressed sets the gear, and it starts in P.
Pressing two or more at once sends gear 0 (invalid) until the next single press; the dash
should show that as P with the warning lamp flashing. The car stays "running" with the
motor stopped; the temperatures and the battery still sweep. Set it to `false` for the
40 s drive cycle.

Once a second it prints the phase, each message's values and raw bytes, and how many
messages were sent, heard back and failed.

Bytes checked by hand against the DBC:

- 102 in Park, running: `0 17`;
- 200 at −1500 rpm: bytes 0–1 = `36 250`;
- −100 Nm: bytes 2–3 = `24 252`;
- 350.0 V: bytes 4–5 = `172 13`;
- 202 at 30 °C: `70`;
- 300 at 380.00 V, cells 3.900 and 3.920 V, pre-charge done: `112 148 60 15 80 15 2 0`;
- 310 at 50 % and 20 °C: `100 60`.

Not sent, because Dynam's documents leave too much open:

- 201 and 203, the second drive unit (the Buick has one motor);
- 400 `VCU_gps`: the DBC marks longitude unsigned and doesn't say how frames are sent;
- 500 `VCU_error`: the DBC gives no send rate.

**Self-test.** `SELF_TEST = true` in `src/main.cpp` uses TWAI No-ACK mode: with only
this board on the bus, nobody has to acknowledge, and it hears each message back.
That proves TX, the transceiver and RX. Set it to `false` once the dash-reader board
is on the bus.

**Hardware:** ESP32-WROOM-32D dev board (`board = esp32dev`, CP2102, COM8 when plugged in
alone) and a 3.3 V CAN transceiver board ("3.3V" printed on it, chip not identified yet),
powered from the ESP32's **3V3** pin (since 2026-11-19; it replaced a TJA1050 board on 5 V).

- 3.3V on the CAN board → ESP32 3V3, GND → GND. Not VIN/5V: on 5 V the board's RXD
  puts 5 V on GPIO22, which is only rated to about 3.6 V. Measured 3.3 V on the board's
  3.3V pin (2026-11-19).
- GPIO21 → TXD on the CAN board.
- RXD on the CAN board → GPIO22, straight. No divider: the board's RXD is already 3.3 V
  logic, and the old divider would pull it below the ESP32's 2.475 V input-high threshold.
- Gear buttons: P GPIO32, R GPIO33, N GPIO25, D GPIO13. Each button goes from its pin
  to GND. The ESP32's internal pull-ups hold the pins high, so no resistors are needed,
  and a held button reads low. The bench buttons are 4-lead tactile switches like the
  Omron B3F (leads 1–2 joined, 3–4 joined); use two diagonally opposite leads. The
  Dash Brain's R and N LEDs are on GPIO25 and GPIO33, the other way round.

**Bit rate:** 500 kbit/s. Dynam's [Pulse Getting Started](https://dynamlabs.com/documentation/pulse/getting-started)
page (rev Sep 22, 2026) says "Bitrate is usually 500 kbps". "Usually", so confirm the
car's rate before the car test. The same page says the VCU+ (firmware v2.0.19-beta.6 or
newer) broadcasts on CAN2 or CAN3.

**Build and flash** from PowerShell. This board doesn't enter download mode by itself:

1. Hold BOOT, tap EN, release BOOT.
2. Run `pio run -t upload`.
3. Run `pio device monitor` (115200 baud).

Close the monitor before the next upload.
