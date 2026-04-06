#pragma once // Prevent multiple inclusions of this header

// Initialise all hardware modules and display the LCD welcome screen
void parkingController_init();

// Execute one control cycle: read sensors, update LCD, handle exit/entry events
void parkingController_update();
