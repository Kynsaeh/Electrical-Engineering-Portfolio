// One X27 gauge stepper driven through a DRV8908-Q1 over SPI.
//
// The drive and the checks come from X27-SPI-Test, proven on the bench 2026-11-17
// (0 bad SPI replies in over 100,000 writes, up to a 500 deg/s peak). Here the needle
// follows a target angle instead of running sweeps.
//
// Stepping runs from an esp_timer, which ESP-IDF dispatches from its own task on
// core 0. Arduino's loop() runs on core 1, so serial printing and CAN can't make the
// needle stutter.
//
// Angles are degrees clockwise of rest. Rest is the zero mark, 5 deg clockwise of the
// motor's counter-clockwise stop: the bottom of every scale (FR-26).

#pragma once
#include <Arduino.h>

namespace x27 {

enum class State : uint8_t {
  Off,       // outputs off, position unknown; home() starts it again
  Faulted,   // a reply check failed: outputs off, retried every 5 s
  Starting,  // chip set up, coils about to be energised
  Homing,    // driving into the stop (FR-27)
  Tracking,  // following setTarget()
};

struct Status {
  State       state;
  float       needleDeg;    // where the needle is now (NAN unless Tracking)
  float       targetDeg;    // where it is heading
  uint32_t    writes;       // SPI step writes since power-up
  uint32_t    badReplies;   // garbled or mismatched replies since power-up
  uint32_t    worstLateUs;  // worst step lateness since the last status() call
  uint8_t     lastStatus;   // status byte of the last good reply
  const char *fault;        // why it stopped (nullptr if it hasn't)
  bool        nFaultLow;    // the DRV8908's nFAULT pin
};

// Pins, SPI, a link check (printed), chip set-up, then homing starts in the background.
void begin();

// Where the needle should point, in degrees clockwise of rest. Clamped to the travel.
void setTarget(float degFromRest);

// Home again. From Off or Faulted it sets the chip up first.
void home();

// Outputs off. The motor stays off until home().
void off();

// Call from loop(): retries the set-up 5 s after a fault.
void service(uint32_t nowMs);

// A snapshot for the report. Resets worstLateUs.
Status status();

State currentState();

const char *stateName(State s);

}  // namespace x27
