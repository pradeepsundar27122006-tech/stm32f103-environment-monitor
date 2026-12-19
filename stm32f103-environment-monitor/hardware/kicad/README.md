# KiCad project

Place the KiCad project files here:

- `*.kicad_pro`
- `*.kicad_sch`
- `*.kicad_pcb`
- any project-specific symbol or footprint libraries

Generated Gerber files should be attached to a GitHub release, not committed to the source tree.

## Design summary

| Item | Value |
|---|---|
| MCU | STM32F103C8T6, LQFP-48 (bare chip) |
| Crystal | 8 MHz, with two 20 pF load capacitors |
| Reset | 100 nF on NRST |
| Boot | BOOT0 to GND through 10 k |
| Decoupling | 100 nF on each supply pin group |
| Sensor | AM2302 / DHT22 with 4.7 k pull-up on the data line |
| Display | 0.91 in SSD1306 I2C module with 4.7 k pull-ups on SCL and SDA |
| Programming header | 5 pins: 3.3 V, SWDIO (PA13), SWCLK (PA14), NRST, GND |
| Layers | 2; ground zone on the bottom layer |

## Open items

- Verify each footprint against the physical OLED module, DHT22 and crystal.
- Confirm the OLED resolution. The firmware assumes 128 x 64.
- The board has no voltage regulator or USB connector. It is powered from the programmer's 3.3 V pin.
- Keep the crystal and its load capacitors close to PD0 and PD1.
