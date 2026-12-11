# IoT Car Parking

An Arduino Uno parking controller that monitors four parking spaces, displays occupancy on a 16×2 LCD, and controls separate entry and exit gates. IR sensors detect cars at the spaces and gates; an LED and buzzer provide feedback.

## Schematic

The circuit schematic covers the ATmega328P, LCD, IR sensors, L293D motor driver, indicators, power regulators, and optional ESP-01 header.

![IoT Car Parking circuit schematic](schematic/IoT_Car_Parking.png)

The original bitmap is also available at [`schematic/IoT_Car_Parking.BMP`](schematic/IoT_Car_Parking.BMP).

## Features

- Reads four parking-space sensors; **LOW** means occupied.
- Shows the occupancy of all four spaces on a 16×2 LCD.
- Opens the entry gate only when a space is available.
- Opens the exit gate whenever a car is detected at the exit.
- Runs each gate through an open, hold, and close sequence.
- Lights the green LED while a gate is operating.
- Sounds the buzzer for five seconds when entry is attempted while the lot is full.
- Includes an ESP-01 connection in the schematic for future IoT extensions; cloud communication is not implemented in the firmware.

## Hardware

| Component | Qty | Notes |
|---|---:|---|
| Arduino Uno (ATmega328P) | 1 | 5 V logic, 16 MHz |
| IR obstacle sensor modules | 6 | Four space sensors, one entry sensor, one exit sensor |
| L293D motor driver | 1 | Drives both gate motors |
| DC gear motors | 2 | One for each gate |
| 16×2 character LCD | 1 | Parallel 4-bit interface |
| Green LED | 1 | Use a 220 Ω series resistor |
| Buzzer | 1 | Active-HIGH |
| LM7805 regulator | 1 | 12 V to 5 V |
| LM1117 regulator | 1 | 5 V to 3.3 V for the optional ESP-01 |
| ESP-01 module | 1 | Optional; firmware does not currently use it |
| 12 V power supply | 1 | Circuit input |

## Wiring and pinout

| Signal | Arduino pin | AVR port | Notes |
|---|---|---|---|
| Slot 1 IR sensor | D11 | PB3 | Input; LOW = occupied |
| Slot 2 IR sensor | D12 | PB4 | Input; LOW = occupied |
| Slot 3 IR sensor | D13 | PB5 | Input; LOW = occupied |
| Slot 4 IR sensor | A0 | PC0 | Input; LOW = occupied |
| Entry IR sensor | D10 | PB2 | Input; LOW = car detected |
| Exit IR sensor | A1 | PC1 | Input; LOW = car detected |
| L293D IN1 (exit forward) | A2 | PC2 | Output |
| L293D IN2 (exit reverse) | A3 | PC3 | Output |
| L293D IN3 (entry forward) | A4 | PC4 | Output |
| L293D IN4 (entry reverse) | A5 | PC5 | Output |
| LCD RS | D5 | PD5 | |
| LCD EN | D4 | PD4 | |
| LCD D4 | D0 | PD0 | Shared with hardware UART RX |
| LCD D5 | D1 | PD1 | Shared with hardware UART TX |
| LCD D6 | D2 | PD2 | |
| LCD D7 | D3 | PD3 | |
| Green LED | D9 | PB1 | Active-HIGH; 220 Ω series resistor |
| Buzzer | D6 | PD6 | Active-HIGH |

> **Upload note:** The LCD uses D0 and D1, which are also the Uno's USB serial pins. If uploading fails, temporarily disconnect those two LCD data wires while uploading, then reconnect them.

## Build and upload

Install [PlatformIO Core](https://platformio.org/install/cli) and connect an Arduino Uno. From the project root:

```sh
# Compile the firmware
pio run

# Upload to the connected Arduino Uno
pio run --target upload

# Optional: open the serial monitor (firmware does not currently print serial output)
pio device monitor --baud 9600
```

The project uses the Arduino framework and the `LiquidCrystal` library configured in `platformio.ini`.

## CI/CD

GitHub Actions builds the Arduino Uno firmware for every push and pull request.
Successful builds upload `firmware.hex` and `firmware.elf` as workflow artifacts.

To publish a firmware release, push a semantic version tag:

```sh
git tag v1.0.0
git push origin v1.0.0
```

The tagged workflow run builds the firmware and attaches both output files to a
GitHub release.

## Operation

1. On startup, the LCD displays **Welcome!** for two seconds, then shows the live state of the four spaces (`0` = empty, `1` = occupied).
2. When a car is detected at the exit, the exit gate opens for four seconds, stays open for ten seconds, and closes over four seconds.
3. When a car is detected at the entry and at least one space is free, the entry gate runs the same sequence.
4. If all four spaces are occupied, an entry attempt sounds the buzzer for five seconds and does not open the gate.

Adjust timing values and the configured number of spaces in [`include/config.h`](include/config.h).

## Project structure

```text
IoT_Car_Parking/
├── include/
│   ├── config.h                 # Pin assignments, slot count, and timing
│   ├── gate_motor.h
│   ├── indicator.h
│   ├── ir_sensors.h
│   ├── lcd_display.h
│   └── parking_controller.h
├── schematic/
│   ├── IoT_Car_Parking.BMP      # Original schematic
│   └── IoT_Car_Parking.png      # README-friendly schematic image
├── src/
│   ├── gate_motor.cpp           # Entry and exit gate motor sequences
│   ├── indicator.cpp            # LED and buzzer control
│   ├── ir_sensors.cpp           # Sensor setup and readings
│   ├── lcd_display.cpp          # LCD setup and occupancy display
│   ├── main.cpp                 # Arduino setup() and loop()
│   └── parking_controller.cpp   # Sensor, display, and gate logic
└── platformio.ini
```

## License

MIT
