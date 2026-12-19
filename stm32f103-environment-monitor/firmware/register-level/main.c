#include "stm32f103.h"
#include "timer.h"
#include "dht22.h"
#include "oled.h"

void Reset_Handler(void);
int  main(void);

/* Copy the section name from your working Project 1 main.c if it differs. */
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
    int16_t temp_x10 = 0;
    int16_t hum_x10  = 0;
    uint8_t result;
    uint8_t led_on = 0U;

    timer_init();
    dht22_init();

    RCC_APB2ENR |= RCC_APB2ENR_IOPCEN;      /* heartbeat LED PC13       */
    GPIOC_CRH &= ~(0xFUL << 20);
    GPIOC_CRH |=  (0x2UL << 20);

    oled_init();
    delay_ms(1000);                         /* DHT22 needs time after power-on */

    oled_set_cursor(0, 0);
    oled_print("DHT22 MONITOR");

    while (1)
    {
        result = dht22_read(&temp_x10, &hum_x10);

        if (result == DHT22_OK)
        {
            oled_clear_page(2);
            oled_set_cursor(2, 0);
            oled_print("TEMP: ");
            oled_print_x10(temp_x10);
            oled_print(" C");

            oled_clear_page(4);
            oled_set_cursor(4, 0);
            oled_print("HUM: ");
            oled_print_x10(hum_x10);
            oled_print(" %");

            oled_clear_page(6);
        }
        else
        {
            oled_clear_page(6);
            oled_set_cursor(6, 0);
            oled_print("DHT ERR ");
            oled_putc((char)('0' + result));
        }

        if (led_on) { GPIOC_BSRR = (1UL << 13); led_on = 0U; }        /* LED OFF */
        else        { GPIOC_BSRR = (1UL << (13 + 16)); led_on = 1U; } /* LED ON  */

        delay_ms(2000);                     /* DHT22: one reading per 2 s */
    }
}
