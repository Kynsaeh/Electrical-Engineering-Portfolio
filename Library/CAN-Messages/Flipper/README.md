# Flipper copies

Small DBC files for the Flipper Zero's **CAN Tools** app (v1.1). The app only reads files in `/ext/apps_data/can_tools/` on the SD card, so these go there. The full files stay in the part folders.

Made by [`Tools/build_can_library.py`](../Tools/build_can_library.py). Don't edit it by hand: change the script or the original files and run the script again.

| File | Shown on the Flipper as | Message IDs | Signals | Left out |
|---|---|---|---|---|
| `dynam_vcu_plus.dbc` | Dynam VCU+ (all but GPS position) | 0x064, 0x065, 0x066, 0x0C8, 0x0C9, 0x0CA, 0x0CB, 0x12C, 0x190, 0x1F4 | 26 | VCU_gps.VCU_gpsHeading, VCU_gps.VCU_lat, VCU_gps.VCU_long, VCU_gps.VCU_gpsVelocity |
| `tesla_s_du_torque.dbc` | Model S LDU: torque, speed, gear | 0x106, 0x116 | 18 | none |
| `tesla_s_du_state.dbc` | Model S LDU: drive state | 0x256 | 15 | none |
| `tesla_3_rdu_torque.dbc` | Model 3 rear DU: torque, HV, power | 0x108, 0x126, 0x1D8, 0x266 | 24 | none |
| `tesla_3_rdu_temps.dbc` | Model 3 rear DU: temps, oil pump | 0x315, 0x5D5, 0x5D7, 0x395 | 27 | none |
| `tesla_3_drive_status.dbc` | Model 3: drive status, speed | 0x118, 0x257 | 20 | none |
| `tesla_3_battery.dbc` | Model 3 battery: V, A, SOC, limits | 0x132, 0x292, 0x352, 0x2D2, 0x252 | 27 | none |
| `tesla_3_contactors.dbc` | Model 3: HV contactors, battery cooling | 0x20A, 0x312 | 31 | none |
| `tesla_3_charger.dbc` | Model 3 PCS: charger and DC-DC | 0x204, 0x2B4, 0x264 | 21 | none |
| `tesla_3_compressor.dbc` | Model 3 A/C compressor | 0x281, 0x227, 0x2A8 | 30 | none |
| `tesla_3_heater_coolant.dbc` | Model 3 cabin heater, coolant | 0x287, 0x241 | 17 | none |

## Why they're small

Limits read from the app's source code (`cantools_app.c`):

- It lists at most **16 files**. There are 11 here, leaving room for files you make on the Flipper with DBC Maker.
- It loads at most **32 signals** per file and silently drops the rest.
- It decodes **big-endian (`@0`) signals wrongly**, so they are left out.
- It ignores **multiplexing**, so multiplexed signals (the ones that change meaning with a selector value) would show wrong numbers. They are left out.
- It ignores **value tables**, so a gear shows as `4`, not `D`. Look the names up in the part folder's README.
- Lines longer than 255 characters get cut, so comments and value tables are not copied.

Every file was checked: 200 random frames per message, decoded the way the app decodes them, give the same values as cantools.

## Typing a CAN ID on the Flipper

Type hex with `0x` (`0x106`) or plain decimal (`262`). Don't type a leading zero without the `x`: `0106` is read as octal, which is 70.
