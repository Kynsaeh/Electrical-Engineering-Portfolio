/*
 * ESP32-Blink — cyan indicator.
 *
 * The onboard LED on GPIO 2 is a single-color blue die, so it cannot produce
 * cyan. Cyan is green + blue mixed, which needs an actual RGB part. This
 * supports both common options — pick one with LED_MODE below.
 *
 *   MODE_RGB_PWM   Discrete RGB LED, 3 GPIOs + 3 resistors. Cyan = green and
 *                  blue on, red off. Uses the LEDC peripheral for PWM.
 *   MODE_NEOPIXEL  WS2812 / NeoPixel, 1 data GPIO. Cyan = RGB(0, 255, 255).
 *
 * The onboard blue LED keeps blinking as a heartbeat either way, so there is
 * always visible proof the firmware is alive even with nothing wired up.
 */
#include <Arduino.h>

#define MODE_RGB_PWM  0
#define MODE_NEOPIXEL 1

// ---- pick your hardware here ----
#define LED_MODE MODE_RGB_PWM

// Set to 1 if your RGB LED is common ANODE (longest leg goes to 3V3).
// Common cathode (longest leg to GND) is more typical in starter kits.
#define RGB_COMMON_ANODE 0

// Overall brightness, 0-255. Green dies are usually brighter than blue, so
// lower GREEN_TRIM if the mix looks minty instead of cyan.
const uint8_t BRIGHTNESS = 255;
const uint8_t GREEN_TRIM = 255;

// Safe GPIOs — deliberately avoiding strapping pins 0, 2, 12, 15.
const int PIN_R = 25;
const int PIN_G = 26;
const int PIN_B = 27;
const int PIN_NEOPIXEL = 4;

const int LED_PIN = 2;  // onboard blue heartbeat
uint32_t count = 0;

// Arduino-ESP32 core 2.0.17 uses the channel-based LEDC API:
// ledcSetup(channel, ...) + ledcAttachPin(pin, channel), then ledcWrite(channel, duty).
const int PWM_FREQ = 5000;
const int PWM_RES  = 8;
const int CH_R = 0;
const int CH_G = 1;
const int CH_B = 2;

static uint8_t level(uint8_t v) {
  uint8_t scaled = (uint16_t)v * BRIGHTNESS / 255;
  return RGB_COMMON_ANODE ? 255 - scaled : scaled;
}

static void setColor(uint8_t r, uint8_t g, uint8_t b) {
#if LED_MODE == MODE_RGB_PWM
  ledcWrite(CH_R, level(r));
  ledcWrite(CH_G, level((uint16_t)g * GREEN_TRIM / 255));
  ledcWrite(CH_B, level(b));
#else
  neopixelWrite(PIN_NEOPIXEL, (uint16_t)r * BRIGHTNESS / 255,
                (uint16_t)g * GREEN_TRIM * BRIGHTNESS / 65025,
                (uint16_t)b * BRIGHTNESS / 255);
#endif
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

#if LED_MODE == MODE_RGB_PWM
  ledcSetup(CH_R, PWM_FREQ, PWM_RES);
  ledcSetup(CH_G, PWM_FREQ, PWM_RES);
  ledcSetup(CH_B, PWM_FREQ, PWM_RES);
  ledcAttachPin(PIN_R, CH_R);
  ledcAttachPin(PIN_G, CH_G);
  ledcAttachPin(PIN_B, CH_B);
  Serial.println("\nESP32 up. Cyan on RGB LED (GPIO 26 green + 27 blue).");
#else
  Serial.println("\nESP32 up. Cyan on WS2812 (GPIO 4).");
#endif

  setColor(0, 255, 255);  // cyan: red off, green + blue full
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(500);
  digitalWrite(LED_PIN, LOW);
  delay(500);
  Serial.printf("cyan holding, blink %lu\n", ++count);
}
