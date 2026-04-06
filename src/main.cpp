#include "parking_controller.h" // Parking controller public API: init + update
#include <Arduino.h> // Arduino core framework: setup(), loop(), delay(), Serial

void setup() {
  // Called once at power-on; initialise all hardware modules and the parking
  parkingController_init();
}
void loop() {
  // Called repeatedly; read sensors, update LCD, control gates, and print debug
  // info
  parkingController_update();
}
