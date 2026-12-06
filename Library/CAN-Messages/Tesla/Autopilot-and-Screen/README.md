# Tesla: Autopilot and Screen

Autopilot (DAS), touchscreen (UI, MCU), parking sensors, GPS.

Made by [`Tools/build_can_library.py`](../../Tools/build_can_library.py). Don't edit it by hand: change the script or the original files and run the script again.

| File | Car | Taken from | Messages | Signals |
|---|---|---|---|---|
| [`tesla_model_3_autopilot_screen_model3dbc.dbc`](tesla_model_3_autopilot_screen_model3dbc.dbc) | Model 3/Y | [model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses](https://github.com/joshwardell/model3dbc) | 30 | 560 |
| [`tesla_model_3_autopilot_screen_opendbc_vehicle.dbc`](tesla_model_3_autopilot_screen_opendbc_vehicle.dbc) | Model 3 | [opendbc (comma.ai), Model 3 vehicle bus](https://github.com/commaai/opendbc) | 1 | 11 |
| [`tesla_model_3_autopilot_screen_opendbc_party.dbc`](tesla_model_3_autopilot_screen_opendbc_party.dbc) | Model 3 | [opendbc (comma.ai), Model 3 party bus](https://github.com/commaai/opendbc) | 10 | 106 |
| [`tesla_model_s_autopilot_screen_opendbc.dbc`](tesla_model_s_autopilot_screen_opendbc.dbc) | Model S | [opendbc (comma.ai), Model S](https://github.com/commaai/opendbc) | 24 | 337 |
| [`tesla_model_s_autopilot_screen_opendbc_powertrain.dbc`](tesla_model_s_autopilot_screen_opendbc_powertrain.dbc) | Model S | [opendbc (comma.ai), Model S powertrain bus](https://github.com/commaai/opendbc) | 1 | 9 |

**How to read a signal's layout:** `32|16@1-` means it starts at bit 32, is 16 bits
long, is little-endian (`@1`; `@0` is big-endian) and signed (`-`; `+` is unsigned).
The value is raw × scale + offset. IDs are the same number twice: hex as a sniffer
prints it, decimal as the DBC file writes it.

## Model 3/Y, from model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses

File: [`tesla_model_3_autopilot_screen_model3dbc.dbc`](tesla_model_3_autopilot_screen_model3dbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x00C | 12 | ID00CUI_status | 8 |  | 25 |
| 0x353 | 851 | ID353UI_status | 8 |  | 25 |
| 0x082 | 130 | ID082UI_tripPlanning | 8 |  | 6 |
| 0x123 | 291 | ID123UI_alertMatrix1 | 8 |  | 64 |
| 0x20E | 526 | ID20EPARK_sdiFront | 8 |  | 8 |
| 0x273 | 627 | ID273UI_vehicleControl | 8 |  | 38 |
| 0x22E | 558 | ID22EPARK_sdiRear | 8 |  | 8 |
| 0x238 | 568 | ID238UI_driverAssistMapData | 8 |  | 30 |
| 0x239 | 569 | ID239DAS_lanes | 8 |  | 13 |
| 0x24A | 586 | ID24ADAS_visualDebug | 8 |  | 24 |
| 0x25B | 603 | ID25BAPP_environment | 1 |  | 2 |
| 0x2B9 | 697 | ID2B9DAS_control | 8 |  | 9 |
| 0x2D3 | 723 | ID2D3UI_solarData | 8 |  | 7 |
| 0x309 | 777 | ID309DAS_object | 8 |  | 57 |
| 0x389 | 905 | ID389DAS_status2 | 8 |  | 18 |
| 0x399 | 921 | ID399DAS_status | 8 |  | 26 |
| 0x3D9 | 985 | ID3D9UI_gpsVehicleSpeed | 8 |  | 11 |
| 0x3E9 | 1001 | ID3E9DAS_bodyControls | 8 |  | 14 |
| 0x3F3 | 1011 | ID3F3UI_odo | 3 |  | 1 |
| 0x3F8 | 1016 | ID3F8UI_driverAssistControl | 8 |  | 42 |
| 0x3FD | 1021 | ID3FDUI_autopilotControl | 8 |  | 38 |
| 0x313 | 787 | ID313UI_trackModeSettings | 8 |  | 7 |
| 0x3B3 | 947 | ID3B3UI_vehicleControl2 | 4 |  | 24 |
| 0x334 | 820 | ID334UI_powertrainControl | 8 |  | 14 |
| 0x33A | 826 | ID33AUI_rangeSOC | 8 |  | 5 |
| 0x3BB | 955 | ID3BBUI_power | 2 |  | 2 |
| 0x284 | 644 | ID284UIvehicleModes | 5 |  | 12 |
| 0x293 | 659 | ID293UI_chassisControl | 8 | 500 ms | 26 |
| 0x04F | 79 | ID04FGPSLatLong | 8 | 1000 ms | 3 |
| 0x3D8 | 984 | ID3D8Elevation | 2 | 1000 ms | 1 |

### 0x00C (12) ID00CUI_status

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>25 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_touchActive | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_audioActive | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_bluetoothActive | `2\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_cellActive | `3\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_displayReady | `4\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_displayOn | `5\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_wifiActive | `6\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_wifiConnected | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_systemActive | `8\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_readyForDrive | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_cellConnected | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_vpnActive | `11\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_autopilotTrial | `12\|2@1+` | 1 | 0 | 0 to 3 |  | 3 ACTIVE, 0 NONE, 1 START, 2 STOP |
| UI_factoryReset | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 3 CUSTOMER, 1 DEVELOPER, 2 DIAGNOSTIC, 0 NONE_SNA |
| UI_gpsActive | `16\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_screenshotActive | `17\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_radioActive | `18\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_cellNetworkTechnology | `19\|4@1+` | 1 | 0 | 0 to 15 |  | 9 CELL_NETWORK_CDMA, 2 CELL_NETWORK_EDGE, 1 CELL_NETWORK_GPRS, 8 CELL_NETWORK_GSM, 4 CELL_NETWORK_HSDPA, 6 CELL_NETWORK_HSPA, 5 CELL_NETWORK_HSUPA, 7 CELL_NETWORK_LTE, ... |
| UI_cellReceiverPower | `24\|8@1+` | 1 | -128 | -128 to 127 | dB |  |
| UI_falseTouchCounter | `32\|8@1+` | 1 | 0 | 0 to 255 | 1 |  |
| UI_developmentCar | `40\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_cameraActive | `41\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_cellSignalBars | `42\|3@1+` | 1 | 0 | 0 to 7 |  | 5 FIVE, 4 FOUR, 1 ONE, 7 SNA, 3 THREE, 2 TWO, 0 ZERO |
| UI_pcbTemperature | `48\|8@1-` | 1 | 40 | -20 to 100 | C |  |
| UI_cpuTemperature | `56\|8@1-` | 1 | 40 | -20 to 100 | C |  |

</details>

### 0x353 (851) ID353UI_status

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>25 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_touchActive | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_audioActive | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_bluetoothActive | `2\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_cellActive | `3\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_displayReady | `4\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_displayOn | `5\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_wifiActive | `6\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_wifiConnected | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_systemActive | `8\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_readyForDrive | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_cellConnected | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_vpnActive | `11\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_autopilotTrial | `12\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| UI_factoryReset | `14\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| UI_gpsActive | `16\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_screenshotActive | `17\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_radioActive | `18\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_cellNetworkTechnology | `19\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| UI_cellReceiverPower | `24\|8@1+` | 1 | -128 | -128 to 127 | dB |  |
| UI_falseTouchCounter | `32\|8@1+` | 1 | 0 | 0 to 255 | 1 |  |
| UI_developmentCar | `40\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_cameraActive | `41\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_cellSignalBars | `42\|3@1+` | 1 | 0 | 0 to 7 |  |  |
| UI_pcbTemperature | `48\|8@1-` | 1 | 40 | -20 to 100 | C |  |
| UI_cpuTemperature | `56\|8@1-` | 1 | 40 | -20 to 100 | C |  |

</details>

### 0x082 (130) ID082UI_tripPlanning

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_tripPlanningActive | `0\|1@1+` | 1 | 0 | 0 to 1 |  | Navigation Active |
| UI_navToSupercharger | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_requestActiveBatteryHeating | `2\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_predictedEnergy | `16\|16@1-` | 0.01 | 0 | -327.67 to 327.67 | kWh | 32768 SNA, 32767 TRIP_TOO_LONG |
| UI_hindsightEnergy | `32\|16@1-` | 0.01 | 0 | -327.67 to 327.67 | kWh | 32768 SNA, 32767 TRIP_TOO_LONG |
| UI_energyAtDestination | `48\|16@1-` | 0.01 | 0 | -327.67 to 327.67 | kWh | 32768 SNA, 32767 TRIP_TOO_LONG |

</details>

### 0x123 (291) ID123UI_alertMatrix1

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>64 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_a001_DriverDoorOpen | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a002_DoorOpen | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a003_TrunkOpen | `2\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a004_FrunkOpen | `3\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a005_HeadlightsOnDoorOpen | `4\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a006_RemoteServiceAlert | `5\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a007_SoftPackConfigMismatch | `6\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a008_TouchScreenError | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a009_SquashfsError | `8\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a010_MapsMissing | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a011_IncorrectMap | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a012_NotOnPrivateProperty | `11\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a013_TPMSHardWarning | `12\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a014_TPMSSoftWarning | `13\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a015_TPMSOverPressureWarning | `14\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a016_TPMSTemperatureWarning | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a017_TPMSSystemFault | `16\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a018_SlipStartOn | `17\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a019_ParkBrakeFault | `18\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a020_SteeringReduced | `19\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a021_RearSeatbeltUnbuckled | `20\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a022_ApeFusesEtc | `21\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a023_CellInternetCheckFailed | `22\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a024_WifiInternetCheckFailed | `23\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a025_WifiOnlineCheckFailed | `24\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a026_ModemResetLoopDetected | `25\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a027_AutoSteerMIA | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a028_FrontTrunkPopupClosed | `27\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a029_ModemMIA | `28\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a030_ModemVMCrash | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a031_BrakeFluidLow | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a032_CellModemRecoveryResets | `31\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a033_ApTrialExpired | `32\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a034_WakeupProblem | `33\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a035_AudioWatchdogKernelError | `34\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a036_AudioWatchdogHfpError | `35\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a037_AudioWatchdogXrunStormEr | `36\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a038_AudioWatchdogA2bI2cLocku | `37\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a039_AudioA2bNeedRediscovery | `38\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a040_HomelinkTransmit | `39\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a041_AudioDmesgXrun | `40\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a042_AudioDmesgRtThrottling | `41\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a043_InvalidMapDataOverride | `42\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a044_AudioDmesgDspException | `43\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a045_ECallNeedsService | `44\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a046_BackupCameraStreamError | `45\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a047_CellRoamingDisallowed | `46\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a048_AudioPremiumAmpCheckFail | `47\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a049_BrakeShiftRequired | `48\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a050_BackupCameraIPUTimeout | `49\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a051_BackupCameraFrameTimeout | `50\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a052_KernelPanicReported | `51\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a053_QtCarExitError | `52\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a054_AudioBoostPowerBad | `53\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a055_ManualECallDisabled | `54\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a056_ManualECallButtonDisconn | `55\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a057_CellAntennaDisconnected | `56\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a058_GPSAntennaDisconnected | `57\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a059_ECallSpeakerDisconnected | `58\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a060_ECallMicDisconnected | `59\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a061_SIMTestFailed | `60\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a062_ENSTestFailed | `61\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a063_CellularTestFailed | `62\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_a064_ModemFirmwareTestFailed | `63\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x20E (526) ID20EPARK_sdiFront

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| PARK_sdiSensor1RawDistData | `0\|9@1+` | 1 | 0 | 0 to 511 | cm | 0 BLOCKED, 1 NEAR_DETECTION, 500 NO_OBJECT_DETECTED, 511 SNA |
| PARK_sdiSensor2RawDistData | `9\|9@1+` | 1 | 0 | 0 to 511 | cm | 0 BLOCKED, 1 NEAR_DETECTION, 500 NO_OBJECT_DETECTED, 511 SNA |
| PARK_sdiSensor3RawDistData | `18\|9@1+` | 1 | 0 | 0 to 511 | cm | 0 BLOCKED, 1 NEAR_DETECTION, 500 NO_OBJECT_DETECTED, 511 SNA |
| PARK_sdiSensor4RawDistData | `27\|9@1+` | 1 | 0 | 0 to 511 | cm | 0 BLOCKED, 1 NEAR_DETECTION, 500 NO_OBJECT_DETECTED, 511 SNA |
| PARK_sdiSensor5RawDistData | `36\|9@1+` | 1 | 0 | 0 to 511 | cm | 0 BLOCKED, 1 NEAR_DETECTION, 500 NO_OBJECT_DETECTED, 511 SNA |
| PARK_sdiSensor6RawDistData | `45\|9@1+` | 1 | 0 | 0 to 511 | cm | 0 BLOCKED, 1 NEAR_DETECTION, 500 NO_OBJECT_DETECTED, 511 SNA |
| PARK_sdiFrontCounter | `54\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| PARK_sdiFrontChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x273 (627) ID273UI_vehicleControl

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>38 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_accessoryPowerRequest | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_frontFogSwitch | `3\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_summonActive | `4\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_frunkRequest | `5\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_wiperMode | `6\|2@1+` | 1 | 0 | 0 to 3 |  | 2 WIPER_MODE_NORMAL, 3 WIPER_MODE_PARK, 1 WIPER_MODE_SERVICE, 0 WIPER_MODE_SNA |
| UI_steeringBacklightEnabled | `8\|1@1+` | 1 | 0 | 0 to 1 |  | 0 STEERING_BACKLIGHT_DISABLED, 1 STEERING_BACKLIGHT_ENABLED |
| UI_steeringButtonMode | `9\|3@1+` | 1 | 0 | 0 to 5 |  | 4 STEERING_BUTTON_MODE_HEADLIGHT_LEFT, 5 STEERING_BUTTON_MODE_HEADLIGHT_RIGHT, 2 STEERING_BUTTON_MODE_MIRROR_LEFT, 3 STEERING_BUTTON_MODE_MIRROR_RIGHT, 0 STEERING_BUTTON_MODE_OFF, 1 STEERING_BUTTON_MODE_STEERING_COLUMN_ADJ |
| UI_walkUpUnlock | `12\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_walkAwayLock | `13\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_unlockOnPark | `14\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_globalUnlockOn | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_childDoorLockOn | `16\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_lockRequest | `17\|3@1+` | 1 | 0 | 0 to 7 |  | 0 UI_LOCK_REQUEST_IDLE, 1 UI_LOCK_REQUEST_LOCK, 4 UI_LOCK_REQUEST_REMOTE_LOCK, 3 UI_LOCK_REQUEST_REMOTE_UNLOCK, 7 UI_LOCK_REQUEST_SNA, 2 UI_LOCK_REQUEST_UNLOCK |
| UI_alarmEnabled | `20\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_intrusionSensorOn | `21\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_stop12vSupport | `22\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_rearFogSwitch | `23\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_mirrorFoldRequest | `24\|2@1+` | 1 | 0 | 0 to 3 |  | 0 MIRROR_FOLD_REQUEST_IDLE, 2 MIRROR_FOLD_REQUEST_PRESENT, 1 MIRROR_FOLD_REQUEST_RETRACT, 3 MIRROR_FOLD_REQUEST_SNA |
| UI_mirrorHeatRequest | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_remoteStartRequest | `27\|3@1+` | 1 | 0 | 0 to 4 |  | 0 UI_REMOTE_START_REQUEST_IDLE, 4 UI_REMOTE_START_REQUEST_SNA, 1 UI_REMOTE_START_REQUEST_START |
| UI_seeYouHomeLightingOn | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_powerOff | `31\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_displayBrightnessLevel | `32\|8@1+` | 0.5 | 0 | 0 to 127 | % | 255 SNA |
| UI_ambientLightingEnabled | `40\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_autoHighBeamEnabled | `41\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_frontLeftSeatHeatReq | `42\|2@1+` | 1 | 0 | 0 to 3 |  | 1 HEATER_REQUEST_LEVEL1, 2 HEATER_REQUEST_LEVEL2, 3 HEATER_REQUEST_LEVEL3, 0 HEATER_REQUEST_OFF |
| UI_frontRightSeatHeatReq | `44\|2@1+` | 1 | 0 | 0 to 3 |  | 1 HEATER_REQUEST_LEVEL1, 2 HEATER_REQUEST_LEVEL2, 3 HEATER_REQUEST_LEVEL3, 0 HEATER_REQUEST_OFF |
| UI_rearLeftSeatHeatReq | `46\|2@1+` | 1 | 0 | 0 to 3 |  | 1 HEATER_REQUEST_LEVEL1, 2 HEATER_REQUEST_LEVEL2, 3 HEATER_REQUEST_LEVEL3, 0 HEATER_REQUEST_OFF |
| UI_rearCenterSeatHeatReq | `48\|2@1+` | 1 | 0 | 0 to 3 |  | 1 HEATER_REQUEST_LEVEL1, 2 HEATER_REQUEST_LEVEL2, 3 HEATER_REQUEST_LEVEL3, 0 HEATER_REQUEST_OFF |
| UI_rearRightSeatHeatReq | `50\|2@1+` | 1 | 0 | 0 to 3 |  | 1 HEATER_REQUEST_LEVEL1, 2 HEATER_REQUEST_LEVEL2, 3 HEATER_REQUEST_LEVEL3, 0 HEATER_REQUEST_OFF |
| UI_autoFoldMirrorsOn | `52\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_mirrorDipOnReverse | `53\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_remoteClosureRequest | `54\|2@1+` | 1 | 0 | 0 to 3 |  | 2 UI_REMOTE_CLOSURE_REQUEST_FRONT_TRUNK_MOVE, 0 UI_REMOTE_CLOSURE_REQUEST_IDLE, 1 UI_REMOTE_CLOSURE_REQUEST_REAR_TRUNK_MOVE, 3 UI_REMOTE_CLOSURE_REQUEST_SNA |
| UI_wiperRequest | `56\|3@1+` | 1 | 0 | 0 to 6 |  | 2 WIPER_REQUEST_AUTO, 6 WIPER_REQUEST_FAST_CONTINUOUS, 4 WIPER_REQUEST_FAST_INTERMITTENT, 1 WIPER_REQUEST_OFF, 5 WIPER_REQUEST_SLOW_CONTINUOUS, 3 WIPER_REQUEST_SLOW_INTERMITTENT, 0 WIPER_REQUEST_SNA |
| UI_domeLightSwitch | `59\|2@1+` | 1 | 0 | 0 to 2 |  | 2 DOME_LIGHT_SWITCH_AUTO, 0 DOME_LIGHT_SWITCH_OFF, 1 DOME_LIGHT_SWITCH_ON |
| UI_honkHorn | `61\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_driveStateRequest | `62\|1@1+` | 1 | 0 | 0 to 1 |  | 0 DRIVE_STATE_REQ_IDLE, 1 DRIVE_STATE_REQ_START |
| UI_rearWindowLockout | `63\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x22E (558) ID22EPARK_sdiRear

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| PARK_sdiSensor7RawDistData | `0\|9@1+` | 1 | 0 | 0 to 511 | cm | 0 BLOCKED, 1 NEAR_DETECTION, 500 NO_OBJECT_DETECTED, 511 SNA |
| PARK_sdiSensor8RawDistData | `9\|9@1+` | 1 | 0 | 0 to 511 | cm | 0 BLOCKED, 1 NEAR_DETECTION, 500 NO_OBJECT_DETECTED, 511 SNA |
| PARK_sdiSensor9RawDistData | `18\|9@1+` | 1 | 0 | 0 to 511 | cm | 0 BLOCKED, 1 NEAR_DETECTION, 500 NO_OBJECT_DETECTED, 511 SNA |
| PARK_sdiSensor10RawDistData | `27\|9@1+` | 1 | 0 | 0 to 511 | cm | 0 BLOCKED, 1 NEAR_DETECTION, 500 NO_OBJECT_DETECTED, 511 SNA |
| PARK_sdiSensor11RawDistData | `36\|9@1+` | 1 | 0 | 0 to 511 | cm | 0 BLOCKED, 1 NEAR_DETECTION, 500 NO_OBJECT_DETECTED, 511 SNA |
| PARK_sdiSensor12RawDistData | `45\|9@1+` | 1 | 0 | 0 to 511 | cm | 0 BLOCKED, 1 NEAR_DETECTION, 500 NO_OBJECT_DETECTED, 511 SNA |
| PARK_sdiRearCounter | `54\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| PARK_sdiRearChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x238 (568) ID238UI_driverAssistMapData

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>30 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_mapSpeedLimitDependency | `0\|3@1+` | 1 | 0 | 0 to 7 |  | 6 LANE, 0 NONE, 2 RAIN, 1 SCHOOL, 5 SEASON, 7 SNA, 3 SNOW, 4 TIME |
| UI_roadClass | `3\|3@1+` | 1 | 0 | 0 to 6 |  | 1 CLASS_1_MAJOR, 2 CLASS_2, 3 CLASS_3, 4 CLASS_4, 5 CLASS_5, 6 CLASS_6_MINOR, 0 UNKNOWN_INVALID_SNA |
| UI_inSuperchargerGeofence | `6\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_mapSpeedUnits | `7\|1@1+` | 1 | 0 | 0 to 1 |  | 1 KPH, 0 MPH |
| UI_mapSpeedLimit | `8\|5@1+` | 1 | 0 | 0 to 31 |  | 3 LESS_OR_EQ_10, 21 LESS_OR_EQ_100, 22 LESS_OR_EQ_105, 23 LESS_OR_EQ_110, 24 LESS_OR_EQ_115, 25 LESS_OR_EQ_120, 26 LESS_OR_EQ_130, 27 LESS_OR_EQ_140, ... |
| UI_mapSpeedLimitType | `13\|3@1+` | 1 | 0 | 0 to 7 |  | 2 ADVISORY, 4 BUMPS, 3 DEPENDENT, 1 REGULAR, 7 UNKNOWN_SNA |
| UI_countryCode | `16\|10@1+` | 1 | 0 | 0 to 1023 |  | 1023 SNA, 0 UNKNOWN |
| UI_streetCount | `26\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| UI_gpsRoadMatch | `28\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_navRouteActive | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_parallelAutoparkEnabled | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_perpendicularAutoparkEnabled | `31\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_nextBranchDist | `32\|5@1+` | 10 | 0 | 0 to 300 | m | 31 SNA |
| UI_controlledAccess | `37\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_nextBranchLeftOffRamp | `38\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_nextBranchRightOffRamp | `39\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_rejectLeftLane | `40\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_rejectRightLane | `41\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_rejectHPP | `42\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_rejectNav | `43\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_rejectLeftFreeSpace | `44\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_rejectRightFreeSpace | `45\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_rejectAutosteer | `46\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_rejectHandsOn | `47\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_acceptBottsDots | `48\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_autosteerRestricted | `49\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_pmmEnabled | `50\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_scaEnabled | `51\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_mapDataCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| UI_mapDataChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x239 (569) ID239DAS_lanes

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>13 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_leftLaneExists | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_rightLaneExists | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_virtualLaneWidth | `4\|4@1+` | 0.3125 | 2 | 2 to 6.6875 | m |  |
| DAS_virtualLaneViewRange | `8\|8@1+` | 1 | 0 | 0 to 160 | m |  |
| DAS_virtualLaneC0 | `16\|8@1+` | 0.035 | -3.5 | -3.5 to 3.5 | m |  |
| DAS_virtualLaneC1 | `24\|8@1+` | 0.0016 | -0.2 | -0.2 to 0.2 | rad |  |
| DAS_virtualLaneC2 | `32\|8@1+` | 2e-05 | -0.0025 | -0.0025 to 0.0025 | m-1 |  |
| DAS_virtualLaneC3 | `40\|8@1+` | 2.4e-07 | -3e-05 | -3e-05 to 3e-05 | m-2 |  |
| DAS_leftLineUsage | `48\|2@1+` | 1 | 0 | 0 to 3 |  | 1 AVAILABLE, 3 BLACKLISTED, 2 FUSED, 0 REJECTED_UNAVAILABLE |
| DAS_rightLineUsage | `50\|2@1+` | 1 | 0 | 0 to 3 |  | 1 AVAILABLE, 3 BLACKLISTED, 2 FUSED, 0 REJECTED_UNAVAILABLE |
| DAS_leftFork | `52\|2@1+` | 1 | 0 | 0 to 3 |  | 1 LEFT_FORK_AVAILABLE, 0 LEFT_FORK_NONE, 2 LEFT_FORK_SELECTED, 3 LEFT_FORK_UNAVAILABLE |
| DAS_rightFork | `54\|2@1+` | 1 | 0 | 0 to 3 |  | 1 RIGHT_FORK_AVAILABLE, 0 RIGHT_FORK_NONE, 2 RIGHT_FORK_SELECTED, 3 RIGHT_FORK_UNAVAILABLE |
| DAS_lanesCounter | `60\|4@1+` | 1 | 0 | 0 to 15 |  |  |

</details>

### 0x24A (586) ID24ADAS_visualDebug

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>24 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_autosteerVehiclesUsage | `4\|2@1+` | 1 | 0 | 0 to 3 |  | 1 AVAILABLE, 3 BLACKLISTED, 2 FUSED, 0 REJECTED_UNAVAILABLE |
| DAS_autosteerHPPUsage | `6\|2@1+` | 1 | 0 | 0 to 3 |  | 1 AVAILABLE, 3 BLACKLISTED, 2 FUSED, 0 REJECTED_UNAVAILABLE |
| DAS_autosteerNavigationUsage | `8\|2@1+` | 1 | 0 | 0 to 3 |  | 1 AVAILABLE, 3 BLACKLISTED, 2 FUSED, 0 REJECTED_UNAVAILABLE |
| DAS_autosteerModelUsage | `10\|2@1+` | 1 | 0 | 0 to 3 |  | 1 AVAILABLE, 3 BLACKLISTED, 2 FUSED, 0 REJECTED_UNAVAILABLE |
| DAS_autosteerBottsDotsUsage | `12\|2@1+` | 1 | 0 | 0 to 3 |  | 1 AVAILABLE, 3 BLACKLISTED, 2 FUSED, 0 REJECTED_UNAVAILABLE |
| DAS_offsetSide | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 0 NO_OFFSET, 3 OFFSET_BOTH_OBJECTS, 2 OFFSET_LEFT_OBJECT, 1 OFFSET_RIGHT_OBJECT |
| DAS_roadSurfaceType | `16\|2@1+` | 1 | 0 | 0 to 2 |  | 2 ROAD_SURFACE_ENHANCED, 1 ROAD_SURFACE_NORMAL, 0 ROAD_SURFACE_SNA |
| DAS_autosteerHealthAnomalyLevel | `18\|3@1+` | 1 | 0 | 0 to 7 |  |  |
| DAS_autosteerHealthState | `21\|3@1+` | 1 | 0 | 0 to 5 |  | 4 HEALTH_ABORTING, 2 HEALTH_DEGRADED, 5 HEALTH_FAULT, 1 HEALTH_NOMINAL, 3 HEALTH_SEVERELY_DEGRADED, 0 HEALTH_UNAVAILABLE |
| DAS_lastLinePreferenceReason | `24\|4@1+` | 1 | 0 | 0 to 15 |  | 1 AGREEMENT_WITH_NEIGHBOR_LANES, 4 AVOID_ONCOMING_LANES, 5 COUNTRY_DRIVING_SIDE, 3 NAVIGATION_BRANCH, 2 NEIGHBOR_LANE_PROBABILIY, 15 NONE, 0 OTHER_LANE_DISAGREES_WITH_MODEL |
| DAS_plannerState | `28\|4@1+` | 1 | 0 | 0 to 7 |  | 0 TP_EXTSTATE_DISABLED, 2 TP_EXTSTATE_FOLLOW, 7 TP_EXTSTATE_LANECHANGE_ABORT, 4 TP_EXTSTATE_LANECHANGE_IN_PROGRESS, 3 TP_EXTSTATE_LANECHANGE_REQUESTED, 6 TP_EXTSTATE_LANECHANGE_WAIT_FOR_FWD_OBSTACLE, 5 TP_EXTSTATE_LANECHANGE_WAIT_FOR_SIDE_OBSTACLE, 1 TP_EXTSTATE_VL |
| DAS_lastAutosteerAbortReason | `32\|6@1+` | 1 | 0 | 0 to 34 |  | 29 UI_ABORT_REASON_ACC_CANCEL, 32 UI_ABORT_REASON_AEB, 14 UI_ABORT_REASON_APP_ME_STATE_NOT_VISION, 30 UI_ABORT_REASON_CAMERA_FAILSAFES, 16 UI_ABORT_REASON_CAM_MSG_MIA, 17 UI_ABORT_REASON_CAM_WATCHDOG, 23 UI_ABORT_REASON_CID_SWITCH_DISABLED, 21 UI_ABORT_REASON_COMPONENT_MIA, ... |
| DAS_devAppInterfaceEnabled | `38\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_navAvailable | `39\|1@1+` | 1 | 0 | 0 to 1 |  | 1 DAS_NAV_AVAILABLE, 0 DAS_NAV_UNAVAILABLE |
| DAS_navDistance | `40\|8@1+` | 100 | 0 | 0 to 25500 | km |  |
| DAS_accSmartSpeedActive | `48\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_accSmartSpeedState | `49\|3@1+` | 1 | 0 | 0 to 7 |  | 2 ACTIVE_INTEGRATING, 1 ACTIVE_OFFRAMP, 3 ACTIVE_ONRAMP, 0 NOT_ACTIVE, 5 OFFRAMP_DELAY, 4 SET_SPEED_SET_REQUESTED, 7 SNA |
| DAS_ulcInProgress | `52\|1@1+` | 1 | 0 | 0 to 1 |  | 1 ULC_ACTIVE, 0 ULC_INACTIVE |
| DAS_behaviorType | `56\|2@1+` | 1 | 0 | 0 to 3 |  | 0 DAS_BEHAVIOR_INVALID, 1 DAS_BEHAVIOR_IN_LANE, 2 DAS_BEHAVIOR_LANE_CHANGE_LEFT, 3 DAS_BEHAVIOR_LANE_CHANGE_RIGHT |
| DAS_ulcType | `58\|2@1+` | 1 | 0 | 0 to 2 |  | 1 ULC_TYPE_NAV, 0 ULC_TYPE_NONE, 2 ULC_TYPE_SPEED |
| DAS_rearVehDetectedThisCycle | `60\|1@1+` | 1 | 0 | 0 to 1 |  | 1 VEHICLE_DETECTED, 0 VEHICLE_NOT_DETECTED |
| DAS_rearLeftVehDetectedCurrent | `61\|1@1+` | 1 | 0 | 0 to 1 |  | 1 VEHICLE_DETECTED, 0 VEHICLE_NOT_DETECTED |
| DAS_rearRightVehDetectedTrip | `62\|1@1+` | 1 | 0 | 0 to 1 |  | 1 VEHICLE_DETECTED, 0 VEHICLE_NOT_DETECTED |
| DAS_rearLeftVehDetectedTrip | `63\|1@1+` | 1 | 0 | 0 to 1 |  | 1 VEHICLE_DETECTED, 0 VEHICLE_NOT_DETECTED |

</details>

### 0x25B (603) ID25BAPP_environment

1 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| APP_environmentRainy | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| APP_environmentSnowy | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x2B9 (697) ID2B9DAS_control

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>9 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_setSpeed | `0\|12@1+` | 0.1 | 0 | 0 to 409.4 | kph | 4095 SNA |
| DAS_accState | `12\|4@1+` | 1 | 0 | 0 to 15 |  | 1 ACC_CANCEL_CAMERA_BLIND, 0 ACC_CANCEL_GENERIC, 13 ACC_CANCEL_GENERIC_SILENT, 14 ACC_CANCEL_OUT_OF_CALIBRATION, 12 ACC_CANCEL_PATH_NOT_CLEAR, 2 ACC_CANCEL_RADAR_BLIND, 3 ACC_HOLD, 4 ACC_ON, ... |
| DAS_aebEvent | `16\|2@1+` | 1 | 0 | 0 to 3 |  | 1 AEB_ACTIVE, 2 AEB_FAULT, 0 AEB_NOT_ACTIVE, 3 AEB_SNA |
| DAS_jerkMin | `18\|9@1+` | 0.03 | -15.232 | -15.232 to 0.098 | m/s^3 | 511 SNA |
| DAS_jerkMax | `27\|8@1+` | 0.059 | 0 | 0 to 15.045 | m/s^3 | 255 SNA |
| DAS_accelMin | `35\|9@1+` | 0.04 | -15 | -15 to 5.44 | m/s^2 | 511 SNA |
| DAS_accelMax | `44\|9@1+` | 0.04 | -15 | -15 to 5.44 | m/s^2 | 511 SNA |
| DAS_controlCounter | `53\|3@1+` | 1 | 0 | 0 to 7 |  |  |
| DAS_controlChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x2D3 (723) ID2D3UI_solarData

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_solarAzimuthAngle | `0\|16@1-` | 1 | 0 | -32767 to 32767 | deg | 32768 SNA |
| UI_solarAzimuthAngleCarRef | `16\|9@1-` | 1 | 0 | -256 to 254 | deg | 255 SNA |
| UI_isSunUp | `25\|2@1+` | 1 | 0 | 0 to 3 |  | 0 SUN_DOWN, 3 SUN_SNA, 1 SUN_UP |
| UI_solarElevationAngle | `32\|8@1-` | 1 | 0 | -128 to 126 | deg | 127 SNA |
| UI_screenPCBTemperature | `40\|8@1-` | 0.5 | 40 | -20 to 100 | C |  |
| UI_minsToSunset | `48\|8@1+` | 10 | 0 | 0 to 2550 | min |  |
| UI_minsToSunrise | `56\|8@1+` | 10 | 0 | 0 to 2550 | min |  |

</details>

### 0x309 (777) ID309DAS_object

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>57 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_objectId | `0\|3@1+` | 1 | 0 | 0 to 5 |  | selects which signals the frame carries; 3 CUTIN_VEHICLE, 0 LEAD_VEHICLES, 1 LEFT_VEHICLES, 2 RIGHT_VEHICLES, 4 ROAD_SIGN, 5 VEHICLE_HEADINGS |
| DAS_cutinVehType | `3\|3@1+` | 1 | 0 | 0 to 5 |  | only when DAS_objectId = 3; 4 BICYCLE, 2 CAR, 3 MOTORCYCLE, 5 PEDESTRIAN, 1 TRUCK, 0 UNKNOWN |
| DAS_leadVehType | `3\|3@1+` | 1 | 0 | 0 to 6 |  | only when DAS_objectId = 0; 4 BICYCLE, 2 CAR, 6 IPSO, 3 MOTORCYCLE, 5 PEDESTRIAN, 1 TRUCK, 0 UNKNOWN |
| DAS_leftVehType | `3\|3@1+` | 1 | 0 | 0 to 5 |  | only when DAS_objectId = 1; 4 BICYCLE, 2 CAR, 3 MOTORCYCLE, 5 PEDESTRIAN, 1 TRUCK, 0 UNKNOWN |
| DAS_rightVehType | `3\|3@1+` | 1 | 0 | 0 to 5 |  | only when DAS_objectId = 2; 4 BICYCLE, 2 CAR, 3 MOTORCYCLE, 5 PEDESTRIAN, 1 TRUCK, 0 UNKNOWN |
| DAS_roadSignColor | `3\|3@1+` | 1 | 0 | 0 to 4 |  | only when DAS_objectId = 4; 3 GREEN, 0 NONE, 1 RED, 4 RED_YELLOW, 2 YELLOW |
| DAS_roadSignId | `6\|8@1+` | 1 | 0 | 0 to 255 |  | only when DAS_objectId = 4; 255 SNA, 0 STOP_SIGN, 1 TRAFFIC_LIGHT |
| DAS_cutinVehRelevantForControl | `7\|1@1+` | 1 | 0 | 0 to 1 |  | only when DAS_objectId = 3 |
| DAS_leadVehRelevantForControl | `7\|1@1+` | 1 | 0 | 0 to 1 |  | only when DAS_objectId = 0 |
| DAS_leftVehRelevantForControl | `7\|1@1+` | 1 | 0 | 0 to 1 |  | only when DAS_objectId = 1 |
| DAS_rightVehRelevantForControl | `7\|1@1+` | 1 | 0 | 0 to 1 |  | only when DAS_objectId = 2 |
| DAS_cutinVehDx | `8\|8@1+` | 0.5 | 0 | 0 to 127 | m | only when DAS_objectId = 3; 255 SNA |
| DAS_leadVehDx | `8\|8@1+` | 0.5 | 0 | 0 to 127 | m | only when DAS_objectId = 0; 255 SNA |
| DAS_leadVehHeading | `8\|8@1+` | 0.0245437 | -3.14159 | -3.14159 to 3.09251 | rad | only when DAS_objectId = 5; 255 SNA |
| DAS_leftVehDx | `8\|8@1+` | 0.5 | 0 | 0 to 127 | m | only when DAS_objectId = 1; 255 SNA |
| DAS_rightVehDx | `8\|8@1+` | 0.5 | 0 | 0 to 127 | m | only when DAS_objectId = 2; 255 SNA |
| DAS_roadSignStopLineDist | `14\|10@1+` | 0.2 | -20 | -20 to 184.4 | m | only when DAS_objectId = 4; 1023 SNA |
| DAS_cutinVehVxRel | `16\|4@1+` | 4 | -30 | -30 to 26 | m/s | only when DAS_objectId = 3; 15 SNA |
| DAS_leadVeh2Heading | `16\|8@1+` | 0.0245437 | -3.14159 | -3.14159 to 3.09251 | rad | only when DAS_objectId = 5; 255 SNA |
| DAS_leadVehVxRel | `16\|4@1+` | 4 | -30 | -30 to 26 | m/s | only when DAS_objectId = 0; 15 SNA |
| DAS_leftVehVxRel | `16\|4@1+` | 4 | -30 | -30 to 26 | m/s | only when DAS_objectId = 1; 15 SNA |
| DAS_rightVehVxRel | `16\|4@1+` | 4 | -30 | -30 to 26 | m/s | only when DAS_objectId = 2; 15 SNA |
| DAS_cutinVehDy | `20\|7@1+` | 0.35 | -22.05 | -22.05 to 22.4 | m | only when DAS_objectId = 3 |
| DAS_leadVehDy | `20\|7@1+` | 0.35 | -22.05 | -22.05 to 22.4 | m | only when DAS_objectId = 0 |
| DAS_leftVehDy | `20\|7@1+` | 0.35 | -22.05 | -22.05 to 22.4 | m | only when DAS_objectId = 1 |
| DAS_rightVehDy | `20\|7@1+` | 0.35 | -22.05 | -22.05 to 22.4 | m | only when DAS_objectId = 2 |
| DAS_leftVehHeading | `24\|8@1+` | 0.0245437 | -3.14159 | -3.14159 to 3.09251 | rad | only when DAS_objectId = 5; 255 SNA |
| DAS_roadSignControlActive | `24\|1@1+` | 1 | 0 | 0 to 1 |  | only when DAS_objectId = 4 |
| DAS_roadSignSource | `25\|2@1+` | 1 | 0 | 0 to 2 |  | only when DAS_objectId = 4; 1 NAV, 0 NONE, 2 VISION |
| DAS_cutinVehId | `27\|7@1+` | 1 | 0 | 0 to 127 |  | only when DAS_objectId = 3; 127 SNA |
| DAS_leadVehId | `27\|7@1+` | 1 | 0 | 0 to 127 |  | only when DAS_objectId = 0; 127 SNA |
| DAS_leftVehId | `27\|7@1+` | 1 | 0 | 0 to 127 |  | only when DAS_objectId = 1; 127 SNA |
| DAS_rightVehId | `27\|7@1+` | 1 | 0 | 0 to 127 |  | only when DAS_objectId = 2; 127 SNA |
| DAS_roadSignArrow | `27\|3@1+` | 1 | 0 | 0 to 4 |  | only when DAS_objectId = 4; 0 CIRCLE, 1 LEFT, 2 RIGHT, 3 STRAIGHT, 4 UNKNOWN |
| DAS_roadSignOrientation | `30\|2@1+` | 1 | 0 | 0 to 2 |  | only when DAS_objectId = 4; 2 HORIZONTAL_3_LIGHT, 0 UNKNOWN, 1 VERTICAL_3_LIGHT |
| DAS_leftVeh2Heading | `32\|8@1+` | 0.0245437 | -3.14159 | -3.14159 to 3.09251 | rad | only when DAS_objectId = 5; 255 SNA |
| DAS_leadVeh2Type | `34\|3@1+` | 1 | 0 | 0 to 5 |  | only when DAS_objectId = 0; 4 BICYCLE, 2 CAR, 3 MOTORCYCLE, 5 PEDESTRIAN, 1 TRUCK, 0 UNKNOWN |
| DAS_leftVeh2Type | `34\|3@1+` | 1 | 0 | 0 to 5 |  | only when DAS_objectId = 1; 4 BICYCLE, 2 CAR, 3 MOTORCYCLE, 5 PEDESTRIAN, 1 TRUCK, 0 UNKNOWN |
| DAS_rightVeh2Type | `34\|3@1+` | 1 | 0 | 0 to 5 |  | only when DAS_objectId = 2; 4 BICYCLE, 2 CAR, 3 MOTORCYCLE, 5 PEDESTRIAN, 1 TRUCK, 0 UNKNOWN |
| DAS_leadVeh2RelevantForControl | `38\|1@1+` | 1 | 0 | 0 to 1 |  | only when DAS_objectId = 0 |
| DAS_leftVeh2RelevantForControl | `38\|1@1+` | 1 | 0 | 0 to 1 |  | only when DAS_objectId = 1 |
| DAS_rightVeh2RelevantForControl | `38\|1@1+` | 1 | 0 | 0 to 1 |  | only when DAS_objectId = 2 |
| DAS_leadVeh2Dx | `39\|8@1+` | 0.5 | 0 | 0 to 127 | m | only when DAS_objectId = 0; 255 SNA |
| DAS_leftVeh2Dx | `39\|8@1+` | 0.5 | 0 | 0 to 127 | m | only when DAS_objectId = 1; 255 SNA |
| DAS_rightVeh2Dx | `39\|8@1+` | 0.5 | 0 | 0 to 127 | m | only when DAS_objectId = 2; 255 SNA |
| DAS_rightVehHeading | `40\|8@1+` | 0.0245437 | -3.14159 | -3.14159 to 3.09251 | rad | only when DAS_objectId = 5; 255 SNA |
| DAS_leadVeh2VxRel | `47\|4@1+` | 4 | -30 | -30 to 26 | m/s | only when DAS_objectId = 0; 15 SNA |
| DAS_leftVeh2VxRel | `47\|4@1+` | 4 | -30 | -30 to 26 | m/s | only when DAS_objectId = 1; 15 SNA |
| DAS_rightVeh2VxRel | `47\|4@1+` | 4 | -30 | -30 to 26 | m/s | only when DAS_objectId = 2; 15 SNA |
| DAS_rightVeh2Heading | `48\|8@1+` | 0.0245437 | -3.14159 | -3.14159 to 3.09251 | rad | only when DAS_objectId = 5; 255 SNA |
| DAS_leadVeh2Dy | `51\|7@1+` | 0.35 | -22.05 | -22.05 to 22.4 | m | only when DAS_objectId = 0 |
| DAS_leftVeh2Dy | `51\|7@1+` | 0.35 | -22.05 | -22.05 to 22.4 | m | only when DAS_objectId = 1 |
| DAS_rightVeh2Dy | `51\|7@1+` | 0.35 | -22.05 | -22.05 to 22.4 | m | only when DAS_objectId = 2 |
| DAS_cutinVehHeading | `56\|8@1+` | 0.0245437 | -3.14159 | -3.14159 to 3.09251 | rad | only when DAS_objectId = 5; 255 SNA |
| DAS_leadVeh2Id | `58\|6@1+` | 1 | 0 | 0 to 63 |  | only when DAS_objectId = 0; 0 SNA |
| DAS_leftVeh2Id | `58\|6@1+` | 1 | 0 | 0 to 63 |  | only when DAS_objectId = 1; 0 SNA |
| DAS_rightVeh2Id | `58\|6@1+` | 1 | 0 | 0 to 63 |  | only when DAS_objectId = 2; 0 SNA |

</details>

### 0x389 (905) ID389DAS_status2

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>18 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_accSpeedLimit | `0\|10@1+` | 0.2 | 0 | 0 to 204.6 | mph | 0 NONE, 1023 SNA |
| DAS_pmmObstacleSeverity | `10\|3@1+` | 1 | 0 | 0 to 7 |  | 6 PMM_ACCEL_LIMIT, 3 PMM_BRAKE_REQUEST, 5 PMM_CRASH_FRONT, 4 PMM_CRASH_REAR, 2 PMM_IMMINENT_FRONT, 1 PMM_IMMINENT_REAR, 0 PMM_NONE, 7 PMM_SNA |
| DAS_pmmLoggingRequest | `13\|1@1+` | 1 | 0 | 0 to 1 |  | 0 FALSE, 1 TRUE |
| DAS_activationFailureStatus | `14\|2@1+` | 1 | 0 | 0 to 2 |  | 1 LC_ACTIVATION_FAILED_1, 2 LC_ACTIVATION_FAILED_2, 0 LC_ACTIVATION_IDLE |
| DAS_pmmUltrasonicsFaultReason | `16\|3@1+` | 1 | 0 | 0 to 4 |  | 3 PMM_ULTRASONICS_BLOCKED_BOTH, 1 PMM_ULTRASONICS_BLOCKED_FRONT, 2 PMM_ULTRASONICS_BLOCKED_REAR, 4 PMM_ULTRASONICS_INVALID_MIA, 0 PMM_ULTRASONICS_NO_FAULT |
| DAS_pmmRadarFaultReason | `19\|2@1+` | 1 | 0 | 0 to 2 |  | 1 PMM_RADAR_BLOCKED_FRONT, 2 PMM_RADAR_INVALID_MIA, 0 PMM_RADAR_NO_FAULT |
| DAS_pmmSysFaultReason | `21\|3@1+` | 1 | 0 | 0 to 7 |  | 7 PMM_FAULT_BRAKE_PEDAL_INHIBIT, 1 PMM_FAULT_DAS_DISABLED, 5 PMM_FAULT_DISABLED_BY_USER, 3 PMM_FAULT_DI_FAULT, 0 PMM_FAULT_NONE, 6 PMM_FAULT_ROAD_TYPE, 2 PMM_FAULT_SPEED, 4 PMM_FAULT_STEERING_ANGLE_RATE |
| DAS_pmmCameraFaultReason | `24\|2@1+` | 1 | 0 | 0 to 2 |  | 1 PMM_CAMERA_BLOCKED_FRONT, 2 PMM_CAMERA_INVALID_MIA, 0 PMM_CAMERA_NO_FAULT |
| DAS_ACC_report | `26\|5@1+` | 1 | 0 | 0 to 24 |  | 24 ACC_REPORT_BEHAVIOR_REPORT, 23 ACC_REPORT_CAMERA_ONLY, 21 ACC_REPORT_CIPV_CUTTING_OUT, 10 ACC_REPORT_CSA, 18 ACC_REPORT_FLEET_SPEEDS, 13 ACC_REPORT_LC_EXTERNAL_STATE_ABORTED, 12 ACC_REPORT_LC_EXTERNAL_STATE_ABORTING, 14 ACC_REPORT_LC_EXTERNAL_STATE_ACTIVE_RESTRICTED, ... |
| DAS_relaxCruiseLimits | `31\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_csaState | `32\|2@1+` | 1 | 0 | 0 to 3 |  | 1 CSA_EXTERNAL_STATE_AVAILABLE, 2 CSA_EXTERNAL_STATE_ENABLE, 3 CSA_EXTERNAL_STATE_HOLD, 0 CSA_EXTERNAL_STATE_UNAVAILABLE |
| DAS_radarTelemetry | `34\|2@1+` | 1 | 0 | 0 to 2 |  | 0 RADAR_TELEMETRY_IDLE, 1 RADAR_TELEMETRY_NORMAL, 2 RADAR_TELEMETRY_URGENT |
| DAS_robState | `36\|2@1+` | 1 | 0 | 0 to 3 |  | 2 ROB_STATE_ACTIVE, 0 ROB_STATE_INHIBITED, 3 ROB_STATE_MAPLESS, 1 ROB_STATE_MEASURE |
| DAS_driverInteractionLevel | `38\|2@1+` | 1 | 0 | 0 to 2 |  | 2 CONTINUED_DRIVER_NOT_INTERACTING, 0 DRIVER_INTERACTING, 1 DRIVER_NOT_INTERACTING |
| DAS_ppOffsetDesiredRamp | `40\|8@1+` | 0.01 | -1.28 | -1.28 to 1.27 | m | 128 PP_NO_OFFSET |
| DAS_longCollisionWarning | `48\|4@1+` | 1 | 0 | 0 to 15 |  | 3 FCM_LONG_COLLISION_WARNING_IPSO, 0 FCM_LONG_COLLISION_WARNING_NONE, 2 FCM_LONG_COLLISION_WARNING_PEDESTRIAN, 15 FCM_LONG_COLLISION_WARNING_SNA, 4 FCM_LONG_COLLISION_WARNING_STOPSIGN_STOPLINE, 5 FCM_LONG_COLLISION_WARNING_TFL_STOPLINE, 6 FCM_LONG_COLLISION_WARNING_VEHICLE_CIPV, 12 FCM_LONG_COLLISION_WARNING_VEHICLE_CIPV2, ... |
| DAS_status2Counter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DAS_status2Checksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x399 (921) ID399DAS_status

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>26 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_autopilotState | `0\|4@1+` | 1 | 0 | 0 to 15 |  | 9 ABORTED, 8 ABORTING, 5 ACTIVE_NAV, 3 ACTIVE_NOMINAL, 4 ACTIVE_RESTRICTED, 2 AVAILABLE, 0 DISABLED, 14 FAULT, ... |
| DAS_blindSpotRearLeft | `4\|2@1+` | 1 | 0 | 0 to 3 |  | 0 NO_WARNING, 3 SNA, 1 WARNING_LEVEL_1, 2 WARNING_LEVEL_2 |
| DAS_blindSpotRearRight | `6\|2@1+` | 1 | 0 | 0 to 3 |  | 0 NO_WARNING, 3 SNA, 1 WARNING_LEVEL_1, 2 WARNING_LEVEL_2 |
| DAS_fusedSpeedLimit | `8\|5@1+` | 5 | 0 | 0 to 150 | kph/mph | 31 NONE, 0 UNKNOWN_SNA |
| DAS_suppressSpeedWarning | `13\|1@1+` | 1 | 0 | 0 to 1 |  | 0 Do_Not_Suppress, 1 Suppress_Speed_Warning |
| DAS_summonObstacle | `14\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_summonClearedGate | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_visionOnlySpeedLimit | `16\|5@1+` | 5 | 0 | 0 to 150 | kph/mph | 31 NONE, 0 UNKNOWN_SNA |
| DAS_heaterState | `21\|1@1+` | 1 | 0 | 0 to 1 |  | 0 HEATER_OFF_SNA, 1 HEATER_ON |
| DAS_forwardCollisionWarning | `22\|2@1+` | 1 | 0 | 0 to 3 |  | 1 FORWARD_COLLISION_WARNING, 0 NONE, 3 SNA |
| DAS_autoparkReady | `24\|1@1+` | 1 | 0 | 0 to 1 |  | 1 AUTOPARK_READY, 0 AUTOPARK_UNAVAILABLE |
| DAS_autoParked | `25\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_autoparkWaitingForBrake | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_summonFwdLeashReached | `27\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_summonRvsLeashReached | `28\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_lssState | `29\|3@1+` | 1 | 0 | 0 to 7 |  | 6 LSS_STATE_ABORT, 5 LSS_STATE_BLINDSPOT, 3 LSS_STATE_ELK, 0 LSS_STATE_FAULT, 1 LSS_STATE_LDW, 2 LSS_STATE_LKA, 4 LSS_STATE_MONITOR, 7 LSS_STATE_OFF |
| DAS_sideCollisionAvoid | `32\|2@1+` | 1 | 0 | 0 to 3 |  | 1 AVOID_LEFT, 2 AVOID_RIGHT, 0 NONE, 3 SNA |
| DAS_sideCollisionWarning | `34\|2@1+` | 1 | 0 | 0 to 3 |  | 0 NONE, 1 WARN_LEFT, 3 WARN_LEFT_RIGHT, 2 WARN_RIGHT |
| DAS_sideCollisionInhibit | `36\|1@1+` | 1 | 0 | 0 to 1 |  | 1 INHIBIT, 0 NO_INHIBIT |
| DAS_laneDepartureWarning | `37\|3@1+` | 1 | 0 | 0 to 5 |  | 1 LEFT_WARNING, 3 LEFT_WARNING_SEVERE, 0 NONE, 2 RIGHT_WARNING, 4 RIGHT_WARNING_SEVERE, 5 SNA |
| DAS_fleetSpeedState | `40\|2@1+` | 1 | 0 | 0 to 3 |  | 2 FLEETSPEED_ACTIVE, 1 FLEETSPEED_AVAILABLE, 3 FLEETSPEED_HOLD, 0 FLEETSPEED_UNAVAILABLE |
| DAS_autopilotHandsOnState | `42\|4@1+` | 1 | 0 | 0 to 15 |  | 0 LC_HANDS_ON_NOT_REQD, 4 LC_HANDS_ON_REQD_CHIME_1, 5 LC_HANDS_ON_REQD_CHIME_2, 1 LC_HANDS_ON_REQD_DETECTED, 9 LC_HANDS_ON_REQD_ESCALATED_CHIME_1, 10 LC_HANDS_ON_REQD_ESCALATED_CHIME_2, 2 LC_HANDS_ON_REQD_NOT_DETECTED, 6 LC_HANDS_ON_REQD_SLOWING, ... |
| DAS_autoLaneChangeState | `46\|5@1+` | 1 | 0 | 0 to 31 |  | 19 ALC_ABORT_BLINKER_TURNED_OFF, 18 ALC_ABORT_LC_HEALTH_BAD, 30 ALC_ABORT_MISSION_PLAN_INVALID, 20 ALC_ABORT_OTHER_REASON, 17 ALC_ABORT_POOR_VIEW_RANGE, 15 ALC_ABORT_SIDE_OBSTACLE_PRESENT_L, 16 ALC_ABORT_SIDE_OBSTACLE_PRESENT_R, 29 ALC_ABORT_TIMEOUT, ... |
| DAS_summonAvailable | `51\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_statusCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DAS_statusChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x3D9 (985) ID3D9UI_gpsVehicleSpeed

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>11 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_gpsHDOP | `0\|8@1+` | 0.1 | 0 | 0 to 25.5 |  |  |
| UI_gpsVehicleHeading | `8\|16@1+` | 0.0078125 | 0 | 0 to 511.992 | deg | GPS Heading |
| UI_gpsVehicleSpeed | `24\|16@1+` | 0.00390625 | 0 | 0 to 250.996 | kph | GPS Speed |
| UI_userSpeedOffset | `40\|6@1+` | 1 | -30 | -30 to 33 | kph/mph |  |
| UI_mapSpeedLimitUnits | `46\|1@1+` | 1 | 0 | 0 to 1 |  | 1 KPH, 0 MPH |
| UI_userSpeedOffsetUnits | `47\|1@1+` | 1 | 0 | 0 to 1 |  | 1 KPH, 0 MPH |
| UI_mppSpeedLimit | `48\|5@1+` | 5 | 0 | 0 to 155 | kph/mph |  |
| UI_gpsNmeaMIA | `53\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_gpsAntennaDisconnected | `54\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_conditionalLimitActive | `55\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_conditionalSpeedLimit | `56\|5@1+` | 5 | 0 | 0 to 155 | kph/mph | 31 SNA |

</details>

### 0x3E9 (1001) ID3E9DAS_bodyControls

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>14 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_headlightRequest | `0\|2@1+` | 1 | 0 | 0 to 3 |  | 3 DAS_HEADLIGHT_REQUEST_INVALID, 0 DAS_HEADLIGHT_REQUEST_OFF, 1 DAS_HEADLIGHT_REQUEST_ON |
| DAS_hazardLightRequest | `2\|2@1+` | 1 | 0 | 0 to 3 |  | 0 DAS_REQUEST_HAZARDS_OFF, 1 DAS_REQUEST_HAZARDS_ON, 3 DAS_REQUEST_HAZARDS_SNA, 2 DAS_REQUEST_HAZARDS_UNUSED |
| DAS_wiperSpeed | `4\|4@1+` | 1 | 0 | 0 to 15 |  | 1 DAS_WIPER_SPEED_1, 10 DAS_WIPER_SPEED_10, 11 DAS_WIPER_SPEED_11, 12 DAS_WIPER_SPEED_12, 13 DAS_WIPER_SPEED_13, 14 DAS_WIPER_SPEED_14, 2 DAS_WIPER_SPEED_2, 3 DAS_WIPER_SPEED_3, ... |
| DAS_turnIndicatorRequest | `8\|3@1+` | 1 | 0 | 0 to 4 |  | 3 DAS_TURN_INDICATOR_CANCEL, 4 DAS_TURN_INDICATOR_DEFER, 1 DAS_TURN_INDICATOR_LEFT, 0 DAS_TURN_INDICATOR_NONE, 2 DAS_TURN_INDICATOR_RIGHT |
| DAS_highLowBeamDecision | `11\|2@1+` | 1 | 0 | 0 to 3 |  | 1 DAS_HIGH_BEAM_OFF, 2 DAS_HIGH_BEAM_ON, 3 DAS_HIGH_BEAM_SNA, 0 DAS_HIGH_BEAM_UNDECIDED |
| DAS_heaterRequest | `13\|2@1+` | 1 | 0 | 0 to 2 |  | 1 DAS_HEATER_OFF, 2 DAS_HEATER_ON, 0 DAS_HEATER_SNA |
| DAS_highLowBeamOffReason | `15\|3@1+` | 1 | 0 | 0 to 5 |  | 3 HIGH_BEAM_OFF_REASON_AMBIENT_LIGHT, 4 HIGH_BEAM_OFF_REASON_HEAD_LIGHT, 2 HIGH_BEAM_OFF_REASON_MOVING_RADAR_TARGET, 1 HIGH_BEAM_OFF_REASON_MOVING_VISION_TARGET, 5 HIGH_BEAM_OFF_REASON_SNA, 0 HIGH_BEAM_ON |
| DAS_turnIndicatorRequestReason | `18\|4@1+` | 1 | 0 | 0 to 12 |  | 8 DAS_ACTIVE_COMMANDED_LANE_CHANGE, 3 DAS_ACTIVE_FORK, 9 DAS_ACTIVE_INTERSECTION, 6 DAS_ACTIVE_MERGE, 1 DAS_ACTIVE_NAV_LANE_CHANGE, 2 DAS_ACTIVE_SPEED_LANE_CHANGE, 11 DAS_ACTIVE_SUMMMON, 5 DAS_CANCEL_FORK, ... |
| DAS_dynamicBrakeLightRequest | `22\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_radarHeaterRequest | `23\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_ahlbOverride | `24\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_mirrorFoldRequest | `25\|2@1+` | 1 | 0 |  |  | 0 NONE, 1 FOLD, 2 UNFOLD, 3 SNA |
| DAS_bodyControlsCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DAS_bodyControlsChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x3F3 (1011) ID3F3UI_odo

3 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>1 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_odometer | `0\|24@1+` | 0.1 | 0 | 0 to 1677720 | km | 16777215 SNA; UI Odometer |

</details>

### 0x3F8 (1016) ID3F8UI_driverAssistControl

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>42 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_autopilotControlRequest | `0\|1@1+` | 1 | 0 | 0 to 1 |  | 0 LEGACY_LAT_CTRL, 1 NEXT_GEN_CTRL |
| UI_ulcStalkConfirm | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_summonHeartbeat | `2\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| UI_curvSpeedAdaptDisable | `4\|1@1+` | 1 | 0 | 0 to 1 |  | 1 CSA_OFF, 0 CSA_ON |
| UI_dasDeveloper | `5\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_enableVinAssociation | `6\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_lssLkaEnabled | `7\|1@1+` | 1 | 0 | 0 to 1 |  | 0 LKA_OFF, 1 LKA_ON |
| UI_lssLdwEnabled | `8\|1@1+` | 1 | 0 | 0 to 1 |  | 0 LDW_OFF, 1 LDW_ON |
| UI_coastToCoast | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_autoSummonEnable | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_exceptionListEnable | `11\|1@1+` | 1 | 0 | 0 to 1 |  | 0 EXCEPTION_LIST_OFF, 1 EXCEPTION_LIST_ON |
| UI_roadCheckDisable | `12\|1@1+` | 1 | 0 | 0 to 1 |  | 1 RC_OFF, 0 RC_ON |
| UI_driveOnMapsEnable | `13\|1@1+` | 1 | 0 | 0 to 1 |  | 0 DOM_OFF, 1 DOM_ON |
| UI_handsOnRequirementDisable | `14\|1@1+` | 1 | 0 | 0 to 1 |  | 1 HANDS_ON_REQ_OFF, 0 HANDS_ON_REQ_ON |
| UI_ulcOffHighway | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_fuseLanesDisable | `16\|1@1+` | 1 | 0 | 0 to 1 |  | 1 FUSE_LANES_OFF, 0 FUSE_LANES_ON |
| UI_fuseHPPDisable | `17\|1@1+` | 1 | 0 | 0 to 1 |  | 1 FUSE_HPP_OFF, 0 FUSE_HPP_ON |
| UI_fuseVehiclesDisable | `18\|1@1+` | 1 | 0 | 0 to 1 |  | 1 FUSE_VEH_OFF, 0 FUSE_VEH_ON |
| UI_visionSpeedType | `20\|2@1+` | 1 | 0 | 0 to 3 |  | 0 VISION_SPEED_DISABLED, 1 VISION_SPEED_ONE_SECOND, 3 VISION_SPEED_OPTIMIZED, 2 VISION_SPEED_TWO_SECOND |
| UI_curvatureDatabaseOnly | `22\|1@1+` | 1 | 0 | 0 to 1 |  | 0 OFF, 1 ON |
| UI_lssElkEnabled | `23\|1@1+` | 1 | 0 | 0 to 1 |  | 0 ELK_OFF, 1 ELK_ON |
| UI_summonExitType | `24\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 0 STRAIGHT, 2 TURN_LEFT, 1 TURN_RIGHT |
| UI_summonEntryType | `26\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 0 STRAIGHT, 2 TURN_LEFT, 1 TURN_RIGHT |
| UI_selfParkRequest | `28\|4@1+` | 1 | 0 | 0 to 15 |  | 3 ABORT, 9 AUTO_SUMMON_CANCEL, 7 AUTO_SUMMON_FORWARD, 10 AUTO_SUMMON_PRIMED, 8 AUTO_SUMMON_REVERSE, 0 NONE, 5 PAUSE, 4 PRIME, ... |
| UI_summonReverseDist | `32\|6@1+` | 1 | 0 | 0 to 63 |  | 63 SNA |
| UI_undertakeAssistEnable | `38\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_adaptiveSetSpeedEnable | `39\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_drivingSide | `40\|2@1+` | 1 | 0 | 0 to 2 |  | 0 DRIVING_SIDE_LEFT, 1 DRIVING_SIDE_RIGHT, 2 DRIVING_SIDE_UNKNOWN |
| UI_enableClipTelemetry | `42\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_enableTripTelemetry | `43\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_enableRoadSegmentTelemetry | `44\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_accFollowDistanceSetting | `45\|3@1+` | 1 | 0 | 0 to 7 |  | 0 DISTANCE_SETTING_1, 1 DISTANCE_SETTING_2, 2 DISTANCE_SETTING_3, 3 DISTANCE_SETTING_4, 4 DISTANCE_SETTING_5, 5 DISTANCE_SETTING_6, 6 DISTANCE_SETTING_7, 7 DISTANCE_SETTING_SNA |
| UI_hasDriveOnNav | `48\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_followNavRouteEnable | `49\|1@1+` | 1 | 0 | 0 to 1 |  | 0 NAV_ROUTE_OFF, 1 NAV_ROUTE_ON |
| UI_ulcSpeedConfig | `50\|2@1+` | 1 | 0 | 0 to 3 |  | 2 SPEED_BASED_ULC_AVERAGE, 0 SPEED_BASED_ULC_DISABLED, 3 SPEED_BASED_ULC_MAD_MAX, 1 SPEED_BASED_ULC_MILD |
| UI_ulcBlindSpotConfig | `52\|2@1+` | 1 | 0 | 0 to 2 |  | 1 AGGRESSIVE, 2 MAD_MAX, 0 STANDARD |
| UI_alcOffHighwayEnable | `56\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_validationLoop | `57\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_smartSummonType | `58\|2@1+` | 1 | 0 | 0 to 2 |  | 1 FIND_ME, 0 PIN_DROP, 2 SMART_AUTOPARK |
| UI_enableVisionOnlyStops | `60\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_source3D | `61\|2@1+` | 1 | 0 | 0 to 2 |  | 2 XYZ_PREDICTION, 0 Z_FROM_MAP, 1 Z_FROM_PATH_PREDICTION |
| UI_enableBrakeLightPulse | `63\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x3FD (1021) ID3FDUI_autopilotControl

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>38 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_autopilotControlIndex | `0\|3@1+` | 1 | 0 | 0 to 7 |  | selects which signals the frame carries; 0 AUTOPILOT_CONTROL_0, 1 AUTOPILOT_CONTROL_1, 2 AUTOPILOT_CONTROL_2, 3 AUTOPILOT_CONTROL_3, 4 AUTOPILOT_CONTROL_4, 5 AUTOPILOT_CONTROL_5, 6 AUTOPILOT_CONTROL_6, 7 AUTOPILOT_CONTROL_7 |
| UI_hovEnabled | `3\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 0; 0 HOV_OFF, 1 HOV_ON |
| UI_donDisableAutoWiperDuration | `4\|3@1+` | 1 | 0 | 0 to 6 |  | only when UI_autopilotControlIndex = 0; 5 DON_DISABLE_AUTO_WIPER_DURATION_120_S, 2 DON_DISABLE_AUTO_WIPER_DURATION_15_S, 3 DON_DISABLE_AUTO_WIPER_DURATION_30_S, 1 DON_DISABLE_AUTO_WIPER_DURATION_5_S, 4 DON_DISABLE_AUTO_WIPER_DURATION_60_S, 0 DON_DISABLE_AUTO_WIPER_DURATION_DEFAULT, 6 DON_DISABLE_AUTO_WIPER_DURATION_OFF |
| UI_donDisableOnAutoWiperSpeed | `7\|4@1+` | 1 | 0 | 0 to 15 |  | only when UI_autopilotControlIndex = 0; 1 DAS_WIPER_SPEED_1, 10 DAS_WIPER_SPEED_10, 11 DAS_WIPER_SPEED_11, 12 DAS_WIPER_SPEED_12, 13 DAS_WIPER_SPEED_13, 14 DAS_WIPER_SPEED_14, 2 DAS_WIPER_SPEED_2, 3 DAS_WIPER_SPEED_3, ... |
| UI_blindspotMinSpeed | `11\|4@1+` | 1 | 0 | 0 to 10 |  | only when UI_autopilotControlIndex = 0; 2 BLINDSPOT_MIN_SPEED_10_KPH, 3 BLINDSPOT_MIN_SPEED_15_KPH, 4 BLINDSPOT_MIN_SPEED_20_KPH, 5 BLINDSPOT_MIN_SPEED_25_KPH, 6 BLINDSPOT_MIN_SPEED_30_KPH, 7 BLINDSPOT_MIN_SPEED_35_KPH, 8 BLINDSPOT_MIN_SPEED_40_KPH, 9 BLINDSPOT_MIN_SPEED_45_KPH, ... |
| UI_blindspotDistance | `15\|3@1+` | 1 | 0 | 0 to 5 |  | only when UI_autopilotControlIndex = 0; 1 BLINDSPOT_DISTANCE_0P5_M, 2 BLINDSPOT_DISTANCE_1_M, 3 BLINDSPOT_DISTANCE_2_M, 4 BLINDSPOT_DISTANCE_4_M, 0 BLINDSPOT_DISTANCE_DEFAULT, 5 BLINDSPOT_DISTANCE_OFF |
| UI_driverMonitorConfirmation | `17\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_blindspotTTC | `18\|3@1+` | 1 | 0 | 0 to 7 |  | only when UI_autopilotControlIndex = 0; 1 BLINDSPOT_TTC_0P5_S, 2 BLINDSPOT_TTC_1_S, 3 BLINDSPOT_TTC_2_S, 5 BLINDSPOT_TTC_3_S, 4 BLINDSPOT_TTC_4_S, 6 BLINDSPOT_TTC_5_S, 0 BLINDSPOT_TTC_DEFAULT, 7 BLINDSPOT_TTC_OFF |
| UI_applyEceR79 | `19\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_enableMapStops | `20\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_donStopEndOfRampBuffer | `21\|3@1+` | 1 | 0 | 0 to 4 |  | only when UI_autopilotControlIndex = 0; 1 DON_STOP_END_OF_RAMP_BUFFER_15_M, 2 DON_STOP_END_OF_RAMP_BUFFER_30_M, 3 DON_STOP_END_OF_RAMP_BUFFER_45_M, 0 DON_STOP_END_OF_RAMP_BUFFER_DEFAULT, 4 DON_STOP_END_OF_RAMP_BUFFER_OFF |
| UI_disableMain | `23\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_disableNarrow | `24\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_donDisableCutin | `24\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 0; 0 DON_DISABLE_CUTIN_OFF, 1 DON_DISABLE_CUTIN_ON |
| UI_disableFisheye | `25\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_donMinGoreWidthForAbortMap | `25\|4@1+` | 1 | 0 | 0 to 11 |  | only when UI_autopilotControlIndex = 0; 2 DON_MIN_GORE_WIDTH_FOR_ABORT_0P5_M, 1 DON_MIN_GORE_WIDTH_FOR_ABORT_0_M, 4 DON_MIN_GORE_WIDTH_FOR_ABORT_1P5_M, 3 DON_MIN_GORE_WIDTH_FOR_ABORT_1_M, 6 DON_MIN_GORE_WIDTH_FOR_ABORT_2P5_M, 5 DON_MIN_GORE_WIDTH_FOR_ABORT_2_M, 8 DON_MIN_GORE_WIDTH_FOR_ABORT_3P5_M, 7 DON_MIN_GORE_WIDTH_FOR_ABORT_3_M, ... |
| UI_disableLeftPillar | `26\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_disableRightPillar | `27\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_disableLeftRepeater | `28\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_disableRightRepeater | `29\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_donAlcProgGoreAbortThres | `29\|4@1+` | 1 | 0 | 0 to 9 |  | only when UI_autopilotControlIndex = 0; 1 DON_ALC_PROGRESS_GORE_ABORT_THRESHOLD_0P00, 2 DON_ALC_PROGRESS_GORE_ABORT_THRESHOLD_0P05, 3 DON_ALC_PROGRESS_GORE_ABORT_THRESHOLD_0P10, 4 DON_ALC_PROGRESS_GORE_ABORT_THRESHOLD_0P15, 5 DON_ALC_PROGRESS_GORE_ABORT_THRESHOLD_0P20, 6 DON_ALC_PROGRESS_GORE_ABORT_THRESHOLD_0P25, 7 DON_ALC_PROGRESS_GORE_ABORT_THRESHOLD_0P30, 8 DON_ALC_PROGRESS_GORE_ABORT_THRESHOLD_0P35, ... |
| UI_disableBackup | `30\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_disableRadar | `31\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_noStalkConfirmAlertHaptic | `32\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_donMinGoreWidthForAbortNotMap | `33\|4@1+` | 1 | 0 | 0 to 11 |  | only when UI_autopilotControlIndex = 0; 2 DON_MIN_GORE_WIDTH_FOR_ABORT_0P5_M, 1 DON_MIN_GORE_WIDTH_FOR_ABORT_0_M, 4 DON_MIN_GORE_WIDTH_FOR_ABORT_1P5_M, 3 DON_MIN_GORE_WIDTH_FOR_ABORT_1_M, 6 DON_MIN_GORE_WIDTH_FOR_ABORT_2P5_M, 5 DON_MIN_GORE_WIDTH_FOR_ABORT_2_M, 8 DON_MIN_GORE_WIDTH_FOR_ABORT_3P5_M, 7 DON_MIN_GORE_WIDTH_FOR_ABORT_3_M, ... |
| UI_ulcSnooze | `36\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_fsdVisualizationEnabled | `37\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 0 |
| UI_noStalkConfirmAlertChime | `37\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_fsdStopsControlEnabled | `38\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 0 |
| UI_factorySummonEnable | `39\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_apmv3Branch | `40\|3@1+` | 1 | 0 | 0 to 5 |  | only when UI_autopilotControlIndex = 1; 5 DEMO, 2 DEV, 4 EAP, 0 LIVE, 1 STAGE, 3 STAGE2 |
| UI_enableCabinCamera | `43\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_enableAutopilotStopWarning | `44\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_homelinkNearby | `45\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 0; 1 HOMELINK_NEARBY, 0 HOMELINK_NOT_NEARBY |
| UI_showLaneGraph | `45\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_showTrackLabels | `46\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_hardCoreSummon | `47\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |
| UI_enableCabinCameraTelemetry | `48\|1@1+` | 1 | 0 | 0 to 1 |  | only when UI_autopilotControlIndex = 1 |

</details>

### 0x313 (787) ID313UI_trackModeSettings

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_trackModeRequest | `0\|2@1+` | 1 | 0 | 0 to 2 |  | 0 TRACK_MODE_REQUEST_IDLE, 2 TRACK_MODE_REQUEST_OFF, 1 TRACK_MODE_REQUEST_ON |
| UI_trackRotationTendency | `8\|8@1+` | 0.5 | 0 | 0 to 100 | % |  |
| UI_trackStabilityAssist | `16\|8@1+` | 0.5 | 0 | 0 to 100 | % |  |
| UI_trackPostCooling | `24\|1@1+` | 1 | 0 | 0 to 1 |  | 0 TRACK_MODE_POST_COOLING_OFF, 1 TRACK_MODE_POST_COOLING_ON |
| UI_trackCmpOverclock | `25\|1@1+` | 1 | 0 | 0 to 1 |  | 0 TRACK_MODE_CMP_OVERCLOCK_OFF, 1 TRACK_MODE_CMP_OVERCLOCK_ON |
| UI_trackModeSettingsCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| UI_trackModeSettingsChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x3B3 (947) ID3B3UI_vehicleControl2

4 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>24 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_gloveboxRequest | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_trunkRequest | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_UMCUpdateInhibit | `2\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_WCUpdateInhibit | `3\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_soundHornOnLock | `4\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_locksPanelActive | `5\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_PINToDriveEnabled | `6\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_PINToDrivePassed | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_lightSwitch | `9\|3@1+` | 1 | 0 | 0 to 4 |  | 0 LIGHT_SWITCH_AUTO, 3 LIGHT_SWITCH_OFF, 1 LIGHT_SWITCH_ON, 2 LIGHT_SWITCH_PARKING, 4 LIGHT_SWITCH_SNA |
| UI_readyToAddKey | `12\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_alarmTriggerRequest | `13\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_VCSECFeature1 | `14\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_VCLEFTFeature1 | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_summonState | `16\|2@1+` | 1 | 0 | 0 to 3 |  | 3 ACTIVE, 1 IDLE, 2 PRE_PRIMED, 0 SNA |
| UI_userPresent | `18\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_freeRollModeRequest | `19\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_windowRequest | `20\|3@1+` | 1 | 0 | 0 to 4 |  | 3 WINDOW_REQUEST_GOTO_CLOSED, 4 WINDOW_REQUEST_GOTO_OPEN, 1 WINDOW_REQUEST_GOTO_PERCENT, 2 WINDOW_REQUEST_GOTO_VENT, 0 WINDOW_REQUEST_IDLE |
| UI_batteryPreconditioningRequest | `23\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_coastDownMode | `24\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_autopilotPowerStateRequest | `25\|2@1+` | 1 | 0 | 0 to 2 |  | 0 AUTOPILOT_NOMINAL, 1 AUTOPILOT_SENTRY, 2 AUTOPILOT_SUSPEND |
| UI_shorted12VCellTestMode | `27\|2@1+` | 1 | 0 | 0 to 2 |  | 2 SHORTED_CELL_TEST_MODE_ACTIVE, 0 SHORTED_CELL_TEST_MODE_DISABLED, 1 SHORTED_CELL_TEST_MODE_SHADOW |
| UI_autoRollWindowsOnLockEnable | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_efuseMXResistanceEstArmed | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_conditionalLoggingEnabledVCSE | `31\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x334 (820) ID334UI_powertrainControl

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>14 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_systemPowerLimit | `0\|5@1+` | 20 | 20 | 20 to 640 | kW | 31 SNA |
| UI_pedalMap | `5\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CHILL, 2 PERFORMANCE, 1 SPORT |
| UI_systemTorqueLimit | `8\|6@1+` | 100 | 4000 | 4000 to 10300 | Nm | 63 SNA |
| UI_closureConfirmed | `14\|2@1+` | 1 | 0 | 0 to 2 |  | 1 CONFIRMED_FRUNK, 0 CONFIRMED_NONE, 2 CONFIRMED_PROX |
| UI_speedLimit | `16\|8@1+` | 1 | 50 | 50 to 285 | kph | 255 SNA |
| UI_regenTorqueMax | `24\|8@1+` | 0.5 | 0 | 0 to 100 | % |  |
| UI_limitMode | `32\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIMIT_FACTORY, 0 LIMIT_NORMAL, 3 LIMIT_SERVICE, 1 LIMIT_VALET |
| UI_motorOnMode | `34\|2@1+` | 1 | 0 | 0 to 2 |  | 1 MOTORONMODE_FRONT_ONLY, 0 MOTORONMODE_NORMAL, 2 MOTORONMODE_REAR_ONLY |
| UI_wasteMode | `36\|2@1+` | 1 | 0 | 0 to 2 |  | 2 WASTE_TYPE_FULL, 0 WASTE_TYPE_NONE, 1 WASTE_TYPE_PARTIAL |
| UI_wasteModeRegenLimit | `38\|2@1+` | 1 | 0 | 0 to 3 |  | 3 MAX_REGEN_CURRENT_0A, 2 MAX_REGEN_CURRENT_10A, 1 MAX_REGEN_CURRENT_30A, 0 MAX_REGEN_CURRENT_MAX |
| UI_stoppingMode | `40\|2@1+` | 1 | 0 | 0 to 2 |  | 1 CREEP, 2 HOLD, 0 STANDARD |
| UI_DIAppSliderDebug | `42\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| UI_powertrainControlCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| UI_powertrainControlChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x33A (826) ID33AUI_rangeSOC

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_Range | `0\|10@1+` | 1 | 0 | 0 to 1023 | mi | Range |
| UI_idealRange | `16\|10@1+` | 1 | 0 | 0 to 1023 | mi |  |
| UI_ratedWHpM | `32\|10@1+` | 1 | 0 | 0 to 1023 | WHpM | WHM Rating |
| UI_SOC | `48\|7@1+` | 1 | 0 | 0 to 127 | % | State of Charge UI |
| UI_uSOE | `56\|7@1+` | 1 | 0 | 0 to 127 | % | UI fine SOC |

</details>

### 0x3BB (955) ID3BBUI_power

2 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_powerExpected | `0\|8@1+` | 1 | 0 | 0 to 100 | kW |  |
| UI_powerIdeal | `8\|8@1+` | 1 | 0 | 0 to 100 | kW |  |

</details>

### 0x284 (644) ID284UIvehicleModes

5 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>12 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UIfactoryMode284 | `0\|1@1+` | 1 | 0 |  |  |  |
| UItransportMode284 | `1\|1@1+` | 1 | 0 |  |  |  |
| UIshowroomMode284 | `2\|1@1+` | 1 | 0 |  |  |  |
| UIserviceMode284 | `3\|1@1+` | 1 | 0 |  |  |  |
| UIisDelivered284 | `4\|1@1+` | 1 | 0 |  |  |  |
| UIsentryMode284 | `5\|1@1+` | 1 | 0 |  |  |  |
| UIhomelinkV2Command0284 | `8\|8@1+` | 1 | 0 |  |  |  |
| UIhomelinkV2Command1284 | `16\|8@1+` | 1 | 0 |  |  |  |
| UIhomelinkV2Command2284 | `24\|8@1+` | 1 | 0 |  |  |  |
| UIcarWashModeRequest284 | `32\|1@1+` | 1 | 0 |  |  |  |
| UIvaletMode284 | `33\|1@1+` | 1 | 0 |  |  |  |
| UIgameMode284 | `34\|1@1+` | 1 | 0 |  |  |  |

</details>

### 0x293 (659) ID293UI_chassisControl

8 bytes, every 500 ms, sender in the file: VehicleBus.

<details><summary>26 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_steeringTuneRequest | `0\|2@1+` | 1 | 0 | 0 to 2 |  | 0 STEERING_TUNE_COMFORT, 2 STEERING_TUNE_SPORT, 1 STEERING_TUNE_STANDARD |
| UI_tractionControlMode | `2\|3@1+` | 1 | 0 | 0 to 6 |  | 2 TC_DEV_MODE_1_SELECTED, 3 TC_DEV_MODE_2_SELECTED, 5 TC_DYNO_MODE_SELECTED, 0 TC_NORMAL_SELECTED, 6 TC_OFFROAD_ASSIST_SELECTED, 4 TC_ROLLS_MODE_SELECTED, 1 TC_SLIP_START_SELECTED |
| UI_parkBrakeRequest | `5\|2@1+` | 1 | 0 | 0 to 3 |  | 0 PARK_BRAKE_REQUEST_IDLE, 1 PARK_BRAKE_REQUEST_PRESSED, 3 PARK_BRAKE_REQUEST_SNA |
| UI_narrowGarages | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_winchModeRequest | `8\|2@1+` | 1 | 0 | 0 to 2 |  | 1 WINCH_MODE_ENTER, 2 WINCH_MODE_EXIT, 0 WINCH_MODE_IDLE |
| UI_zeroSpeedConfirmed | `10\|2@1+` | 1 | 0 | 0 to 3 |  | 0 ZERO_SPEED_CANCELED, 1 ZERO_SPEED_CONFIRMED, 3 ZERO_SPEED_SNA, 2 ZERO_SPEED_UNUSED |
| UI_trailerMode | `12\|1@1+` | 1 | 0 | 0 to 1 |  | 0 TRAILER_MODE_OFF, 1 TRAILER_MODE_ON |
| UI_distanceUnits | `13\|1@1+` | 1 | 0 | 0 to 1 |  | 0 DISTANCEUNITS_KM, 1 DISTANCEUNITS_MILES |
| UI_dasDebugEnable | `14\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_accOvertakeEnable | `16\|2@1+` | 1 | 0 | 0 to 3 |  | 0 ACC_OVERTAKE_OFF, 1 ACC_OVERTAKE_ON, 3 SNA |
| UI_aebEnable | `18\|2@1+` | 1 | 0 | 0 to 3 |  | 0 AEB_OFF, 1 AEB_ON, 3 SNA |
| UI_aesEnable | `20\|2@1+` | 1 | 0 | 0 to 3 |  | 0 AES_OFF, 1 AES_ON, 3 SNA |
| UI_ahlbEnable | `22\|2@1+` | 1 | 0 | 0 to 3 |  | 0 AHLB_OFF, 1 AHLB_ON, 3 SNA |
| UI_autoLaneChangeEnable | `24\|2@1+` | 1 | 0 | 0 to 3 |  | 0 OFF, 1 ON, 3 SNA |
| UI_rebootAutopilot | `27\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_autoParkRequest | `28\|4@1+` | 1 | 0 | 0 to 15 |  | 7 ABORT, 8 COMPLETE, 0 NONE, 5 PARALLEL_PULL_OUT_TO_LEFT, 6 PARALLEL_PULL_OUT_TO_RIGHT, 2 PARK_LEFT_CROSS, 1 PARK_LEFT_PARALLEL, 4 PARK_RIGHT_CROSS, ... |
| UI_bsdEnable | `32\|2@1+` | 1 | 0 | 0 to 3 |  | 0 BSD_OFF, 1 BSD_ON, 3 SNA |
| UI_fcwEnable | `34\|2@1+` | 1 | 0 | 0 to 3 |  | 0 FCW_OFF, 1 FCW_ON, 3 SNA |
| UI_fcwSensitivity | `36\|2@1+` | 1 | 0 | 0 to 3 |  | 1 AEB_SENSITIVITY_AVERAGE, 0 AEB_SENSITIVITY_EARLY, 2 AEB_SENSITIVITY_LATE, 3 SNA |
| UI_latControlEnable | `38\|2@1+` | 1 | 0 | 0 to 3 |  | 0 LATERAL_CONTROL_OFF, 1 LATERAL_CONTROL_ON, 3 LATERAL_CONTROL_SNA, 2 LATERAL_CONTROL_UNAVAILABLE |
| UI_ldwEnable | `40\|2@1+` | 1 | 0 | 0 to 3 |  | 1 LDW_TRIGGERS_HAPTIC, 0 NO_HAPTIC, 3 SNA |
| UI_pedalSafetyEnable | `42\|2@1+` | 1 | 0 | 0 to 3 |  | 0 PEDAL_SAFETY_OFF, 1 PEDAL_SAFETY_ON, 3 SNA |
| UI_redLightStopSignEnable | `46\|2@1+` | 1 | 0 | 0 to 3 |  | 0 RLSSW_OFF, 1 RLSSW_ON, 3 SNA |
| UI_selfParkTune | `48\|4@1+` | 1 | 0 | 0 to 15 |  | 15 SNA |
| UI_chassisControlCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| UI_chassisControlChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x04F (79) ID04FGPSLatLong

8 bytes, every 1000 ms, sender in the file: ChassisBus.

<details><summary>3 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| GPSLatitude04F | `0\|28@1-` | 1e-06 | 0 | -134.218 to 134.218 | Deg | Latitude |
| GPSLongitude04F | `28\|28@1-` | 1e-06 | 0 | -134.218 to 134.218 | Deg | Longitude |
| GPSAccuracy04F | `57\|7@1+` | 0.2 | 0 | 0 to 25.2 | m |  |

</details>

### 0x3D8 (984) ID3D8Elevation

2 bytes, every 1000 ms, sender in the file: VehicleBus.

<details><summary>1 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| Elevation3D8 | `0\|14@1-` | 1 | 0 | -8192 to 8191 | M | Elevation |

</details>

## Model 3, from opendbc (comma.ai), Model 3 vehicle bus

File: [`tesla_model_3_autopilot_screen_opendbc_vehicle.dbc`](tesla_model_3_autopilot_screen_opendbc_vehicle.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x3E9 | 1001 | DAS_bodyControls | 8 |  | 11 |

### 0x3E9 (1001) DAS_bodyControls

8 bytes, send rate not in the file, sender in the file: VEH.

<details><summary>11 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_headlightRequest | `0\|2@1+` | 1 | 0 | 0 to 3 |  | 3 DAS_HEADLIGHT_REQUEST_INVALID, 1 DAS_HEADLIGHT_REQUEST_ON, 0 DAS_HEADLIGHT_REQUEST_OFF |
| DAS_hazardLightRequest | `2\|2@1+` | 1 | 0 | 0 to 3 |  | 3 DAS_REQUEST_HAZARDS_SNA, 2 DAS_REQUEST_HAZARDS_UNUSED, 0 DAS_REQUEST_HAZARDS_OFF, 1 DAS_REQUEST_HAZARDS_ON |
| DAS_wiperSpeed | `4\|4@1+` | 1 | 0 | 0 to 15 |  | 3 DAS_WIPER_SPEED_3, 12 DAS_WIPER_SPEED_12, 8 DAS_WIPER_SPEED_8, 14 DAS_WIPER_SPEED_14, 5 DAS_WIPER_SPEED_5, 13 DAS_WIPER_SPEED_13, 2 DAS_WIPER_SPEED_2, 0 DAS_WIPER_SPEED_OFF, ... |
| DAS_turnIndicatorRequest | `8\|2@1+` | 1 | 0 | 0 to 3 |  | 0 DAS_TURN_INDICATOR_NONE, 2 DAS_TURN_INDICATOR_RIGHT, 3 DAS_TURN_INDICATOR_CANCEL, 1 DAS_TURN_INDICATOR_LEFT |
| DAS_highLowBeamDecision | `10\|2@1+` | 1 | 0 | 0 to 3 |  | 2 DAS_HIGH_BEAM_ON, 1 DAS_HIGH_BEAM_OFF, 3 DAS_HIGH_BEAM_SNA, 0 DAS_HIGH_BEAM_UNDECIDED |
| DAS_heaterRequest | `12\|2@1+` | 1 | 0 | 0 to 2 |  | 0 DAS_HEATER_SNA, 2 DAS_HEATER_ON, 1 DAS_HEATER_OFF |
| DAS_turnIndicatorRequestReason | `17\|4@1+` | 1 | 0 | 0 to 8 |  | 8 DAS_ACTIVE_COMMANDED_LANE_CHANGE, 4 DAS_CANCEL_LANE_CHANGE, 6 DAS_ACTIVE_MERGE, 2 DAS_ACTIVE_SPEED_LANE_CHANGE, 5 DAS_CANCEL_FORK, 0 DAS_NONE, 3 DAS_ACTIVE_FORK, 7 DAS_CANCEL_MERGE, ... |
| DAS_autopilotActive | `24\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_accActive | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_bodyControlsCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DAS_bodyControlsChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

## Model 3, from opendbc (comma.ai), Model 3 party bus

File: [`tesla_model_3_autopilot_screen_opendbc_party.dbc`](tesla_model_3_autopilot_screen_opendbc_party.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x389 | 905 | DAS_status2 | 8 |  | 17 |
| 0x2B9 | 697 | DAS_control | 8 |  | 9 |
| 0x3C9 | 969 | APS_status | 4 |  | 9 |
| 0x27D | 637 | APS_eacMonitor | 3 |  | 3 |
| 0x25D | 605 | DAS_road | 6 |  | 2 |
| 0x488 | 1160 | DAS_steeringControl | 4 |  | 5 |
| 0x489 | 1161 | DAS_redundantBrakingControl | 8 |  | 10 |
| 0x293 | 659 | DAS_settings | 8 |  | 14 |
| 0x311 | 785 | UI_warning | 7 |  | 11 |
| 0x39B | 923 | DAS_status | 8 |  | 26 |

### 0x389 (905) DAS_status2

8 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>17 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_accSpeedLimit | `0\|10@1+` | 0.4 | 0 | 0 to 204.6 | mph | 1023 SNA, 0 NONE |
| DAS_pmmObstacleSeverity | `10\|3@1+` | 1 | 0 | 0 to 7 |  | 5 PMM_CRASH_FRONT, 0 PMM_NONE, 2 PMM_IMMINENT_FRONT, 4 PMM_CRASH_REAR, 1 PMM_IMMINENT_REAR, 6 PMM_ACCEL_LIMIT, 7 PMM_SNA, 3 PMM_BRAKE_REQUEST |
| DAS_pmmLoggingRequest | `13\|1@1+` | 1 | 0 | 0 to 1 |  | 0 FALSE, 1 TRUE |
| DAS_activationFailureStatus | `14\|2@1+` | 1 | 0 | 0 to 2 |  | 0 LC_ACTIVATION_IDLE, 2 LC_ACTIVATION_FAILED_2, 1 LC_ACTIVATION_FAILED_1 |
| DAS_pmmUltrasonicsFaultReason | `16\|3@1+` | 1 | 0 | 0 to 4 |  | 2 PMM_ULTRASONICS_BLOCKED_REAR, 0 PMM_ULTRASONICS_NO_FAULT, 1 PMM_ULTRASONICS_BLOCKED_FRONT, 3 PMM_ULTRASONICS_BLOCKED_BOTH, 4 PMM_ULTRASONICS_INVALID_MIA |
| DAS_pmmRadarFaultReason | `19\|2@1+` | 1 | 0 | 0 to 2 |  | 2 PMM_RADAR_INVALID_MIA, 1 PMM_RADAR_BLOCKED_FRONT, 0 PMM_RADAR_NO_FAULT |
| DAS_pmmSysFaultReason | `21\|3@1+` | 1 | 0 | 0 to 7 |  | 4 PMM_FAULT_STEERING_ANGLE_RATE, 6 PMM_FAULT_ROAD_TYPE, 5 PMM_FAULT_DISABLED_BY_USER, 0 PMM_FAULT_NONE, 1 PMM_FAULT_DAS_DISABLED, 3 PMM_FAULT_DI_FAULT, 2 PMM_FAULT_SPEED, 7 PMM_FAULT_BRAKE_PEDAL_INHIBIT |
| DAS_pmmCameraFaultReason | `24\|2@1+` | 1 | 0 | 0 to 2 |  | 1 PMM_CAMERA_BLOCKED_FRONT, 2 PMM_CAMERA_INVALID_MIA, 0 PMM_CAMERA_NO_FAULT |
| DAS_ACC_report | `26\|5@1+` | 1 | 0 | 0 to 24 |  | 12 ACC_REPORT_LC_EXTERNAL_STATE_ABORTING, 17 ACC_REPORT_TARGET_MCP, 11 ACC_REPORT_LC_HANDS_ON_REQD_STRUCK_OUT, 19 ACC_REPORT_MCVLR_DPP, 1 ACC_REPORT_TARGET_CIPV, 15 ACC_REPORT_RADAR_OBJ_ONE, 16 ACC_REPORT_RADAR_OBJ_TWO, 14 ACC_REPORT_LC_EXTERNAL_STATE_ACTIVE_RESTRICTED, ... |
| DAS_lssState | `31\|3@1+` | 1 | 0 | 0 to 7 |  | 7 LSS_STATE_OFF, 1 LSS_STATE_LDW, 4 LSS_STATE_MONITOR, 2 LSS_STATE_LKA, 3 LSS_STATE_ELK, 0 LSS_STATE_FAULT, 5 LSS_STATE_BLINDSPOT, 6 LSS_STATE_ABORT |
| DAS_radarTelemetry | `34\|2@1+` | 1 | 0 | 0 to 2 |  | 0 RADAR_TELEMETRY_IDLE, 1 RADAR_TELEMETRY_NORMAL, 2 RADAR_TELEMETRY_URGENT |
| DAS_robState | `36\|2@1+` | 1 | 0 | 0 to 3 |  | 0 ROB_STATE_INHIBITED, 2 ROB_STATE_ACTIVE, 3 ROB_STATE_MAPLESS, 1 ROB_STATE_MEASURE |
| DAS_driverInteractionLevel | `38\|2@1+` | 1 | 0 | 0 to 2 |  | 0 DRIVER_INTERACTING, 1 DRIVER_NOT_INTERACTING, 2 CONTINUED_DRIVER_NOT_INTERACTING |
| DAS_ppOffsetDesiredRamp | `40\|8@1+` | 0.01 | -1.28 | -1.28 to 1.27 | m | 128 PP_NO_OFFSET |
| DAS_longCollisionWarning | `48\|4@1+` | 1 | 0 | 0 to 15 |  | 7 FCM_LONG_COLLISION_WARNING_VEHICLE_CUTIN, 0 FCM_LONG_COLLISION_WARNING_NONE, 4 FCM_LONG_COLLISION_WARNING_STOPSIGN_STOPLINE, 9 FCM_LONG_COLLISION_WARNING_VEHICLE_MCVL2, 15 FCM_LONG_COLLISION_WARNING_SNA, 8 FCM_LONG_COLLISION_WARNING_VEHICLE_MCVL, 5 FCM_LONG_COLLISION_WARNING_TFL_STOPLINE, 2 FCM_LONG_COLLISION_WARNING_PEDESTRIAN, ... |
| DAS_status2Counter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DAS_status2Checksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x2B9 (697) DAS_control

8 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>9 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_setSpeed | `0\|12@1+` | 0.1 | 0 | 0 to 409.4 | kph | 4095 SNA |
| DAS_accState | `12\|4@1+` | 1 | 0 | 0 to 15 |  | 4 ACC_ON, 9 APC_PAUSE, 14 ACC_CANCEL_OUT_OF_CALIBRATION, 10 APC_UNPARK_COMPLETE, 6 APC_FORWARD, 3 ACC_HOLD, 2 ACC_CANCEL_RADAR_BLIND, 7 APC_COMPLETE, ... |
| DAS_aebEvent | `16\|2@1+` | 1 | 0 | 0 to 3 |  | 2 AEB_FAULT, 0 AEB_NOT_ACTIVE, 3 AEB_SNA, 1 AEB_ACTIVE |
| DAS_jerkMin | `18\|9@1+` | 0.018 | -9.1 | -9.1 to 0.097999999999999 | m/s^3 | 511 SNA |
| DAS_jerkMax | `27\|8@1+` | 0.034 | 0 | 0 to 8.67 | m/s^3 | 255 SNA |
| DAS_accelMin | `35\|9@1+` | 0.04 | -15 | -15 to 5.44 | m/s^2 | 511 SNA |
| DAS_accelMax | `44\|9@1+` | 0.04 | -15 | -15 to 5.44 | m/s^2 | 511 SNA |
| DAS_controlCounter | `53\|3@1+` | 1 | 0 | 0 to 7 |  |  |
| DAS_controlChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x3C9 (969) APS_status

4 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>9 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| APS_appStatusMonitorState | `0\|3@1+` | 1 | 0 | 0 to 7 |  | 1 STATUS_MONITOR_STATE_PWR_OFF, 2 STATUS_MONITOR_STATE_INIT, 7 STATUS_MONITOR_NUM_STATES, 0 STATUS_MONITOR_STATE_UNKNOWN, 4 STATUS_MONITOR_STATE_CRITICAL, 6 STATUS_MONITOR_STATE_RECOVERY, 5 STATUS_MONITOR_STATE_SHUTTING_DOWN, 3 STATUS_MONITOR_STATE_NOMINAL |
| APS_vehBehaviorState | `4\|3@1+` | 1 | 0 | 0 to 7 |  | 0 VEH_BEHAVIOR_STATE_UNKNOWN, 3 VEH_BEHAVIOR_STATE_APS_BRIDGE_APP, 1 VEH_BEHAVIOR_STATE_APS_AVAILABLE, 5 VEH_BEHAVIOR_STATE_APS_FAIL_SAFE, 7 VEH_BEHAVIOR_NUM_STATES, 2 VEH_BEHAVIOR_STATE_APS_CONTROL, 6 VEH_BEHAVIOR_STATE_APS_OVERRIDE, 4 VEH_BEHAVIOR_STATE_APS_BRIDGE_APB |
| APS_canMaster | `8\|2@1+` | 1 | 0 | 0 to 3 |  | 0 CAN_MASTER_APS, 2 CAN_MASTER_APB, 3 CAN_MASTER_SNA, 1 CAN_MASTER_APP |
| APS_appGpioState | `10\|2@1+` | 1 | 0 | 0 to 3 |  | 0 AP_GPIO_STATE_PWR_DOWN_REBOOT, 3 AP_GPIO_STATE_HEALTHY, 1 AP_GPIO_STATE_DISABLED, 2 AP_GPIO_STATE_CRITICAL |
| APS_eacInternalState | `12\|3@1+` | 1 | 0 | 0 to 7 |  | 1 APS_EAC_STATE_MOMENTARY, 3 APS_EAC_STATE_AUTOPARK, 5 APS_EAC_STATE_OVERRIDE, 4 APS_EAC_STATE_INHIBIT, 0 APS_EAC_STATE_INIT, 2 APS_EAC_STATE_CONTINUOUS, 7 APS_EAC_NUM_STATES, 6 APS_EAC_STATE_LSS |
| APS_switchState | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| APS_apbStatusMonitorState | `16\|3@1+` | 1 | 0 | 0 to 7 |  | 1 STATUS_MONITOR_STATE_PWR_OFF, 2 STATUS_MONITOR_STATE_INIT, 7 STATUS_MONITOR_NUM_STATES, 0 STATUS_MONITOR_STATE_UNKNOWN, 4 STATUS_MONITOR_STATE_CRITICAL, 6 STATUS_MONITOR_STATE_RECOVERY, 5 STATUS_MONITOR_STATE_SHUTTING_DOWN, 3 STATUS_MONITOR_STATE_NOMINAL |
| APS_apbGpioState | `20\|2@1+` | 1 | 0 | 0 to 3 |  | 0 AP_GPIO_STATE_PWR_DOWN_REBOOT, 3 AP_GPIO_STATE_HEALTHY, 1 AP_GPIO_STATE_DISABLED, 2 AP_GPIO_STATE_CRITICAL |
| APS_statusCounter | `22\|4@1+` | 1 | 0 | 0 to 15 |  |  |

</details>

### 0x27D (637) APS_eacMonitor

3 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>3 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| APS_eacAllow | `0\|2@1+` | 1 | 0 |  |  | 0 INHIBIT, 1 ALLOW, 2 RESERVED, 3 SNA |
| APS_eacMonitorCounter | `8\|4@1+` | 1 | 0 |  |  |  |
| APS_eacMonitorChecksum | `16\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x25D (605) DAS_road

6 bytes, send rate not in the file, sender in the file: XXX.
Note in the file: Bytes change when toggling between FSD and AP, as well as Traffic Light and Stop Sign Control in TACC

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_stopLineDist | `16\|8@1+` | 0.5 | 0 | 0 to 127.5 | m |  |
| DAS_trafficLightColor | `26\|3@0+` | 1 | 0 | 0 to 7 |  | 0 NONE, 1 RED, 2 GREEN, 3 YELLOW |

</details>

### 0x488 (1160) DAS_steeringControl

4 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_steeringHapticRequest | `7\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| DAS_steeringAngleRequest | `6\|15@0+` | 0.1 | -1638.35 | -1638.35 to 1638.35 | deg | 16384 ZERO_ANGLE |
| DAS_steeringControlCounter | `16\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DAS_steeringControlType | `23\|3@0+` | 1 | 0 | 0 to 7 |  | 2 LANE_KEEP_ASSIST, 0 NONE, 1 ANGLE_CONTROL, 3 EMERGENCY_LANE_KEEP, 4 FSD; Older firmware only used the top 2 bits (bits 7:6), and is not supported |
| DAS_steeringControlChecksum | `24\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x489 (1161) DAS_redundantBrakingControl

8 bytes, send rate not in the file, sender in the file: XXX.
Note in the file: Sent by HW3/HW4 Autopilot computers only on firmware with the 3-bit DAS_steeringControlType (not by HW2.5)

<details><summary>10 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_redundantBrakingControlChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| DAS_redundantBrakingControlCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DAS_useDasFallbackBrakeCommands | `12\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_brakeTorqueCommand | `13\|13@1+` | 3 | 0 | 0 to 24573 |  |  |
| DAS_brakeTorqueRequestActive | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_miaBrakeTorqueCommand | `27\|13@1+` | 3 | 0 | 0 to 24573 |  |  |
| DAS_preAbbaBrakeTorqueDebug | `40\|13@1+` | 3 | 0 | 0 to 24573 |  |  |
| DAS_abbaStateDebug | `56\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DAS_abbaESPMiaBit | `60\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_abbaLongStabilityIsUnavailableBit | `61\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x293 (659) DAS_settings

8 bytes, send rate not in the file, sender in the file: XXX.

<details><summary>14 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_offRoadAssist | `3\|2@1+` | 1 | 0 | 0 to 63 |  | 0 disabled, 3 enabled |
| DAS_slipStart | `2\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| DAS_driverSteeringWeight | `1\|2@0+` | 1 | 0 | 0 to 255 |  | 0 light, 1 standard, 2 heavy |
| DAS_distanceUnits | `13\|1@1+` | 1 | 0 | 0 to 255 |  | 1 miles, 0 kilometers |
| DAS_aebEnabled | `18\|1@0+` | 1 | 0 | 0 to 255 |  |  |
| DAS_adaptiveHeadlights | `22\|1@1+` | 1 | 0 | 0 to 31 |  |  |
| DAS_autosteerEnabled2 | `24\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| DAS_autosteerEnabled | `38\|1@0+` | 1 | 0 | 0 to 1 |  | 1 if Autosteer or FSD is enabled, 0 otherwise |
| DAS_fcwSensitivity | `37\|2@0+` | 1 | 0 | 0 to 63 |  | 0 early, 1 medium, 2 late, 3 off |
| DAS_fcwEnabled | `34\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| DAS_driverAccelerationMode | `44\|1@1+` | 1 | 0 | 0 to 127 |  | 0 chill, 1 standard |
| DAS_obstacleAwareAcceleration | `42\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| DAS_settingCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DAS_settingChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x311 (785) UI_warning

7 bytes, send rate not in the file, sender in the file: XXX.

<details><summary>11 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_warningChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| UI_warningCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| buckleStatus | `13\|1@0+` | 1 | 0 | 0 to 1 |  | 1 LATCHED, 0 UNLATCHED |
| rightBlinkerOn | `23\|1@0+` | 1 | 0 | 0 to 1 |  | only describes stalk position if half pressed without auto-cancel blinkers. otherwise acts as expected |
| leftBlinkerOn | `22\|1@0+` | 1 | 0 | 0 to 1 |  | only describes stalk position if half pressed without auto-cancel blinkers. otherwise acts as expected |
| scrollWheelPressed | `21\|1@0+` | 1 | 0 | 0 to 1 |  | captures either scroll wheel left, right or down press |
| rightBlinkerBlinking | `26\|2@1+` | 1 | 0 | 0 to 15 |  | 0 off, 1 blinking, off, 2 blinking, on |
| anyDoorOpen | `28\|1@0+` | 1 | 0 | 0 to 1 |  | 1 OPEN, 0 CLOSED |
| leftBlinkerBlinking | `25\|2@0+` | 1 | 0 | 0 to 3 |  | 0 off, 1 blinking, off, 2 blinking, on |
| wiperSettings | `39\|8@0+` | 1 | 0 | 0 to 255 |  |  |
| highBeam | `50\|1@0+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x39B (923) DAS_status

8 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>26 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_autopilotState | `0\|4@1+` | 1 | 0 | 0 to 15 |  | 15 SNA, 8 ABORTING, 3 ACTIVE_NOMINAL, 0 DISABLED, 4 ACTIVE_RESTRICTED, 5 ACTIVE_NAV, 6 ACTIVE_FSD, 14 FAULT, ... |
| DAS_blindSpotRearLeft | `4\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 0 NO_WARNING, 1 WARNING_LEVEL_1, 2 WARNING_LEVEL_2 |
| DAS_blindSpotRearRight | `6\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 0 NO_WARNING, 1 WARNING_LEVEL_1, 2 WARNING_LEVEL_2 |
| DAS_fusedSpeedLimit | `8\|5@1+` | 5 | 0 | 0 to 150 | kph/mph | 31 NONE, 0 UNKNOWN_SNA |
| DAS_suppressSpeedWarning | `13\|1@1+` | 1 | 0 | 0 to 1 |  | 1 Suppress_Speed_Warning, 0 Do_Not_Suppress |
| DAS_summonObstacle | `14\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_summonClearedGate | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_visionOnlySpeedLimit | `16\|5@1+` | 5 | 0 | 0 to 150 | kph/mph | 31 NONE, 0 UNKNOWN_SNA |
| DAS_heaterState | `21\|1@1+` | 1 | 0 | 0 to 1 |  | 0 HEATER_OFF_SNA, 1 HEATER_ON |
| DAS_forwardCollisionWarning | `22\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 0 NONE, 1 FORWARD_COLLISION_WARNING |
| DAS_autoparkReady | `24\|1@1+` | 1 | 0 | 0 to 1 |  | 0 AUTOPARK_UNAVAILABLE, 1 AUTOPARK_READY |
| DAS_autoParked | `25\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_autoparkWaitingForBrake | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_summonFwdLeashReached | `28\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_summonRvsLeashReached | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_sideCollisionAvoid | `30\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 0 NONE, 1 AVOID_LEFT, 2 AVOID_RIGHT |
| DAS_sideCollisionWarning | `32\|2@1+` | 1 | 0 | 0 to 3 |  | 0 NONE, 2 WARN_RIGHT, 1 WARN_LEFT, 3 WARN_LEFT_RIGHT |
| DAS_sideCollisionInhibit | `34\|1@1+` | 1 | 0 | 0 to 1 |  | 0 NO_INHIBIT, 1 INHIBIT |
| DAS_csaState | `35\|2@1+` | 1 | 0 | 0 to 3 |  | 1 CSA_EXTERNAL_STATE_AVAILABLE, 3 CSA_EXTERNAL_STATE_HOLD, 2 CSA_EXTERNAL_STATE_ENABLE, 0 CSA_EXTERNAL_STATE_UNAVAILABLE |
| DAS_laneDepartureWarning | `37\|3@1+` | 1 | 0 | 0 to 5 |  | 5 SNA, 0 NONE, 2 RIGHT_WARNING, 4 RIGHT_WARNING_SEVERE, 3 LEFT_WARNING_SEVERE, 1 LEFT_WARNING |
| DAS_fleetSpeedState | `40\|2@1+` | 1 | 0 | 0 to 3 |  | 0 FLEETSPEED_UNAVAILABLE, 1 FLEETSPEED_AVAILABLE, 2 FLEETSPEED_ACTIVE, 3 FLEETSPEED_HOLD |
| DAS_autopilotHandsOnState | `42\|4@1+` | 1 | 0 | 0 to 15 |  | 8 LC_HANDS_ON_SUSPENDED, 15 LC_HANDS_ON_SNA, 7 LC_HANDS_ON_REQD_STRUCK_OUT, 3 LC_HANDS_ON_REQD_VISUAL, 4 LC_HANDS_ON_REQD_CHIME_1, 6 LC_HANDS_ON_REQD_SLOWING, 1 LC_HANDS_ON_REQD_DETECTED, 2 LC_HANDS_ON_REQD_NOT_DETECTED, ... |
| DAS_autoLaneChangeState | `46\|5@1+` | 1 | 0 | 0 to 31 |  | 5 ALC_UNAVAILABLE_VEHICLE_SPEED, 17 ALC_ABORT_POOR_VIEW_RANGE, 23 ALC_BLOCKED_VEH_TTC_AND_USS_L, 0 ALC_UNAVAILABLE_DISABLED, 26 ALC_BLOCKED_LANE_TYPE_L, 29 ALC_ABORT_TIMEOUT, 9 ALC_IN_PROGRESS_L, 4 ALC_UNAVAILABLE_EXITING_HIGHWAY, ... |
| DAS_summonAvailable | `51\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_statusCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DAS_statusChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

## Model S, from opendbc (comma.ai), Model S

File: [`tesla_model_s_autopilot_screen_opendbc.dbc`](tesla_model_s_autopilot_screen_opendbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x488 | 1160 | DAS_steeringControl | 4 |  | 5 |
| 0x2B9 | 697 | DAS_control | 8 |  | 9 |
| 0x209 | 521 | DAS_longControl | 8 |  | 10 |
| 0x239 | 569 | DAS_lanes | 8 |  | 13 |
| 0x2F8 | 760 | UI_gpsVehicleSpeed | 8 |  | 8 |
| 0x218 | 536 | MCU_chassisControl | 8 |  | 28 |
| 0x388 | 904 | MCU_clusterBacklightRequest | 3 |  | 4 |
| 0x3D8 | 984 | MCU_locationStatus | 8 |  | 3 |
| 0x068 | 104 | MCU_locationStatus2 | 8 |  | 2 |
| 0x3EE | 1006 | UI_autopilotControl | 8 |  | 24 |
| 0x2D8 | 728 | UI_csaOfframpCurvature | 8 |  | 7 |
| 0x2E8 | 744 | UI_csaRoadCurvature | 8 |  | 7 |
| 0x438 | 1080 | UI_driverAssistAnonDebugParams | 8 |  | 12 |
| 0x3E8 | 1000 | UI_driverAssistControl | 8 |  | 43 |
| 0x3C8 | 968 | UI_driverAssistMapData | 8 |  | 30 |
| 0x238 | 568 | UI_driverAssistRoadSign | 8 |  | 18 |
| 0x2B8 | 696 | UI_radarMapData | 8 |  | 6 |
| 0x2C8 | 712 | UI_roadCurvature | 8 |  | 7 |
| 0x246 | 582 | UI_solarData | 5 |  | 4 |
| 0x338 | 824 | UI_status | 8 |  | 28 |
| 0x428 | 1064 | UI_telemetryControl | 8 |  | 17 |
| 0x399 | 921 | AutopilotStatus | 8 |  | 26 |
| 0x389 | 905 | DAS_status2 | 8 |  | 17 |
| 0x3E9 | 1001 | DAS_bodyControls | 8 |  | 9 |

### 0x488 (1160) DAS_steeringControl

4 bytes, send rate not in the file, sender in the file: NEO.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_steeringHapticRequest | `7\|1@0+` | 1 | 0 |  |  | 1 ACTIVE, 0 IDLE |
| DAS_steeringAngleRequest | `6\|15@0+` | 0.1 | -1638.35 | -1638.35 to 1638.35 | deg | 16384 ZERO_ANGLE |
| DAS_steeringControlType | `23\|2@0+` | 1 | 0 |  |  | 1 ANGLE_CONTROL, 3 DISABLED, 0 NONE, 2 RESERVED |
| DAS_steeringControlCounter | `19\|4@0+` | 1 | 0 |  |  |  |
| DAS_steeringControlChecksum | `31\|8@0+` | 1 | 0 |  |  |  |

</details>

### 0x2B9 (697) DAS_control

8 bytes, send rate not in the file, sender in the file: NEO.

<details><summary>9 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_setSpeed | `0\|12@1+` | 0.1 | 0 | 0 to 409.4 | kph | 4095 SNA |
| DAS_accState | `12\|4@1+` | 1 | 0 |  |  | 15 FAULT_SNA, 13 ACC_CANCEL_GENERIC_SILENT, 11 APC_SELFPARK_START, 10 APC_UNPARK_COMPLETE, 9 APC_PAUSE, 8 APC_ABORT, 7 APC_COMPLETE, 6 APC_FORWARD, ... |
| DAS_aebEvent | `16\|2@1+` | 1 | 0 | 0 to 3 |  | 3 AEB_SNA, 2 AEB_FAULT, 1 AEB_ACTIVE, 0 AEB_NOT_ACTIVE |
| DAS_jerkMin | `18\|9@1+` | 0.03 | -15.232 | -15.232 to 0.098 | m/s^3 | 511 SNA |
| DAS_jerkMax | `27\|8@1+` | 0.059 | 0 | 0 to 15.045 | m/s^3 | 255 SNA |
| DAS_accelMin | `35\|9@1+` | 0.04 | -15 | -15 to 5.44 | m/s^2 | 511 SNA |
| DAS_accelMax | `44\|9@1+` | 0.04 | -15 | -15 to 5.44 | m/s^2 | 511 SNA |
| DAS_controlCounter | `53\|3@1+` | 1 | 0 |  |  |  |
| DAS_controlChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x209 (521) DAS_longControl

8 bytes, send rate not in the file, sender in the file: NEO.

<details><summary>10 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_locMode | `0\|2@1+` | 1 | 0 |  |  | 3 DAS_LOC_DRIVERLESS, 2 DAS_LOC_RESTRICTED, 1 DAS_LOC_NORMAL, 0 DAS_LOC_OFF |
| DAS_locState | `2\|3@1+` | 1 | 0 |  |  | 7 DAS_LOC_FAULT_SNA, 6 DAS_LOC_AEB_ACTIVE, 2 DAS_LOC_CANCEL_SILENT, 1 DAS_LOC_CANCEL_GENERIC, 0 DAS_LOC_HEALTHY |
| DAS_locRequest | `5\|3@1+` | 1 | 0 |  |  | 4 DAS_RQ_PARK, 3 DAS_RQ_HOLD, 2 DAS_RQ_BACKWARD, 1 DAS_RQ_FORWARD, 0 DAS_RQ_IDLE |
| DAS_locJerkMin | `8\|8@1+` | 0.034 | -8.67 | -8.67 to 0 | m/s^3 | 255 SNA |
| DAS_locJerkMax | `16\|8@1+` | 0.034 | 0 | 0 to 8.67 | m/s^3 | 255 SNA |
| DAS_locSpeed | `24\|11@1+` | 0.1 | 0 | 0 to 204.7 | kph | 2047 SNA |
| DAS_locAccelMin | `35\|9@1+` | 0.04 | -15 | -15 to 5.44 | m/s^2 | 511 SNA |
| DAS_locAccelMax | `44\|9@1+` | 0.04 | -15 | -15 to 5.44 | m/s^2 | 511 SNA |
| DAS_longControlCounter | `53\|3@1+` | 1 | 0 |  |  |  |
| DAS_longControlChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x239 (569) DAS_lanes

8 bytes, send rate not in the file, sender in the file: NEO.

<details><summary>13 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_leftLaneExists | `0\|1@1+` | 1 | 0 |  |  |  |
| DAS_rightLaneExists | `1\|1@1+` | 1 | 0 |  |  |  |
| DAS_virtualLaneWidth | `4\|4@1+` | 0.3125 | 2 | 2 to 7 | m |  |
| DAS_virtualLaneViewRange | `8\|8@1+` | 1 | 0 | 0 to 160 | m |  |
| DAS_virtualLaneC0 | `16\|8@1+` | 0.035 | -3.5 | -3.5 to 3.5 | m |  |
| DAS_virtualLaneC1 | `24\|8@1+` | 0.0016 | -0.2 | -0.2 to 0.2 | rad |  |
| DAS_virtualLaneC2 | `32\|8@1+` | 2e-05 | -0.0025 | -0.0025 to 0.0025 | m-1 |  |
| DAS_virtualLaneC3 | `40\|8@1+` | 2.4e-07 | -3e-05 | -3e-05 to 3e-05 | m-2 |  |
| DAS_leftLineUsage | `48\|2@1+` | 1 | 0 | 0 to 3 |  | 3 BLACKLISTED, 2 FUSED, 1 AVAILABLE, 0 REJECTED_UNAVAILABLE |
| DAS_rightLineUsage | `50\|2@1+` | 1 | 0 | 0 to 3 |  | 3 BLACKLISTED, 2 FUSED, 1 AVAILABLE, 0 REJECTED_UNAVAILABLE |
| DAS_leftFork | `52\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LEFT_FORK_UNAVAILABLE, 2 LEFT_FORK_SELECTED, 1 LEFT_FORK_AVAILABLE, 0 LEFT_FORK_NONE |
| DAS_rightFork | `54\|2@1+` | 1 | 0 | 0 to 3 |  | 3 RIGHT_FORK_UNAVAILABLE, 2 RIGHT_FORK_SELECTED, 1 RIGHT_FORK_AVAILABLE, 0 RIGHT_FORK_NONE |
| DAS_lanesCounter | `60\|4@1+` | 1 | 0 |  |  |  |

</details>

### 0x2F8 (760) UI_gpsVehicleSpeed

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_gpsHDOP | `0\|8@1+` | 0.1 | 0 | 0 to 25.5 | 1 |  |
| UI_gpsVehicleHeading | `8\|16@1+` | 0.0078125 | 0 | 0 to 511.9921875 | deg |  |
| UI_gpsVehicleSpeed | `24\|16@1+` | 0.00390625 | 0 | 0 to 250.996 | km/hr |  |
| UI_userSpeedOffset | `40\|6@1+` | 1 | -30 | -30 to 33 | kph/mph |  |
| UI_mapSpeedLimitUnits | `46\|1@1+` | 1 | 0 | 0 to 1 |  | 1 KPH, 0 MPH |
| UI_userSpeedOffsetUnits | `47\|1@1+` | 1 | 0 | 0 to 1 |  | 1 KPH, 0 MPH |
| UI_mppSpeedLimit | `48\|5@1+` | 5 | 0 | 0 to 155 | kph/mph |  |
| UI_gpsNmeaMIA | `53\|1@1+` | 1 | 0 |  |  |  |

</details>

### 0x218 (536) MCU_chassisControl

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>28 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| MCU_dasDebugEnable | `0\|1@1+` | 1 | 0 |  |  |  |
| MCU_parkBrakeRequest | `1\|2@1+` | 1 | 0 |  |  |  |
| MCU_trailerModeCH | `3\|1@1+` | 1 | 0 |  |  |  |
| MCU_fcwSensitivity | `4\|2@1+` | 1 | 0 |  |  |  |
| MCU_fcwEnable | `6\|2@1+` | 1 | 0 |  |  |  |
| MCU_latControlEnable | `8\|2@1+` | 1 | 0 |  |  |  |
| MCU_accOvertakeEnable | `10\|2@1+` | 1 | 0 |  |  |  |
| MCU_ldwEnable | `12\|2@1+` | 1 | 0 |  |  |  |
| MCU_aebEnable | `14\|2@1+` | 1 | 0 |  |  |  |
| MCU_bsdEnable | `16\|2@1+` | 1 | 0 |  |  |  |
| MCU_ahlbEnable | `18\|2@1+` | 1 | 0 |  |  |  |
| MCU_parkSetting | `20\|2@1+` | 1 | 0 |  |  |  |
| MCU_pedalSafetyEnable | `22\|2@1+` | 1 | 0 |  |  |  |
| MCU_frontDefrostReq_das | `24\|2@1+` | 1 | 0 |  |  |  |
| MCU_autoParkRequest | `26\|4@1+` | 1 | 0 |  |  |  |
| MCU_redLightStopSignEnable | `30\|2@1+` | 1 | 0 |  |  |  |
| MCU_enableCreepTorqueCH | `32\|1@1+` | 1 | 0 |  |  |  |
| MCU_narrowGarages | `33\|1@1+` | 1 | 0 |  |  |  |
| MCU_rebootAutopilot | `34\|1@1+` | 1 | 0 |  |  |  |
| MCU_enableAutowipers | `35\|1@1+` | 1 | 0 |  |  |  |
| MCU_overPaintedUSS | `38\|2@1+` | 1 | 0 |  |  |  |
| MCU_selfParkTune | `40\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| MCU_towModeEnable | `44\|2@1+` | 1 | 0 |  |  |  |
| MCU_zeroSpeedConfirmed | `46\|2@1+` | 1 | 0 |  |  |  |
| MCU_aesEnable | `48\|2@1+` | 1 | 0 |  |  |  |
| MCU_autoLaneChangeEnable | `50\|2@1+` | 1 | 0 |  |  |  |
| MCU_chassisControlCounter | `52\|4@1+` | 1 | 0 |  |  |  |
| MCU_chassisControlChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x388 (904) MCU_clusterBacklightRequest

3 bytes, send rate not in the file, sender in the file: NEO.

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| MCU_clusterReadyForPowerOff | `5\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| MCU_clusterReadyForDrive | `6\|1@1+` | 1 | 0 | -1 to 2 |  | 0 NO_SNA, 1 YES |
| MCU_clusterBacklightOn | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| MCU_clusterBrightnessLevel | `8\|8@1+` | 0.5 | 0 | 0 to 127.5 | % |  |

</details>

### 0x3D8 (984) MCU_locationStatus

8 bytes, send rate not in the file, sender in the file: MCU.

<details><summary>3 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| MCU_latitude | `0\|28@1-` | 1e-06 | 0 |  | deg |  |
| MCU_longitude | `28\|29@1-` | 1e-06 | 0 |  | deg |  |
| MCU_gpsAccuracy | `57\|7@1+` | 0.2 | 0 |  | m |  |

</details>

### 0x068 (104) MCU_locationStatus2

8 bytes, send rate not in the file, sender in the file: MCU.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| MCU_elevation | `0\|32@1-` | 0.1 | 0 |  | m |  |
| MCU_navigonExpectedSpeed | `32\|7@1+` | 1 | 0 | 0 to 126 | mph |  |

</details>

### 0x3EE (1006) UI_autopilotControl

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>24 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_autopilotControlIndex | `0\|3@1+` | 1 | 0 | 0 to 7 |  | selects which signals the frame carries |
| UI_hovEnabled | `3\|1@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_camBlockLaneCheckDisable | `3\|1@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 1 |
| UI_donDisableAutoWiperDuration | `4\|3@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_camBlockLaneCheckThreshold | `4\|6@1+` | 0.01587 | 0 | 0 to 1 | % | only when UI_autopilotControlIndex = 1 |
| UI_donDisableOnAutoWiperSpeed | `7\|4@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_camBlockBlurDisable | `10\|1@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 1 |
| UI_blindspotMinSpeed | `11\|4@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_camBlockBlurThreshold | `11\|6@1+` | 0.01587 | 0 | 0 to 1 | % | only when UI_autopilotControlIndex = 1 |
| UI_blindspotDistance | `15\|3@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_blindspotTTC | `18\|3@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_donStopEndOfRampBuffer | `21\|3@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_donDisableCutin | `24\|1@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_donMinGoreWidthForAbortMap | `25\|4@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_donAlcProgGoreAbortThres | `29\|4@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_donMinGoreWidthForAbortNotMap | `33\|4@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_alcDisableUltrasonicCheck | `37\|1@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_alcUltrasonicDistance | `38\|4@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_alcUltrasonicWaitTime | `42\|3@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_alcEgoLeadingReactionAccel | `48\|2@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_alcMergIntervalRearDHyst | `50\|2@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_alcMergingIntervalHeadwayHyst | `52\|2@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_alcAssertivenessRate | `54\|2@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |
| UI_alcViewRangeSensitivity | `56\|2@1+` | 1 | 0 |  |  | only when UI_autopilotControlIndex = 0 |

</details>

### 0x2D8 (728) UI_csaOfframpCurvature

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_csaOfframpCurvC2 | `0\|16@1-` | 1e-06 | 0 | -0.032768 to 0.032767 | 1/m |  |
| UI_csaOfframpCurvC3 | `16\|16@1-` | 4e-09 | 0 | -0.000131072 to 0.000131068 | 1/m2 |  |
| UI_csaOfframpCurvRange | `32\|8@1+` | 2 | 0 | 0 to 510 | m |  |
| UI_csaOfframpCurvCounter | `40\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| UI_csaOfframpCurvUsingTspline | `48\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_csaOfframpCurvReserved | `49\|7@1+` | 1 | 0 |  |  |  |
| UI_csaOfframpCurvChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x2E8 (744) UI_csaRoadCurvature

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_csaRoadCurvC2 | `0\|16@1-` | 1e-06 | 0 | -0.032768 to 0.032767 | 1/m |  |
| UI_csaRoadCurvC3 | `16\|16@1-` | 4e-09 | 0 | -0.000131072 to 0.000131068 | 1/m2 |  |
| UI_csaRoadCurvRange | `32\|8@1+` | 2 | 0 | 0 to 510 | m |  |
| UI_csaRoadCurvCounter | `40\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| UI_csaRoadCurvUsingTspline | `48\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_csaRoadCurvReserved | `49\|7@1+` | 1 | 0 |  |  |  |
| UI_csaRoadCurvChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x438 (1080) UI_driverAssistAnonDebugParams

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>12 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_anonDebugParam1 | `0\|7@1+` | 1 | 0 | 0 to 100 |  |  |
| UI_anonDebugFlag1 | `7\|1@1+` | 1 | 0 |  |  |  |
| UI_anonDebugParam2 | `8\|7@1+` | 1 | 0 | 0 to 100 |  |  |
| UI_anonDebugFlag2 | `15\|1@1+` | 1 | 0 |  |  |  |
| UI_anonDebugParam3 | `16\|7@1+` | 1 | 0 | 0 to 100 |  |  |
| UI_anonDebugFlag3 | `23\|1@1+` | 1 | 0 |  |  |  |
| UI_anonDebugParam4 | `24\|7@1+` | 1 | 0 | 0 to 100 |  |  |
| UI_anonDebugFlag4 | `31\|1@1+` | 1 | 0 |  |  |  |
| UI_anonDebugParam5 | `32\|7@1+` | 1 | 0 | 0 to 100 |  |  |
| UI_anonDebugParam6 | `40\|7@1+` | 1 | 0 | 0 to 100 |  |  |
| UI_anonDebugParam7 | `48\|7@1+` | 1 | 0 | 0 to 100 |  |  |
| UI_visionSpeedSlider | `56\|7@1+` | 1 | 0 | 0 to 100 |  |  |

</details>

### 0x3E8 (1000) UI_driverAssistControl

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>43 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_autopilotControlRequest | `0\|1@1+` | 1 | 0 | 1 to 0 |  |  |
| UI_ulcStalkConfirm | `1\|1@1+` | 1 | 0 | 1 to 0 |  |  |
| UI_summonHeartbeat | `2\|2@1+` | 1 | 0 |  |  |  |
| UI_curvSpeedAdaptDisable | `4\|1@1+` | 1 | 0 |  |  |  |
| UI_dasDeveloper | `5\|1@1+` | 1 | 0 |  |  |  |
| UI_enableVinAssociation | `6\|1@1+` | 1 | 0 |  |  |  |
| UI_lssLkaEnabled | `7\|1@1+` | 1 | 0 |  |  |  |
| UI_lssLdwEnabled | `8\|1@1+` | 1 | 0 |  |  |  |
| UI_autoSummonEnable | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_exceptionListEnable | `11\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_roadCheckDisable | `12\|1@1+` | 1 | 0 |  |  |  |
| UI_driveOnMapsEnable | `13\|1@1+` | 1 | 0 |  |  |  |
| UI_handsOnRequirementDisable | `14\|1@1+` | 1 | 0 |  |  |  |
| UI_forksEnable | `15\|1@1+` | 1 | 0 |  |  |  |
| UI_fuseLanesDisable | `16\|1@1+` | 1 | 0 |  |  |  |
| UI_fuseHPPDisable | `17\|1@1+` | 1 | 0 |  |  |  |
| UI_fuseVehiclesDisable | `18\|1@1+` | 1 | 0 |  |  |  |
| UI_enableNextGenACC | `19\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_visionSpeedType | `20\|2@1+` | 1 | 0 |  |  |  |
| UI_curvatureDatabaseOnly | `22\|1@1+` | 1 | 0 |  |  |  |
| UI_lssElkEnabled | `23\|1@1+` | 1 | 0 |  |  |  |
| UI_summonExitType | `24\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| UI_summonEntryType | `26\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| UI_selfParkRequest | `28\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| UI_summonReverseDist | `32\|6@1+` | 1 | 0 | 0 to 63 |  |  |
| UI_undertakeAssistEnable | `38\|1@1+` | 1 | 0 |  |  |  |
| UI_adaptiveSetSpeedEnable | `39\|1@1+` | 1 | 0 |  |  |  |
| UI_drivingSide | `40\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| UI_enableClipTelemetry | `42\|1@1+` | 1 | 0 |  |  |  |
| UI_enableTripTelemetry | `43\|1@1+` | 1 | 0 |  |  |  |
| UI_enableRoadSegmentTelemetry | `44\|1@1+` | 1 | 0 |  |  |  |
| UI_followNavRouteEnable | `46\|1@1+` | 1 | 0 |  |  |  |
| UI_ulcSpeedConfig | `48\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| UI_ulcBlindSpotConfig | `50\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| UI_autopilotAlwaysOn | `52\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_accFromZero | `53\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_alcOffHighwayEnable | `54\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_validationLoop | `55\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_ulcOffHighway | `56\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_enableNavRouteCSA | `57\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_enableCutinExperiments | `58\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_source3D | `60\|3@1+` | 1 | 0 | 0 to 7 |  |  |
| UI_enableVisionOnlyStops | `63\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x3C8 (968) UI_driverAssistMapData

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>30 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_mapSpeedLimitDependency | `0\|3@1+` | 1 | 0 |  |  |  |
| UI_roadClass | `3\|3@1+` | 1 | 0 |  |  |  |
| UI_inSuperchargerGeofence | `6\|1@1+` | 1 | 0 |  |  |  |
| UI_mapSpeedUnits | `7\|1@1+` | 1 | 0 |  |  |  |
| UI_mapSpeedLimit | `8\|5@1+` | 1 | 0 |  |  |  |
| UI_mapSpeedLimitType | `13\|3@1+` | 1 | 0 |  |  |  |
| UI_countryCode | `16\|10@1+` | 1 | 0 |  |  |  |
| UI_streetCount | `26\|2@1+` | 1 | 0 |  |  |  |
| UI_gpsRoadMatch | `28\|1@1+` | 1 | 0 |  |  |  |
| UI_navRouteActive | `29\|1@1+` | 1 | 0 |  |  |  |
| UI_parallelAutoparkEnabled | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_perpendicularAutoparkEnabled | `31\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_nextBranchDist | `32\|5@1+` | 10 | 0 | 0 to 300 | m |  |
| UI_controlledAccess | `37\|1@1+` | 1 | 0 |  |  |  |
| UI_nextBranchLeftOffRamp | `38\|1@1+` | 1 | 0 |  |  |  |
| UI_nextBranchRightOffRamp | `39\|1@1+` | 1 | 0 |  |  |  |
| UI_rejectLeftLane | `40\|1@1+` | 1 | 0 |  |  |  |
| UI_rejectRightLane | `41\|1@1+` | 1 | 0 |  |  |  |
| UI_rejectHPP | `42\|1@1+` | 1 | 0 |  |  |  |
| UI_rejectNav | `43\|1@1+` | 1 | 0 |  |  |  |
| UI_rejectLeftFreeSpace | `44\|1@1+` | 1 | 0 |  |  |  |
| UI_rejectRightFreeSpace | `45\|1@1+` | 1 | 0 |  |  |  |
| UI_rejectAutosteer | `46\|1@1+` | 1 | 0 |  |  |  |
| UI_rejectHandsOn | `47\|1@1+` | 1 | 0 |  |  |  |
| UI_acceptBottsDots | `48\|1@1+` | 1 | 0 |  |  |  |
| UI_autosteerRestricted | `49\|1@1+` | 1 | 0 |  |  |  |
| UI_pmmEnabled | `50\|1@1+` | 1 | 0 |  |  |  |
| UI_scaEnabled | `51\|1@1+` | 1 | 0 |  |  |  |
| UI_mapDataCounter | `52\|4@1+` | 1 | 0 |  |  |  |
| UI_mapDataChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x238 (568) UI_driverAssistRoadSign

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>18 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_roadSign | `0\|8@1+` | 1 | 0 |  |  | selects which signals the frame carries |
| UI_dummyData | `8\|1@1+` | 1 | 0 |  |  | only when UI_roadSign = 0 |
| UI_stopSignStopLineDist | `8\|10@1+` | 0.25 | -8 | -8 to 247.5 | m | only when UI_roadSign = 1 |
| UI_trafficLightStopLineDist | `8\|10@1+` | 0.25 | -8 | -8 to 247.5 | m | only when UI_roadSign = 2 |
| UI_baseMapSpeedLimitMPS | `8\|8@1+` | 0.25 | 0 | 0 to 63.75 | m/s | only when UI_roadSign = 3 |
| UI_meanFleetSplineSpeedMPS | `8\|8@1+` | 0.25 | 0 | 0 to 63.75 | m/s | only when UI_roadSign = 4 |
| UI_currSplineIdFull | `8\|32@1+` | 1 | 0 | 0 to 1 |  | only when UI_roadSign = 5 |
| UI_bottomQrtlFleetSpeedMPS | `16\|8@1+` | 0.25 | 0 | 0 to 63.75 | m/s | only when UI_roadSign = 3 |
| UI_medianFleetSpeedMPS | `16\|8@1+` | 0.25 | 0 | 0 to 63.75 | m/s | only when UI_roadSign = 4 |
| UI_stopSignStopLineConf | `18\|7@1+` | 1 | 0 | 0 to 100 |  | only when UI_roadSign = 1 |
| UI_trafficLightStopLineConf | `18\|7@1+` | 1 | 0 | 0 to 100 |  | only when UI_roadSign = 2 |
| UI_topQrtlFleetSpeedMPS | `24\|8@1+` | 0.25 | 0 | 0 to 63.75 | m/s | only when UI_roadSign = 3 |
| UI_meanFleetSplineAccelMPS2 | `24\|8@1+` | 0.05 | -6.35 | -6.35 to 6.4 | m/s^2 | only when UI_roadSign = 4 |
| UI_rampType | `32\|3@1+` | 1 | 0 | 0 to 7 |  | only when UI_roadSign = 4 |
| UI_splineLocConfidence | `40\|7@1+` | 1 | 0 | 0 to 100 |  |  |
| UI_splineID | `48\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| UI_roadSignCounter | `52\|4@1+` | 1 | 0 |  |  |  |
| UI_roadSignChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x2B8 (696) UI_radarMapData

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_radarTargetDx | `0\|8@1+` | 1 | -95 | -95 to 160 | m |  |
| UI_radarTargetDxEnd | `8\|8@1+` | 1 | 0 | 0 to 255 | m |  |
| UI_radarTargetTrustMap | `16\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_radarEnableBraking | `17\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| UI_radarMapDataCounter | `52\|4@1+` | 1 | 0 |  |  |  |
| UI_radarMapDataChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x2C8 (712) UI_roadCurvature

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_roadCurvC0 | `0\|11@1-` | 0.02 | 0 | -20.48 to 20.46 | m |  |
| UI_roadCurvC1 | `11\|10@1-` | 0.00075 | 0 | -0.384 to 0.38325 | 1 |  |
| UI_roadCurvC2 | `21\|14@1-` | 7.5e-06 | 0 | -0.03072 to 0.03071625 | 1/m |  |
| UI_roadCurvC3 | `35\|13@1-` | 3e-08 | 0 | -0.00012288 to 0.00012285 | 1/m2 |  |
| UI_roadCurvRange | `48\|6@1+` | 4 | 0 | 0 to 252 | m |  |
| UI_roadCurvHealth | `54\|2@1+` | 1 | 0 |  |  |  |
| UI_roadCurvChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x246 (582) UI_solarData

5 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_solarAzimuthAngle | `0\|16@1-` | 1 | 0 | 0 to 360 | deg |  |
| UI_solarAzimuthAngleCarRef | `16\|9@1-` | 1 | 0 | -180 to 180 | deg |  |
| UI_isSunUp | `25\|1@1+` | 1 | 0 |  |  |  |
| UI_solarElevationAngle | `32\|8@1-` | 1 | 0 | -90 to 90 | deg |  |

</details>

### 0x338 (824) UI_status

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>28 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_touchActive | `0\|1@1+` | 1 | 0 |  |  |  |
| UI_audioActive | `1\|1@1+` | 1 | 0 |  |  |  |
| UI_bluetoothActive | `2\|1@1+` | 1 | 0 |  |  |  |
| UI_cellActive | `3\|1@1+` | 1 | 0 |  |  |  |
| UI_displayReady | `4\|1@1+` | 1 | 0 |  |  |  |
| UI_gpsActive | `5\|1@1+` | 1 | 0 |  |  |  |
| UI_wifiConnected | `6\|1@1+` | 1 | 0 |  |  |  |
| UI_systemActive | `7\|1@1+` | 1 | 0 |  |  |  |
| UI_xmActive | `8\|1@1+` | 1 | 0 |  |  |  |
| UI_displayOn | `9\|1@1+` | 1 | 0 |  |  |  |
| UI_readyForDrive | `10\|1@1+` | 1 | 0 |  |  |  |
| UI_cellConnected | `11\|1@1+` | 1 | 0 |  |  |  |
| UI_vpnActive | `12\|1@1+` | 1 | 0 |  |  |  |
| UI_wifiActive | `13\|1@1+` | 1 | 0 |  |  |  |
| UI_cameraActive | `14\|1@1+` | 1 | 0 |  |  |  |
| UI_usbActive | `15\|1@1+` | 1 | 0 |  |  |  |
| UI_screenshotActive | `16\|1@1+` | 1 | 0 |  |  |  |
| UI_monitorModemPower | `17\|1@1+` | 1 | 0 |  |  |  |
| UI_factoryReset | `18\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| UI_cellNetworkTechnology | `20\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| UI_tegraCoreTemperature | `24\|8@1+` | 1 | -64 |  | deg C |  |
| UI_tegraAmbientTemperature | `32\|8@1+` | 1 | -64 |  | deg C |  |
| UI_googleWifiUsages | `40\|8@1+` | 1 | 0 |  |  |  |
| UI_autopilotTrial | `48\|2@1+` | 1 | 0 |  |  |  |
| UI_cellSignalBars | `50\|3@1+` | 1 | 0 | 0 to 7 |  |  |
| UI_hardwareType | `53\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| UI_developmentCar | `55\|1@1+` | 1 | 0 |  |  |  |
| UI_cellReceiverPower | `56\|8@1+` | 1 | -128 | -128 to 127 | dB |  |

</details>

### 0x428 (1064) UI_telemetryControl

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>17 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UI_TCR_enable | `0\|1@1+` | 1 | 0 |  |  |  |
| UI_TCR_moveStateStanding | `1\|1@1+` | 1 | 0 |  |  |  |
| UI_TCR_moveStateStopped | `2\|1@1+` | 1 | 0 |  |  |  |
| UI_TCR_moveStateMoving | `3\|1@1+` | 1 | 0 |  |  |  |
| UI_TCR_moveStateIndeterm | `4\|1@1+` | 1 | 0 |  |  |  |
| UI_TCR_classConstElem | `5\|1@1+` | 1 | 0 |  |  |  |
| UI_TCR_classMovingPed | `6\|1@1+` | 1 | 0 |  |  |  |
| UI_TCR_classMovingTwoWheel | `7\|1@1+` | 1 | 0 |  |  |  |
| UI_TCR_classMovingFourWheel | `8\|1@1+` | 1 | 0 |  |  |  |
| UI_TCR_classUnknown | `9\|1@1+` | 1 | 0 |  |  |  |
| UI_TCR_downSampleFactor | `16\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| UI_TCR_wExist | `24\|5@1+` | 1 | 0 | 0 to 31 |  |  |
| UI_TCR_vehSpeed | `32\|8@1+` | 1 | 0 |  |  |  |
| UI_TCR_minRCS | `40\|8@1+` | 0.25 | -14 | -14 to 49.75 | dB |  |
| UI_TCR_maxDy | `48\|5@1+` | 0.5 | 0 | 0 to 15.5 | m |  |
| UI_TCR_maxObjects | `56\|5@1+` | 1 | 0 | 0 to 31 |  |  |
| UI_TCR_maxRoadClass | `61\|3@1+` | 1 | 0 | 0 to 7 |  |  |

</details>

### 0x399 (921) AutopilotStatus

8 bytes, send rate not in the file, sender in the file: XXX.

<details><summary>26 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| autopilotStatus | `0\|4@1+` | 1 | 0 |  |  | 5 ACTIVE_NAVIGATE_ON_AUTOPILOT, 4 ACTIVE_2, 3 ACTIVE_1, 2 AVAILABLE, 1 UNAVAILABLE, 0 DISABLED |
| DAS_blindSpotRearLeft | `4\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 WARNING_LEVEL_2, 1 WARNING_LEVEL_1, 0 NO_WARNING |
| DAS_blindSpotRearRight | `6\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 WARNING_LEVEL_2, 1 WARNING_LEVEL_1, 0 NO_WARNING |
| DAS_fusedSpeedLimit | `8\|5@1+` | 5 | 0 | 0 to 150 | kph/mph | 31 NONE, 0 UNKNOWN_SNA |
| DAS_suppressSpeedWarning | `13\|1@1+` | 1 | 0 |  |  | 1 Suppress_Speed_Warning, 0 Do_Not_Suppress |
| DAS_summonObstacle | `14\|1@1+` | 1 | 0 |  |  |  |
| DAS_summonClearedGate | `15\|1@1+` | 1 | 0 |  |  |  |
| DAS_visionOnlySpeedLimit | `16\|5@1+` | 5 | 0 | 0 to 150 | kph/mph | 31 NONE, 0 UNKNOWN_SNA |
| DAS_heaterState | `21\|1@1+` | 1 | 0 |  |  | 1 HEATER_ON, 0 HEATER_OFF_SNA |
| DAS_forwardCollisionWarning | `22\|2@1+` | 1 | 0 |  |  | 3 SNA, 1 FORWARD_COLLISION_WARNING, 0 NONE |
| DAS_autoparkReady | `24\|1@1+` | 1 | 0 | 0 to 1 |  | 1 AUTOPARK_READY, 0 AUTOPARK_UNAVAILABLE |
| DAS_autoParked | `25\|1@1+` | 1 | 0 |  |  |  |
| DAS_autoparkWaitingForBrake | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_summonFwdLeashReached | `28\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_summonRvsLeashReached | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_sideCollisionAvoid | `30\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 AVOID_RIGHT, 1 AVOID_LEFT, 0 NONE |
| DAS_sideCollisionWarning | `32\|2@1+` | 1 | 0 |  |  | 3 WARN_LEFT_RIGHT, 2 WARN_RIGHT, 1 WARN_LEFT, 0 NONE |
| DAS_sideCollisionInhibit | `34\|1@1+` | 1 | 0 |  |  | 1 INHIBIT, 0 NO_INHIBIT |
| DAS_csaState | `35\|2@1+` | 1 | 0 |  |  | 3 CSA_EXTERNAL_STATE_HOLD, 2 CSA_EXTERNAL_STATE_ENABLE, 1 CSA_EXTERNAL_STATE_AVAILABLE, 0 CSA_EXTERNAL_STATE_UNAVAILABLE |
| DAS_laneDepartureWarning | `37\|3@1+` | 1 | 0 |  |  | 5 SNA, 4 RIGHT_WARNING_SEVERE, 3 LEFT_WARNING_SEVERE, 2 RIGHT_WARNING, 1 LEFT_WARNING, 0 NONE |
| DAS_fleetSpeedState | `40\|2@1+` | 1 | 0 |  |  | 3 FLEETSPEED_HOLD, 2 FLEETSPEED_ACTIVE, 1 FLEETSPEED_AVAILABLE, 0 FLEETSPEED_UNAVAILABLE |
| DAS_autopilotHandsOnState | `42\|4@1+` | 1 | 0 |  |  | 15 LC_HANDS_ON_SNA, 8 LC_HANDS_ON_SUSPENDED, 7 LC_HANDS_ON_REQD_STRUCK_OUT, 5 LC_HANDS_ON_REQD_CHIME_2, 4 LC_HANDS_ON_REQD_CHIME_1, 3 LC_HANDS_ON_REQD_VISUAL, 2 LC_HANDS_ON_REQD_NOT_DETECTED, 1 LC_HANDS_ON_REQD_DETECTED, ... |
| DAS_autoLaneChangeState | `46\|5@1+` | 1 | 0 |  |  | 31 ALC_SNA, 30 ALC_ABORT_MISSION_PLAN_INVALID, 29 ALC_ABORT_TIMEOUT, 28 ALC_WAITING_HANDS_ON, 27 ALC_BLOCKED_LANE_TYPE_R, 26 ALC_BLOCKED_LANE_TYPE_L, 25 ALC_BLOCKED_VEH_TTC_AND_USS_R, 24 ALC_BLOCKED_VEH_TTC_R, ... |
| DAS_summonAvailable | `51\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DAS_statusCounter | `52\|4@1+` | 1 | 0 |  |  |  |
| DAS_statusChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x389 (905) DAS_status2

8 bytes, send rate not in the file, sender in the file: XXX.

<details><summary>17 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_accSpeedLimit | `0\|10@1+` | 0.2 | 0 | 0 to 204.6 | mph | 1023 SNA, 0 NONE |
| DAS_pmmObstacleSeverity | `10\|3@1+` | 1 | 0 | 0 to 7 |  | 7 PMM_SNA, 6 PMM_ACCEL_LIMIT, 5 PMM_CRASH_FRONT, 4 PMM_CRASH_REAR, 3 PMM_BRAKE_REQUEST, 2 PMM_IMMINENT_FRONT, 1 PMM_IMMINENT_REAR, 0 PMM_NONE |
| DAS_pmmLoggingRequest | `13\|1@1+` | 1 | 0 | 0 to 1 |  | 1 TRUE, 0 FALSE |
| DAS_activationFailureStatus | `14\|2@1+` | 1 | 0 | 0 to 1 |  | 2 LC_ACTIVATION_FAILED_2, 1 LC_ACTIVATION_FAILED_1, 0 LC_ACTIVATION_IDLE |
| DAS_pmmUltrasonicsFaultReason | `16\|3@1+` | 1 | 0 | 0 to 7 |  | 4 PMM_ULTRASONICS_INVALID_MIA, 3 PMM_ULTRASONICS_BLOCKED_BOTH, 2 PMM_ULTRASONICS_BLOCKED_REAR, 1 PMM_ULTRASONICS_BLOCKED_FRONT, 0 PMM_ULTRASONICS_NO_FAULT |
| DAS_pmmRadarFaultReason | `19\|2@1+` | 1 | 0 | 0 to 3 |  | 2 PMM_RADAR_INVALID_MIA, 1 PMM_RADAR_BLOCKED_FRONT, 0 PMM_RADAR_NO_FAULT |
| DAS_pmmSysFaultReason | `21\|3@1+` | 1 | 0 | 0 to 7 |  | 7 PMM_FAULT_BRAKE_PEDAL_INHIBIT, 6 PMM_FAULT_ROAD_TYPE, 5 PMM_FAULT_DISABLED_BY_USER, 4 PMM_FAULT_STEERING_ANGLE_RATE, 3 PMM_FAULT_DI_FAULT, 2 PMM_FAULT_SPEED, 1 PMM_FAULT_DAS_DISABLED, 0 PMM_FAULT_NONE |
| DAS_pmmCameraFaultReason | `24\|2@1+` | 1 | 0 | 0 to 3 |  | 2 PMM_CAMERA_INVALID_MIA, 1 PMM_CAMERA_BLOCKED_FRONT, 0 PMM_CAMERA_NO_FAULT |
| DAS_ACC_report | `26\|5@1+` | 1 | 0 |  |  | 24 ACC_REPORT_BEHAVIOR_REPORT, 23 ACC_REPORT_CAMERA_ONLY, 22 ACC_REPORT_RADAR_OBJ_FIVE, 21 ACC_REPORT_CIPV_CUTTING_OUT, 20 ACC_REPORT_MCVLR_IN_PATH, 19 ACC_REPORT_MCVLR_DPP, 18 ACC_REPORT_FLEET_SPEEDS, 17 ACC_REPORT_TARGET_MCP, ... |
| DAS_lssState | `31\|3@1+` | 1 | 0 |  |  | 7 LSS_STATE_OFF, 6 LSS_STATE_ABORT, 5 LSS_STATE_BLINDSPOT, 4 LSS_STATE_MONITOR, 3 LSS_STATE_ELK, 2 LSS_STATE_LKA, 1 LSS_STATE_LDW, 0 LSS_STATE_FAULT |
| DAS_radarTelemetry | `34\|2@1+` | 1 | 0 |  |  | 2 RADAR_TELEMETRY_URGENT, 1 RADAR_TELEMETRY_NORMAL, 0 RADAR_TELEMETRY_IDLE |
| DAS_robState | `36\|2@1+` | 1 | 0 | 0 to 3 |  | 3 ROB_STATE_MAPLESS, 2 ROB_STATE_ACTIVE, 1 ROB_STATE_MEASURE, 0 ROB_STATE_INHIBITED |
| DAS_driverInteractionLevel | `38\|2@1+` | 1 | 0 | 0 to 3 |  | 2 CONTINUED_DRIVER_NOT_INTERACTING, 1 DRIVER_NOT_INTERACTING, 0 DRIVER_INTERACTING |
| DAS_ppOffsetDesiredRamp | `40\|8@1+` | 0.01 | -1.28 | -1.28 to 1.27 | m | 128 PP_NO_OFFSET |
| DAS_longCollisionWarning | `48\|4@1+` | 1 | 0 | 0 to 15 |  | 15 FCM_LONG_COLLISION_WARNING_SNA, 12 FCM_LONG_COLLISION_WARNING_VEHICLE_CIPV2, 11 FCM_LONG_COLLISION_WARNING_VEHICLE_MCVR2, 10 FCM_LONG_COLLISION_WARNING_VEHICLE_MCVR, 9 FCM_LONG_COLLISION_WARNING_VEHICLE_MCVL2, 8 FCM_LONG_COLLISION_WARNING_VEHICLE_MCVL, 7 FCM_LONG_COLLISION_WARNING_VEHICLE_CUTIN, 6 FCM_LONG_COLLISION_WARNING_VEHICLE_CIPV, ... |
| DAS_status2Counter | `52\|4@1+` | 1 | 0 |  |  |  |
| DAS_status2Checksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x3E9 (1001) DAS_bodyControls

8 bytes, send rate not in the file, sender in the file: XXX.

<details><summary>9 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_headlightRequest | `0\|2@1+` | 1 | 0 | 0 to 3 |  | 3 DAS_HEADLIGHT_REQUEST_INVALID, 1 DAS_HEADLIGHT_REQUEST_ON, 0 DAS_HEADLIGHT_REQUEST_OFF |
| DAS_hazardLightRequest | `2\|2@1+` | 1 | 0 | 0 to 3 |  | 3 DAS_REQUEST_HAZARDS_SNA, 2 DAS_REQUEST_HAZARDS_UNUSED, 1 DAS_REQUEST_HAZARDS_ON, 0 DAS_REQUEST_HAZARDS_OFF |
| DAS_wiperSpeed | `4\|4@1+` | 1 | 0 | 0 to 15 |  | 15 DAS_WIPER_SPEED_INVALID, 14 DAS_WIPER_SPEED_14, 13 DAS_WIPER_SPEED_13, 12 DAS_WIPER_SPEED_12, 11 DAS_WIPER_SPEED_11, 10 DAS_WIPER_SPEED_10, 9 DAS_WIPER_SPEED_9, 8 DAS_WIPER_SPEED_8, ... |
| DAS_turnIndicatorRequest | `8\|2@1+` | 1 | 0 | 0 to 3 |  | 3 DAS_TURN_INDICATOR_CANCEL, 2 DAS_TURN_INDICATOR_RIGHT, 1 DAS_TURN_INDICATOR_LEFT, 0 DAS_TURN_INDICATOR_NONE |
| DAS_highLowBeamDecision | `10\|2@1+` | 1 | 0 | 0 to 3 |  | 3 DAS_HIGH_BEAM_SNA, 2 DAS_HIGH_BEAM_ON, 1 DAS_HIGH_BEAM_OFF, 0 DAS_HIGH_BEAM_UNDECIDED |
| DAS_highLowBeamOffReason | `12\|3@1+` | 1 | 0 | 0 to 4 |  | 5 HIGH_BEAM_OFF_REASON_SNA, 4 HIGH_BEAM_OFF_REASON_HEAD_LIGHT, 3 HIGH_BEAM_OFF_REASON_AMBIENT_LIGHT, 2 HIGH_BEAM_OFF_REASON_MOVING_RADAR_TARGET, 1 HIGH_BEAM_OFF_REASON_MOVING_VISION_TARGET, 0 HIGH_BEAM_ON |
| DAS_turnIndicatorRequestReason | `16\|4@1+` | 1 | 0 | 0 to 15 |  | 6 DAS_ACTIVE_COMMANDED_LANE_CHANGE, 5 DAS_CANCEL_FORK, 4 DAS_CANCEL_LANE_CHANGE, 3 DAS_ACTIVE_FORK, 2 DAS_ACTIVE_SPEED_LANE_CHANGE, 1 DAS_ACTIVE_NAV_LANE_CHANGE, 0 DAS_NONE |
| DAS_bodyControlsCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DAS_bodyControlsChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

## Model S, from opendbc (comma.ai), Model S powertrain bus

File: [`tesla_model_s_autopilot_screen_opendbc_powertrain.dbc`](tesla_model_s_autopilot_screen_opendbc_powertrain.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x2BF | 703 | DAS_control | 8 |  | 9 |

### 0x2BF (703) DAS_control

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>9 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DAS_setSpeed | `0\|12@1+` | 0.1 | 0 | 0 to 409.4 | kph | 4095 SNA |
| DAS_accState | `12\|4@1+` | 1 | 0 |  |  | 15 FAULT_SNA, 13 ACC_CANCEL_GENERIC_SILENT, 11 APC_SELFPARK_START, 10 APC_UNPARK_COMPLETE, 9 APC_PAUSE, 8 APC_ABORT, 7 APC_COMPLETE, 6 APC_FORWARD, ... |
| DAS_aebEvent | `16\|2@1+` | 1 | 0 | 0 to 3 |  | 3 AEB_SNA, 2 AEB_FAULT, 1 AEB_ACTIVE, 0 AEB_NOT_ACTIVE |
| DAS_jerkMin | `18\|9@1+` | 0.03 | -15.232 | -15.232 to 0.098 | m/s^3 | 511 SNA |
| DAS_jerkMax | `27\|8@1+` | 0.059 | 0 | 0 to 15.045 | m/s^3 | 255 SNA |
| DAS_accelMin | `35\|9@1+` | 0.04 | -15 | -15 to 5.44 | m/s^2 | 511 SNA |
| DAS_accelMax | `44\|9@1+` | 0.04 | -15 | -15 to 5.44 | m/s^2 | 511 SNA |
| DAS_controlCounter | `53\|3@1+` | 1 | 0 |  |  |  |
| DAS_controlChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>
