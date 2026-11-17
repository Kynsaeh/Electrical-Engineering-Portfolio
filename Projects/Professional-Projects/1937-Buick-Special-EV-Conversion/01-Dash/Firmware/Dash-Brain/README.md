# Dash Brain

PlatformIO program for the ESP32 behind the dash: it listens to the car's CAN bus and
works out where each needle should point. On the bench, the car is the
[Fake VCU](../Fake-VCU/README.md) board.

**Step 1 (this version):** receive, decode and print. The X27 steppers and the DRV8908
board haven't arrived, so no motor moves yet. Once a second it prints:

- each message's decoded values, how many arrived in the last second, and how many the
  DBC cycle time says should have (20/s for 102, 10/s for the rest);
- where each needle would point;
- whether the BRIGHT LIGHTS lamp would be flashing for a warning, and why.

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
- **Speed:** not computed yet. It needs the drive unit's reduction and the tyre's rolling
  circumference (FR-2).

**Warning lamp (PRD FR-34, FR-35):** with the key on, the BRIGHT LIGHTS lamp flashes for:

1. any fault bit set in the latest 500;
2. a stale 102, 200, 202 or 310, after the first 2 s from power-up;
3. a live 102 with an invalid gear.

The bench has no ignition input, so the key counts as on unless a live 102 says the car
is off. Warning 4, the 12 V check, needs a divider from the 12 V supply to an analog pin,
which the bench doesn't have, so it isn't in this version. Nothing drives a lamp yet; the
report only prints `Lamp: FLASHING (reasons)` or `Lamp: no warning`. Alone on the bus, it
should print FLASHING with all four messages stale.

**Hardware:** classic ESP32 (ESP32-D0WD-V3 rev 3.1, 40 MHz crystal, 4 MB flash) on a
clone dev board with a CP2102 USB-to-UART bridge, MAC `58:2a:bd:d3:b9:e8`. TJA1050 CAN
board powered from the ESP32's 5V pin.

- GPIO21 → TXD on the CAN board.
- RXD on the CAN board → 10 kΩ → GPIO22, with 10 kΩ + 2 kΩ + 1 kΩ in series from
  GPIO22 to GND. That divides the TJA1050's 5 V logic high to about 2.8 V: under the
  ESP32's 3.3 V supply and above its 2.475 V input-high threshold, even with every
  resistor 5 % off in the worst direction.

**Bit rate:** 500 kbit/s, the same bench choice as the Fake VCU.

**Build and flash** from PowerShell. This board's auto-reset works, so no button press
is needed:

1. Run `pio run -t upload`.
2. Run `pio device monitor` (115200 baud).

Close the monitor before the next upload. Both bench boards come up as COM8 when
plugged in alone, because their CP2102s share the serial number `0001`. Before trusting
an upload, check that esptool printed this board's MAC.

**Bench results:**

- 2026-11-13, alone on the bus: CAN running, 0 receive errors, every message "never
  received", every needle at rest. That's correct with no sender.
