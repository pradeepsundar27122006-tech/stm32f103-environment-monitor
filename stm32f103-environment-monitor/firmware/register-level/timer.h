#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

void     timer_init(void);
void     delay_us(uint16_t us);
void     delay_ms(uint32_t ms);
uint16_t timer_now(void);

#endif /* TIMER_H */
