#pragma once // Prevent multiple inclusions of this header

// Configure all four L293D motor control pins as OUTPUT and set them to idle
// (LOW)
void gateMotor_init();

// Open the entry gate, hold open, then close (blocking — uses delays
// internally)
void gateMotor_openEntryGate();

// Open the exit gate, hold open, then close (blocking — uses delays internally)
void gateMotor_openExitGate();
