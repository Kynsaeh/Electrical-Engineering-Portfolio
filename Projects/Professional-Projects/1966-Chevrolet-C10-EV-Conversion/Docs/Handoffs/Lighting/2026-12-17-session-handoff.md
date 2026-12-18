# Session handoff, 2026-12-17: 1966 C10, LED lighting integration

For the next session on the C10 lighting. This is the first lighting note kept in the repo; it carries forward two earlier session notes that were kept outside it, so read this one alone. The power mirror work runs as its own thread in [`../Power-Mirrors/`](../Power-Mirrors/). Newest file in this folder wins.

## 1. Current state

**Repo.** Branch `claude/confident-franklin-bwh899`, rebased onto `main` at `bb910b8` on 2026-12-17, two commits ahead of `main` and not merged:

- `cc31606` "1966 C10: record the donor vehicle, a 2023 Model Y with a 16 V low-voltage system": the "Donor vehicle" section and its build-log row in the [project README](../../../README.md).
- The commit that adds `Docs/Handoffs/`.

The branch is pushed from more than one machine: run `git fetch` and `git status` before reading anything else. `Electrical/`, `Firmware/` and `Docs/` hold only `.gitkeep`.

**VIN (question B from the earlier notes): settled.** The owner chose to redact on 2026-12-17. The README keeps the position-by-position decode table (maker, model, model year, plant), which is all the electrical work uses, and no longer prints the full VIN. The commit that first carried it was rewritten before merge, so `main` has never held it, and `git log --all` finds it on no branch. Nothing was added to `accepted-risks.txt`.

**Vehicle.** Donor is a 2023 model year Tesla Model Y built at Fremont in late 2022, cut in half with every electronic module kept; the C10 body goes over it. The C10 side is a body with its original incandescent lamp sockets.

**Hardware on the bench.** One Tesla headlamp assembly is open: its die-cast headlamp ECU (Tesla `P1532925-09-E`) is separated from the lamp and the high and low beam matrix LED board is exposed. Nothing is wired to the C10. No firmware, no controller board, no CAN logger connected.

**Gate.** Architecture stage, blocked on question A (section 2). Nothing is verified on the car beyond two meter readings the owner reported (section 4).

## 2. Continue here: question A

The owner asked for this question to be explained before answering it. The explanation below is what was given; the answer is still owed.

**Why the Tesla headlamps stay in every option.** The front body controller (VCFRONT) talks to each headlamp ECU over LIN, and each ECU polls the nine LED manager chips on its LED board over UART. Remove the board, or the ECU, and the car is expected to log a lamp fault (the exact behaviour is untested; next step 4). So both Tesla headlamps stay wired and powered, mounted out of sight. Question A is only about what makes the light the C10's own lamp openings show.

**A1. LED lamps in the C10 housings (recommended).** The C10 keeps its period housings and gets LED lamps: the headlamps are 7-inch (178 mm) round sealed-beam units (confirm on the truck), so they become sealed 7-inch LED headlamp units rather than bulbs; the park, turn, tail and brake sockets get 9 to 30 V LED bulbs with switching drivers, which run on the 16 V bus without a buck converter. A new "C10 lighting control module" listens to the Tesla's lamp status on CAN (`0x3F5`, `0x3E2`, `0x3E3`) and switches each C10 lamp through a lamp-rated high-side driver. It looks original and is the least packaging work. It costs the Tesla light output and the adaptive, glare-free high beam. The hidden Tesla headlamps still light, draw power and make heat whenever the C10 lamps are on, so give them air and measure their input current (next step 2) before sizing anything.

**A2. Tesla LED boards in the C10 housings.** Move the Tesla matrix high and low beam, DRL and tail boards into the C10 housings, each board still on its own Tesla ECU. It keeps the Tesla light output and the adaptive high beam, and no light is wasted in a hidden lamp. It is the hardest option: the heatsink, fan and thermistor `NTC1` go with each board, the boards are much larger than a 7-inch round opening allows without a new mount, and the reflectors and lenses were shaped for the Tesla lamp, so the beam cut-off and glare have to be checked against the lighting rules where the truck is registered.

**A3. Mix.** Tesla matrix boards behind the C10 headlamp bezels, where light output matters most; LED bulbs from the control module in the tail, brake, turn and marker sockets. It keeps the Tesla headlamp performance, but carries A2's headlamp packaging, cooling and beam work, and still needs the control module for the rear.

Record the answer as a decision in the project README or a `Docs/` note.

**Open, outside question A.** The Model Y front fender side repeaters carry the turn repeater LED and, from general knowledge of the Model 3 and Model Y, the side-facing driver-assistance cameras. Where they go on the C10 body is undecided; confirm what this car's repeaters contain before planning.

## 3. This session

- Pulled `main` to `bb910b8`, checked out and rebased the C10 branch onto it (no overlap with the three new `main` commits, which were Buick work and a risk-audit scanner change).
- Question B settled as redaction (section 1); branch force-pushed with a lease on the old tip. Verified afterwards that no ref on origin reaches a commit carrying the full VIN.
- Explained question A (section 2). Not yet answered.
- Created `Docs/Handoffs/Lighting/` and `Docs/Handoffs/Power-Mirrors/` in the C10 project.
- No hardware work and no measurements.

## 4. Findings carried forward

### Verified, from parts in hand or files in the repo

- **Headlamp ECU** is a separate die-cast module on each lamp, Tesla `P1532925-09-E`, between the front body controller (VCFRONT, LIN) and the lamp's LED boards. Label read directly by the owner.
- **High and low beam LED board** is silkscreened `PIXCELL_102PX_HELLA_TI_REV1.4`, date code 2D22. Nine TI **TPS92662A-Q1** matrix LED managers (marked `92662AQ`), a 102-pixel LED array, thermistor `NTC1`, UART test points `TX`, `RX`, `SYNC`. One constant current from the ECU flows through series sub-strings of pixels; each TPS92662A channel is a MOSFET across one pixel that bypasses it to turn it off or dim it by PWM. The chips report pixel open and short faults and temperature to the ECU over UART.
- **Lighting state on CAN.** The Model 3 body-controller DBC in [`Library/CAN-Messages/Tesla/Body-Controllers/`](../../../../../../Library/CAN-Messages/Tesla/Body-Controllers/) (`tesla_model_3_body_controllers_model3dbc.dbc`) defines `0x3F5 VCFRONT_lighting` (low and high beam, DRL, park, turn and side marker per side; indicator and hazard requests; headlamp voltage, current, temperature, fan and fault per side), `0x3E2 VCLEFT_lightStatus` (brake, tail, turn, trailer) and `0x3E3 VCRIGHT_lightStatus` (brake, tail, turn, reverse). Status fields are two bits: 0 off, 1 on, 2 fault, 3 not available. Not yet confirmed on this car's bus.
- **Low-voltage system** is the lithium type, bus near 16 V (about 15.5 V resting, about 16 V awake). Inferred from model year and plant; **not yet measured**.

### Reported by the owner, not instrumented

- A Fluke 87V MAX on DC volts lit its 30 V hazard indicator while probing the open lamp with one headlamp plugged into the car. Pins, exact value, and whether the LED board was on the ECU were not recorded. Consistent with a lit matrix sub-string (about 36 to 40 V for twelve pixels) or the ECU's open-output clamp.
- "18 V for the headlights", quoted by a colleague. Most likely a shorter string (DRL or turn) or a partly lit sub-string; unconfirmed.
- The meter's duty-cycle function read 0.2 %. Meaningless at the string terminals of a matrix board; the meter triggers on the stepped terminal voltage. Duty is only measurable per pixel with a scope.

### Conclusions reached

1. C10 incandescent bulbs cannot hang off Tesla lamp outputs: cold-filament inrush (about ten times hot current) trips the solid-state outputs, and 16 V on 13.5 V bulbs cuts life to roughly a tenth (life scales about as V^-13).
2. Dummy resistor loads cannot replace the matrix board: the ECU polls nine chips over UART and faults when they do not answer. Emulating the ECU towards VCFRONT over LIN, or the LED managers towards the ECU, is a reverse-engineering project and the last resort. So the Tesla ECUs and boards stay in the loop whichever option A is chosen.
3. **Recommended architecture:** keep each Tesla headlamp ECU and its LED boards connected exactly as stock, mounted hidden on their original heatsink with fan and `NTC1` attached. Drive the C10 lamps from a separate C10 lighting control module that reads `0x3F5`, `0x3E2` and `0x3E3` on Vehicle CAN and switches the C10 circuits through lamp-rated high-side drivers. Candidate parts already in [`Library/Parts/`](../../../../../../Library/Parts/): ESP32-S3-WROOM-1, TCAN1042HGVDRQ1 (no wake-on-bus; a TCAN1043-class part if hardware wake is wanted), ESD2CAN24DBZRQ1, ISL78201 buck, SMBJ-Q TVS. No lamp-rated high-side driver is in the library yet.
4. Firmware implements the C10's lamp logic, not a bit pass-through: the 1966 C10 rear turn signal is the red brake filament flashing, so the rear output is turn flash overriding brake, per side. The front 1157 sockets share park and turn. Decide a CAN-loss behaviour (hold last state briefly, then off) and a sleep strategy (microamps when the bus is quiet; the lithium low-voltage battery is small).
5. If the C10 lamps go LED (9 to 30 V switching-driver bulbs, not resistor-ballast types), no buck converter is needed for the lamps. If incandescents stay, either a buck to 13.5 V or PWM at duty (13.5/16)^2, about 0.71, with inrush handled.

### Not done

- No CAN capture on this car. No fault-mapping test. No measurement of bus voltage, ECU input current, or string voltages with the board connected.
- No headlamp ECU car-side pinout. Source is Tesla's Model Y SOP3 (2021 to 2024) electrical reference on service.tesla.com, unreachable from these sessions. Bench method: the ground pin reads near 0 Ω to the housing; the LIN pin reads about 30 kΩ to supply through a diode; on the car, LIN idles near bus voltage with 19.2 kbit/s bursts.

## 5. Next steps, in order

1. Owner answers question A (section 2). Record it as a decision in the project README or a `Docs/` note.
2. Reassemble the open headlamp enough to reconnect its LED boards to the ECU, plug it into the car, and measure: bus voltage (asleep, awake, charging), ECU input voltage and current per function, string voltages with the boards connected.
3. Log `0x3F5`, `0x3E2` and `0x3E3` with the Flipper or an ESP32 while cycling every lamp function from the stalk and pedal. Confirm the fields follow. The mirror thread wants a capture of its own messages from the same session ([`../Power-Mirrors/`](../Power-Mirrors/), next step 3).
4. Fault mapping, car awake, one at a time: LED board off the ECU; LIN off the ECU; power off the ECU. Record the CAN fault field, screen alert, and recovery time.
5. With option A settled, breadboard: ESP32-S3 devkit, CAN transceiver breakout, one lamp-rated high-side driver evaluation board, one C10 lamp (or, for A2 and A3, one Tesla board on its ECU in a mock C10 housing to check fit and heat).
6. Before any board layout, settle with the mirror thread whether the lamps and mirrors share one C10 body module (one MCU, one CAN node, one sleep strategy) or get two.
7. Only then: Altium board for the module, enclosure, sealed connector, harness.
8. Download the TPS92662A-Q1 datasheet (ti.com) into `Library/Parts/`; it is also the fallback if an ECU dies.

## 6. Suggested skills

- `/portfolio-crucible` on the chosen option A before any parts are bought.
- `/portfolio-risk-audit` before the next push; the VIN finding should now be clear, so confirm it.
- `/portfolio-audit` before merging the branch, for house style on the README section and these handoffs.
