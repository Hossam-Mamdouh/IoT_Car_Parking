# Module Template

Use this template for every hardware module pair.

---

## Header: `include/<module>.h`

```cpp
#pragma once

#include <Arduino.h>
#include "config.h"

// ── Public API ─────────────────────────────────────────────────────

/**
 * Initialize the <Module> hardware.
 * Call once in setup().
 */
void <module>_init();

/**
 * Read / update <Module> state.
 * Call every loop iteration (or on timer).
 */
void <module>_update();

/**
 * @return Latest reading from <Module>.
 */
float <module>_getValue();
```

---

## Implementation: `src/<module>.cpp`

```cpp
#include "<module>.h"

// ── Private state ──────────────────────────────────────────────────
static float _lastValue = 0.0f;

// ── Public implementation ──────────────────────────────────────────

void <module>_init() {
    pinMode(PIN_<SIGNAL>, INPUT);   // or OUTPUT, as needed
    // Additional setup …
}

void <module>_update() {
    // Read hardware, update _lastValue
    _lastValue = analogRead(PIN_<SIGNAL>) * (5.0f / 1023.0f);
}

float <module>_getValue() {
    return _lastValue;
}
```

---

## Rules

1. **One responsibility** — a module owns exactly one hardware peripheral or logical subsystem.
2. **No globals** — use `static` local variables for per-module state.
3. **No pin literals** — always reference `PIN_*` constants from `config.h`.
4. **ISR compatibility** — if the module uses interrupts, mark shared variables `volatile`.
5. **No `delay()`** — use non-blocking timing (`millis()` deltas) unless the old code requires it for hardware timing.
6. **Include guard** — always `#pragma once` at the top of every header.
