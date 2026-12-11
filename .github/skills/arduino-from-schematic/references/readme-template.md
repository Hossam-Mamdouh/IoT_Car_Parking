# README Template

Fill in the sections below when running the `arduino-from-schematic` skill.
Replace all `<placeholders>` with project-specific content.

---

```markdown
# <Project Name>

> <One-sentence description of what the device does.>

![Project Photo](photos/<main-photo.jpg>)

---

## Features

- <Feature 1>
- <Feature 2>
- <Feature 3>

---

## Hardware

| Component | Quantity | Notes |
|-----------|----------|-------|
| Arduino Uno (or <board>) | 1 | |
| <Sensor / module name> | 1 | <part number or link> |
| <Component> | <qty> | |

---

## Wiring / Pinout

| Signal | Arduino Pin | Notes |
|--------|-------------|-------|
| <SIGNAL_A> | D<n> | |
| <SIGNAL_B> | A<n> | analog |
| VCC | 5 V | |
| GND | GND | |

Schematic diagram: [`schematic/<file.png>`](schematic/<file.png>)

---

## Software Dependencies

| Library | Version | Purpose |
|---------|---------|---------|
| `<LibraryName>` | `^<x.y.z>` | <what it does> |

Install via PlatformIO:

```ini
lib_deps =
    <LibraryName>@^<x.y.z>
```

---

## Build & Upload

```bash
# Build
pio run

# Upload to board
pio run --target upload

# Open serial monitor
pio device monitor --baud 115200
```

---

## File Structure

```
<project-root>/
├── platformio.ini
├── README.md
├── photos/            ← device photos
├── schematic/         ← schematic files
├── include/
│   ├── config.h
│   ├── <module_a>.h
│   └── <module_b>.h
└── src/
    ├── main.cpp
    ├── <module_a>.cpp
    └── <module_b>.cpp
```

---

## Usage

1. Wire the hardware according to the wiring table above.
2. Open the project in VS Code with PlatformIO extension.
3. Click **Build** then **Upload**.
4. Open Serial Monitor at 115200 baud to see readings.

<Add any operating instructions specific to the device.>

---

## License

MIT © <Year> <Author>
```
