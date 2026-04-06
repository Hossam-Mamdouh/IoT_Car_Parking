#include "gate_motor.h" // Own module header (public API declarations)
#include "config.h"     // Motor pin assignments and gate timing constants
#include <Arduino.h>    // Core Arduino API: pinMode, digitalWrite, delay

void gateMotor_init() {
  pinMode(PIN_IN1, OUTPUT);   // L293D IN1: exit gate forward drive pin
  pinMode(PIN_IN2, OUTPUT);   // L293D IN2: exit gate reverse drive pin
  pinMode(PIN_IN3, OUTPUT);   // L293D IN3: entry gate forward drive pin
  pinMode(PIN_IN4, OUTPUT);   // L293D IN4: entry gate reverse drive pin
  digitalWrite(PIN_IN1, LOW); // Ensure exit gate motor is idle at startup
  digitalWrite(PIN_IN2, LOW); // Ensure exit gate motor reverse is idle
  digitalWrite(PIN_IN3, LOW); // Ensure entry gate motor is idle at startup
  digitalWrite(PIN_IN4, LOW); // Ensure entry gate motor reverse is idle
}

void gateMotor_openEntryGate() {
  digitalWrite(PIN_IN3, HIGH); // Drive entry gate motor forward to open
  digitalWrite(PIN_IN4, LOW);  // Keep reverse channel off during forward drive
  delay(GATE_OPEN_DRIVE_MS);   // Run motor for GATE_OPEN_DRIVE_MS to fully open
                               // the gate

  digitalWrite(PIN_IN3, LOW); // Stop motor → gate is now fully open
  digitalWrite(PIN_IN4, LOW); // Keep reverse channel off during hold
  delay(GATE_HOLD_OPEN_MS); // Hold gate open for GATE_HOLD_OPEN_MS to allow car
                            // passage

  digitalWrite(PIN_IN3, LOW);  // Disable forward channel during close
  digitalWrite(PIN_IN4, HIGH); // Drive entry gate motor in reverse to close
  delay(GATE_CLOSE_DRIVE_MS);  // Run motor for GATE_CLOSE_DRIVE_MS to fully
                               // close the gate

  digitalWrite(PIN_IN3, LOW); // Stop reverse drive → gate is fully closed
  digitalWrite(PIN_IN4, LOW); // Ensure reverse channel returns to idle
}

void gateMotor_openExitGate() {
  digitalWrite(PIN_IN1, HIGH); // Drive exit gate motor forward to open
  digitalWrite(PIN_IN2, LOW);  // Keep reverse channel off during forward drive
  delay(GATE_OPEN_DRIVE_MS);   // Run motor for GATE_OPEN_DRIVE_MS to fully open
                               // the gate

  digitalWrite(PIN_IN1, LOW); // Stop motor → gate is now fully open
  digitalWrite(PIN_IN2, LOW); // Keep reverse channel off during hold
  delay(GATE_HOLD_OPEN_MS); // Hold gate open for GATE_HOLD_OPEN_MS to allow car
                            // passage

  digitalWrite(PIN_IN1, LOW);  // Disable forward channel during close
  digitalWrite(PIN_IN2, HIGH); // Drive exit gate motor in reverse to close
  delay(GATE_CLOSE_DRIVE_MS);  // Run motor for GATE_CLOSE_DRIVE_MS to fully
                               // close the gate

  digitalWrite(PIN_IN1, LOW); // Stop reverse drive → gate is fully closed
  digitalWrite(PIN_IN2, LOW); // Ensure reverse channel returns to idle
}
