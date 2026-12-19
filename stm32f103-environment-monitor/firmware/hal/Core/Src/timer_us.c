#include "main.h"
#include "timer_us.h"

extern TIM_HandleTypeDef htim2;

void timer_us_start(void)
{
    (void)HAL_TIM_Base_Start(&htim2);      /* start TIM2 counting      */
}

uint16_t timer_us_now(void)
{
    return (uint16_t)__HAL_TIM_GET_COUNTER(&htim2);
}

void delay_us(uint16_t us)
{
    uint16_t start = timer_us_now();

    while ((uint16_t)(timer_us_now() - start) < us)
    {
        /* wait */
    }
}
