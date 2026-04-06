#include "lcd_display.h"   // Own module header (public API declarations)
#include "config.h"        // LCD pin assignments and dimension constants
#include <Arduino.h>       // Core Arduino API: delay()
#include <LiquidCrystal.h> // Arduino bundled parallel LCD driver


// Module-private LCD object; pin order: RS, EN, D4, D5, D6, D7 (from config.h)
static LiquidCrystal _lcd(PIN_LCD_RS, PIN_LCD_EN, PIN_LCD_D4, PIN_LCD_D5,
                          PIN_LCD_D6, PIN_LCD_D7);

void lcdDisplay_init() {
  _lcd.begin(
      LCD_COLS,
      LCD_ROWS); // Initialise LCD in 4-bit mode with configured dimensions
  _lcd.print("Welcome!"); // Display the greeting message on the first row
  delay(
      WELCOME_DELAY_MS); // Hold the welcome screen for the configured duration
  _lcd.clear(); // Erase the welcome message before entering normal operation

  // Draw the static slot-label layout that will persist throughout the session
  _lcd.setCursor(0, 0); // Column 0, row 0
  _lcd.print("S1: ");   // Slot 1 label
  _lcd.setCursor(7, 0); // Column 7, row 0
  _lcd.print("S2: ");   // Slot 2 label
  _lcd.setCursor(0, 1); // Column 0, row 1
  _lcd.print("S3: ");   // Slot 3 label
  _lcd.setCursor(7, 1); // Column 7, row 1
  _lcd.print("S4: ");   // Slot 4 label
}

void lcdDisplay_updateSlots(uint8_t s1, uint8_t s2, uint8_t s3, uint8_t s4) {
  _lcd.setCursor(5, 0);  // Column 5, row 0 → position of Slot 1 status digit
  _lcd.print(s1);        // 0 = empty, 1 = occupied
  _lcd.setCursor(12, 0); // Column 12, row 0 → position of Slot 2 status digit
  _lcd.print(s2);        // 0 = empty, 1 = occupied
  _lcd.setCursor(5, 1);  // Column 5, row 1 → position of Slot 3 status digit
  _lcd.print(s3);        // 0 = empty, 1 = occupied
  _lcd.setCursor(12, 1); // Column 12, row 1 → position of Slot 4 status digit
  _lcd.print(s4);        // 0 = empty, 1 = occupied
}
