# Smart Blind Stick

An Arduino Uno-based **Smart Blind Stick** obstacle detector using an HC-SR04 ultrasonic distance sensor to trigger haptic vibration, an audible piezo alert, and a warning LED when obstacles are within `50 cm`.

- **Tinkercad Source**: [Surprising Kup-Krunk](https://www.tinkercad.com/things/kPvFebGbhif-surprising-kup-krunk)
- **Controller**: Arduino Uno R3

## Circuit & Schematic

| Circuit View | Schematic View |
|---|---|
| ![Circuit](docs/circuit.png) | ![Schematic](docs/schematic.png) |

## Pin Mapping

| Component | Tinkercad Ref | Arduino Pin | Purpose |
|---|---|---|---|
| Ultrasonic Sensor (`TRIG`, `ECHO`) | `DIST100` | `D7`, `D6` | Measures distance to obstacles ahead |
| Piezo Buzzer | `PIEZO100` | `D8` | Audible warning (`1000 Hz` < 50 cm, `1500 Hz` < 20 cm) |
| Vibration Motor | `M50` | `D9` | Haptic vibration alert when obstacle is detected |
| Red LED + 1 kΩ Resistor | `D1`, `R1` | `D12` | Visual obstacle alert |

## Bill of Materials

See [hardware/bom.csv](hardware/bom.csv):
- 1 × Arduino Uno R3 (`U1`)
- 1 × Ultrasonic Distance Sensor 4-pin (`DIST100`)
- 1 × Piezo Buzzer (`PIEZO100`)
- 1 × Vibration Motor (`M50`)
- 1 × Red LED (`D1`) + 1 × 1 kΩ Resistor (`R1`)

## Fixes Applied from Original Tinkercad Export

The original exported sketch ([original/surprising_kup_krunk.ino](original/surprising_kup_krunk.ino)) matched the circuit pins and was refined for reliability:
1. **Added `pulseIn` Timeout (`30 ms`)**: Prevents the main loop from stalling for 1 full second if an ultrasonic echo is missed or out of range.
2. **Accurate Integer Distance Math & Safe Initialization**: Uses `0.0343 cm/µs` speed of sound and initializes all outputs (`LOW` / `noTone`) cleanly in `setup()`.
3. **Two-Stage Proximity Pitch**: Provides `1000 Hz` alert under `50 cm` and `1500 Hz` urgent alert under `20 cm`.

> **Hardware Recommendation**: In physical builds, drive Vibration Motor `M50` through an NPN transistor (e.g., 2N2222) and flyback diode rather than directly from GPIO `D9` to avoid exceeding Arduino pin current limits.
