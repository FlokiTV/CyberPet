# Cyberpet

**A tiny electronic companion with animated eyes and a personality of its own.**

English · [Português (Brasil)](README.pt-BR.md)

`ATmega32U4` · `Arduino C++` · `SSD1306 OLED` · `Capacitive touch`

## Overview

Cyberpet is a compact, interactive electronic pet built around a Pro Micro and a monochrome OLED display. It communicates through expressive eyes, responds to touch, and changes its behavior over time. A simple capacitive electrode, made from aluminum foil and a resistor, replaces physical buttons.

The firmware runs directly on the microcontroller. No companion app or internet connection is required. Development and production builds share the same behavior and animation code.

## Features

- 14 eye expressions, including happiness, curiosity, irritation, dizziness and affection.
- Natural blinking, changing gaze, animated hearts, spiral eyes and sleeping Zs.
- Capacitive touch with automatic calibration, filtering, hysteresis and debounce.
- Short, repeated and sustained touch gestures.
- Autonomous behavior based on time since the last interaction.
- A development profile with USB serial diagnostics and CSV logging.
- A leaner production profile without application-level serial commands or telemetry.

## How Cyberpet behaves

| Interaction | Response |
| --- | --- |
| One tap | Happy eyes |
| Two consecutive taps | Surprise |
| Three consecutive taps | Happiness |
| Four to nine consecutive taps | Irritation |
| Ten or more consecutive taps | Animated dizzy eyes |
| Single continuous touch for 1.2 seconds | Animated hearts |
| Touch while sleeping | Gradual wake-up followed by happiness |

A tap sequence allows up to 1.4 seconds between presses, within a 12-second window. Irritation and dizziness last approximately 3.2 and 5 seconds after release. Waking takes about 950 ms, followed by a 1.8-second happy expression.

When left alone, Cyberpet gradually changes its behavior:

| Time without interaction | Idle behavior |
| --- | --- |
| 0–30 seconds | Active and cheerful |
| 30 seconds–2 minutes | Calm and curious |
| 2–5 minutes | Bored |
| 5–10 minutes | Sleepy, with occasional yawns |
| 10 minutes or more | Sleeping until touched |

## Hardware

| Component | Specification |
| --- | --- |
| Microcontroller | Pro Micro, ATmega32U4, 5 V / 16 MHz |
| Display | SSD1306, 128 × 32 pixels, I²C |
| Touch resistor | 1.5 MΩ |
| Touch electrode | Insulated aluminum foil |
| Power | USB, for the current prototype |

### Wiring

| Component | Pro Micro pin |
| --- | --- |
| OLED SDA | D2 |
| OLED SCL / SCK | D3 |
| OLED VCC | Compatible supply for the specific module |
| OLED GND | GND |
| Resistor, first terminal | D4 |
| Resistor, second terminal | D5 |
| Aluminum electrode | D5 |

```text
D4 ─── [ 1.5 MΩ ] ─── D5
                        │
                        └── Insulated aluminum electrode
```

Check the display module's supply and I²C logic-level compatibility before connecting it. Disconnect power before changing the wiring. Keep the electrode insulated and away from exposed circuitry; do not connect it to VCC or GND. After power-up, leave the sensor untouched for approximately three seconds so it can calibrate.

## Firmware architecture

Cyberpet uses one shared firmware core and two compile-time profiles. Behavioral changes are made once in the shared code.

| Capability | DEV | PROD |
| --- | :---: | :---: |
| Autonomous animations and touch | Yes | Yes |
| Automatic sensor calibration | Yes | Yes |
| Serial commands and test expressions | Yes | No |
| Touch telemetry and CSV diagnostics | Yes | No |
| USB firmware upload | Yes | Yes |

PROD excludes application-level serial diagnostics during compilation. The Arduino USB/CDC core remains available, so a COM port may still appear. Battery runtime and power consumption have not yet been measured.

### Project structure

```text
firmware/
  dev/CyberpetDev/           Development sketch
  prod/CyberpetProd/         Production sketch
  shared/CyberpetCore/       Shared Arduino library
    src/
      Behavior.h             Interaction and idle rules
      CyberpetFirmware.h    Sensor, animations and main loop
tools/
  Build-Firmware.ps1         Build and optional upload
  Monitor-Touch.ps1          DEV serial diagnostics
docs/
  ROADMAP.md                 Planned milestones
  VALIDATION.md              Validation notes and checklist
README.md
README.pt-BR.md
```

Build outputs, diagnostic logs, historical backups and local agent context are intentionally excluded from version control.

## Getting started

### Requirements

- Arduino IDE or Arduino CLI.
- Arduino AVR Boards core (tested with 1.8.8).
- Adafruit GFX Library, Adafruit SSD1306 and Adafruit BusIO.
- CapacitiveSensor (tested with 0.5.1).
- Windows PowerShell for the included tools.

Use the Arduino Leonardo board profile (`arduino:avr:leonardo`) for the current 5 V / 16 MHz Pro Micro.

### Build and upload

From the repository root, compile either profile with PowerShell:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Build-Firmware.ps1 -Profile dev
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Build-Firmware.ps1 -Profile prod
```

The script uses Arduino CLI from PATH or the local Arduino IDE installation. If needed, pass `-Cli` with the executable path. Binaries are written to `build/dev/` and `build/prod/`.

Uploading is explicit. First close any serial monitor and identify the board's port with Arduino CLI or the IDE. Replace COM12 in this example with the detected port:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Build-Firmware.ps1 -Profile dev -Upload -Port COM12
```

Use `-Profile prod` to upload the production build. Without `-Upload`, the script never changes the board.

For Arduino IDE builds, install the local library from `firmware/shared/CyberpetCore/` into the sketchbook's libraries directory and open the corresponding DEV or PROD sketch. The build script is recommended because it always uses the repository's current shared source.

### Serial diagnostics (DEV only)

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Monitor-Touch.ps1 -Port COM12 -DurationSeconds 240 -Label touch-test
```

Add `-ForceSleep` to test waking without waiting ten minutes. Logs are written locally to `logs/`. The serial connection uses 115200 baud. Do not run multiple serial monitors at the same time.

| Command | Action |
| --- | --- |
| `?` | Print a diagnostic sample |
| `T` / `q` | Start / stop telemetry |
| `t` | Toggle telemetry |
| `r` | Recalibrate the touch sensor |
| `a` | Return to autonomous mode |
| `s` | Simulate sleep in autonomous mode |
| `0`–`9`, `A`–`D` | Select an expression in manual mode |

Expression codes: 0 normal, 1 happy, 2 angry, 3 sleepy, 4 surprised, 5 asleep, 6 hearts, 7 dizzy, 8 bored, 9 curious, A wink, B yawn, C skeptical, D joyful.

## Project status

**Current source version: 3.2.1 — functional prototype.**

The V3.2 firmware was physically tested with the capacitive sensor and OLED. Both refactored V3.2.1 profiles compile successfully; physical regression tests for these builds remain pending.

| Memory usage | DEV | PROD |
| --- | ---: | ---: |
| Flash (28,672 bytes available) | 27,452 B (95.7%) | 26,364 B (92.0%) |
| Static SRAM (2,560 bytes available) | 661 B | 647 B |

The OLED also allocates a 512-byte framebuffer at runtime. PROD saves 1,088 bytes of flash compared with DEV.

## Roadmap

- [x] OLED animations and capacitive touch
- [x] Touch sequence detection and autonomous idle behavior
- [x] Separate development and production builds
- [ ] Compact 3D-printed enclosure — next milestone
- [ ] Further memory optimization and automated tests
- [ ] Expanded personality and animation system
- [ ] Motion sensing
- [ ] Rechargeable battery and measured power management
- [ ] Final hardware and production validation

See [roadmap](docs/ROADMAP.md) and [validation notes](docs/VALIDATION.md) for more details (Portuguese).

## License

No license has been specified yet. Publication of the repository does not by itself grant permission to reuse or redistribute the code.
