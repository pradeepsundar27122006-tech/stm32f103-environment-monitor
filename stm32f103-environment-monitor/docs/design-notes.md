# Design notes

## Pin map

| Function | Pin | Notes |
|---|---|---|
| DHT22 data | PA1 | Open-drain output for the start signal, floating input for the reply; 4.7 k pull-up to 3.3 V |
| I2C1 SCL | PB6 | Alternate function open-drain; 4.7 k pull-up |
| I2C1 SDA | PB7 | Alternate function open-drain; 4.7 k pull-up |
| Status LED | PC13 | Active low on the Blue Pill |
| Debug | PA13 (SWDIO), PA14 (SWCLK) | Serial Wire |
| Crystal | PD0, PD1 | HSE 8 MHz |

## Clock configuration

| Version | SYSCLK | Timer clock | 1 us tick |
|---|---|---|---|
| Register-level | 8 MHz (HSI) | 8 MHz | TIM2 PSC = 7 |
| HAL | 72 MHz (HSE + PLL x9) | 72 MHz (APB1 prescaler /2 doubles the timer clock) | TIM2 PSC = 71 |

## DHT22 protocol

| Phase | Timing |
|---|---|
| Start | Host pulls the line low for at least 1 ms, then releases it for 20 to 40 us |
| Reply | Sensor: low 80 us, high 80 us |
| Each bit | Low about 50 us, then high about 27 us (bit 0) or about 70 us (bit 1); decision threshold 40 us |
| Frame | 40 bits: humidity (16), temperature (16, top bit = sign), checksum (8) |
| Checksum | Low 8 bits of the sum of the first four bytes |
| Minimum read interval | 2 s |

Return codes of `dht22_read()`: `0` OK, `1` no reply, `2` timing timeout, `3` checksum mismatch.

## SSD1306 over I2C

| Item | Value |
|---|---|
| Address | 0x3C (7-bit) |
| Control byte | `0x00` commands, `0x40` pixel data |
| Addressing | Page mode, 8 pages of 128 columns |
| Charge pump | Enabled (`0x8D`, `0x14`); the display stays dark without it |

## Bring-up checklist (real hardware)

1. Check for shorts between 3.3 V and GND before applying power.
2. Power from the programmer and confirm 3.3 V at the chip supply pins.
3. Connect with the debugger and confirm the target is detected.
4. Run the clock test (`main_blink_test.c` or an equivalent) and confirm the timing.
5. Confirm the I2C device responds at 0x3C.
6. Confirm DHT22 readings and compare against a reference thermometer.

## Known limitations

- Simulation does not model wire noise; checksum errors may occur on real hardware.
- No on-board power regulation.
- The font contains 27 characters only.
