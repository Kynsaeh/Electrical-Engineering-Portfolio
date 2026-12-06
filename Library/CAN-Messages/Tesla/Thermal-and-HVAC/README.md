# Tesla: Thermal and HVAC

A/C compressor, cabin heater, coolant flow, blower and cabin climate.

Made by [`Tools/build_can_library.py`](../../Tools/build_can_library.py). Don't edit it by hand: change the script or the original files and run the script again.

| File | Car | Taken from | Messages | Signals |
|---|---|---|---|---|
| [`tesla_model_3_thermal_hvac_model3dbc.dbc`](tesla_model_3_thermal_hvac_model3dbc.dbc) | Model 3/Y | [model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses](https://github.com/joshwardell/model3dbc) | 10 | 128 |

**How to read a signal's layout:** `32|16@1-` means it starts at bit 32, is 16 bits
long, is little-endian (`@1`; `@0` is big-endian) and signed (`-`; `+` is unsigned).
The value is raw × scale + offset. IDs are the same number twice: hex as a sniffer
prints it, decimal as the DBC file writes it.

## Model 3/Y, from model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses

File: [`tesla_model_3_thermal_hvac_model3dbc.dbc`](tesla_model_3_thermal_hvac_model3dbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x282 | 642 | ID282VCLEFT_hvacBlowerFeedback | 8 |  | 25 |
| 0x2F3 | 755 | ID2F3UI_hvacRequest | 5 |  | 11 |
| 0x383 | 899 | ID383VCRIGHT_thsStatus | 8 |  | 7 |
| 0x287 | 647 | ID287PTCcabinHeatSensorStatus | 8 |  | 7 |
| 0x241 | 577 | ID241VCFRONT_coolant | 7 | 100 ms | 10 |
| 0x243 | 579 | ID243VCRIGHT_hvacStatus | 8 |  | 25 |
| 0x20C | 524 | ID20CVCRIGHT_hvacRequest | 8 |  | 13 |
| 0x281 | 641 | ID281VCFRONT_CMPRequest | 8 |  | 4 |
| 0x227 | 551 | ID227CMP_state | 8 |  | 16 |
| 0x2A8 | 680 | ID2A8CMPD_state | 8 |  | 10 |

### 0x282 (642) ID282VCLEFT_hvacBlowerFeedback

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>25 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCLEFT_blowerIndex | `0\|2@1+` | 1 | 0 | 0 to 1 |  | selects which signals the frame carries; 0 HVAC_FEEDBACK_SIGNALS, 1 HVAC_VARS |
| VCLEFT_hvacBlowerEnabled | `2\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_blowerIndex = 0 |
| VCLEFT_hvacBlowerRs | `2\|8@1+` | 0.25 | 0 | 0 to 60 | mOhm | only when VCLEFT_blowerIndex = 1; 255 SNA |
| VCLEFT_hvacBlowerOutputDuty | `3\|7@1+` | 1 | 0 | 0 to 100 | % | only when VCLEFT_blowerIndex = 0; 127 SNA |
| VCLEFT_hvacBlowerIPhase0 | `10\|8@1+` | 0.2 | 0 | 0 to 50 | A | only when VCLEFT_blowerIndex = 1; 255 SNA |
| VCLEFT_hvacBlowerRPMTarget | `10\|10@1+` | 10 | 0 | 0 to 10000 | rpm | only when VCLEFT_blowerIndex = 0; 1023 SNA |
| VCLEFT_hvacBlowerIPhase1 | `18\|8@1+` | 0.2 | 0 | 0 to 50 | A | only when VCLEFT_blowerIndex = 1; 255 SNA |
| VCLEFT_hvacBlowerRPMActual | `20\|10@1+` | 10 | 0 | 0 to 10000 | rpm | only when VCLEFT_blowerIndex = 0; HVAC Blower Speed |
| VCLEFT_hvacBlowerIPhase2 | `26\|8@1+` | 0.2 | 0 | 0 to 50 | A | only when VCLEFT_blowerIndex = 1; 255 SNA |
| VCLEFT_hvacBlowerTorque | `34\|10@1+` | 0.006 | -1.5 | -1.5 to 4.5 | Nm | only when VCLEFT_blowerIndex = 0; 1023 SNA |
| VCLEFT_hvacBlower_IO_CBC_HEAD | `34\|4@1+` | 1 | 0 | 0 to 15 |  | only when VCLEFT_blowerIndex = 1 |
| VCLEFT_hvacBlower_IO_CBC_TAIL | `38\|4@1+` | 1 | 0 | 0 to 15 |  | only when VCLEFT_blowerIndex = 1 |
| VCLEFT_hvacBlower_IO_CBC_TAIL_va | `42\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_blowerIndex = 1 |
| VCLEFT_hvacBlower_IO_CBC_Status | `43\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_blowerIndex = 1; 0 IDLE, 1 RX |
| VCLEFT_hvacBlowerFETTemp | `44\|7@1+` | 1.5 | -40 | -40 to 149 | C | only when VCLEFT_blowerIndex = 0; 127 SNA |
| VCLEFT_hvacBlower_IO_CBC_numUart | `46\|8@1+` | 1 | 0 | 0 to 255 |  | only when VCLEFT_blowerIndex = 1 |
| VCLEFT_hvacBlowerITerm | `51\|7@1+` | 0.05 | -1.5 | -1.5 to 4.5 | Nm | only when VCLEFT_blowerIndex = 0; 127 SNA |
| VCLEFT_hvacBlowerCBCEstState | `54\|4@1+` | 1 | 0 | 0 to 14 |  | only when VCLEFT_blowerIndex = 1; 14 COUNT, 0 ERROR, 1 IDLE, 5 IDRATED, 10 INDUCTANCE_EST, 9 LOCKROTOR, 12 MOTOR_IDENTIFIED, 13 ONLINE, ... |
| VCLEFT_hvacBlowerCBCCtrlState | `58\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCLEFT_blowerIndex = 1; 4 COUNT, 0 ERROR, 1 IDLE, 2 OFFLINE, 3 ONLINE |
| VCLEFT_hvacBlowerInitd | `58\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_blowerIndex = 0 |
| VCLEFT_hvacBlowerFault | `59\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_blowerIndex = 0 |
| VCLEFT_hvacBlowerLimitFETTemps | `60\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_blowerIndex = 0 |
| VCLEFT_hvacBlowerPowerOn | `61\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_blowerIndex = 0 |
| VCLEFT_hvacBlowerRsOnlineActive | `61\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_blowerIndex = 1 |
| VCLEFT_hvacBlowerSpiError | `62\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_blowerIndex = 0 |

</details>

### 0x2F3 (755) ID2F3UI_hvacRequest

5 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>11 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_hvacReqTempSetpointLeft | `0\|5@1+` | 0.5 | 15 | 15 to 28 | C | 26 HI, 0 LO |
| UI_hvacReqTempSetpointRight | `8\|5@1+` | 0.5 | 15 | 15 to 28 | C | 26 HI, 0 LO |
| UI_hvacReqAirDistributionMode | `13\|3@1+` | 1 | 0 | 0 to 7 |  | 0 AUTO, 4 MANUAL_DEFROST, 5 MANUAL_DEFROST_FLOOR, 6 MANUAL_DEFROST_PANEL, 7 MANUAL_DEFROST_PANEL_FLOOR, 1 MANUAL_FLOOR, 2 MANUAL_PANEL, 3 MANUAL_PANEL_FLOOR |
| UI_hvacReqBlowerSegment | `16\|4@1+` | 1 | 0 | 0 to 11 |  | 1 1, 10 10, 2 2, 3 3, 4 4, 5 5, 6 6, 7 7, ... |
| UI_hvacReqRecirc | `20\|2@1+` | 1 | 0 | 0 to 2 |  | 0 AUTO, 2 FRESH, 1 RECIRC |
| UI_hvacReqACDisable | `22\|2@1+` | 1 | 0 | 0 to 2 |  | 0 AUTO, 1 OFF, 2 ON |
| UI_hvacReqManualDefogState | `24\|2@1+` | 1 | 0 | 0 to 2 |  | 1 DEFOG, 2 DEFROST, 0 NONE |
| UI_hvacReqUserPowerState | `26\|3@1+` | 1 | 0 | 0 to 4 |  | 0 OFF, 1 ON, 4 OVERHEAT_PROTECT, 3 OVERHEAT_PROTECT_FANONLY, 2 PRECONDITION |
| UI_hvacReqSecondRowState | `29\|3@1+` | 1 | 0 | 0 to 4 |  | 0 AUTO, 4 HIGH, 2 LOW, 3 MED, 1 OFF |
| UI_hvacUseModeledDuctTemp | `32\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_hvacReqKeepClimateOn | `33\|2@1+` | 1 | 0 | 0 to 3 |  | 2 KEEP_CLIMATE_ON_REQ_DOG, 0 KEEP_CLIMATE_ON_REQ_OFF, 1 KEEP_CLIMATE_ON_REQ_ON, 3 KEEP_CLIMATE_ON_REQ_PARTY |

</details>

### 0x383 (899) ID383VCRIGHT_thsStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCRIGHT_thsActive | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_thsTemperature | `1\|8@1-` | 1 | -40 | -40 to 150 | C | 128 SNA |
| VCRIGHT_thsHumidity | `17\|8@1+` | 1 | 0 | 0 to 100 | % | 255 SNA |
| VCRIGHT_estimatedVehicleSituatio | `31\|2@1+` | 1 | 0 | 0 to 2 |  | 1 VEHICLE_SITUATION_INDOOR, 2 VEHICLE_SITUATION_OUTDOOR, 0 VEHICLE_SITUATION_UNKNOWN |
| VCRIGHT_thsSolarLoadInfrared | `33\|10@1+` | 1 | 0 | 0 to 1022 | W/m2 | 1023 SNA |
| VCRIGHT_thsSolarLoadVisible | `43\|10@1+` | 1 | 0 | 0 to 1022 | W/m2 | 1023 SNA |
| VCRIGHT_estimatedThsSolarLoad | `53\|10@1+` | 1 | 0 | 0 to 1022 | W/m2 | 1023 SNA |

</details>

### 0x287 (647) ID287PTCcabinHeatSensorStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| PTC_leftTempIGBT | `0\|8@1+` | 1 | -40 | -40 to 200 | C |  |
| PTC_tempOCP | `8\|8@1+` | 1 | -40 | -40 to 200 | C |  |
| PTC_rightTempIGBT | `16\|8@1+` | 1 | -40 | -40 to 200 | C |  |
| PTC_tempPCB | `24\|8@1+` | 1 | -40 | -40 to 200 | C |  |
| PTC_voltageHV | `32\|10@1+` | 0.5 | 0 | 0 to 511.5 | V | Heater Voltage |
| PTC_leftCurrentHV | `48\|8@1+` | 0.2 | 0 | 0 to 50 | A | Heater Left Current |
| PTC_rightCurrentHV | `56\|8@1+` | 0.2 | 0 | 0 to 50 | A | Heater Right Current |

</details>

### 0x241 (577) ID241VCFRONT_coolant

7 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>10 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_coolantFlowBatActual | `0\|9@1+` | 0.1 | 0 | 0 to 40 | LPM | Battery Coolant Flow |
| VCFRONT_coolantFlowBatTarget | `9\|9@1+` | 0.1 | 0 | 0 to 40 | LPM |  |
| VCFRONT_coolantFlowBatReason | `18\|4@1+` | 1 | 0 | 0 to 14 |  | 4 ACTIVE_MANAGER_BATT, 9 ACTIVE_MANAGER_PT, 6 BMS_FLOW_REQ, 1 COOLANT_AIR_PURGE, 7 DAS_FLOW_REQ, 13 DIS_FLOW_REQ, 12 DI_FLOW_REQ, 14 HP_FLOW_REQ, ... |
| VCFRONT_coolantFlowPTActual | `22\|9@1+` | 0.1 | 0 | 0 to 40 | LPM | Powertrain Coolant Flow |
| VCFRONT_coolantFlowPTTarget | `31\|9@1+` | 0.1 | 0 | 0 to 40 | LPM |  |
| VCFRONT_coolantFlowPTReason | `40\|4@1+` | 1 | 0 | 0 to 14 |  | 4 ACTIVE_MANAGER_BATT, 9 ACTIVE_MANAGER_PT, 6 BMS_FLOW_REQ, 1 COOLANT_AIR_PURGE, 7 DAS_FLOW_REQ, 13 DIS_FLOW_REQ, 12 DI_FLOW_REQ, 14 HP_FLOW_REQ, ... |
| VCFRONT_wasteHeatRequestType | `44\|2@1+` | 1 | 0 | 0 to 2 |  | 2 WASTE_TYPE_FULL, 0 WASTE_TYPE_NONE, 1 WASTE_TYPE_PARTIAL |
| VCFRONT_coolantHasBeenFilled | `46\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_radiatorIneffective | `47\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_coolantAirPurgeBatState | `48\|3@1+` | 1 | 0 | 0 to 4 |  | 1 AIR_PURGE_STATE_ACTIVE, 2 AIR_PURGE_STATE_COMPLETE, 0 AIR_PURGE_STATE_INACTIVE, 3 AIR_PURGE_STATE_INTERRUPTED, 4 AIR_PURGE_STATE_PENDING |

</details>

### 0x243 (579) ID243VCRIGHT_hvacStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>25 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCRIGHT_hvacStatusIndex | `0\|2@1+` | 1 | 0 | 0 to 3 |  | selects which signals the frame carries; 3 END, 0 STATUS_UI, 1 STATUS_VCFRONT, 2 STATUS_VCFRONT2 |
| VCRIGHT_hvacMassflowRefrigSystem | `2\|8@1+` | 1 | 0 | 0 to 250 | g/s | only when VCRIGHT_hvacStatusIndex = 1 |
| VCRIGHT_hvacQdotLeft | `2\|14@1+` | 1 | -8191 | -8191 to 8191 | W | only when VCRIGHT_hvacStatusIndex = 0 |
| VCRIGHT_tempDuctLeftUpper | `2\|8@1+` | 0.5 | -22 | -22 to 105 | C | only when VCRIGHT_hvacStatusIndex = 2; 255 SNA |
| VCRIGHT_hvacRecircDoorPercent | `10\|6@1+` | 1.6 | 0 | 0 to 100 | % | only when VCRIGHT_hvacStatusIndex = 1 |
| VCRIGHT_tempDuctRightUpper | `10\|8@1+` | 0.5 | -22 | -22 to 105 | C | only when VCRIGHT_hvacStatusIndex = 2; 255 SNA |
| VCRIGHT_hvacQdotRight | `16\|14@1+` | 1 | -8191 | -8191 to 8191 | W | only when VCRIGHT_hvacStatusIndex = 0 |
| VCRIGHT_tempDuctLeft | `16\|8@1+` | 0.5 | -22 | -22 to 105 | C | only when VCRIGHT_hvacStatusIndex = 1; 255 SNA |
| VCRIGHT_hvacEvapInletTempEstimat | `19\|10@1+` | 0.13 | -40 | -40 to 90 | C | only when VCRIGHT_hvacStatusIndex = 2; 1023 SNA |
| VCRIGHT_tempDuctLeftLower | `24\|8@1+` | 0.5 | -22 | -22 to 105 | C | only when VCRIGHT_hvacStatusIndex = 1; 255 SNA |
| VCRIGHT_hvacCabinTempEst | `30\|11@1+` | 0.1 | -40 | -40 to 164 | C | only when VCRIGHT_hvacStatusIndex = 0; Cabin Temperature |
| VCRIGHT_tempDuctRight | `32\|8@1+` | 0.5 | -22 | -22 to 105 | C | only when VCRIGHT_hvacStatusIndex = 1; 255 SNA |
| VCRIGHT_tempDuctRightLower | `40\|8@1+` | 0.5 | -22 | -22 to 105 | C | only when VCRIGHT_hvacStatusIndex = 1; 255 SNA |
| VCRIGHT_hvacAirDistributionMode | `41\|3@1+` | 1 | 0 | 0 to 7 |  | only when VCRIGHT_hvacStatusIndex = 0; 4 DEFROST, 5 DEFROST_FLOOR, 6 DEFROST_PANEL, 7 DEFROST_PANEL_FLOOR, 1 FLOOR, 0 NONE, 2 PANEL, 3 PANEL_FLOOR |
| VCRIGHT_hvacBlowerSegment | `44\|4@1+` | 1 | 0 | 0 to 11 |  | only when VCRIGHT_hvacStatusIndex = 0; 1 1, 10 10, 11 11, 2 2, 3 3, 4 4, 5 5, 6 6, ... |
| VCRIGHT_hvacDuctTargetLeft | `48\|8@1+` | 0.5 | -40 | -40 to 80 | C | only when VCRIGHT_hvacStatusIndex = 1; 255 SNA |
| VCRIGHT_hvacRecirc | `48\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCRIGHT_hvacStatusIndex = 0; 0 AUTO, 2 FRESH, 1 RECIRC |
| VCRIGHT_hvacACRunning | `50\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCRIGHT_hvacStatusIndex = 0; 0 OFF, 1 ON |
| VCRIGHT_hvacPowerState | `51\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCRIGHT_hvacStatusIndex = 0; 0 OFF, 1 ON, 4 OVERHEAT_PROTECT, 3 OVERHEAT_PROTECT_FANONLY, 2 PRECONDITION |
| VCRIGHT_hvacVentStatus | `54\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCRIGHT_hvacStatusIndex = 0; 0 BOTH, 1 LEFT, 2 RIGHT |
| VCRIGHT_hvacDuctTargetRight | `56\|8@1+` | 0.5 | -40 | -40 to 80 | C | only when VCRIGHT_hvacStatusIndex = 1; 255 SNA |
| VCRIGHT_hvacSecondRowState | `56\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCRIGHT_hvacStatusIndex = 0; 0 AUTO, 4 HIGH, 2 LOW, 3 MED, 1 OFF |
| VCRIGHT_hvacSystemNominal | `59\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCRIGHT_hvacStatusIndex = 0 |
| VCRIGHT_hvacModelInitStatus | `60\|3@1+` | 1 | 0 | 0 to 5 |  | only when VCRIGHT_hvacStatusIndex = 0; 4 INIT_FORWARD_CALC, 2 INIT_FROM_SENSORS, 3 INIT_FROM_SENSORS_PREDICTION_ERROR, 5 INIT_WAITING_FOR_SENSORS, 1 NOT_INIT_WAIT_FOR_GTW, 0 NOT_INIT_WAIT_FOR_SENSORS |
| VCRIGHT_hvacOverheatProtActive | `63\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCRIGHT_hvacStatusIndex = 0 |

</details>

### 0x20C (524) ID20CVCRIGHT_hvacRequest

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>13 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCRIGHT_wattsDemandEvap | `0\|11@1+` | 5 | 0 | 0 to 10000 | W | Evaporator Power |
| VCRIGHT_hvacEvapEnabled | `11\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_conditioningRequest | `12\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_tempEvaporator | `13\|11@1+` | 0.1 | -40 | -40 to 105 | C | 2047 SNA |
| VCRIGHT_tempEvaporatorTarget | `24\|8@1+` | 0.2 | 0 | 0 to 50 | C | 255 SNA |
| VCRIGHT_hvacBlowerSpeedRPMReq | `32\|10@1+` | 5 | 0 | 0 to 5115 | RPM |  |
| VCRIGHT_hvacPerfTestRunning | `42\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_evapPerformanceLow | `43\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_tempAmbientRaw | `44\|8@1+` | 0.5 | -40 | -40 to 80 | C | 0 SNA |
| VCRIGHT_hvacHeatingEnabledLeft | `52\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_hvacHeatingEnabledRight | `53\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_hvacPerfTestState | `54\|2@1+` | 1 | 0 | 0 to 2 |  | 2 BLOWING, 0 STOPPED, 1 WAITING |
| VCRIGHT_hvacUnavailable | `56\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x281 (641) ID281VCFRONT_CMPRequest

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_CMPTargetDuty | `0\|16@1+` | 0.1 | 0 | 0 to 100 | % |  |
| VCFRONT_CMPPowerLimit | `16\|16@1+` | 1 | 0 | 0 to 65534 | W |  |
| VCFRONT_CMPReset | `32\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| VCFRONT_CMPEnable | `40\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x227 (551) ID227CMP_state

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>16 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CMP_speedRPM | `0\|16@1+` | 1 | 0 | 0 to 65534 | RPM |  |
| CMP_speedDuty | `16\|16@1+` | 0.1 | 0 | 0 to 100 | % |  |
| CMP_inverterTemperature | `32\|8@1+` | 1 | -40 | -40 to 200 | C |  |
| CMP_HVOverVoltage | `40\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMP_HVUnderVoltage | `41\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMP_overTemperature | `42\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMP_underTemperature | `43\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMP_VCFRONTCANTimeout | `44\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMP_overCurrent | `45\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMP_currentSensorCal | `46\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMP_failedStart | `47\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMP_motorVoltageSat | `48\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMP_shortCircuit | `49\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMP_repeatOverCurrent | `50\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMP_state | `56\|4@1+` | 1 | 0 | 0 to 15 |  | 3 CMP_STATE_FAULT, 0 CMP_STATE_NONE, 1 CMP_STATE_NORMAL, 15 CMP_STATE_SNA, 5 CMP_STATE_SOFT_SHUTDOWN, 4 CMP_STATE_SOFT_START, 2 CMP_STATE_WAIT |
| CMP_ready | `63\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x2A8 (680) ID2A8CMPD_state

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>10 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| CMPD_speedRPM | `0\|11@1+` | 10 | 0 | 0 to 20000 | RPM |  |
| CMPD_speedDuty | `11\|10@1+` | 0.1 | 0 | 0 to 100 | % |  |
| CMPD_inputHVPower | `21\|11@1+` | 10 | 0 | 0 to 20000 | W |  |
| CMPD_inputHVCurrent | `32\|9@1+` | 0.1 | 0 | 0 to 50 | A |  |
| CMPD_inputHVVoltage | `41\|11@1+` | 0.5 | 0 | 0 to 1000 | V |  |
| CMPD_powerLimitActive | `55\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMPD_state | `56\|4@1+` | 1 | 0 | 0 to 15 |  | 3 CMPD_STATE_FAULT, 4 CMPD_STATE_IDLE, 0 CMPD_STATE_INIT, 1 CMPD_STATE_RUNNING, 15 CMPD_STATE_SNA, 2 CMPD_STATE_STANDBY |
| CMPD_wasteHeatState | `60\|2@1+` | 1 | 0 | 0 to 3 |  | 1 CMPD_WASTE_HEAT_STATE_ACTIVE, 2 CMPD_WASTE_HEAT_STATE_NOT_AVAILABLE, 0 CMPD_WASTE_HEAT_STATE_OFF, 3 CMPD_WASTE_HEAT_STATE_UNUSED |
| CMPD_powerLimitTooLowToStart | `62\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| CMPD_ready | `63\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>
