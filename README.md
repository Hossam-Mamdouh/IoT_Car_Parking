# IoT Car Parking

ATMEGA328P-based smart parking system. Four IR sensors monitor slot occupancy and update a 16×2 parallel LCD in real time. An entry IR sensor triggers the entry gate motor only when a free slot exists; an exit IR sensor always opens the exit gate. Both gates are driven by an L293D H-bridge. A green LED and buzzer provide visual and audio feedback. An ESP-01 module (cloud integration) is provisioned for IoT extension.

![Schematic](schematic/schematic.png)

---

## Features

- Monitors 4 parking slots via IR sensors (LOW = occupied)
- 16×2 LCD shows live occupancy status for all four slots
- Entry gate opens only when at least one slot is free
- Exit gate opens unconditionally when a car is detected
- Green LED lights during any gate operation
- Buzzer sounds for 5 s when the lot is full and a car tries to enter
- ESP-01 header provisioned for optional cloud/IoT integration

---

## Hardware

| Component | Qty | Notes |
|---|---|---|
| Arduino Uno (ATMEGA328P) | 1 | 5 V logic, 16 MHz crystal |
| IR obstacle sensor module | 6 | 4 slot sensors + 1 entry + 1 exit |
| L293D motor driver IC | 1 | Dual H-bridge, controls both gates |
| DC gear motor | 2 | Entry gate motor and exit gate motor |
| 16×2 parallel LCD | 1 | 4-bit mode, no I2C backpack |
| Green LED | 1 | Active-HIGH gate-operation indicator |
| Buzzer | 1 | Active-HIGH full-lot alert |
| LM7805 regulator | 1 | 12 V → 5 V for MCU and peripherals |
| LM1117 regulator | 1 | 5 V → 3.3 V for ESP-01 |
| ESP-01 module | 1 | Cloud/IoT extension (optional) |
| 12 V power supply | 1 | Input to LM7805 |

---

## Wiring / Pinout

| Signal | Arduino Pin | AVR Port | Notes |
|---|---|---|---|
| Slot 1 IR sensor | D11 | PB3 | INPUT; LOW = occupied |
| Slot 2 IR sensor | D12 | PB4 | INPUT; LOW = occupied |
| Slot 3 IR sensor | D13 | PB5 | INPUT; LOW = occupied |
| Slot 4 IR sensor | A0  | PC0 | INPUT; LOW = occupied |
| Entry IR sensor  | D10 | PB2 | INPUT; LOW = car at entry |
| Exit IR sensor   | A1  | PC1 | INPUT; LOW = car at exit |
| L293D IN1 (exit forward)  | A2 | PC2 | OUTPUT |
| L293D IN2 (exit reverse)  | A3 | PC3 | OUTPUT |
| L293D IN3 (entry forward) | A4 | PC4 | OUTPUT |
| L293D IN4 (entry reverse) | A5 | PC5 | OUTPUT |
| LCD RS | D5 | PD5 | |
| LCD EN | D4 | PD4 | |
| LCD D4 | D0 | PD0 | |
| LCD D5 | D1 | PD1 | |
| LCD D6 | D2 | PD2 | |
| LCD D7 | D3 | PD3 | |
| Green LED | D9 | PB1 | Active-HIGH; 220 Ω in series |
| Buzzer | D6 | PD6 | Active-HIGH |

---

## Software Dependencies

`LiquidCrystal` is bundled with the Arduino AVR framework — no external libraries are required. `platformio.ini` needs no `lib_deps` entry.

---

## Build & Upload

```bash
# Build
pio run

# Upload to Arduino Uno
pio run --target upload

# Serial monitor (not used by this firmware, 9600 baud default)
pio device monitor --baud 9600
```

---

## Usage

1. Wire hardware per the pinout table.
2. Build and upload the firmware.
3. On power-on the LCD shows **Welcome!** for 2 s, then displays the live slot status grid.
4. **Slot grid:** `S1: 0  S2: 1` (0 = empty, 1 = occupied).
5. **Exit:** When the exit IR sensor is triggered, green LED turns on, exit gate opens for 4 s, holds 10 s, closes in 4 s, LED off.
6. **Entry (space available):** When entry sensor is triggered and `counter < 4`, same gate sequence runs on the entry gate.
7. **Entry (full):** When `counter == 4` and entry sensor triggers, buzzer sounds for 5 s — no gate movement.

> **Change timing:** Adjust `GATE_OPEN_DRIVE_MS`, `GATE_HOLD_OPEN_MS`, `GATE_CLOSE_DRIVE_MS`, `BUZZER_FULL_MS` in `include/config.h`.
> **Change slot count:** Update `NUM_SLOTS` in `include/config.h`.

---

## File Structure

```
IoT_Car_Parking/
├── platformio.ini
├── README.md
├── photos/                      ← add device photos here
│   └── .gitkeep
├── schematic/                   ← add schematic files here
│   └── .gitkeep
├── include/
│   ├── config.h                 ← all pin assignments and timing constants
│   ├── ir_sensors.h
│   ├── gate_motor.h
│   ├── lcd_display.h
│   ├── indicator.h
│   └── parking_controller.h
└── src/
    ├── main.cpp                 ← setup() / loop() orchestration only
    ├── ir_sensors.cpp           ← 6 IR sensor reads (4 slots + entry + exit)
    ├── gate_motor.cpp           ← L293D entry/exit gate open-hold-close sequences
    ├── lcd_display.cpp          ← 16×2 parallel LCD init and slot status update
    ├── indicator.cpp            ← green LED and buzzer control
    └── parking_controller.cpp  ← business logic: sensors → LCD → gate/buzzer decisions
```

---

## License

MIT © 2026
