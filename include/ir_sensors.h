#pragma once // Prevent multiple inclusions of this header

#include <stdint.h> // Provides uint8_t fixed-width integer type

// Configure all six IR sensor pins as INPUT
void irSensors_init();

// Populate the four slot occupancy flags (0 = empty, 1 = occupied) via output
// pointers
void irSensors_readSlots(uint8_t *s1, uint8_t *s2, uint8_t *s3, uint8_t *s4);

// Return true when the entry IR sensor beam is broken (car waiting to enter)
bool irSensors_isEntryTriggered();

// Return true when the exit IR sensor beam is broken (car waiting to exit)
bool irSensors_isExitTriggered();
