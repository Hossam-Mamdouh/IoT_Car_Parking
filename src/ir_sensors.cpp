#include "ir_sensors.h" // Own module header (public API declarations)
#include "config.h"     // Pin definitions for all six IR sensors
#include <Arduino.h>    // Core Arduino API: pinMode, digitalRead

void irSensors_init() {
  pinMode(PIN_ENTRY_SENSOR, INPUT); // Entry gate sensor reads beam state; no
                                    // pull-up (sensor has its own)
  pinMode(PIN_EXIT_SENSOR, INPUT);  // Exit gate sensor reads beam state
  pinMode(PIN_SLOT_1, INPUT);       // Slot 1 sensor reads occupancy state
  pinMode(PIN_SLOT_2, INPUT);       // Slot 2 sensor reads occupancy state
  pinMode(PIN_SLOT_3, INPUT);       // Slot 3 sensor reads occupancy state
  pinMode(PIN_SLOT_4, INPUT);       // Slot 4 sensor reads occupancy state
}

void irSensors_readSlots(uint8_t *s1, uint8_t *s2, uint8_t *s3, uint8_t *s4) {
  *s1 = (digitalRead(PIN_SLOT_1) == LOW)
            ? 1
            : 0; // 1 = slot 1 occupied (beam broken), 0 = empty
  *s2 = (digitalRead(PIN_SLOT_2) == LOW) ? 1
                                         : 0; // 1 = slot 2 occupied, 0 = empty
  *s3 = (digitalRead(PIN_SLOT_3) == LOW) ? 1
                                         : 0; // 1 = slot 3 occupied, 0 = empty
  *s4 = (digitalRead(PIN_SLOT_4) == LOW) ? 1
                                         : 0; // 1 = slot 4 occupied, 0 = empty
}

bool irSensors_isEntryTriggered() {
  return digitalRead(PIN_ENTRY_SENSOR) ==
         LOW; // Returns true when entry beam is broken (car present)
}

bool irSensors_isExitTriggered() {
  return digitalRead(PIN_EXIT_SENSOR) ==
         LOW; // Returns true when exit beam is broken (car present)
}
