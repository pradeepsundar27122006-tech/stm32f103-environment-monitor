#include "stm32f103.h"
#include "timer.h"

void timer_init(void)
{
    RCC_APB1ENR |= RCC_APB1ENR_TIM2EN;   /* 1. clock ON for TIM2        */
    TIM2_PSC  = CPU_MHZ - 1U;            /* 2. tick = 1 us              */
    TIM2_ARR  = 0xFFFFU;                 /* 3. count 0 to 65535, repeat */
    TIM2_EGR  = TIM_EGR_UG;              /* 4. load PSC and ARR now     */
    TIM2_CR1 |= TIM_CR1_CEN;             /* 5. start counting           */
}

uint16_t timer_now(void)
{
    return (uint16_t)TIM2_CNT;
}

void delay_us(uint16_t us)
{
    uint16_t start = (uint16_t)TIM2_CNT;

    while ((uint16_t)((uint16_t)TIM2_CNT - start) < us)
    {
        /* wait */
    }
}

void delay_ms(uint32_t ms)
{
    while (ms > 0U)
    {
        delay_us(1000U);
        ms--;
    }
}
