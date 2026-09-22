# SKI (1995 Range Rover EV) reference code

Black Moon is a port of SKI's *lessons*, not its code. These files are here to read, not to copy wholesale. See `CLAUDE.md` for what must never be reused.

## What to borrow

| From | Reuse | Do not reuse |
| --- | --- | --- |
| `aem_node_*.ino` | TWAI init (`driver/twai.h`, `twai_driver_install`, `twai_receive`). The compiled-out GPIO gear-select path: `applyGearOutputs()`, `GEARSEL_BBM_MS 25`, `GEARSEL_BOOT GEAR_PARK`, 5 km/h direction-flip interlock. Set `GEAROUT_HAS_NEUTRAL 1` and `GEAROUT_ACTIVE_HIGH 1` | `decodeGearFromM100()`, SKI gear numbering, `AemStatusMsg`, anything ESP-NOW, the keypad emulator unless bench test 2 fails |
| `rrc_eas_controller_*.ino` | Working code on the **same Waveshare board**: relay pins, buttons on GPIO 4/5/6, OTA, NVS | The EAS logic |
| `ski_knob_*.ino` | Truth reconcile, bounded resend, park coupling order, speed gate, as logic only | Display code, ESP-NOW |
| `SKI_engineering_handoff.md`, `SKI_project_instructions.md` | House rules, struct contract lesson, gear rules | |

## Where the originals are

Russ's backup on the NAS, `\\ESC-NAS\Electric Supercar Shared\russ's backup\Electric supercar\`. The folder tree is deeply nested and duplicated; filenames and version banners disagree, so confirm a file by its banner.

Newest copies found in the backup as of 2026-09-22:

| Family | File | Path under `Rangrover\v3.0 forked on car now all 3 nodes\` | Date |
| --- | --- | --- | --- |
| aem_node | `aem_node_v1_9_9.ino` (banner matches) | `aem node\aem_node_v1_9_9 working espnow shifting 7.27.26\` | 2026-07-23 |
| ski_knob | `ski_knob_v3_3.ino` | `Gear select knob\Tony's knob\ski_knob_v3_3 working dpio 7.23.26\` | 2026-07-23 |
| rrc_eas | `rrc_eas_controller_v4_1_ota.ino` | `eas\rrc_eas_controller_v4_1_ota on unit\` | 2026-07-06 |
| docs | `SKI_engineering_handoff.md`, `SKI_project_instructions.md` | `..\braden\context\` | 2026-07-14 |

Also on the share, outside the backup, in `\\ESC-NAS\Electric Supercar Shared\arduino ide stuff\`:

| Family | File | Date | Note |
| --- | --- | --- | --- |
| ski_parkbrake | `ski_parkbrake_v1_2.ino` | 2026-07-31 | the only park-brake sketch on the share |
| can_logger | `can_logger_notouch_5.0.0.ino` | 2026-09-03 | newest house TWAI listen-only pattern |
| ski_knob | `ski_knob_v1_5.ino` | 2026-07-22 | older than v3_3, not copied |

**The versions the handoff names do not exist on the share.** `aem_node_v1_9_17`, `rrc_eas_controller_v4_5_ota`, `ski_knob_amoled_v4_0` and `ski_parkbrake_v2_2` were searched for across russ's backup, the Vehicles tree, and the arduino ide stuff folder on 2026-09-22 and are not there. Treat the files in this folder as the newest available and do not search again unless someone says they have restored a newer backup. Copies here are named with their version and source date.
