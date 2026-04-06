#include "indicator.h" // Own module header (public API declarations)
#include "config.h"    // PIN_GREEN_LED, PIN_BUZZER constants
#include <Arduino.h>   // Core Arduino API: pinMode, digitalWrite, delay

void indicator_init() {
  pinMode(PIN_GREEN_LED,
          OUTPUT); // Green LED indicates available slots / gate operation
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer alerts driver when parking lot is full
  digitalWrite(PIN_GREEN_LED,
               LOW); // LED starts off — no gate activity at power-on
  digitalWrite(PIN_BUZZER,
               LOW); // Buzzer starts off — no alert condition at power-on
}

void indicator_setGreenLed(bool on) {
  digitalWrite(PIN_GREEN_LED,
               on ? HIGH : LOW); // HIGH turns LED on; LOW turns it off
}

void indicator_buzzFor(unsigned long durationMs) {
  digitalWrite(PIN_BUZZER, HIGH); // Activate the buzzer
  delay(durationMs); // Keep buzzer on for the requested duration (blocking)
  digitalWrite(PIN_BUZZER,
               LOW); // Deactivate the buzzer after the duration has elapsed
}
