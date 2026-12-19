# stm32f103-environment-monitor
Temperature and humidity monitor on STM32F103C8T6: register-level firmware (Wokwi), HAL firmware (STM32CubeIDE) and KiCad PCB.

# STM32F103 Environment Monitor

A temperature and humidity monitor built around the STM32F103C8T6. A DHT22 sensor is sampled every two seconds and the result is shown on an SSD1306 OLED display. The repository contains two independent firmware implementations (register-level C and STM32 HAL) and a KiCad design for a bare-chip two-layer board.

| | |
|---|---|
| Status | Prototype. Firmware simulated; PCB designed, not fabricated |
| Revision | 0.1 (unreleased) |
| MCU | STM32F103C8T6, Cortex-M3, LQFP-48 |
| Tools | Wokwi, STM32CubeIDE / CubeMX, KiCad 10 |

## Contents

1. [Overview](#1-overview)
2. [System architecture](#2-system-architecture)
3. [Hardware](#3-hardware)
4. [Firmware](#4-firmware)
5. [Build and run](#5-build-and-run)
6. [Simulation result](#6-simulation-result)
7. [Verification status](#7-verification-status)
8. [Known issues and open items](#8-known-issues-and-open-items)
9. [Roadmap](#9-roadmap)
10. [Repository structure](#10-repository-structure)
11. [Documentation](#11-documentation)
12. [License](#12-license)

## 1. Overview

### Features

- DHT22 temperature and humidity readings, one sample every 2 s (the sensor's minimum interval).
- Checksum validation of every frame; failed readings are reported on screen with an error code.
- 128 x 64 SSD1306 OLED output over I2C with a built-in 5x7 font.
- Integer-only arithmetic: no floating point and no `printf`.
- Two firmware implementations of the same application, kept strictly separate:
  - Register-level (bare-metal) C, built for the Wokwi simulator.
  - HAL-based C, built in STM32CubeIDE.
- Microsecond timing from a single hardware timer (TIM2), derived from one clock definition.
- Two-layer KiCad board with an 8 MHz crystal, supply decoupling and a bottom-layer ground zone.

### Output

```
DHT22 MONITOR
TEMP: 24.0 C
HUM: 40.0 %
```

A failed reading shows `DHT ERR n` on the last line (see [error codes](#error-codes)).

## 2. System architecture

```
 +-----------+   one-wire    +-------------------+   I2C1    +-------------+
 |   DHT22   | ------------> |  STM32F103C8T6    | --------> |  SSD1306    |
 |  (input)  |     PA1       |  (processing)     | PB6, PB7  |  OLED       |
 +-----------+               +-------------------+           | (output)    |
                                  |  PC13: status LED        +-------------+
                                  |  TIM2: 1 us time base
```


### Data flow

| Step | Component | Action |
|---|---|---|
| 1 | STM32 | Holds the data line low for 2 ms (start signal), then releases it |
| 2 | DHT22 | Replies with an 80 us low and an 80 us high pulse |
| 3 | DHT22 | Sends 40 bits; the STM32 measures each high pulse with TIM2 |
| 4 | STM32 | Verifies the checksum and converts the bytes to tenths of a degree and tenths of a percent |
| 5 | STM32 | Formats the values with integer arithmetic and sends them to the OLED |
| 6 | STM32 | Toggles the status LED and waits 2 s |

## 3. Hardware

### 3.1 Pin map

| Function | MCU pin | Mode | Notes |
|---|---|---|---|
| DHT22 data | PA1 | Open-drain output (start), floating input (reply) | 4.7 k pull-up to 3.3 V |
| I2C1 SCL | PB6 | Alternate function, open-drain | 4.7 k pull-up to 3.3 V |
| I2C1 SDA | PB7 | Alternate function, open-drain | 4.7 k pull-up to 3.3 V |
| Status LED | PC13 | Push-pull output | Active low on the Blue Pill |
| Crystal | PD0, PD1 | HSE oscillator | 8 MHz |
| Debug | PA13, PA14 | SWDIO, SWCLK | Serial Wire |

All devices run from 3.3 V. No part in this design needs 5 V.
<img width="905" height="710" alt="project" src="https://github.com/user-attachments/assets/056aa382-2a3f-4917-a91a-9d4beb245113" />
<img width="722" height="608" alt="mx pins" src="https://github.com/user-attachments/assets/a5536551-dfbe-4efb-9f86-a99d8d7caf0a" />
<img width="1021" height="737" alt="mx clock" src="https://github.com/user-attachments/assets/e7bc774c-b450-4fa2-aa9e-a1480f0ff579" />


### 3.2 Bill of materials

| Ref | Part | Value | Footprint | Notes |
|---|---|---|---|---|
| U1 | STM32F103C8T6 | - | `Package_QFP:LQFP-48_7x7mm_P0.5mm` | Microcontroller |
| U2 | AM2302 (DHT22) | - | `Sensor:ASAIR_AM2302_P2.54mm_Vertical` | Temperature and humidity sensor |
| U3 | SSD1306 OLED module | 0.91 in, I2C | `Display:ER_OLEDM0.91_1x-I2C` | Display; resolution to be confirmed |
| Y1 | Crystal | 8 MHz | Through-hole | HSE clock source |
| C2, C3 | Capacitor | 20 pF | SMD | Crystal load capacitors |
| C1 | Capacitor | 100 nF | SMD | NRST filter |
| C4 - C7 | Capacitor | 100 nF | SMD | Supply decoupling |
| R1 | Resistor | 4.7 k | SMD | DHT22 data pull-up |
| R2, R3 | Resistor | 4.7 k | SMD | I2C pull-ups (SCL, SDA) |
| R4 | Resistor | 10 k | SMD | BOOT0 pull-down |

### 3.3 Schematic

<img width="1137" height="793" alt="pbc" src="https://github.com/user-attachments/assets/ca93d048-8516-4a79-8315-ad993227972e" />

*Figure 1. Schematic of the bare-chip design (KiCad). Net labels: `scl_oled`, `sda_oled`, `sda_dht22`.*

Design notes:

- BOOT0 is tied to GND through R4, so the chip boots from internal flash.
- NRST has a 100 nF capacitor to ground.
- Each supply pin group has a 100 nF decoupling capacitor.
- Power flags mark the 3.3 V and GND nets as externally supplied.

### 3.4 PCB

<img width="1917" height="1015" alt="pcb route" src="https://github.com/user-attachments/assets/e9074a4f-eeb3-4ff3-be89-68bae865625f" />

*Figure 2. PCB layout in the KiCad editor. Bottom-layer ground zone filled.*

<img width="1580" height="852" alt="3d" src="https://github.com/user-attachments/assets/84e005e7-2d91-45e8-8e92-6576d2916401" />

*Figure 3. 3D view from the KiCad 3D viewer.*

| Item | Value |
|---|---|
| Layers | 2 (F.Cu, B.Cu) |
| Ground | Filled zone on B.Cu, stitched with vias |
| Pads / vias / track segments | 80 / 17 / 140 |
| Unrouted connections | 0 |
| Design rule check | 0 violations, schematic parity checked (reported by the author) |

Open hardware items are listed in [section 8](#8-known-issues-and-open-items) and in [hardware/kicad](hardware/kicad/README.md).

### 3.5 Power

The design has no voltage regulator and no USB connector. It is intended to be powered at 3.3 V from an external source or from a programmer's 3.3 V pin. Only one 3.3 V source may be connected at a time.

## 4. Firmware

### 4.1 Register-level version

Location: [`firmware/register-level`](firmware/register-level/README.md). No vendor libraries; registers are accessed directly.

| Module | Files | Responsibility |
|---|---|---|
| Register map | `stm32f103.h` | Peripheral addresses, bit masks, `CPU_MHZ` |
| Timer | `timer.h`, `timer.c` | TIM2 as a free-running 1 us counter; `delay_us()`, `delay_ms()` |
| DHT22 driver | `dht22.h`, `dht22.c` | Start signal, pulse-width decoding, checksum, conversion |
| OLED driver | `oled.h`, `oled.c` | I2C1 master, SSD1306 initialisation, font, text and number output |
| Application | `main.c` | Vector table, `Reset_Handler`, main loop |

```
main.c --> timer.h --> stm32f103.h
       --> dht22.h --> timer.h, stm32f103.h
       --> oled.h  --> timer.h, stm32f103.h
```

Design constraints:

- All timing values derive from the single `CPU_MHZ` definition.
- The startup code does not initialise `.data` or `.bss`, so no global variable has an initial value.
- Every wait loop has a time-out, so a missing device cannot freeze the program.
- Interrupts are not used; the DHT22 timing is measured by polling.

### 4.2 HAL version

Location: [`firmware/hal`](firmware/hal/README.md). Application code for a project generated by STM32CubeMX; only the files listed there are added, and generated files are edited only inside `USER CODE` markers.

| Module | Files | Responsibility |
|---|---|---|
| Timer | `timer_us.h`, `timer_us.c` | Microsecond delay on `htim2` |
| DHT22 driver | `dht22.h`, `dht22.c` | Same protocol; interrupts are disabled only while the 40 bits are read |
| OLED driver | `oled.h`, `oled.c` | SSD1306 over `HAL_I2C_Master_Transmit` on `hi2c1` |

### 4.3 Clock and timing

| Version | System clock | TIM2 clock | Prescaler | Tick |
|---|---|---|---|---|
| Register-level | 8 MHz (HSI) | 8 MHz | 7 | 1 us |
| HAL | 72 MHz (HSE + PLL x9) | 72 MHz (APB1 /2, timer clock doubled) | 71 | 1 us |

The two versions are separate projects with separate clock settings.

### 4.4 DHT22 protocol

| Phase | Timing |
|---|---|
| Start | Host pulls low for at least 1 ms, releases for 20 - 40 us |
| Reply | Sensor: low 80 us, high 80 us |
| Bit | Low about 50 us, then high about 27 us (0) or about 70 us (1); threshold 40 us |
| Frame | Humidity (16 bits), temperature (16 bits, top bit is the sign), checksum (8 bits) |
| Checksum | Low 8 bits of the sum of the first four bytes |
| Sample interval | At least 2 s |

Values are stored multiplied by 10 (for example 24.0 C is 240), so display formatting needs only integer division and remainder.

### 4.5 SSD1306 interface

| Item | Value |
|---|---|
| Bus | I2C1, standard mode, 100 kHz |
| Address | 0x3C (7-bit) |
| Control byte | `0x00` commands, `0x40` pixel data |
| Addressing mode | Page mode, 8 pages of 128 columns |
| Charge pump | Enabled (`0x8D`, `0x14`) |
| Font | 5x7, 27 characters (digits, a few symbols and the letters used in the messages) |

### Error codes

| Code | Name | Meaning |
|---|---|---|
| 0 | `DHT22_OK` | Valid reading |
| 1 | `DHT22_ERR_NO_REPLY` | The sensor did not answer the start signal |
| 2 | `DHT22_ERR_TIMEOUT` | A pulse was missing or too long during the 40-bit frame |
| 3 | `DHT22_ERR_CHECKSUM` | Received data failed the checksum |

## 5. Build and run

### 5.1 Register-level version (Wokwi)

1. Open the Wokwi project: <https://wokwi.com/projects/483399417650018305>
2. The online builder compiles plain C files; the eight files in `firmware/register-level` must be present.
3. Start the simulation. Adjust the DHT22 values in the simulator to see the display change.
4. To check the clock, build `tests/main_blink_test.c` in place of `main.c`: the LED on PC13 must toggle every 0.5 s.

### 5.2 HAL version (STM32CubeIDE)

1. Create a project for the STM32F103C8Tx with the settings in [`firmware/hal/README.md`](firmware/hal/README.md).
2. Generate code and copy the files from `firmware/hal/Core` into the project's `Core/Inc` and `Core/Src`.
3. Add the four `USER CODE` blocks to the generated `main.c`.
4. Build and flash through an ST-Link (SWD).

## 6. Simulation result

![Wokwi simulation](docs/images/wokwi-simulation.png)

*Figure 4. Wokwi simulation: DHT22 values shown on the OLED. The title line in this capture shows blank characters because the font table at the time lacked the letters I and N. The current source includes them; the capture has not been repeated.*

## 7. Verification status

| Item | Status |
|---|---|
| Register-level firmware | Built and run in Wokwi; temperature and humidity shown on the OLED |
| HAL firmware | Written for the documented CubeMX configuration; build result not yet recorded |
| Schematic | Electrical rules check to be re-run and recorded for the release |
| PCB layout | Design rule check, schematic parity checked: 0 violations (reported by the author) |
| Fabricated board | Not built |
| Hardware testing | Not performed |

## 8. Known issues and open items

| ID | Item | Impact | Action |
|---|---|---|---|
| H-1 | No SWD programming header in the current revision | The chip cannot be programmed in circuit | Add a 5-pin header: 3.3 V, SWDIO (PA13), SWCLK (PA14), NRST, GND |
| H-2 | No voltage regulator or USB connector | Needs an external 3.3 V supply | Add a regulator and a power input in a later revision |
| H-3 | Footprints not checked against physical parts | The OLED, DHT22 or crystal may not fit | Print the layout 1:1 and compare before ordering |
| H-4 | OLED resolution not confirmed | The firmware assumes 128 x 64; a 128 x 32 module needs code changes | Check the module datasheet |
| H-5 | Crystal placement | Long crystal traces can affect start-up and noise | Keep the crystal and its load capacitors close to PD0 and PD1 |
| F-1 | HAL build not yet verified | Unknown build errors | Build in STM32CubeIDE and record the result |
| F-2 | Simulation has no electrical noise | Checksum errors may occur on real hardware | Test on a physical board |

## 9. Roadmap

- Add the programming header and a 3.3 V regulator (revision 0.2).
- Build the HAL project and record the build result.
- Order and assemble the board; follow the bring-up checklist in [`docs/design-notes.md`](docs/design-notes.md).
- Compare DHT22 readings with a reference thermometer.
- Add a Gerber release (`v0.2.0`) after hardware review.

## 10. Repository structure

```
stm32f103-environment-monitor/
├── README.md
├── CHANGELOG.md
├── .gitignore
├── docs/
│   ├── design-notes.md
│   ├── code-book-register-level.pdf
│   ├── code-book-hal.pdf
│   └── images/
├── firmware/
│   ├── register-level/        bare-metal C for Wokwi
│   │   └── tests/             clock check program
│   └── hal/                   application code for an STM32CubeIDE project
│       └── Core/{Inc,Src}
└── hardware/
    └── kicad/                 schematic and PCB
```

## 11. Documentation

| Document | Content |
|---|---|
| [`docs/design-notes.md`](docs/design-notes.md) | Pin map, clock settings, protocol timing, bring-up checklist |
| [`docs/code-book-register-level.pdf`](docs/code-book-register-level.pdf) | Register-level source with line-by-line explanation |
| [`docs/code-book-hal.pdf`](docs/code-book-hal.pdf) | HAL source with line-by-line explanation |
| [`CHANGELOG.md`](CHANGELOG.md) | Version history |

## 12. License

No license has been selected yet. Until one is added, all rights are reserved by the author.

## Author

[@pradeepsundar27122006-tech](https://github.com/pradeepsundar27122006-tech)
## License

No license has been selected yet. Until one is added, all rights are reserved by the author.
