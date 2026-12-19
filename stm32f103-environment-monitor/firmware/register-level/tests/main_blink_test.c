#include "stm32f103.h"
#include "timer.h"

void Reset_Handler(void);
int  main(void);

__attribute__((section(".isr_vector"), used))
const uint32_t vector_table[2] =
{
    0x20005000UL,               /* initial stack pointer */
    (uint32_t)&Reset_Handler    /* first function to run */
};

void Reset_Handler(void)
{
    (void)main();
    while (1) { }
}

int main(void)
{
    timer_init();

    RCC_APB2ENR |= RCC_APB2ENR_IOPCEN;      /* clock ON for GPIOC       */

    GPIOC_CRH &= ~(0xFUL << 20);            /* clear PC13 bits 23..20   */
    GPIOC_CRH |=  (0x2UL << 20);            /* output push-pull, 2 MHz  */

    while (1)
    {
        GPIOC_BSRR = (1UL << (13 + 16));    /* PC13 = 0 -> LED ON       */
        delay_ms(500);
        GPIOC_BSRR = (1UL << 13);           /* PC13 = 1 -> LED OFF      */
        delay_ms(500);
    }
}
