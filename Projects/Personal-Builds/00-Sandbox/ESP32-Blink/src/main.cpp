/*
 * ESP32-Blink — cyan heartbeat on the Waveshare ESP32-S3-Relay-6CH.
 *
 * This board has no plain LED. Its only indicator is a WS2812 RGB LED on
 * GPIO 38, so the heartbeat is the RGB blinking cyan: 500 ms on, 500 ms off.
 *
 * Do NOT use the classic-ESP32 pins here:
 *   GPIO 1, 2, 41, 42, 45, 46 drive relays CH1..CH6 (a "blink" on GPIO 2
 *   would click relay CH2 every half second).
 *   GPIO 26..32 are the flash bus on the WROOM-1 module.
 *
 * Bench finding 2026-09-22 (Black Moon sniffer): this board's WS2812 takes
 * its bytes in RGB order, not the GRB order rgbLedWrite() assumes, so R and
 * G are swapped in rgbWrite() and every colour below reads as written.
 *
 * Built on arduino-esp32 3.x (pioarduino platform).
 */
#include <Arduino.h>

const int PIN_RGB = 38;

// Overall brightness 0-255. The die is bright; 64 is comfortable on a bench.
const uint8_t BRIGHTNESS = 64;

uint32_t count = 0;

static void rgbWrite(uint8_t r, uint8_t g, uint8_t b) {
  rgbLedWrite(PIN_RGB,
              (uint16_t)g * BRIGHTNESS / 255,   // swapped on purpose, see header
              (uint16_t)r * BRIGHTNESS / 255,
              (uint16_t)b * BRIGHTNESS / 255);
}

void setup() {
  Serial.begin(115200);
  delay(300);  // give the USB-CDC port a moment to enumerate
  Serial.println("\nESP32-S3-Relay-6CH up. Cyan heartbeat on WS2812 (GPIO 38).");
  Serial.println("Relay pins 1/2/41/42/45/46 are not configured or driven.");
}

void loop() {
  rgbWrite(0, 255, 255);  // cyan: red off, green + blue on
  delay(500);
  rgbWrite(0, 0, 0);
  delay(500);
  Serial.printf("cyan blink %lu\n", ++count);
}
