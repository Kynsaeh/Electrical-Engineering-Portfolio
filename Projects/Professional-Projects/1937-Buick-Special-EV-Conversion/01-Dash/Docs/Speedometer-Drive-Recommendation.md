# Speedometer drive recommendation (draft)

> **Superseded (owner, 2026-11-11).** The owner chose a hybrid: a bought cable drive box (Dakota Digital ECD-200BT-1) turns the original speedometer head, and our own board drives the four small-gauge steppers. The chosen drive is in [`../Electrical/Speedometer-Drive-All-In-One-Parts-List.md`](../Electrical/Speedometer-Drive-All-In-One-Parts-List.md), and the requirements are in [`PRD.md`](PRD.md) v0.4. This recommendation is kept as the rejected alternative and isn't maintained. Its drawing, `AZR-BUICK-TS-002`, was withdrawn and deleted on 2026-12-03 (owner); it is in the git history.

2026-11-06 · @Kynsaeh

## Recommendation

Spin the original AC speedometer head with a **[Nanotec SC2818M1504-A](https://www.nanotec.com/eu/en/products/2454-sc2818m1504-a)** NEMA 11 stepper (€44.30), driven by a Trinamic stepper driver chip on our dash board and mounted on the head's input boss.

- **Enough speed and torque:** about 52 mNm at 1,650 rpm on 12 V. That is the most the head needs for 120 MPH (193 km/h; drill test).
- **No extra box:** our board reads speed from CAN in every option anyway. This adds only a motor, a driver chip and a coupling.
- **Calibration lives in our firmware:** one turns-per-mile number, plus an optional needle-correction table.
- **One plug stays one plug (NFR-5):** the motor rides on the head, inside the cluster.
- **Gate:** order only after the coin torque test reads about 20 g or less at 100 mm, which leaves at least 2× margin.

## Parts list and prices

The bought parts come to under $100. The bracket and the shaft adapter are custom parts and haven't been costed.

| Part | Part number | Seller | Qty | Unit price | Price status |
| --- | --- | --- | --- | --- | --- |
| Stepper motor: NEMA 11, 28 × 28 × 41.5 mm, Ø5 mm shaft, 1.5 A, 135 mNm holding, 0.14 kg | [Nanotec SC2818M1504-A](https://www.nanotec.com/eu/en/products/2454-sc2818m1504-a) | Nanotec (EU shop) | 1 | €44.30 | Confirmed on Nanotec's page; US shop and shipping not checked |
| Driver chip on the dash board: 2 A RMS, 2.8 A peak, UART | Analog Devices TMC2209-LA-T | Digi-Key or LCSC | 1 | About $2.50–3 | Search listings only; the seller pages blocked automated reading |
| Bench driver module, for testing before our board exists | BIGTREETECH TMC2209 V1.3 | BIQU | 1 | About $7 | Search listing only |
| Motor plug, mates the motor's Molex 53253-0670 | Molex 51065-0600 housing + 4 × 50212-8000 contacts | Digi-Key or Mouser | 1 set | Not priced (cents) | Part numbers from [Nanotec's drawing](https://www.nanotec.com/fileadmin/files/Datenblaetter/Schrittmotoren/SC2818/M/SC2818M1504-A.pdf) |
| Square drive tip: 3.30 mm cable core, 3,048 mm long, tip, washer, staking tool | [Pioneer CA-4001 make-up kit](https://lordco.com/Product/Speedometer-Cable-Make-Up-Kit-120-114CA-4001) | Lord Co. | 1 | CAD 16.09 | Confirmed; that page doesn't state the tip size. [Eckler's similar kit](https://www.ecklers.com/speedometer-cable-core-replacement-kit-70-long-42-49686-1.html) states a 2.64 mm square end |
| Shaft adapter, 5 mm bore to the cable core | Custom | Machined | 1 | Not costed | Design after the boss is measured |
| Motor bracket on the input boss | Custom | Machined or printed | 1 | Not costed | Waits on the boss thread |

The TMC2240 driver chip (about $6.60 in listings) is the step up if the head needs more current than the TMC2209 can give.

## Torque and speed check

At 1,650 rpm (120 MPH, 193 km/h) the motor gives about 52 mNm on 12 V. We don't know yet how much torque the head needs, so the coin test decides.

| Input speed (rpm) | Speed at 825 turns per mile, MPH (km/h) | Motor torque, 12 V, 1.5 A (mNm) |
| --- | --- | --- |
| 500 | 36 (59) | 125 |
| 1,000 | 73 (117) | 82 |
| 1,650 | 120 (193) | 52 |

Torque figures are read off Nanotec's published curve for this motor, measured on Nanotec's own drive. On 24 V the same motor gives about 101 mNm at 1,650 rpm. The MPH column assumes the upper bound of 825 turns per mile; the real head may need fewer rpm.

| Coin reading at 100 mm | Torque | What to do |
| --- | --- | --- |
| 20 g or less | 20 mNm or less | Order the Nanotec. At least 2× margin, even with the driver set below 1.5 A |
| 20–40 g | 20–40 mNm | Thin margin. Choose a 24 V motor supply, a bigger motor, or the Dakota box |
| Over 40 g | Over 40 mNm | Dakota box or a bigger motor |

The coin test measures the torque needed to start the head with the needle at 0. The running torque is checked once a motor is on the bench: spin the head at 1,650 rpm and turn the driver current down until it skips. If it still runs clean at half current, the margin is at least 2×.

## Calibration

Calibration is one number in our firmware, the head's turns per mile. The stepper measures it for us, so no tachometer is needed.

```latex
\text{rpm} = \frac{\text{MPH} \times \text{turns per mile}}{60}
```

1. **Bench:** the step rate sets the input rpm exactly (200 full steps per turn). Command a known rpm and read the needle.
2. **Several points:** repeat at about 20, 40, 60, 80, 100 and 120 MPH (32, 64, 97, 129, 161 and 193 km/h). Each gives turns per mile = 60 × rpm ÷ MPH.
3. **If the points agree:** store one turns-per-mile number.
4. **If the needle is off at some speeds:** store the MPH-vs-rpm points as a table, and the firmware interpolates between them.
5. **In the car:** CAN speed → rpm from the number or the table → step rate.

## Controlling the motor

Control needs one new chip, a TMC2209 driver, between the dash board's ESP32 and the motor. The ESP32 sends it a speed number, and the chip makes the motor steps itself.

| Block | Job | Status |
| --- | --- | --- |
| ESP32 | Reads road speed from CAN, works out the input rpm, sends it to the driver | Already in the PRD |
| CAN transceiver | Connects the ESP32's built-in CAN controller to the car's bus | Already in the PRD |
| TMC2209 driver | Turns the speed number into coil current; the sign of the number sets the direction | New |
| 12 V motor feed | Powers the motor through the driver. It must come after the board's input protection, because the chip's limit is 29 V | New branch of the board supply |

**Support parts around the TMC2209** (datasheet's standard circuit):

- At least 100 µF of low-ESR capacitance plus 100 nF at the motor supply pin
- 22 nF (50 V) and 100 nF for the charge pump
- 2.2–4.7 µF ceramic on its internal 5 V regulator
- Two 150 mΩ current-sense resistors (low-inductance film, 0.5 W), which cap the current at 1.35 A RMS in hardware
- 1 kΩ to join the ESP32's UART to the driver's one-wire serial pin

**ESP32 pins:** 3, plus 1 optional.

- UART TX and RX
- Enable, pulled up so the motor stays off while the ESP32 boots. The datasheet warns that full current flows at power-up until the chip is set.
- Optional: DIAG, which goes high on a stall such as a jammed head

**What the firmware does:**

1. At power-up, with the motor off, sets the current, StealthChop and direction.
2. Converts CAN speed to input rpm with the turns-per-mile number, then to the driver's speed value.
3. Ramps that value in small steps. The chip has no ramp of its own, and a jump to high speed can stall the motor.
4. Turns the motor off at 0 MPH (0 km/h).
5. Follows the PRD's rule when CAN data goes stale.
6. Optional: reads the stall flag and reports a jammed head.

**Bench setup before our board exists:** an ESP32 dev board, a BIGTREETECH TMC2209 V1.3 module, the Nanotec motor and the bench supply at 12 V, with 100 µF across the module's motor supply. Speeds can be typed in over USB, so CAN isn't needed at first. Expect under 1 A from the supply (estimate: about 3.5 W of coil heat at 1.1 A).

## Noise and driver settings

Run the TMC2209 in its quiet StealthChop mode at about 1.0–1.2 A RMS. Switch to SpreadCycle near the top of the range only if the motor skips there.

- **Current:** the TMC2209 is rated 2 A RMS, 2.8 A peak. Trinamic warns that PCB heat becomes critical at 1.4 A RMS or more, so stay below that.
- **Mode:** StealthChop is the silent mode. The datasheet says SpreadCycle "may bring more stable operation in the upper velocity range". A speed threshold (TPWMTHRS) sets the switch point, so town speeds can stay silent.
- **Speeds that matter most:** at 825 turns per mile (about 513 per km), 30 MPH (48 km/h) is about 410 rpm and 60 MPH (97 km/h) about 825 rpm. Listen for stepping noise there on the bench, against the PRD's no-audible-stepping requirement.
- **Why torque falls at speed:** at 1,650 rpm the motor makes about 7.8 V RMS of back EMF per coil (datasheet formula: holding torque ÷ 2 × rated current). That is close to the 12 V supply, which is why 24 V roughly doubles the top-end torque.
- **Parked (0 MPH, 0 km/h):** turn the motor current off, so there's no heat or hum. This relies on the needle falling back to 0 by itself, which hasn't been checked yet.

## Mounting and coupling

The motor bolts to a bracket that grips the head's input boss. A short stub of cable core with a 2.64 mm square tip carries the drive into the socket.

The drive train, from the motor to the head:

1. **Motor face:** 4 × M2.5 holes on 23 mm centres, Ø22 mm pilot, Ø5 mm shaft about 20 mm long (Nanotec drawing).
2. **Adapter:** 5 mm bore on the motor shaft, gripping the 3.30 mm cable core.
3. **Core stub:** a short length cut from the kit. Being flexible, it takes up small misalignment between the motor and the head.
4. **Square tip:** 2.64 mm, staked onto the core with the kit's tool, seated in the head's socket.
5. **Bracket:** grips the boss with a nut cut to the boss thread. Common speedometer threads are 15.9 mm × 1.41 mm pitch (5/8-18, modern) and 19.05 mm × 1.27 mm (3/4-20, often pre-1964). Ours isn't measured yet.

The bracket must clear the trip-reset knob, which sticks out 28.02 mm from the can's back face. The motor weighs 0.14 kg, so the bracket should also tie to the can or the enclosure rather than hang off the boss alone (inferred, for vibration).

## Alternatives

The Dakota box costs about four times the stepper parts, and it adds a box outside the head. It wins only if the head turns out to be stiff.

| Option | Price | Calibration | One plug (NFR-5)? | When it wins |
| --- | --- | --- | --- | --- |
| **A. Nanotec stepper (recommended)** | Under $100 bought parts, plus 2 custom parts | Firmware: one number or a table | Yes | Coin test 20 g or less |
| B. Dakota Digital ECD-200BT-1 | $380 ([Firebird Central](https://firebirdcentral.com/Electronic_Signal_to_Mechanical_Speedometer_Cable_p/das-566.htm), [BJ's Offroad](https://bjsoffroad.com/electronic-signal-to-mechanical-speedometer-cable-drive-adapter)) | Presets of 4,000–128,000 pulses per mile (about 2,500–80,000 per km), or AutoCal. The only box with a documented direction setting | Only if the 140 × 89 × 51 mm box mounts on the cluster; it comes with a 914 mm cable | Head over 40 g, or we want a proven unit |
| C. Faulhaber 2232S012BX4 SC brushless motor with built-in speed controller | Not confirmed: RS's page blocked automated reading; search listings show £133–304, and one marks it discontinued | Firmware, same as A | Yes | The stepper fails the noise test on the bench |
| SpeedHut SpeedBox / Classic Instruments CI Drive | $355–395 / $484–487 (dealer listings from the earlier session, not reopened) | Pulse input; a GPS antenna for the first calibration | Same issue as B | Direction not documented, so B comes first |

Our board reads speed from CAN in every option. None of these boxes accepts a CAN frame we define.

## Open items before ordering

- [ ] **Coin torque test:** the gate for ordering (thresholds in the torque section).
- [ ] **Boss thread:** outside diameter and pitch, for the bracket nut.
- [ ] **Needle return:** spin the head, stop it, and see whether the needle falls to 0 by itself. If it does, the motor can be switched off when parked.
- [ ] **Temperature:** Nanotec's drawing rates the motor for −20 to 50 °C ambient. Check that against a summer car interior and the car's freezing-weather use.
- [ ] **Prices to confirm:** Nanotec's US shop and shipping, and the TMC2209 chip and module (seller pages blocked automated reading).
- [ ] **Mileage:** the head's odometer drums are broken, and the PRD's new drum counters would go. Where mileage shows is your call.

## Sources

- [Nanotec SC2818M1504-A product page](https://www.nanotec.com/eu/en/products/2454-sc2818m1504-a): price, holding torque, torque curve
- [Nanotec SC2818M1504-A drawing (PDF)](https://www.nanotec.com/fileadmin/files/Datenblaetter/Schrittmotoren/SC2818/M/SC2818M1504-A.pdf): dimensions, shaft, connector, temperature range
- TMC2209 datasheet, Rev. 1.09 (2023-02-16): current rating, heat note, StealthChop/SpreadCycle, back-EMF formula
- [Dakota ECD-200BT at Firebird Central](https://firebirdcentral.com/Electronic_Signal_to_Mechanical_Speedometer_Cable_p/das-566.htm) and [at BJ's Offroad](https://bjsoffroad.com/electronic-signal-to-mechanical-speedometer-cable-drive-adapter): $380
- [Pioneer CA-4001 kit at Lord Co.](https://lordco.com/Product/Speedometer-Cable-Make-Up-Kit-120-114CA-4001) and [Eckler's core kit](https://www.ecklers.com/speedometer-cable-core-replacement-kit-70-long-42-49686-1.html): kit contents, 2.64 mm square end
- Head figures (1,650 rpm for 120 MPH or 193 km/h, 28.02 mm knob): our bench log, `01-Dash/Docs/Original-Gauges.md`
- Prices marked "search listing" come from search results, not from seller pages.
