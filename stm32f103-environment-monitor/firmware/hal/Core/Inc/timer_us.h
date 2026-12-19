#ifndef TIMER_US_H
#define TIMER_US_H

#include <stdint.h>

void     timer_us_start(void);
uint16_t timer_us_now(void);
void     delay_us(uint16_t us);

#endif /* TIMER_US_H */
