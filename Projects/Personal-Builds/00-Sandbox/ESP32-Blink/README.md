# ESP32 Blink

PlatformIO blink for the Waveshare ESP32-S3-Relay-6CH board. The board has no plain
LED, so the sketch blinks the WS2812 RGB LED on GPIO 38 cyan and leaves every relay pin
alone. It also corrects the board's RGB colour order, found on the Black Moon bench.

Build and flash: `pio run -t upload`, then `pio device monitor` (115200 baud).
