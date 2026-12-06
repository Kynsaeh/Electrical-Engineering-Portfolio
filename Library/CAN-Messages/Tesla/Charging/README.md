# Tesla: Charging

Charge port, onboard charger and DC-DC converter (the PCS), fast charging.

Made by [`Tools/build_can_library.py`](../../Tools/build_can_library.py). Don't edit it by hand: change the script or the original files and run the script again.

| File | Car | Taken from | Messages | Signals |
|---|---|---|---|---|
| [`tesla_model_3_charging_model3dbc.dbc`](tesla_model_3_charging_model3dbc.dbc) | Model 3/Y | [model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses](https://github.com/joshwardell/model3dbc) | 22 | 254 |

**How to read a signal's layout:** `32|16@1-` means it starts at bit 32, is 16 bits
long, is little-endian (`@1`; `@0` is big-endian) and signed (`-`; `+` is unsigned).
The value is raw × scale + offset. IDs are the same number twice: hex as a sniffer
prints it, decimal as the DBC file writes it.

## Model 3/Y, from model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses

File: [`tesla_model_3_charging_model3dbc.dbc`](tesla_model_3_charging_model3dbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x204 | 516 | ID204PCS_chgStatus | 8 |  | 14 |
| 0x27D | 637 | ID27DCP_dcChargeLimits | 8 |  | 5 |
| 0x2BD | 701 | ID2BDCP_dcPowerLimits | 4 |  | 2 |
| 0x25D | 605 | ID25DCP_status | 8 |  | 29 |
| 0x29D | 669 | ID29DCP_dcChargeStatus | 4 |  | 3 |
| 0x2B4 | 692 | ID2B4PCS_dcdcRailStatus | 5 |  | 3 |
| 0x31C | 796 | ID31CCC_chgStatus | 8 |  | 9 |
| 0x23D | 573 | ID23DCP_chargeStatus | 4 |  | 6 |
| 0x13D | 317 | ID13DCP_chargeStatus | 6 |  | 8 |
| 0x43D | 1085 | ID43DCP_chargeStatusLog | 6 |  | 8 |
| 0x21D | 541 | ID21DCP_evseStatus | 8 |  | 19 |
| 0x75D | 1885 | ID75DCP_sensorData | 8 |  | 44 |
| 0x333 | 819 | ID333UI_chargeRequest | 5 | 500 ms | 11 |
| 0x541 | 1345 | ID541FastChargeMaxLimits | 8 | 100 ms | 2 |
| 0x244 | 580 | ID244FastChargeLimits | 8 | 100 ms | 4 |
| 0x214 | 532 | ID214FastChargeVA | 8 | 100 ms | 9 |
| 0x215 | 533 | ID215FCisolation | 1 | 1000 ms | 1 |
| 0x217 | 535 | ID217FC_status3 | 8 | 1000 ms | 8 |
| 0x264 | 612 | ID264ChargeLineStatus | 8 | 100 ms | 4 |
| 0x224 | 548 | ID224PCSDCDCstatus | 8 | 100 ms | 17 |
| 0x37D | 893 | ID37DCP_thermalStatus | 7 |  | 5 |
| 0x51E | 1310 | ID51EFC_info | 8 |  | 43 |

### 0x204 (516) ID204PCS_chgStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>14 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| PCS_chgMainState | `0\|4@1+` | 1 | 0 | 0 to 9 |  | 9 PCS_CHG_STATE_CLEAR_FAULTS, 6 PCS_CHG_STATE_ENABLE, 8 PCS_CHG_STATE_FAULTED, 1 PCS_CHG_STATE_IDLE, 0 PCS_CHG_STATE_INIT, 4 PCS_CHG_STATE_QUALIFY_LINE_CONFIG, 7 PCS_CHG_STATE_SHUTDOWN, 2 PCS_CHG_STATE_STARTUP, ... |
| PCS_hvChargeStatus | `4\|2@1+` | 1 | 0 | 0 to 3 |  | 1 PCS_CHARGE_BLOCKED, 2 PCS_CHARGE_ENABLED, 3 PCS_CHARGE_FAULTED, 0 PCS_CHARGE_STANDBY |
| PCS_gridConfig | `6\|2@1+` | 1 | 0 | 0 to 3 |  | 1 GRID_CONFIG_SINGLE_PHASE, 0 GRID_CONFIG_SNA, 2 GRID_CONFIG_THREE_PHASE, 3 GRID_CONFIG_THREE_PHASE_DELTA |
| PCS_chgPHAEnable | `8\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| PCS_chgPHBEnable | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| PCS_chgPHCEnable | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| PCS_chgInstantAcPowerAvailable | `16\|8@1+` | 0.1 | 0 | 0 to 20 | kW |  |
| PCS_chgMaxAcPowerAvailable | `24\|8@1+` | 0.1 | 0 | 0 to 20 | kW |  |
| PCS_chgPHALineCurrentRequest | `32\|8@1+` | 0.1 | 0 | 0 to 20 | A |  |
| PCS_chgPHBLineCurrentRequest | `40\|8@1+` | 0.1 | 0 | 0 to 20 | A |  |
| PCS_chgPHCLineCurrentRequest | `48\|8@1+` | 0.1 | 0 | 0 to 20 | A |  |
| PCS_chgPwmEnableLine | `56\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| PCS_chargeShutdownRequest | `57\|2@1+` | 1 | 0 | 0 to 2 |  | 2 EMERGENCY_SHUTDOWN_REQUESTED, 1 GRACEFUL_SHUTDOWN_REQUESTED, 0 NO_SHUTDOWN_REQUESTED |
| PCS_hwVariantType | `59\|2@1+` | 1 | 0 | 0 to 3 |  | 1 PCS_32A_SINGLE_PHASE_VARIANT, 0 PCS_48A_SINGLE_PHASE_VARIANT, 3 PCS_HW_VARIANT_TYPE_SNA, 2 PCS_THREE_PHASES_VARIANT |

</details>

### 0x27D (637) ID27DCP_dcChargeLimits

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CP_evseMaxDcCurrentLimit | `0\|13@1+` | 0.0732422 | 0 | 0 to 599.927 | A |  |
| CP_evseMinDcCurrentLimit | `13\|13@1+` | 0.0732422 | 0 | 0 to 599.927 | A |  |
| CP_evseMaxDcVoltageLimit | `26\|13@1+` | 0.0732422 | 0 | 0 to 599.927 | V |  |
| CP_evseMinDcVoltageLimit | `39\|13@1+` | 0.0732422 | 0 | 0 to 599.927 | V |  |
| CP_evseInstantDcCurrentLimit | `52\|12@1+` | 0.146484 | 0 | 0 to 599.854 | A |  |

</details>

### 0x2BD (701) ID2BDCP_dcPowerLimits

4 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CP_evseInstantDcPowerLimit | `0\|13@1+` | 0.0622559 | 0 | 0 to 509.938 | kW |  |
| CP_evseMaxDcPowerLimit | `16\|13@1+` | 0.0622559 | 0 | 0 to 509.938 | kW |  |

</details>

### 0x25D (605) ID25DCP_status

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>29 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CP_type | `0\|2@1+` | 1 | 0 | 0 to 3 |  | 1 CP_TYPE_EURO_IEC, 2 CP_TYPE_GB, 3 CP_TYPE_IEC_CCS, 0 CP_TYPE_US_TESLA |
| CP_insertEnableLine | `2\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_chargeCablePresent | `3\|1@1+` | 1 | 0 | 0 to 1 |  | 0 CABLE_NOT_PRESENT, 1 CABLE_PRESENT |
| CP_chargeCableSecured | `4\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_latchState | `5\|2@1+` | 1 | 0 | 0 to 3 |  | 3 CP_LATCH_BLOCKING, 1 CP_LATCH_DISENGAGED, 2 CP_LATCH_ENGAGED, 0 CP_LATCH_SNA |
| CP_permanentPowerRequest | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_latch2State | `8\|2@1+` | 1 | 0 | 0 to 3 |  | 3 CP_LATCH_BLOCKING, 1 CP_LATCH_DISENGAGED, 2 CP_LATCH_ENGAGED, 0 CP_LATCH_SNA |
| CP_chargeDoorOpen | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_doorControlState | `11\|3@1+` | 1 | 0 | 0 to 6 |  | 5 CP_doorClosing, 1 CP_doorIdle, 0 CP_doorInit, 2 CP_doorOpenRequested, 3 CP_doorOpening, 6 CP_doorSenseClosed, 4 CP_doorSenseOpen |
| CP_chargeCableState | `14\|2@1+` | 1 | 0 | 0 to 2 |  | 2 CHARGE_CABLE_CONNECTED, 1 CHARGE_CABLE_NOT_CONNECTED, 0 CHARGE_CABLE_UNKNOWN_SNA |
| CP_latchControlState | `16\|3@1+` | 1 | 0 | 0 to 5 |  | 2 CP_latchDisengageRequested, 4 CP_latchDisengaged, 3 CP_latchDisengaging, 5 CP_latchEngaging, 1 CP_latchIdle, 0 CP_latchInit |
| CP_latch2ControlState | `19\|3@1+` | 1 | 0 | 0 to 5 |  | 2 CP_latchDisengageRequested, 4 CP_latchDisengaged, 3 CP_latchDisengaging, 5 CP_latchEngaging, 1 CP_latchIdle, 0 CP_latchInit |
| CP_apsVoltage | `24\|8@1+` | 0.0715686 | 0 | 0 to 18.249 | V |  |
| CP_doorButtonPressed | `32\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_ledColor | `33\|4@1+` | 1 | 0 | 0 to 10 |  | 7 CP_LEDS_AMBER, 3 CP_LEDS_BLUE, 9 CP_LEDS_DEBUG, 6 CP_LEDS_FLASHING_AMBER, 10 CP_LEDS_FLASHING_BLUE, 5 CP_LEDS_FLASHING_GREEN, 2 CP_LEDS_GREEN, 0 CP_LEDS_OFF, ... |
| CP_swcanRelayClosed | `37\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_UHF_controlState | `38\|4@1+` | 1 | 0 | 0 to 10 |  | 3 CP_UHF_CALIBRATE, 6 CP_UHF_CHECK_RX, 1 CP_UHF_CONFIG, 10 CP_UHF_FAULT, 8 CP_UHF_HANDLE_FOUND, 2 CP_UHF_IDLE, 0 CP_UHF_INIT, 4 CP_UHF_PREPARE_RX, ... |
| CP_UHF_handleFound | `42\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_doorOpenRequested | `43\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_faultLineSensed | `44\|1@1+` | 1 | 0 | 0 to 1 |  | 0 FAULT_LINE_CLEARED, 1 FAULT_LINE_SET |
| CP_inductiveDoorState | `45\|3@1+` | 1 | 0 | 0 to 7 |  | 7 CP_INDUCTIVE_DOOR_FAULT, 0 CP_INDUCTIVE_DOOR_INIT, 1 CP_INDUCTIVE_DOOR_INIT_FROM_CHARGE, 2 CP_INDUCTIVE_DOOR_INIT_FROM_DRIVE, 4 CP_INDUCTIVE_DOOR_NOT_PRESENT, 6 CP_INDUCTIVE_DOOR_OFF_CHARGE, 5 CP_INDUCTIVE_DOOR_OFF_DRIVE, 3 CP_INDUCTIVE_DOOR_PRESENT |
| CP_inductiveSensorState | `48\|3@1+` | 1 | 0 | 0 to 7 |  | 7 CP_INDUCTIVE_SENSOR_CONFIG, 5 CP_INDUCTIVE_SENSOR_FAULT, 0 CP_INDUCTIVE_SENSOR_INIT, 3 CP_INDUCTIVE_SENSOR_PAUSE, 1 CP_INDUCTIVE_SENSOR_POLL, 6 CP_INDUCTIVE_SENSOR_RESET, 2 CP_INDUCTIVE_SENSOR_SHUTDOWN, 4 CP_INDUCTIVE_SENSOR_WAIT_FOR_INIT |
| CP_chargeDoorOpenUI | `51\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_vehicleUnlockRequest | `52\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_numAlertsSet | `53\|7@1+` | 1 | 0 | 0 to 127 |  |  |
| CP_coldWeatherMode | `60\|1@1+` | 1 | 0 | 0 to 1 |  | 1 CP_COLD_WEATHER_LATCH_MITIGATION, 0 CP_COLD_WEATHER_NONE |
| CP_hvInletExposed | `61\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_latchEngaged | `62\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_coverClosed | `63\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x29D (669) ID29DCP_dcChargeStatus

4 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>3 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CP_evseOutputDcCurrent | `0\|15@1-` | 0.0732467 | 0 | -1200 to 1200 | A |  |
| CP_evseOutputDcVoltage | `16\|13@1+` | 0.0732422 | 0 | 0 to 599.927 | V |  |
| CP_evseOutputDcCurrentStale | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x2B4 (692) ID2B4PCS_dcdcRailStatus

5 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>3 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| PCS_dcdcLvBusVolt | `0\|10@1+` | 0.0390625 | 0 | 0 to 39.9609 | V | DCDC 12v Voltage |
| PCS_dcdcHvBusVolt | `10\|12@1+` | 0.146484 | 0 | 0 to 599.854 | V | DCDC HV Voltage |
| PCS_dcdcLvOutputCurrent | `24\|12@1+` | 0.1 | 0 | 0 to 400 | A | DCDC 12v Output Current |

</details>

### 0x31C (796) ID31CCC_chgStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>9 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CC_currentLimit | `0\|8@1+` | 0.5 | 0 | 0 to 127.5 | A | 255 SNA |
| CC_pilotState | `8\|2@1+` | 1 | 0 | 0 to 3 |  | 2 CC_PILOT_STATE_FAULTED, 1 CC_PILOT_STATE_IDLE, 0 CC_PILOT_STATE_READY, 3 CC_PILOT_STATE_SNA |
| CC_numPhases | `10\|2@1+` | 1 | 0 | 0 to 3 |  | 0 SNA |
| CC_line1Voltage | `16\|9@1+` | 1 | 0 | 0 to 511 | V | 511 SNA |
| CC_gridGrounding | `26\|2@1+` | 1 | 0 | 0 to 2 |  | 1 CC_GRID_GROUNDING_IT_SplitPhase, 2 CC_GRID_GROUNDING_SNA, 0 CC_GRID_GROUNDING_TN_TT |
| CC_deltaTransformer | `28\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| CC_numVehCharging | `30\|3@1+` | 1 | 0 | 0 to 7 |  |  |
| CC_line2Voltage | `33\|9@1+` | 1 | 0 | 0 to 511 | V | 511 SNA |
| CC_line3Voltage | `42\|9@1+` | 1 | 0 | 0 to 511 | V | 511 SNA |

</details>

### 0x23D (573) ID23DCP_chargeStatus

4 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CP_hvChargeStatus | `0\|3@1+` | 1 | 0 | 0 to 6 |  | 1 CP_CHARGE_CONNECTED, 5 CP_CHARGE_ENABLED, 6 CP_CHARGE_FAULTED, 0 CP_CHARGE_INACTIVE, 2 CP_CHARGE_STANDBY, 4 CP_EVSE_TEST_PASSED, 3 CP_EXT_EVSE_TEST_ACTIVE |
| CP_chargeShutdownRequest | `3\|2@1+` | 1 | 0 | 0 to 2 |  | 2 EMERGENCY_SHUTDOWN_REQUESTED, 1 GRACEFUL_SHUTDOWN_REQUESTED, 0 NO_SHUTDOWN_REQUESTED |
| CP_acChargeCurrentLimit | `8\|8@1+` | 0.5 | 0 | 0 to 127.5 | A |  |
| CP_internalMaxCurrentLimit | `16\|13@1+` | 0.146502 | 0 | 0 to 1200 | A |  |
| CP_vehicleIsoCheckRequired | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_vehiclePrechargeRequired | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x13D (317) ID13DCP_chargeStatus

6 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CP_hvChargeStatus | `0\|3@1+` | 1 | 0 | 0 to 6 |  | 1 CP_CHARGE_CONNECTED, 5 CP_CHARGE_ENABLED, 6 CP_CHARGE_FAULTED, 0 CP_CHARGE_INACTIVE, 2 CP_CHARGE_STANDBY, 4 CP_EVSE_TEST_PASSED, 3 CP_EXT_EVSE_TEST_ACTIVE |
| CP_chargeShutdownRequest | `3\|2@1+` | 1 | 0 | 0 to 2 |  | 2 EMERGENCY_SHUTDOWN_REQUESTED, 1 GRACEFUL_SHUTDOWN_REQUESTED, 0 NO_SHUTDOWN_REQUESTED |
| CP_acChargeCurrentLimit | `8\|8@1+` | 0.5 | 0 | 0 to 127.5 | A |  |
| CP_internalMaxDcCurrentLimit | `16\|13@1+` | 0.146502 | 0 | 0 to 1200 | A |  |
| CP_vehicleIsoCheckRequired | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_vehiclePrechargeRequired | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_internalMaxAcCurrentLimit | `32\|8@1+` | 0.5 | 0 | 0 to 127.5 | A |  |
| CP_evseChargeType | `40\|2@1+` | 1 | 0 | 0 to 2 |  | 2 AC_CHARGER_PRESENT, 1 DC_CHARGER_PRESENT, 0 NO_CHARGER_PRESENT |

</details>

### 0x43D (1085) ID43DCP_chargeStatusLog

6 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CP_hvChargeStatus_log | `0\|3@1+` | 1 | 0 | 0 to 6 |  | 1 CP_CHARGE_CONNECTED, 5 CP_CHARGE_ENABLED, 6 CP_CHARGE_FAULTED, 0 CP_CHARGE_INACTIVE, 2 CP_CHARGE_STANDBY, 4 CP_EVSE_TEST_PASSED, 3 CP_EXT_EVSE_TEST_ACTIVE |
| CP_chargeShutdownRequest_log | `3\|2@1+` | 1 | 0 | 0 to 2 |  | 2 EMERGENCY_SHUTDOWN_REQUESTED, 1 GRACEFUL_SHUTDOWN_REQUESTED, 0 NO_SHUTDOWN_REQUESTED |
| CP_acChargeCurrentLimit_log | `8\|8@1+` | 0.5 | 0 | 0 to 127.5 | A |  |
| CP_internalMaxDcCurrentLimit_log | `16\|13@1+` | 0.146502 | 0 | 0 to 1200 | A |  |
| CP_vehicleIsoCheckRequired_log | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_vehiclePrechargeRequired_log | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_internalMaxAcCurrentLimit_log | `32\|8@1+` | 0.5 | 0 | 0 to 127.5 | A |  |
| CP_evseChargeType_log | `40\|2@1+` | 1 | 0 | 0 to 2 |  | 2 AC_CHARGER_PRESENT, 1 DC_CHARGER_PRESENT, 0 NO_CHARGER_PRESENT |

</details>

### 0x21D (541) ID21DCP_evseStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>19 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CP_evseAccept | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_evseRequest | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_proximity | `2\|2@1+` | 1 | 0 | 0 to 3 |  | 1 CHG_PROXIMITY_DISCONNECTED, 3 CHG_PROXIMITY_LATCHED, 0 CHG_PROXIMITY_SNA, 2 CHG_PROXIMITY_UNLATCHED |
| CP_pilot | `4\|3@1+` | 1 | 0 | 0 to 7 |  | 3 CHG_PILOT_FAST_CHARGE, 1 CHG_PILOT_FAULTED, 4 CHG_PILOT_IDLE, 5 CHG_PILOT_INVALID, 2 CHG_PILOT_LINE_CHARGE, 0 CHG_PILOT_NONE, 7 CHG_PILOT_SNA, 6 CHG_PILOT_UNUSED_6 |
| CP_pilotCurrent | `8\|8@1+` | 0.5 | 0 | 0 to 127.5 | A |  |
| CP_cableType | `16\|3@1+` | 1 | 0 | 0 to 4 |  | 2 CHG_CABLE_TYPE_GB_AC, 3 CHG_CABLE_TYPE_GB_DC, 0 CHG_CABLE_TYPE_IEC, 1 CHG_CABLE_TYPE_SAE, 4 CHG_CABLE_TYPE_SNA |
| CP_cableCurrentLimit | `24\|7@1+` | 1 | 0 | 0 to 127 | A |  |
| CP_digitalCommsAttempts | `32\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| CP_teslaSwcanState | `34\|3@1+` | 1 | 0 | 0 to 6 |  | 1 TESLA_SWCAN_ACCEPT, 3 TESLA_SWCAN_ESTABLISHED, 4 TESLA_SWCAN_FAULT, 5 TESLA_SWCAN_GO_TO_SLEEP, 0 TESLA_SWCAN_INACTIVE, 6 TESLA_SWCAN_OFFBOARD_UPDATE_IN_PROGRESS, 2 TESLA_SWCAN_RECEIVE |
| CP_digitalCommsEstablished | `37\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CP_evseChargeType_UI | `38\|2@1+` | 1 | 0 | 0 to 2 |  | 2 AC_CHARGER_PRESENT, 1 DC_CHARGER_PRESENT, 0 NO_CHARGER_PRESENT |
| CP_acNumRetries | `40\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| CP_gbState | `42\|4@1+` | 1 | 0 | 0 to 15 |  | 10 GBDC_CHARGE_DISABLING, 5 GBDC_CHARGE_PARAM_CONFIG, 8 GBDC_CHARGING, 2 GBDC_COMMS_RECEIVED, 11 GBDC_END_OF_CHARGE, 12 GBDC_ERROR_HANDLING, 14 GBDC_FAULTED, 3 GBDC_HANDSHAKING_EXT_ISO, ... |
| CP_gbdcStopChargeReason | `46\|3@1+` | 1 | 0 | 0 to 7 |  | 3 GBDC_COMMS_TIMEOUT, 5 GBDC_EVSE_CRITICAL_FAULT, 4 GBDC_EVSE_FAULT, 2 GBDC_EVSE_REQUESTED, 6 GBDC_LIVE_DISCONNECT, 0 GBDC_STOP_REASON_NONE, 7 GBDC_SUPERCHARGER_COMMS_TIMEOUT, 1 GBDC_VEH_REQUESTED |
| CP_gbdcFailureReason | `49\|2@1+` | 1 | 0 | 0 to 3 |  | 1 GBDC_ATTEMPTS_EXPIRED, 3 GBDC_CRITICAL_FAILURE, 0 GBDC_FAILURE_NONE, 2 GBDC_SHUTDOWN_FAILURE |
| CP_gbdcChargeAttempts | `51\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| CP_acChargeState | `53\|3@1+` | 1 | 0 | 0 to 6 |  | 1 AC_CHARGE_CONNECTED_CHARGE_BLOCKED, 3 AC_CHARGE_ENABLED, 6 AC_CHARGE_FAULT, 0 AC_CHARGE_INACTIVE, 4 AC_CHARGE_ONBOARD_CHARGER_SHUTDOWN, 2 AC_CHARGE_STANDBY, 5 AC_CHARGE_VEH_SHUTDOWN |
| CP_teslaDcState | `56\|4@1+` | 1 | 0 | 0 to 10 |  | 1 TESLA_DC_CONNECTED_CHARGE_BLOCKED, 9 TESLA_DC_EMERGENCY_SHUTDOWN, 6 TESLA_DC_ENABLED, 7 TESLA_DC_EVSE_SHUTDOWN, 5 TESLA_DC_EXT_PRECHARGE_ACTIVE, 3 TESLA_DC_EXT_TESTS_ENABLED, 4 TESLA_DC_EXT_TEST_ACTIVE, 10 TESLA_DC_FAULT, ... |
| CP_iecComboState | `60\|4@1+` | 1 | 0 | 0 to 12 |  | 6 IEC_COMBO_CABLE_CHECK, 5 IEC_COMBO_CHARGE_PARAM_DISCOVERY, 1 IEC_COMBO_CONNECTED, 8 IEC_COMBO_ENABLED, 10 IEC_COMBO_END_OF_CHARGE, 11 IEC_COMBO_FAULT, 0 IEC_COMBO_INACTIVE, 4 IEC_COMBO_PAYMENT_SELECTION, ... |

</details>

### 0x75D (1885) ID75DCP_sensorData

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>44 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CP_sensorDataSelect | `0\|4@1+` | 1 | 0 | 0 to 12 |  | selects which signals the frame carries; 2 CP_SENSOR_DOOR, 0 CP_SENSOR_DOOR_COUNTS, 4 CP_SENSOR_INDUCTIVE_DOOR, 12 CP_SENSOR_INLET_HARNESS_ID, 3 CP_SENSOR_LATCH, 9 CP_SENSOR_PILOT, 10 CP_SENSOR_PILOT2, 1 CP_SENSOR_PIN_TEMP, ... |
| CP_UHF_chipState | `4\|3@1+` | 1 | 0 | 0 to 7 |  | only when CP_sensorDataSelect = 6 |
| CP_doorPot | `4\|12@1+` | 0.025 | 0 | 0 to 100 | % | only when CP_sensorDataSelect = 2 |
| CP_faultLineV | `4\|12@1+` | 0.00114 | 0 | 0 to 4.65524 | V | only when CP_sensorDataSelect = 5 |
| CP_inductiveSensor_raw | `4\|28@1+` | 1 | 0 | 0 to 268435000 |  | only when CP_sensorDataSelect = 4 |
| CP_inlet1HarnessIdState | `4\|2@1+` | 1 | 0 | 0 to 2 |  | only when CP_sensorDataSelect = 12; 1 HARNESS_PEDIGREE_INVALID, 0 HARNESS_PEDIGREE_UNKNOWN_SNA, 2 HARNESS_PEDIGREE_VALID |
| CP_latchI | `4\|12@1+` | 0.0025 | 0 | 0 to 10.2375 | A | only when CP_sensorDataSelect = 3 |
| CP_pilotLowValue_intervalMax10s | `4\|12@1-` | 0.01 | 0 | -20.48 to 20.47 | V | only when CP_sensorDataSelect = 10 |
| CP_pilotPulseWidth | `4\|12@1+` | 1 | 0 | 0 to 4095 |  | only when CP_sensorDataSelect = 9 |
| CP_UHF_rssi | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when CP_sensorDataSelect = 6 |
| CP_doorCountsFiltered | `8\|16@1+` | 0.0015259 | 0 | 0 to 100 | % | only when CP_sensorDataSelect = 0 |
| CP_inlet1HarnessIdValue | `8\|3@1+` | 1 | 0 | 0 to 7 |  | only when CP_sensorDataSelect = 12 |
| CP_pinTemperature1 | `8\|8@1+` | 0.803922 | -55 | -55 to 149.99 | C | only when CP_sensorDataSelect = 1 |
| CP_proximityV | `8\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | V | only when CP_sensorDataSelect = 8 |
| CP_proximityV_GBCC1 | `8\|14@1+` | 0.001 | 0 | 0 to 13.3 | V | only when CP_sensorDataSelect = 11 |
| CP_refVoltage | `8\|8@1+` | 0.00705882 | 0 | 0 to 1.8 | V | only when CP_sensorDataSelect = 7 |
| CP_UHF_rxOverflow | `16\|1@1+` | 1 | 0 | 0 to 1 |  | only when CP_sensorDataSelect = 6 |
| CP_backCoverCounts | `16\|16@1+` | 0.0015259 | 0 | 0 to 100 | % | only when CP_sensorDataSelect = 5 |
| CP_doorI | `16\|12@1+` | 0.0025 | 0 | 0 to 10.2375 | A | only when CP_sensorDataSelect = 2 |
| CP_inlet1HarnessV | `16\|14@1+` | 0.001 | 0 | 0 to 13.3 | V | only when CP_sensorDataSelect = 12 |
| CP_latch2I | `16\|12@1+` | 0.0025 | 0 | 0 to 10.2375 | A | only when CP_sensorDataSelect = 3 |
| CP_pilotLowValue_intervalMin10s | `16\|12@1-` | 0.01 | 0 | -20.48 to 20.47 | V | only when CP_sensorDataSelect = 10 |
| CP_pilotPeriod | `16\|12@1+` | 1 | 0 | 0 to 4095 |  | only when CP_sensorDataSelect = 9 |
| CP_pinTemperature2 | `16\|8@1+` | 0.803922 | -55 | -55 to 149.99 | C | only when CP_sensorDataSelect = 1 |
| CP_UHF_rxNumBytes | `24\|8@1+` | 1 | 0 | 0 to 255 |  | only when CP_sensorDataSelect = 6 |
| CP_doorCountsDebounced | `24\|16@1+` | 0.0015259 | 0 | 0 to 100 | % | only when CP_sensorDataSelect = 0 |
| CP_pinTemperature3 | `24\|8@1+` | 0.803922 | -55 | -55 to 149.99 | C | only when CP_sensorDataSelect = 1 |
| CP_proximityV_GBCC2 | `24\|14@1+` | 0.001 | 0 | 0 to 13.3 | V | only when CP_sensorDataSelect = 11 |
| CP_proximityV_intervalMin10s | `24\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | V | only when CP_sensorDataSelect = 8 |
| CP_doorLastRequestMaxI | `28\|12@1+` | 0.0025 | 0 | 0 to 10.2375 | A | only when CP_sensorDataSelect = 2 |
| CP_pilotHighValue_intervalMax10s | `28\|12@1-` | 0.01 | 0 | -20.48 to 20.47 | V | only when CP_sensorDataSelect = 10 |
| CP_pilotLowValue | `28\|12@1-` | 0.01 | 0 | -20.48 to 20.47 | V | only when CP_sensorDataSelect = 9 |
| CP_inlet2HarnessIdState | `30\|2@1+` | 1 | 0 | 0 to 2 |  | only when CP_sensorDataSelect = 12; 1 HARNESS_PEDIGREE_INVALID, 0 HARNESS_PEDIGREE_UNKNOWN_SNA, 2 HARNESS_PEDIGREE_VALID |
| CP_UHF_fifoData | `32\|8@1+` | 1 | 0 | 0 to 255 |  | only when CP_sensorDataSelect = 6 |
| CP_backCover2Counts | `32\|16@1+` | 0.0015259 | 0 | 0 to 100 | % | only when CP_sensorDataSelect = 5 |
| CP_boardTemperature | `32\|8@1+` | 1.29412 | -50 | -50 to 280 | C | only when CP_sensorDataSelect = 1 |
| CP_inlet2HarnessIdValue | `32\|3@1+` | 1 | 0 | 0 to 7 |  | only when CP_sensorDataSelect = 12 |
| CP_UHF_selfTestRssi | `40\|8@1+` | 1 | 0 | 0 to 255 |  | only when CP_sensorDataSelect = 6 |
| CP_inlet2HarnessV | `40\|14@1+` | 0.001 | 0 | 0 to 13.3 | V | only when CP_sensorDataSelect = 12 |
| CP_pilotHighValue | `40\|12@1-` | 0.01 | 0 | -20.48 to 20.47 | V | only when CP_sensorDataSelect = 9 |
| CP_pilotHighValue_intervalMin10s | `40\|12@1-` | 0.01 | 0 | -20.48 to 20.47 | V | only when CP_sensorDataSelect = 10 |
| CP_proximityV_intervalMax10s | `40\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | V | only when CP_sensorDataSelect = 8 |
| CP_proxConn1Sense | `56\|1@1+` | 1 | 0 | 0 to 1 |  | only when CP_sensorDataSelect = 8 |
| CP_proxEn | `57\|1@1+` | 1 | 0 | 0 to 1 |  | only when CP_sensorDataSelect = 8 |

</details>

### 0x333 (819) ID333UI_chargeRequest

5 bytes, every 500 ms, sender in the file: VehicleBus.

<details><summary>11 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_openChargePortDoorRequest | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_closeChargePortDoorRequest | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_chargeEnableRequest | `2\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_brickVLoggingRequest | `3\|1@1+` | 1 | 0 | 0 to 1 |  | 0 FALSE, 1 TRUE |
| UI_brickBalancingDisabled | `4\|1@1+` | 1 | 0 | 0 to 1 |  | 0 FALSE, 1 TRUE |
| UI_acChargeCurrentLimit | `8\|7@1+` | 1 | 0 | 0 to 127 | A | 127 SNA; UI Charge Current Limit |
| UI_chargeTerminationPct | `16\|10@1+` | 0.1 | 0 | 25 to 100 | % |  |
| UI_smartAcChargingEnabled | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_scheduledDepartureEnabled | `27\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_socSnapshotExpirationTime | `28\|4@1+` | 1 | 2 |  | weeks |  |
| UI_cpInletHeaterRequest | `32\|1@1+` | 1 | 0 |  |  |  |

</details>

### 0x541 (1345) ID541FastChargeMaxLimits

8 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| FCMaxPowerLimit541 | `0\|13@1+` | 0.062256 | 0 | 0 to 509.939 | kW | Supercharger Power Limit |
| FCMaxCurrentLimit541 | `16\|13@1+` | 0.073242 | 0 | 0 to 599.925 | A | Supercharger Current Limit |

</details>

### 0x244 (580) ID244FastChargeLimits

8 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| FCPowerLimit244 | `0\|13@1+` | 0.062256 | 0 | 0 to 509.939 | kW | Supercharger Max Power |
| FCCurrentLimit244 | `16\|13@1+` | 0.073242 | 0 | 0 to 599.925 | A | Supercharger Max Current |
| FCMaxVlimit244 | `32\|13@1+` | 0.073242 | 0 | 0 to 599.925 | V | Supercharger Max Voltage |
| FCMinVlimit244 | `48\|13@1+` | 0.073242 | 0 | 0 to 599.925 | V | Supercharger Min Voltage |

</details>

### 0x214 (532) ID214FastChargeVA

8 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>9 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| FC_protocolVersion | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| FC_statusCode | `8\|4@1+` | 1 | 0 | 0 to 15 |  | 3 FC_STATUS_DEPRECATED_3, 4 FC_STATUS_DEPRECATED_4, 6 FC_STATUS_EXT_ISOACTIVE, 5 FC_STATUS_INT_ISOACTIVE, 14 FC_STATUS_MALFUNCTION, 15 FC_STATUS_NODATA, 13 FC_STATUS_NOTCOMPATIBLE, 0 FC_STATUS_NOTREADY_SNA, ... |
| FC_adapterLocked | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| FC_minCurrentLimit | `16\|13@1+` | 0.1 | 0 | 0 to 600 | A |  |
| FC_type | `29\|3@1+` | 1 | 0 | 0 to 7 |  | 3 FC_TYPE_CC_EVSE, 1 FC_TYPE_CHADEMO, 4 FC_TYPE_COMBO, 2 FC_TYPE_GB, 5 FC_TYPE_MC_EVSE, 6 FC_TYPE_OTHER, 7 FC_TYPE_SNA, 0 FC_TYPE_SUPERCHARGER |
| FC_dcCurrent | `32\|14@1-` | 0.0732422 | 0 | -600 to 599.927 | A |  |
| FC_postID | `46\|2@1+` | 1 | 0 | 0 to 3 |  | 2 FC_POST_ID_2, 3 FC_POST_ID_SNA, 0 FC_POST_MASTER, 1 FC_POST_SLAVE |
| FC_dcVoltage | `48\|13@1+` | 0.0732422 | 0 | 0 to 599.927 | V |  |
| FC_leakageTestNotSupported | `61\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x215 (533) ID215FCisolation

1 bytes, every 1000 ms, sender in the file: VehicleBus.

<details><summary>1 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| FCIsolation215 | `0\|8@1+` | 40 | 0 | 0 to 10200 | kOhm |  |

</details>

### 0x217 (535) ID217FC_status3

8 bytes, every 1000 ms, sender in the file: VehicleBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| FC_status3DataSelect | `0\|7@1+` | 1 | 0 | 0 to 1 |  | selects which signals the frame carries; 0 Mux0, 1 Mux1 |
| FC_status3DummySig | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| FC_billingEnergy | `8\|16@1+` | 0.015259 | 0 | 0 to 1000 | kWh | only when FC_status3DataSelect = 1 |
| FC_class | `8\|8@1+` | 1 | 0 | 0 to 2 |  | only when FC_status3DataSelect = 0; 0 FC_CLASS_SNA, 1 FC_CLASS_SUPERCHARGER, 2 FC_CLASS_URBANCHARGER |
| FC_brand | `16\|4@1+` | 1 | 0 | 0 to 1 |  | only when FC_status3DataSelect = 0; 0 FC_BRAND_SNA, 1 FC_BRAND_TESLA |
| FC_coolingType | `20\|4@1+` | 1 | 0 | 0 to 2 |  | only when FC_status3DataSelect = 0; 2 FC_COOLING_TYPE_CONVECTION, 1 FC_COOLING_TYPE_LIQUID, 0 FC_COOLING_TYPE_SNA |
| FC_uiStopType | `24\|4@1+` | 1 | 0 | 0 to 2 |  | only when FC_status3DataSelect = 0; 2 FC_UI_STOP_TYPE_MOMENTARY, 0 FC_UI_STOP_TYPE_SNA, 1 FC_UI_STOP_TYPE_TOGGLE |
| FC_generation | `32\|8@1+` | 1 | 0 | 0 to 255 |  | only when FC_status3DataSelect = 0; 0 GENERATION_SNA |

</details>

### 0x264 (612) ID264ChargeLineStatus

8 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| ChargeLineVoltage264 | `0\|14@1+` | 0.0333 | 0 | 0 to 545.554 | V | Charger Line Voltage |
| ChargeLineCurrent264 | `14\|9@1+` | 0.1 | 0 | 0 to 51.1 | A | Charger Line Current |
| ChargeLinePower264 | `24\|8@1+` | 0.1 | 0 | 0 to 25.5 | kW | Charger Line Power |
| ChargeLineCurrentLimit264 | `32\|10@1+` | 0.1 | 0 | 0 to 102.3 | A | Charge Connector Current Limit |

</details>

### 0x224 (548) ID224PCSDCDCstatus

8 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>17 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DCDCPrechargeStatus224 | `0\|2@1+` | 1 | 0 |  |  |  |
| DCDC12VSupportStatus224 | `2\|2@1+` | 1 | 0 |  |  |  |
| DCDCHvBusDischargeStatus224 | `4\|2@1+` | 1 | 0 |  |  |  |
| DCDCstate224 | `6\|4@1+` | 1 | 0 |  |  | 6 Error, 5 Shutdown, 4 HVactive, 3 Precharge, 2 PrechargeStart, 1 12vChg, 0 Idle |
| DCDCSubState224 | `10\|5@1+` | 1 | 0 |  |  | 0 PWR_UP_INIT, 1 STANDBY, 2 12V_SUPPORT_ACTIVE, 3 DIS_HVBUS, 4 PCHG_FAST_DIS_HVBUS, 5 PCHG_SLOW_DIS_HVBUS, 6 PCHG_DWELL_CHARGE, 7 PCHG_DWELL_WAIT, ... |
| DCDCFaulted224 | `15\|1@1+` | 1 | 0 |  |  |  |
| DCDCoutputCurrent224 | `16\|12@1+` | 0.1 | 0 | 0 to 409.5 | A | DCDC Output Current |
| DCDCOutputIsLimited224 | `28\|1@1+` | 1 | 0 |  |  |  |
| DCDCoutputCurrentMax224 | `29\|12@1+` | 0.1 | 0 | 0 to 409.5 | A |  |
| DCDCPrechargeRtyCnt224 | `41\|3@1+` | 1 | 0 |  |  |  |
| DCDC12VSupportRtyCnt224 | `44\|4@1+` | 1 | 0 |  |  |  |
| DCDCDischargeRtyCnt224 | `48\|4@1+` | 1 | 0 |  |  |  |
| DCDCPwmEnableLine224 | `52\|1@1+` | 1 | 0 |  |  |  |
| DCDCSupportingFixedLvTarget224 | `53\|1@1+` | 1 | 0 |  |  |  |
| PCS_ecuLogUploadRequest224 | `54\|2@1+` | 1 | 0 |  |  |  |
| DCDCPrechargeRestartCnt224 | `56\|3@1+` | 1 | 0 |  |  |  |
| DCDCInitialPrechargeSubState224 | `59\|5@1+` | 1 | 0 |  |  |  |

</details>

### 0x37D (893) ID37DCP_thermalStatus

7 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CP_dcPinTemperature | `0\|8@1+` | 0.803922 | -55 | -55 to 149.99 | C |  |
| CP_acPinTemperature | `8\|8@1+` | 0.803922 | -55 | -55 to 149.99 | C |  |
| CP_dTdt_dcPinActual | `16\|12@1+` | 0.005 | -10 | -10 to 10 | C |  |
| CP_dcPinTemperatureModeled | `32\|8@1+` | 0.803922 | -55 | -55 to 149.99 | C |  |
| CP_dTdt_dcPinExpected | `40\|12@1+` | 0.005 | -10 | -10 to 10 | C |  |

</details>

### 0x51E (1310) ID51EFC_info

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>43 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| FC_infoIndex | `0\|8@1+` | 1 | 0 | 0 to 255 |  | selects which signals the frame carries |
| FC_infoAppGitHashBytes | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when FC_infoIndex = 17 |
| FC_infoBootGitHashBytes | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when FC_infoIndex = 18 |
| FC_infoBootSvnRev | `8\|24@1+` | 1 | 0 | 0 to 16777200 |  | only when FC_infoIndex = 14 |
| FC_infoBootUdsProtoVersion | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when FC_infoIndex = 20 |
| FC_infoBuildType | `8\|3@1+` | 1 | 0 | 0 to 4 |  | only when FC_infoIndex = 10 |
| FC_infoPlatformType | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when FC_infoIndex = 19 |
| FC_partNumChar01 | `8\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 25 |
| FC_partNumChar08 | `8\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 26 |
| FC_partNumChar15 | `8\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 27 |
| FC_infoBuildConfigID | `16\|8@1+` | 1 | 0 | 0 to 255 |  | only when FC_infoIndex = 10 |
| FC_infoCPLDVersionMajor | `16\|8@1+` | 1 | 0 | 0 to 255 |  | only when FC_infoIndex = 16 |
| FC_infoMajorVersion | `16\|8@1+` | 1 | 0 | 0 to 255 |  | only when FC_infoIndex = 19 |
| FC_infoPcbaID | `16\|8@1+` | 1 | 0 | 0 to 255 |  | only when FC_infoIndex = 11 |
| FC_partNumChar02 | `16\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 25 |
| FC_partNumChar09 | `16\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 26 |
| FC_partNumChar16 | `16\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 27 |
| FC_infoAssemblyID | `24\|8@1+` | 1 | 0 | 0 to 255 |  | only when FC_infoIndex = 11 |
| FC_infoBranchOrigin | `24\|8@1+` | 1 | 0 | 0 to 255 |  | only when FC_infoIndex = 19 |
| FC_infoCPLDVersionMinor | `24\|8@1+` | 1 | 0 | 0 to 255 |  | only when FC_infoIndex = 16 |
| FC_partNumChar03 | `24\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 25 |
| FC_partNumChar10 | `24\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 26 |
| FC_partNumChar17 | `24\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 27 |
| FC_infoApplicationCRC | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when FC_infoIndex = 13 |
| FC_infoBootCRC | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when FC_infoIndex = 15 |
| FC_infoHardwareID | `32\|16@1+` | 1 | 0 | 0 to 65535 |  | only when FC_infoIndex = 10 |
| FC_infoMaturity | `32\|8@1+` | 1 | 0 | 0 to 255 |  | only when FC_infoIndex = 19 |
| FC_infoUsageID | `32\|16@1+` | 1 | 0 | 0 to 65535 |  | only when FC_infoIndex = 11 |
| FC_infoVariantCRC | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when FC_infoIndex = 22 |
| FC_partNumChar04 | `32\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 25 |
| FC_partNumChar11 | `32\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 26 |
| FC_partNumChar18 | `32\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 27 |
| FC_infoHardwareRevision | `40\|8@1+` | 1 | 0 | 0 to 255 |  | only when FC_infoIndex = 19 |
| FC_partNumChar05 | `40\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 25 |
| FC_partNumChar12 | `40\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 26 |
| FC_partNumChar19 | `40\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 27 |
| FC_infoComponentID | `48\|16@1+` | 1 | 0 | 0 to 65535 |  | only when FC_infoIndex = 10 |
| FC_infoSubUsageID | `48\|16@1+` | 1 | 0 | 0 to 65535 |  | only when FC_infoIndex = 11 |
| FC_partNumChar06 | `48\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 25 |
| FC_partNumChar13 | `48\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 26 |
| FC_partNumChar20 | `48\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 27 |
| FC_partNumChar07 | `56\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 25 |
| FC_partNumChar14 | `56\|8@1+` | 1 | 0 | 0 to 1 |  | only when FC_infoIndex = 26 |

</details>
