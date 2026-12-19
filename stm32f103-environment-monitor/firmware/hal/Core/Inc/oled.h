#ifndef OLED_H
#define OLED_H

#include <stdint.h>

void oled_init(void);
void oled_clear(void);
void oled_clear_page(uint8_t page);
void oled_set_cursor(uint8_t page, uint8_t col);
void oled_putc(char c);
void oled_print(const char *s);
void oled_print_x10(int16_t value);

#endif /* OLED_H */
