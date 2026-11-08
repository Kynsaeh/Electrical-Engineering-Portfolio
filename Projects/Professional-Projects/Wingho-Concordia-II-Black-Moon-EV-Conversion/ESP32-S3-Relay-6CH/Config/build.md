# Build settings and house rules

For the arduino-cli command lines, the compile-everything script, upload steps, and per-sketch tuning notes, see `Setup/firmware-build.md` and `Setup/verify-all.ps1`. This file holds the settings and the rules.

## Arduino IDE

| Setting | Value |
| --- | --- |
| Core | arduino-esp32 **3.3.10** |
| Board | **ESP32S3 Dev Module** |
| USB CDC On Boot | **Enabled** (otherwise `Serial` is silent over USB-C) |
| Upload | USB-C, native USB. No UART bridge on this board |
| Serial monitor | 115200 |

Sketch folders must match the sketch filename: `Output/<name>/<name>.ino`.

## Libraries (as the stages need them)

| Library | Version | Used from |
| --- | --- | --- |
| `driver/twai.h` (in core) | core | Stage 0 |
| ElegantOTA | 3.1.7, at `/update` | Stage 3 |
| ArduinoJson | v7 | if a web status page is added |
| Preferences (NVS, in core) | core | only if persistence is ever needed |

## API traps in arduino-esp32 3.x

- `ledcAttach(pin, freq, resolution)` replaced `ledcSetup` + `ledcAttachPin`.
- `rgbLedWrite(pin, r, g, b)` drives the onboard WS2812. **This board's WS2812 takes RGB byte order, not the GRB the core assumes**: red came out green on the bench (2026-09-22). Every sketch wraps it in `rgbWrite(r, g, b)` which swaps R and G. Use the wrapper.
- `SET_LOOP_TASK_STACK_SIZE()` goes after the includes, not inside the include block.
- Types, structs, enums and globals above the first function body, or the auto-prototype pass produces `'SomeType' does not name a type` on an unrelated line.

## Versioning

- Complete files every version, never diffs.
- Filename and banner carry the same version. Bump both.
- Confirm what is running by the boot banner over serial, never by filename.
