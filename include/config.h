#pragma once // Prevent multiple inclusions of this header

// ── Pin Assignments ────────────────────────────────────────────────
// IR Sensors — all INPUT; LOW = object detected (beam broken)
#define PIN_ENTRY_SENSOR                                                       \
  10 // Entry gate IR sensor → PB2 (D10); LOW = car waiting to enter
#define PIN_EXIT_SENSOR                                                        \
  A1 // Exit gate IR sensor  → PC1 (A1);  LOW = car waiting to exit
#define PIN_SLOT_1                                                             \
  11 // Parking slot 1 IR sensor → PB3 (D11); LOW = slot occupied
#define PIN_SLOT_2                                                             \
  12 // Parking slot 2 IR sensor → PB4 (D12); LOW = slot occupied
#define PIN_SLOT_3                                                             \
  13 // Parking slot 3 IR sensor → PB5 (D13); LOW = slot occupied
#define PIN_SLOT_4                                                             \
  A0 // Parking slot 4 IR sensor → PC0 (A0);  LOW = slot occupied

// L293D Motor Driver — IN1/IN2 drive the exit gate motor; IN3/IN4 drive the
// entry gate motor
#define PIN_IN1 A2 // L293D IN1 → PC2 (A2); exit gate forward direction control
#define PIN_IN2 A3 // L293D IN2 → PC3 (A3); exit gate reverse direction control
#define PIN_IN3 A4 // L293D IN3 → PC4 (A4); entry gate forward direction control
#define PIN_IN4 A5 // L293D IN4 → PC5 (A5); entry gate reverse direction control

// LCD (parallel 4-bit mode) — LiquidCrystal(RS, EN, D4, D5, D6, D7)
#define PIN_LCD_RS 5 // LCD Register Select → PD5 (D5)
#define PIN_LCD_EN 4 // LCD Enable          → PD4 (D4)
#define PIN_LCD_D4 0 // LCD data bit 4      → PD0 (D0)
#define PIN_LCD_D5 1 // LCD data bit 5      → PD1 (D1)
#define PIN_LCD_D6 2 // LCD data bit 6      → PD2 (D2)
#define PIN_LCD_D7 3 // LCD data bit 7      → PD3 (D3)

// Indicators
#define PIN_GREEN_LED                                                          \
  9 // Green LED → PB1 (D9); HIGH = parking has available slots / gate operating
#define PIN_BUZZER                                                             \
  6 // Buzzer    → PD6 (D6); HIGH = alarm active (parking full on entry attempt)

// ── LCD Dimensions ────────────────────────────────────────────────
#define LCD_COLS 16 // Number of character columns on the 16×2 LCD
#define LCD_ROWS 2  // Number of rows on the 16×2 LCD

// ── Parking Constants ─────────────────────────────────────────────
#define NUM_SLOTS 4 // Total number of monitored parking slots in the lot

// ── Timing (milliseconds) ─────────────────────────────────────────
#define WELCOME_DELAY_MS                                                       \
  2000UL // Duration the welcome splash screen is shown at startup
#define GATE_OPEN_DRIVE_MS 4000UL  // Time motor is driven to fully open a gate
#define GATE_HOLD_OPEN_MS 10000UL  // Time the gate remains open before closing
#define GATE_CLOSE_DRIVE_MS 4000UL // Time motor is driven to fully close a gate
#define BUZZER_FULL_MS                                                         \
  5000UL // Duration of full-lot buzzer alert on a rejected entry attempt
#define LOOP_DELAY_MS 1000UL // Pause at the end of each main-loop iteration
