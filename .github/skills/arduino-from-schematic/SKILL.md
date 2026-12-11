---
name: arduino-from-schematic
description: "Implement a complete modular Arduino/PlatformIO project from a schematic diagram and old Arduino code. Use when: given a schematic image and legacy monolithic sketch, scaffold modular .cpp/.h files per hardware module, write main.cpp, generate README.md, and create photos/ and schematic/ directories. Triggers: 'implement from schematic', 'refactor Arduino code', 'modularize sketch', 'generate project structure', 'convert to PlatformIO modules'."
argument-hint: "Attach the schematic image and/or paste the old Arduino code, then run this skill."
---

# Arduino / PlatformIO — Implement from Schematic & Legacy Code

## Purpose
Given a schematic diagram (image) and/or an old monolithic Arduino `.ino` / `.cpp` sketch, produce a **fully modular PlatformIO project** with:
- One `.cpp` + `.h` pair per hardware module
- A clean `src/main.cpp` entry point
- A `README.md` describing the project
- `photos/` and `schematic/` directories for assets

---

## Inputs Required
| Input | How to provide |
|-------|---------------|
| Schematic diagram | Attach image to the chat message |
| Old Arduino code | Paste inline or attach `.ino` / `.cpp` file |
| Target board (optional) | State in message, default: Arduino Uno |

---

## Step-by-Step Procedure

### Step 1 — Analyze Schematic & Legacy Code

1. View the schematic image with the image-viewing tool.
2. List every distinct **hardware component**: sensors, actuators, displays, communication ICs, power components.
3. Read the old Arduino code to extract:
   - Pin assignments
   - Library dependencies
   - Initialization sequences (`setup()`)
   - Periodic logic (`loop()`)
   - Any interrupt service routines (ISRs)
4. Cross-reference schematic pins with code pin numbers.

**Decision — What becomes a module?**
- Each distinct IC, sensor, actuator, or peripheral → **own module** (`.cpp` + `.h`)
- Reusable types / constants shared across modules → `config.h`
- Pure utility math / filters → `utils.cpp` + `utils.h`
- Do NOT create a module for a single GPIO write — fold trivials into the closest logical module

---

### Step 2 — Define Project File Structure

Use this layout for a PlatformIO project:

```
<project-root>/
├── platformio.ini
├── README.md
├── photos/
│   └── .gitkeep
├── schematic/
│   └── .gitkeep
├── include/
│   ├── config.h          ← pin defs, constants, global types
│   ├── <module_a>.h
│   ├── <module_b>.h
│   └── ...
└── src/
    ├── main.cpp
    ├── <module_a>.cpp
    ├── <module_b>.cpp
    └── ...
```

Create `photos/` and `schematic/` directories with `.gitkeep` placeholder files.

---

### Step 3 — Write `include/config.h`

```cpp
#pragma once

// ── Pin Assignments ────────────────────────────────────────────────
// (fill from schematic analysis)
#define PIN_<SIGNAL>  <number>

// ── Constants ──────────────────────────────────────────────────────
#define <CONSTANT>    <value>
```

Rules:
- All pin numbers come here — **never hardcode** pins in module files
- Baud rates, sampling intervals, calibration constants go here too
- Include guards: always use `#pragma once`

---

### Step 4 — Implement Each Module

For each module follow the template in [references/module-template.md](./references/module-template.md).

**Header (`include/<module>.h`):**
- `#pragma once`
- Forward-declare external dependencies (prefer pointers/refs over includes when possible)
- Public API only: `init()`, `update()`, getter/setter functions
- No implementation in headers (except full template specializations)

**Implementation (`src/<module>.cpp`):**
- Include only what is used
- All state in module-scope `static` variables or a class
- ISR functions: declare `volatile` state variables

**Naming convention:**
| Item | Convention |
|------|-----------|
| Files | `snake_case.cpp/.h` |
| Classes | `PascalCase` |
| Functions | `camelCase()` |
| Constants / macros | `UPPER_SNAKE_CASE` |
| Private members | `_leadingUnderscore` |

---

### Step 5 — Write `src/main.cpp`

```cpp
#include <Arduino.h>
#include "config.h"
#include "<module_a>.h"
#include "<module_b>.h"
// … all module headers

void setup() {
    Serial.begin(115200);
    moduleA_init();
    moduleB_init();
    // …
}

void loop() {
    moduleA_update();
    moduleB_update();
    // …
}
```

Rules:
- `main.cpp` must contain **only** orchestration — no business logic
- Preserve the original timing and sequencing from the old sketch

---

### Step 6 — Generate `README.md`

Follow the template in [references/readme-template.md](./references/readme-template.md).

Required sections:
1. **Project Title & Description** — what the device does
2. **Hardware** — bill of materials (table)
3. **Wiring / Pinout** — table mapping signal → Arduino pin
4. **Software Dependencies** — libraries (add to `platformio.ini`)
5. **Build & Upload** — PlatformIO commands
6. **Usage** — how to operate the device
7. **File Structure** — directory tree
8. **License** (optional)

---

### Step 7 — Update `platformio.ini`

Add any required libraries under `lib_deps`:

```ini
[env:uno]
platform = atmelavr
board = uno
framework = arduino
lib_deps =
    <library@version>
```

---

## Quality Checklist

Before finishing, verify:
- [ ] Every pin in the schematic has a `#define` in `config.h`
- [ ] Each module compiles independently (no circular includes)
- [ ] `main.cpp` has no raw pin numbers
- [ ] README wiring table matches schematic
- [ ] `photos/` and `schematic/` directories exist with `.gitkeep`
- [ ] `platformio.ini` lists all external libraries
- [ ] Old code logic is fully preserved — nothing dropped silently

---

## Example Trigger Prompts

```
Based on the attached schematic and old Arduino code, implement the complete modular project.
```
```
Refactor this monolithic .ino sketch into PlatformIO modules, one .cpp/.h per component.
```
```
Implement Water Meter project: generate all modules, README, and asset folders.
```
