#pragma once // Prevent multiple inclusions of this header

// Configure green LED and buzzer pins as OUTPUT and ensure both start off
void indicator_init();

// Turn the green LED on (true) or off (false)
void indicator_setGreenLed(bool on);

// Sound the buzzer for the given duration in milliseconds (blocking)
void indicator_buzzFor(unsigned long durationMs);
