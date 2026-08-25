/*
 * ESP32-Blink — first program.
 * Blinks the onboard LED and prints a heartbeat over USB serial so you can
 * confirm both GPIO output and the serial link are working.
 *
 * Onboard LED on most ESP32 DevKitC / WROOM-32 boards is GPIO 2.
 * If your board's LED is on a different pin, change LED_PIN below.
 */
#include <Arduino.h>

const int LED_PIN = 2;
uint32_t count = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("\nESP32 up. Blinking LED on GPIO 2...");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(500);
  digitalWrite(LED_PIN, LOW);
  delay(500);
  Serial.printf("blink %lu\n", ++count);
}
