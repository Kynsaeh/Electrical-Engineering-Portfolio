# Dynam Labs VCU+

The CAN messages of the Dynam Labs VCU+, the VCU in the 1937 Buick and the 2007 Porsche 997. [`dynam-VCU+.dbc`](dynam-VCU+.dbc) is Dynam's own file, unchanged, from [dynamlabs/vcu-dbc](https://github.com/dynamlabs/vcu-dbc) (MIT license, [`LICENSE.txt`](LICENSE.txt)). The Buick dash keeps an identical copy in its `Docs/Vendor-Docs/`.

The file gives no bit rate. Dynam says the bus "is usually 500 kbps".

Made by [`Tools/build_can_library.py`](../Tools/build_can_library.py). Don't edit it by hand: change the script or the original files and run the script again. (This README only; the DBC file is Dynam's.)

**How to read a signal's layout:** `32|16@1-` means it starts at bit 32, is 16 bits
long, is little-endian (`@1`; `@0` is big-endian) and signed (`-`; `+` is unsigned).
The value is raw × scale + offset. IDs are the same number twice: hex as a sniffer
prints it, decimal as the DBC file writes it.

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x064 | 100 | VCU_torque | 3 | 10 ms | 2 |
| 0x065 | 101 | VCU_shift | 1 |  | 2 |
| 0x066 | 102 | VCU_state | 2 | 50 ms | 3 |
| 0x0C8 | 200 | DI_state | 6 | 100 ms | 3 |
| 0x0C9 | 201 | DIS_state | 4 | 100 ms | 2 |
| 0x0CA | 202 | DI_temperature | 4 | 100 ms | 4 |
| 0x0CB | 203 | DIS_temperatures | 4 | 100 ms | 4 |
| 0x12C | 300 | BMS_info | 8 | 100 ms | 4 |
| 0x190 | 400 | VCU_gps | 8 | 100 ms | 5 |
| 0x1F4 | 500 | VCU_error | 4 |  | 1 |

### 0x064 (100) VCU_torque

3 bytes, every 10 ms, sender in the file: MCU.
Note in the file: Torque request

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| Throttle | `0\|16@1-` | 0.01 | 0 | -100 to 100 | % |  |
| Checksum | `16\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x065 (101) VCU_shift

1 bytes, send rate not in the file, sender in the file: MCU.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCU_gearRequest | `0\|3@1+` | 1 | 0 | 0 to 7 |  | 4 VCU_GEAR_D, 3 VCU_GEAR_N, 2 VCU_GEAR_R, 1 VCU_GEAR_P, 0 VCU_GEAR_NONE |
| VCU_driveMode | `3\|3@1+` | 1 | 0 | 0 to 4 |  | 4 DRIVEMODE_VALET, 3 DRIVEMODE_SPORT, 2 DRIVEMODE_NORMAL, 1 DRIVEMODE_CHILL, 0 DRIVEMODE_NONE |

</details>

### 0x066 (102) VCU_state

2 bytes, every 50 ms, sender in the file: VCU.

<details><summary>3 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCU_pedal | `0\|8@1+` | 0.5 | 0 | 0 to 100 | % |  |
| VCU_gearActual | `8\|3@1+` | 1 | 0 | 0 to 7 |  | 4 VCU_GEAR_D, 3 VCU_GEAR_N, 2 VCU_GEAR_R, 1 VCU_GEAR_P, 0 VCU_GEAR_INVALID |
| VCU_vehicleState | `11\|3@1+` | 1 | 0 | 0 to 7 |  | 4 VCU_STATE_CHARGING, 3 VCU_STATE_DRIVING, 2 VCU_STATE_RUNNING, 1 VCU_STATE_OFF, 0 VCU_STATE_UNKNOWN |

</details>

### 0x0C8 (200) DI_state

6 bytes, every 100 ms, sender in the file: VCU.

<details><summary>3 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_rpm | `0\|16@1-` | 1 | 0 | -32768 to 32767 | RPM |  |
| DI_torque | `16\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | Nm |  |
| DI_voltage | `32\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V |  |

</details>

### 0x0C9 (201) DIS_state

4 bytes, every 100 ms, sender in the file: VCU.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DIS_rpm | `0\|16@1-` | 1 | 0 | -32768 to 32767 | RPM |  |
| DIS_torque | `16\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | Nm |  |

</details>

### 0x0CA (202) DI_temperature

4 bytes, every 100 ms, sender in the file: VCU.
Note in the file: Primary Drive Inverter temperatures

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_hsTemp | `0\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| DI_inletTemp | `8\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| DI_statorTemp | `16\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| DI_inverterTemp | `24\|8@1+` | 1 | -40 | -40 to 215 | C |  |

</details>

### 0x0CB (203) DIS_temperatures

4 bytes, every 100 ms, sender in the file: VCU.
Note in the file: Secondary drive inverter temperatures

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DIS_hsTemp | `0\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| DIS_inletTemp | `8\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| DIS_statorTemp | `16\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| DIS_inverterTemp | `24\|8@1+` | 1 | -40 | -40 to 215 | C |  |

</details>

### 0x12C (300) BMS_info

8 bytes, every 100 ms, sender in the file: VCU.

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BMS_battV | `0\|16@1+` | 0.01 | 0 | 0 to 655.35 | V | Battery Voltage |
| BMS_cellMin | `16\|16@1+` | 0.001 | 0 | 0 to 65.535 | V | Voltage of lowest cell |
| BMS_cellMax | `32\|16@1+` | 0.001 | 0 | 0 to 65.535 | V | Voltage of highest cell |
| BMS_precharge | `48\|8@1+` | 1 | 0 | 0 to 3 | Status | 0 PRECHARGE_UNKNOWN, 1 PRECHARGE_WAITING, 2 PRECHARGE_DONE, 3 PRECHARGE_FAIL; State of pre-charge |

</details>

### 0x190 (400) VCU_gps

8 bytes, every 100 ms, sender in the file: VCU.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCU_gpsIndex | `0\|8@1+` | 1 | 0 | 0 to 3 | Mux | selects which signals the frame carries; 0 Latitude, 1 Longitude, 2 GroundSpeed, 3 Heading |
| VCU_gpsHeading | `8\|16@1+` | 0.01 | 0 | 0 to 360 | deg | only when VCU_gpsIndex = 3 |
| VCU_lat | `8\|32@1+` | 1e-06 | 0 | 0 to 4294.967295 | deg | only when VCU_gpsIndex = 0 |
| VCU_long | `8\|32@1+` | 1e-06 | 0 | 0 to 4294.967295 | deg | only when VCU_gpsIndex = 1 |
| VCU_gpsVelocity | `8\|16@1+` | 0.01 | 0 | 0 to 655.35 | km/h | only when VCU_gpsIndex = 2 |

</details>

### 0x1F4 (500) VCU_error

4 bytes, send rate not in the file, sender in the file: VCU.

<details><summary>1 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCU_errorMatrix | `0\|32@1+` | 1 | 0 | 0 to 4294967295 | ErrorBits | 0 vcuEthernetInitFail, 1 vcuStorageInitFail, 2 vcuCalibDoutInvalid, 3 vcuCalibPedalInInvalid, 4 vcuCalibPedalOutInvalid, 5 vcuCanShifterTimeout, 6 vcuBrakeswitchInplausible, 7 vcuCanSocInvalid, ... |

</details>
