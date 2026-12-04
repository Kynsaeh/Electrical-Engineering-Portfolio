# Dash Brain

PlatformIO program for the ESP32 behind the dash: it listens to the car's CAN bus and
works out where each needle should point. On the bench, the car is the
[Fake VCU](../Fake-VCU/README.md) board.

**Step 1:** receive, decode and print. **Step 2 (this version, PRD milestone M1):** one
X27 on the bench follows one gauge through the DRV8908-Q1EVM; see
**Bench motor** below. Once a second it prints:

- each message's decoded values, how many arrived in the last second, and how many the
  DBC cycle time says should have (20/s for 102, 10/s for the rest);
- where each needle would point;
- whether the BRIGHT LIGHTS lamp would be flashing for a warning, and why;
- the bench motor's state, needle angle, SPI write and bad-reply counts, and nFAULT.

It decodes five messages:

- **102 `VCU_state`**: gear, vehicle state, pedal (Dynam DBC).
- **200 `DI_state`**: motor rpm, torque, voltage (Dynam DBC).
- **202 `DI_temperature`**: four temperatures; the stator one feeds the Motor °C gauge (Dynam DBC).
- **310 `Buick_battery`**: ours. Usable charge % and hottest cell °C, the layout in the
  [Fake VCU README](../Fake-VCU/README.md).
- **500 `VCU_error`**: the VCU's 32 fault bits, only for the warning lamp (Dynam DBC). The
  DBC gives no send rate, so it's never counted as stale. The Fake VCU doesn't send it,
  because Dynam doesn't say how often the VCU+ does.

The decoding was written from
[`../../Docs/Vendor-Docs/dynam-VCU+.dbc`](../../Docs/Vendor-Docs/dynam-VCU+.dbc), not
copied from the Fake VCU code, so a layout mistake at one end shows up as a wrong value
instead of being hidden by the same mistake at the other.

**Needle rules (PRD, section 4 to 6):**

- **Gear:** P, R, N or D from 102. It shows P when 102 is stale, when the car is off, or
  when the gear is invalid, which is a fault (FR-24).
- **Motor °C, Charge, Battery °C:** a reading past either end of its scale is held at
  that end (FR-12). Scales: 0 to 120 °C, 0 to 100 %, −20 to 60 °C.
- **Stale:** a message not heard for more than 500 ms is stale, and its needles go to
  rest at the bottom of the scale (FR-26, FR-28).
- **Speed:** not decoded yet. It will be the GPS ground speed in message 400 (PRD v0.19,
  FR-2 and FR-36), which the Fake VCU doesn't send yet.

**Warning lamp (PRD FR-34, FR-35):** with the key on, the BRIGHT LIGHTS lamp flashes for:

1. any fault bit set in the latest 500;
2. a stale 102, 200, 202 or 310, after the first 2 s from power-up;
3. a live 102 with an invalid gear.

The bench has no ignition input, so the key counts as on unless a live 102 says the car
is off. Warning 4, the 12 V check, needs a divider from the 12 V supply to an analog pin,
which the bench doesn't have, so it isn't in this version. Nothing drives a lamp yet; the
report only prints `Lamp: FLASHING (reasons)` or `Lamp: no warning`. Alone on the bus, it
should print FLASHING with all four messages stale.

**Bench motor (step 2):**

The DRV8908 and X27 code is in [`src/x27.h`](src/x27.h) and [`src/x27.cpp`](src/x27.cpp).
It comes from [X27-SPI-Test](../X27-SPI-Test/README.md), proven on the bench on
2026-11-17. It uses the same 6-state drive, step direction and SPI reply checks. A failed
check turns the outputs off and retries the set-up every 5 s.

- **Stepping** runs from an `esp_timer` on core 0. `loop()` runs on core 1, so CAN and the
  serial report can't make the needle stutter.
- **Power-up:** link check, set-up (CLR_FLT, open-load detection off on HB1–HB4), then
  homing into the counter-clockwise stop at 100 °/s and backing off 5 ° to rest (FR-27).
  After homing, the needle rises to its reading.
- **Motion:** 200 °/s start and stop, 3000 °/s² and a 400 °/s peak. All three were run on
  the bench with the flag back on the mark.
- **Updates:** the target is updated 50 times a second (FR-30), with damping per gauge.
  The time constants are proposed values, not in the PRD: 2 s for the temperatures, 1 s
  for Charge, none for Gear.
- **Commands** (one key over the serial monitor): `m` Motor °C, `c` Charge,
  `b` Battery °C, `g` Gear (the default since 2026-11-20, owner). `z` homes again, `o` turns the motor off until `z`, `?`
  lists the commands.
- **Bench tests without a second board:**
  - `f` swings the needle from rest to the top of the scale and back 5 times, 1 s each
    way, with no damping. It needs no CAN.
  - `s` turns the simulator on or off. The board then builds 102, 200, 202 and 310 itself
    and feeds them to the decoders: Motor °C −10 to 130 °C, Charge 0 to 100 % and
    Battery °C −30 to 70 °C, each every 20 s. The gear steps P, R, N, D, then invalid,
    2 s each.
  - The simulator can't catch a byte-layout mistake, because the same code builds and
    reads the bytes. Only the two-board test with the Fake VCU proves the decoding.

**Placeholders, not measured:** each gauge's needle travel on its own pivot hasn't been
taken from the dials. The bench uses 90 ° from the bottom to the top of every scale.
Motor °C reaches 60 °C at 45 °, because FR-10 maps its two halves separately. The gear
needle has P at rest, then R, N and D, evenly over the 90 ° (0, 30, 60 and 90 °), the
order of a shift lever. On the dash P is at the top of the scale and D at the bottom
(owner, 2026-12-04; PRD FR-23, v0.29; faceplate v10). Until then the bench ran P, N, R, D
with D at the top (owner, 2026-11-19). The firmware counts from the motor's stop, so which
way the needle swings on the bench depends on how the X27 is mounted. The angles are
calibration values (NFR-7).

**Not in this version:**

- microstepping (FR-31);
- the other three motors;
- parking at rest on key-off (FR-26).

Homing takes about 3.2 s at 100 °/s, longer than FR-27's proposed 2 s to live readings.

**Hardware:** classic ESP32 (ESP32-D0WD-V3 rev 3.1, 40 MHz crystal, 4 MB flash) on a
clone dev board with a CP2102 USB-to-UART bridge, MAC `58:2a:bd:d3:b9:e8`. A 3.3 V CAN
transceiver board ("3.3V" printed on it, chip not identified yet), powered from the
ESP32's **3V3** pin (since 2026-11-19; it replaced a TJA1050 board on 5 V).

- 3.3V on the CAN board → ESP32 3V3, GND → GND. Not VIN/5V: on 5 V the board's RXD
  puts 5 V on GPIO22, which is only rated to about 3.6 V.
- GPIO21 → TXD on the CAN board.
- RXD on the CAN board → GPIO22, straight. No divider: the board's RXD is already 3.3 V
  logic, and the old divider would pull it below the ESP32's 2.475 V input-high threshold.
- DRV8908-Q1EVM header J8: nSCS GPIO5, SCLK GPIO18, SDI GPIO23, SDO GPIO19, nSLEEP GPIO27,
  nFAULT GPIO26, GND. The EVM's MSP430 is held in reset (jumper J12.2 to J12.1), and VM
  is 5 V on J7. The X27 is on OUT1–OUT4, wired as in X27-SPI-Test.
- **The EVM's USB must be plugged in**, to the PC or any USB power source such as a
  phone charger. Its 3.3 V regulator (U1), which feeds the DRV8908's VDD and the nFAULT
  pull-up, ran only with USB plugged in (2026-11-19). Without USB, set-up fails every 5 s
  with status byte 0x00 and nFAULT low.
- Bench gear LEDs: P GPIO32 (red), R GPIO25 (yellow), N GPIO33 (white), D GPIO13, each
  pin → 330 Ω → LED → GND. R and N are the other way round from the Fake VCU's buttons
  (owner, 2026-11-19, to match the LED colours already on the breadboard). The lit LED is
  the gear the needle shows, so P lights when 102 is stale, the car is off or the gear is
  invalid (FR-24). These are only for the bench, to check the gear against the
  [Fake VCU's](../Fake-VCU/README.md) gear buttons. In the car the gear is a needle.

**Bit rate:** 500 kbit/s, the same bench choice as the Fake VCU.

**Build and flash** from PowerShell. This board's auto-reset works, so no button press
is needed:

1. Run `pio run -t upload`.
2. Run `pio device monitor` (115200 baud).

Close the monitor before the next upload. Both bench boards come up as COM8 when
plugged in alone, because their CP2102s share the serial number `0001`. With both
plugged in, the second one gets COM9, and which board gets which can change after
re-plugging. Before trusting an upload, check that esptool printed this board's MAC.

**Bench results:**

- 2026-11-13, alone on the bus: CAN running, 0 receive errors, every message "never
  received", every needle at rest. That's correct with no sender.
- 2026-11-19, with the Fake VCU in gear-button mode: 102 at 19/s and 200, 202 and 310 at
  10/s, with 0 receive and 0 bus errors, so the decoding is proven. P, R, N and D all
  reach the brain and stay after the button is released (its report). The owner saw the
  P and N LEDs follow the buttons. Two buttons at once show P with
  `Lamp: FLASHING (gear invalid)`. The X27 follows the gear with `g`. Not run yet:
  pulling the CAN wires (P within 500 ms expected).
  - The brain's first 3.3 V CAN board had a dead receiver: no frames and no errors on
    either ESP32, while the other board worked on both. It was set aside and replaced.
