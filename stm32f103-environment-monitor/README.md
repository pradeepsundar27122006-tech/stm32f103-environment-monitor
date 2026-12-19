# STM32F103 Environment Monitor

Temperature and humidity monitor on the STM32F103C8T6. A DHT22 sensor is read every two seconds and the result is shown on an SSD1306 OLED. The repository contains two firmware implementations (register-level and HAL) and a KiCad design for a bare-chip board.

## Overview

```
 DHT22 (PA1, one-wire)  -->  STM32F103C8T6  -->  SSD1306 OLED (I2C1: PB6 SCL, PB7 SDA)
```

| Item | Detail |
|---|---|
| MCU | STM32F103C8T6 (Cortex-M3) |
| Sensor | DHT22 / AM2302 |
| Display | SSD1306, 128 x 64, I2C address 0x3C |
| Output | `TEMP: xx.x C` and `HUM: xx.x %`; error code on a reading failure |
| Arithmetic | Integer only; values are carried as tenths |

## Repository layout

| Path | Content |
|---|---|
| `firmware/register-level/` | Bare-metal C for the Wokwi simulator |
| `firmware/hal/` | Application code for an STM32CubeIDE / HAL project |
| `hardware/kicad/` | KiCad schematic and PCB |
| `docs/` | Design notes, code books and images |

## Hardware connections

| Signal | MCU pin | Part |
|---|---|---|
| DHT22 data | PA1 | DHT22 data, 4.7 k pull-up to 3.3 V |
| I2C1 SCL | PB6 | OLED SCL, 4.7 k pull-up to 3.3 V |
| I2C1 SDA | PB7 | OLED SDA, 4.7 k pull-up to 3.3 V |
| Status LED | PC13 | On-board LED (active low) |
| Supply | 3.3 V | All parts operate at 3.3 V |

## Firmware

| Version | Toolchain | Clock | Details |
|---|---|---|---|
| Register-level | Wokwi online builder, plain C | 8 MHz (HSI) | [firmware/register-level](firmware/register-level/README.md) |
| HAL | STM32CubeIDE / CubeMX | 72 MHz (HSE + PLL) | [firmware/hal](firmware/hal/README.md) |

The two versions are independent and are never mixed in one file. Simulation project: <https://wokwi.com/projects/483399417650018305>

## Hardware design (KiCad)

![Schematic and layout](docs/images/pcb-routed.png)

![3D view](docs/images/pcb-3d.png)

Details and open items: [hardware/kicad](hardware/kicad/README.md).

## Verification status

| Item | Status |
|---|---|
| Register-level firmware | Built and run in Wokwi; the OLED shows temperature and humidity |
| HAL firmware | Written for the documented CubeMX configuration; build result not yet recorded |
| Schematic | Electrical rules check to be re-run and recorded before release |
| PCB layout | Design rule check with schematic parity reported 0 errors |
| Fabricated board | Not built |
| Hardware testing | Not performed |

## Known limitations

- The board has no voltage regulator or USB connector; it is powered from the programmer's 3.3 V pin.
- Footprints have not been checked against the physical OLED module, DHT22 and crystal.
- The firmware assumes a 128 x 64 display. A 128 x 32 module needs code changes.
- Simulation does not model electrical noise; DHT22 checksum errors can occur on real hardware.

## Documentation

- [Design notes](docs/design-notes.md)
- [Register-level code book (PDF)](docs/code-book-register-level.pdf)
- [HAL code book (PDF)](docs/code-book-hal.pdf)
- [Changelog](CHANGELOG.md)

## License

No license has been selected yet. Until one is added, all rights are reserved by the author.
