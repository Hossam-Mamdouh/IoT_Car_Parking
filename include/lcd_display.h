#pragma once // Prevent multiple inclusions of this header

#include <stdint.h> // Provides uint8_t fixed-width integer type

// Initialise the LCD in 4-bit mode, show welcome message, clear screen, draw
// static slot layout
void lcdDisplay_init();

// Update the four slot status digits on the already-drawn slot layout
void lcdDisplay_updateSlots(uint8_t s1, uint8_t s2, uint8_t s3, uint8_t s4);
