# CAN Messages

Every CAN message definition (DBC file) we have, in one place, sorted by part. Any
build can use it: the 1937 Buick and the 2007 Porsche 997 both run the Dynam VCU+ and
Tesla drive units. The same files are copied to the Flipper Zero (see
[On the Flipper](#on-the-flipper)).

A DBC file is the decoder ring for a CAN bus: for each message ID it says which bits
hold which value, and how to turn the raw number into volts, rpm or °C.

## What's where

```
CAN-Messages/
├── Dynam-VCU-Plus/           Dynam Labs VCU+ messages (the VCU in the Buick and the 997)
├── Tesla/
│   ├── Original-Files/       The public Tesla DBC files, unchanged, with their licenses
│   ├── Drive-Unit/           Motors and inverters: torque, speed, temperatures, HV current
│   ├── Battery-and-HV/       BMS and contactors: pack volts and amps, charge level, cell limits
│   ├── Charging/             Charge port, onboard charger and DC-DC (PCS), fast charging
│   ├── Thermal-and-HVAC/     A/C compressor, cabin heater, coolant flow, blower
│   ├── Steering-and-Stalks/  Steering rack, steering angle, stalks, gear selector
│   ├── Brakes-and-Stability/ ABS/ESP, iBooster, parking brakes, wheel speeds
│   ├── Body-Controllers/     Body controllers, gateway, doors, lights, 12 V, car config
│   └── Autopilot-and-Screen/ Autopilot, touchscreen, GPS
├── Flipper/                  Small copies sized for the Flipper's CAN Tools app
└── Tools/                    Scripts that build the folders and copy them to the Flipper
```

Each folder's README lists every message (ID in hex and decimal, length, send rate)
and every signal (bit layout, scale, offset, unit, value names). The part folders
hold one DBC file per original file, because a Model S message and a Model 3
message can share an ID and must never be mixed in one file.

## Where the files come from

All three sources are MIT-licensed, so they can live in this public repo with their
license files beside them. Downloaded 2026-12-06.

| Source | Covers | Commit |
|---|---|---|
| [dynamlabs/vcu-dbc](https://github.com/dynamlabs/vcu-dbc) | Dynam VCU+, from Dynam itself | `1f509c4c6640` (2026-04-22) |
| [commaai/opendbc](https://github.com/commaai/opendbc) | Model S (`tesla_can`, `tesla_powertrain`) and Model 3 (`tesla_model3_party`, `tesla_model3_vehicle`) | `7ee5b97b6e8b` (2026-12-05) |
| [joshwardell/model3dbc](https://github.com/joshwardell/model3dbc) | Model 3/Y, the biggest community file (159 messages) | `c56c113c353d` (2021-08-29) |

Left out: [thezim/DBCTools](https://github.com/thezim/DBCTools)' `tesla_models_awd.dbc`
has no license, so it can't be copied into a public repo. Use it from its own page.

## Reading a message isn't controlling a part

Almost all of this was decoded by **listening** to running cars. It tells you what
each part says. It doesn't prove a part will obey you if you send it the same
message: many command messages carry a counter and a checksum (see
`DI_torque1Counter` and `DI_torque1Checksum` in the Model S drive unit), and a part
may also wait for other messages before it does anything. Treat every command
message as a lead to test on the bench, not a recipe.

## Also decoded, but as code, not DBC files

These Tesla parts have been worked out by others, but the message layouts live in
their source code. Turning them into DBC files here is a good next project.

| Part | Where | Notes |
|---|---|---|
| Model 3/Y and Model S/X battery packs (Tesla's own BMS) | [Battery-Emulator](https://github.com/dalathegreat/Battery-Emulator) | Many pack revisions; not every pack is guaranteed |
| Model S battery modules, one at a time | [TeslaBMS](https://github.com/collin80/TeslaBMS) | Not CAN: a serial chain at 612,500 baud |
| Gen 2 DC-DC converter | [Stm32-vcu](https://github.com/damienmaguire/Stm32-vcu) (openinverter) | |
| Model S Gen 2 charger | [Tesla-Charger](https://github.com/damienmaguire/Tesla-Charger) | Usually run with a replacement logic board |

## On the Flipper

The Flipper's **CAN Tools** app (v1.1) only reads DBC files in
`/ext/apps_data/can_tools/`, at most 16 files of 32 signals each, and it can't
decode big-endian or multiplexed signals. So that folder gets the small, checked
copies from [`Flipper/`](Flipper). The whole library also goes to
`/ext/CAN-Messages/` on the SD card, so it's stored on the Flipper too.

In the app: **DBC Files**, pick a file, then **Decode Data**, then type the CAN ID,
the length and the bytes. The app can't listen to a bus. The bytes come from a
sniffer or a log.

## Updating

1. To refresh a source, download its files again into `Tesla/Original-Files/` or
   `Dynam-VCU-Plus/`.
2. Rebuild the part folders and Flipper copies (needs `pip install cantools`):
   `python Library/CAN-Messages/Tools/build_can_library.py`
   It checks its own work and stops with an error if anything doesn't match.
3. Copy to the Flipper (needs `pip install pyserial`; close qFlipper first):
   `python Library/CAN-Messages/Tools/upload_to_flipper.py`
   It skips files that are already up to date and checks every file it writes.

To change which messages go on the Flipper, edit `FLIPPER_FILES` in
`build_can_library.py`. To change how messages are sorted into parts, edit `PARTS`.
