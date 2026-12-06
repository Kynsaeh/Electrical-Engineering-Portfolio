# Tesla

Every Tesla CAN message the community has published as a DBC file, sorted by part. Each part folder has one DBC file per original file (a Model S message and a Model 3 message can share an ID, so they are never mixed in one file), and a README that lists every message and signal.

Made by [`Tools/build_can_library.py`](../Tools/build_can_library.py). Don't edit it by hand: change the script or the original files and run the script again.

| Folder | What's in it | Messages | Signals |
|---|---|---|---|
| [Thermal-and-HVAC](Thermal-and-HVAC) | A/C compressor, cabin heater, coolant flow, blower and cabin climate. | 10 | 128 |
| [Charging](Charging) | Charge port, onboard charger and DC-DC converter (the PCS), fast charging. | 22 | 254 |
| [Battery-and-HV](Battery-and-HV) | Battery management (BMS) and HV contactors: pack voltage and current, charge level, cell and brick limits. | 17 | 274 |
| [Drive-Unit](Drive-Unit) | Motors and inverters: torque, speed, temperatures, HV current, oil pump, drive state. | 47 | 648 |
| [Steering-and-Stalks](Steering-and-Stalks) | Steering rack (EPAS), steering angle, the stalks and the gear selector. | 19 | 206 |
| [Brakes-and-Stability](Brakes-and-Stability) | ABS and stability control (ESP), iBooster, parking brakes, wheel speeds, motion sensors. | 19 | 192 |
| [Autopilot-and-Screen](Autopilot-and-Screen) | Autopilot (DAS), touchscreen (UI, MCU), parking sensors, GPS. | 66 | 1023 |
| [Body-Controllers](Body-Controllers) | Body controllers (VCFRONT, VCLEFT, VCRIGHT), gateway, security, doors, lights, 12 V, car configuration, tire pressures. | 43 | 1146 |

## Original files

Unchanged copies in [`Original-Files/`](Original-Files), each beside its license.

| File | Car | Messages | Signals | Source |
|---|---|---|---|---|
| [`Model3CAN.dbc`](Original-Files/model3dbc/Model3CAN.dbc) | Model 3/Y | 159 | 2752 | [model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses](https://github.com/joshwardell/model3dbc) |
| [`tesla_model3_vehicle.dbc`](Original-Files/opendbc/tesla_model3_vehicle.dbc) | Model 3 | 11 | 209 | [opendbc (comma.ai), Model 3 vehicle bus](https://github.com/commaai/opendbc) |
| [`tesla_model3_party.dbc`](Original-Files/opendbc/tesla_model3_party.dbc) | Model 3 | 23 | 264 | [opendbc (comma.ai), Model 3 party bus](https://github.com/commaai/opendbc) |
| [`tesla_can.dbc`](Original-Files/opendbc/tesla_can.dbc) | Model S | 44 | 572 | [opendbc (comma.ai), Model S](https://github.com/commaai/opendbc) |
| [`tesla_powertrain.dbc`](Original-Files/opendbc/tesla_powertrain.dbc) | Model S | 6 | 74 | [opendbc (comma.ai), Model S powertrain bus](https://github.com/commaai/opendbc) |

In model3dbc the "sender" of each message is the bus it was logged on (VehicleBus or ChassisBus), not the module that sends it.
