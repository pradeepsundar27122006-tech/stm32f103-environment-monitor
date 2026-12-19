# Register-level firmware (Wokwi)

Bare-metal C for the STM32F103C8T6, written against the reference manual registers. No HAL, no vendor libraries.

## Files

| File | Purpose |
|---|---|
| `stm32f103.h` | Register addresses, bit masks and the single `CPU_MHZ` clock definition |
| `timer.h`, `timer.c` | TIM2 as a free-running 1 us counter; `delay_us()`, `delay_ms()` |
| `dht22.h`, `dht22.c` | DHT22 one-wire driver (data pin PA1); returns temperature and humidity multiplied by 10 |
| `oled.h`, `oled.c` | I2C1 driver (PB6 SCL, PB7 SDA), SSD1306 initialisation, 5x7 font, integer number printing |
| `main.c` | Vector table, `Reset_Handler`, main loop |
| `tests/main_blink_test.c` | Clock check: blinks PC13 at 1 Hz. Use it in place of `main.c`; do not build both. |

## Run in Wokwi

1. Open the project: <https://wokwi.com/projects/483399417650018305>
2. The Wokwi online builder compiles plain C files, so all eight files in this folder must be present in the project.
3. Wiring is listed in the top-level README.

## Clock

`CPU_MHZ` is `8U` (internal 8 MHz oscillator, no PLL). All timer and I2C settings are derived from this one value. Run `tests/main_blink_test.c` first: the LED must toggle every 0.5 s. If it is about nine times slower, set `CPU_MHZ` to `72U`.

## Design constraints

- The startup code does not initialise `.data` or `.bss`. Do not use global variables with initial values.
- No floating point and no C library. Values are handled as integers multiplied by 10.
- The `.isr_vector` section name in `main.c` must match the linker script of the build environment.
- The font contains only the characters this project prints. Missing characters are drawn as spaces.

## Status

Built and run in the Wokwi simulator. Not tested on hardware.
