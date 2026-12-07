# Stage 1 bench, version 2: breadboard layout that survives a mixed LED batch

Written 2026-09-22 after the first bench. Two problems drove it: some of the prewired LEDs carry a sealed inline resistor and some do not, so "wire direct" is only safe for the ones that were measured; and the stranded 20 cm LED leads kept working loose in the breadboard, which produced the loose-connection symptoms seen during the button tests.

Read `bench-wiring-guide.md` first for the board, header positions and the firmware walk-through. This file replaces its sections 3 to 5 for the physical build. Header positions come from `Shared/Hardware/board-header-pinout.md`.

## Principles

1. **Current limit lives on the breadboard, not inside the LED.** Every LED channel has the same row layout with a resistor position. An LED that already has a sealed resistor gets a wire link in that position. A channel is then a one-part swap, and no LED can ever reach a GPIO with nothing in series by accident.
2. **Measure every LED, not one per batch.** Bench test 5 is repeated per LED with its resistor in place.
3. **Brightness is balanced in firmware, not by trading away pin safety.** Once every LED is under the current limit, a per-gear duty constant in the sketch evens out white and green against red and yellow.
4. **Two grounds, two rails.** Button common and LED return never share a rail or a jumper.
5. **Nothing stranded goes into a breadboard hole.** LED leads land on screw terminals or soldered header pins.

## Layout (half-size breadboard, rows 1 to 30, columns a to e and f to j)

```
        top + rail   : 3V3 from header 36, ONLY while measuring (remove afterwards)
        top GND rail : BUTTON common  -> one jumper to header 28
  rows 1-13, a-e     : LED channels (left half)
  rows 15-28, f-j    : buttons (right half)
        bottom + rail: empty
        bottom GND   : LED return     -> one jumper to header 18
```

### LED channels, left half

One channel per gear, three rows each. Row N takes the GPIO jumper, a resistor (or link) bridges row N to row N+1, the LED anode lands in row N+1 through a screw terminal, the cathode goes to the bottom GND rail through a second screw terminal.

| Gear | GPIO jumper from header pos | Rows | Resistor position |
| --- | --- | --- | --- |
| P (red) | 34 (GPIO 9) | 1 to 2 | see table below |
| R (yellow) | 35 (GPIO 10) | 4 to 5 | see table below |
| N (white) | 19 (GPIO 11) | 7 to 8 | see table below |
| D (green) | 20 (GPIO 12) | 10 to 11 | see table below |

| LED as delivered | Part in the resistor position | Expected current at 3.3 V |
| --- | --- | --- |
| Red or yellow, bare | 150 Ω | 8 to 10 mA |
| White or green, bare | 47 Ω | 5 to 8 mA |
| Any LED with a sealed inline resistor | wire link (0 Ω) | whatever it measures, see test below |

If you cannot tell from the heat-shrink whether an LED has a resistor, start with the resistor in and let the measurement decide.

**Owner's report, 2026-09-22:** the red (P) and yellow (R) LEDs have the sealed inline resistor; the white (N) and green (D) do not. That is the right combination for a 3.3 V pin: white and green drop about 3 V on their own, so the pin's output resistance limits them to roughly 5 to 15 mA, while red and yellow drop about 2 V and would pull 30 mA or more without a resistor. So on the bench: P and R get a wire link, N and D can stay bare once each is measured under 20 mA. For the car, fit 47 Ω on N and D so their current cannot climb as they warm up. No 150 Ω are needed.

### Buttons, right half

Tact switches straddle the centre trench. Use two diagonally opposite pins so the switch is in the circuit whichever way it is oriented.

| Gear | GPIO jumper from header pos | Row | Series resistor |
| --- | --- | --- | --- |
| P | 26 (GPIO 4) | 15 | 1 kΩ |
| R | 27 (GPIO 5) | 19 | 1 kΩ |
| N | 29 (GPIO 6) | 23 | 1 kΩ |
| D | 31 (GPIO 7) | 27 | 1 kΩ |

GPIO jumper into the row, 1 kΩ from that row to one switch pin, the diagonal pin to the top GND rail. The 1 kΩ is the value planned for the car harness and does not affect the read against the 45 kΩ internal pull-up.

## Bench test 5, per LED

With the channel built and the top + rail jumpered to header 36:

1. Pull the GPIO jumper out of the channel's row N.
2. Meter on mA: red lead on the top + rail, black lead into row N. The LED and its resistor are now in series with the meter.
3. Read the current. Target 8 to 15 mA. Hard limit 20 mA.
   - Under 5 mA: the LED already had its own resistor. Swap the breadboard resistor for a wire link and measure again.
   - Over 20 mA: the LED is bare and the resistor is too small or missing. Fit 150 Ω and measure again.
4. Record the LED, the part fitted and the reading in `Shared/Hardware/bench-tests.md`, test 5, one line per LED.
5. Put the GPIO jumper back. Remove the 3V3 jumper from the top rail when all four are done.

## Mechanical

- Solder each stranded LED lead to a short piece of male header, or fit breadboard-pitch (2.54 mm) two-pin screw terminals at the anode row and the GND rail. Screw terminals carry straight over to the car harness.
- Short solid-core 22 AWG (0.33 mm²) jumpers on the breadboard. Male-to-male Dupont leads only for the ten runs from the 40-pin socket (eight signals, two grounds).
- Label the two ground jumpers at both ends. Swapping them is the classic phantom-press generator once PWM is running.

## Parts

Half-size breadboard, 2 x 47 Ω (car build only, for N and D), 4 x 6 mm tact switches, 8 x two-pin screw terminals (or a strip of male header), solid-core 22 AWG (0.33 mm²) jumper kit, 10 x male-to-male Dupont leads. The 150 Ω and 1 kΩ values are only needed if a future LED batch or the car harness calls for them; the switches themselves need nothing. Walk-in source in Salt Lake City: Standard Supply Electronics, 3424 S Main St, (801) 486-3371, Mon to Fri 8 to 5; call ahead with the list.

## After the rebuild

- Re-run the button rows of `bench-wiring-guide.md` section 5 and tick them in the panel checklist.
- If white or green still look dim next to red and yellow with all four under the current limit, set the per-gear duty in the current stage 1 sketch rather than reducing a resistor.
- The Wi-Fi gear selector page (stage 1 v0.6 onward) shows the live state of each physical input and can press each gear itself. A press from the page that works while the physical button does not points at the bench wiring, not the firmware.
