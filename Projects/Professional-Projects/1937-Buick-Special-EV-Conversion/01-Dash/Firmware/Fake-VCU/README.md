# Fake VCU

PlatformIO program for the dash bench: an ESP32 that pretends to be the Dynam VCU+ and
sends its CAN messages, so the dash side can be tested without the car.

It sends four messages:

- **102 `VCU_state`** every 50 ms: pedal, gear, vehicle state (Dynam DBC).
- **200 `DI_state`** every 100 ms: motor rpm, torque, voltage (Dynam DBC).
- **202 `DI_temperature`** every 100 ms: four inverter and motor temperatures (Dynam DBC).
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

Once a second it prints the phase, each message's values and raw bytes, and how many
messages were sent, heard back and failed.

Bytes checked by hand against the DBC:

- 102 in Park, running: `0 17`;
- 200 at −1500 rpm: bytes 0–1 = `36 250`;
- −100 Nm: bytes 2–3 = `24 252`;
- 350.0 V: bytes 4–5 = `172 13`;
- 202 at 30 °C: `70`;
- 310 at 50 % and 20 °C: `100 60`.

**Self-test.** `SELF_TEST = true` in `src/main.cpp` uses TWAI No-ACK mode: with only
this board on the bus, nobody has to acknowledge, and it hears each message back.
That proves TX, the transceiver and RX. Set it to `false` once the dash-reader board
is on the bus.

**Hardware:** ESP32-WROOM-32D dev board (`board = esp32dev`, CP2102, COM8) and a TJA1050
CAN board, powered from the ESP32's 5 V pin.

- GPIO21 → TXD on the CAN board.
- RXD on the CAN board → 10 kΩ → GPIO22, with 20 kΩ (two 10 kΩ in series) from
  GPIO22 to GND. The TJA1050 outputs 5 V and the ESP32 pins are 3.3 V only.
- GPIO22 measured 3.29 V on the bench.

**Bit rate:** 500 kbit/s, a bench choice. The car's rate isn't in the DBC; get it from
Dynam before the car test.

**Build and flash** from PowerShell. This board doesn't enter download mode by itself:

1. Hold BOOT, tap EN, release BOOT.
2. Run `pio run -t upload`.
3. Run `pio device monitor` (115200 baud).

Close the monitor before the next upload.
