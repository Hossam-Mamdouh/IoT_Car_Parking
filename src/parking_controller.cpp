#include "parking_controller.h" // Own module header (public API declarations)
#include "config.h"             // Timing constants and NUM_SLOTS
#include "gate_motor.h"         // Entry and exit gate motor control
#include "indicator.h"          // Green LED and buzzer control
#include "ir_sensors.h"         // Slot and gate IR sensor reads
#include "lcd_display.h"        // LCD slot status display
#include <Arduino.h>            // Core Arduino API: delay()
void parkingController_init() {
  irSensors_init();  // Configure all six IR sensor pins as INPUT
  gateMotor_init();  // Configure L293D motor pins as OUTPUT and idle all
                     // channels
  indicator_init();  // Configure green LED and buzzer pins as OUTPUT and turn
                     // both off
  lcdDisplay_init(); // Initialise LCD in 4-bit mode, show welcome splash, draw
                     // slot layout
}

void parkingController_update() {
  uint8_t s1 = 0, s2 = 0, s3 = 0,
          s4 = 0; // Slot occupancy flags: 0 = empty, 1 = occupied
  irSensors_readSlots(
      &s1, &s2, &s3,
      &s4); // Populate occupancy flags from the four slot sensors
  uint8_t counter =
      s1 + s2 + s3 + s4; // Sum of occupied slots; 4 = lot fully occupied

  lcdDisplay_updateSlots(s1, s2, s3,
                         s4); // Refresh slot status digits on the LCD

  // ── Exit event
  // ────────────────────────────────────────────────────────────────
  if (irSensors_isExitTriggered()) { // A car is waiting at the exit barrier
    indicator_setGreenLed(true); // Light the green LED to signal gate operation
    gateMotor_openExitGate();    // Open exit gate, hold, then close (blocking)
    indicator_setGreenLed(false); // Turn off green LED after gate has closed
  }

  // ── Entry event
  // ───────────────────────────────────────────────────────────────
  if (irSensors_isEntryTriggered()) { // A car is waiting at the entry barrier
    if (counter < NUM_SLOTS) { // At least one slot is available — allow entry
      indicator_setGreenLed(
          true);                 // Light the green LED to signal gate operation
      gateMotor_openEntryGate(); // Open entry gate, hold, then close (blocking)
      indicator_setGreenLed(false); // Turn off green LED after gate has closed
    } else {                        // All slots occupied — reject entry
      indicator_buzzFor(BUZZER_FULL_MS); // Sound buzzer for BUZZER_FULL_MS to
                                         // alert the driver
    }
  }

  delay(LOOP_DELAY_MS); // 1 s pause between loop iterations (preserves original
                        // sketch timing)
}
