#include "stm32f103.h"
#include "timer.h"
#include "dht22.h"

/* DHT22 data pin = PA1 (pin 1 -> CRL, bits 7..4) */
#define DHT_PIN_NUM     1U
#define DHT_CRL_SHIFT   (DHT_PIN_NUM * 4U)
#define DHT_CRL_MASK    (0xFUL << DHT_CRL_SHIFT)
#define DHT_OUT_OD      (0x6UL << DHT_CRL_SHIFT)   /* output open-drain, 2 MHz */
#define DHT_IN_FLOAT    (0x4UL << DHT_CRL_SHIFT)   /* input floating           */

#define DHT_LOW()       (GPIOA_BSRR = (1UL << (DHT_PIN_NUM + 16U)))
#define DHT_HIGH()      (GPIOA_BSRR = (1UL << DHT_PIN_NUM))
#define DHT_READ()      ((GPIOA_IDR >> DHT_PIN_NUM) & 1UL)

#define TIMEOUT_FAIL    0xFFFFU

static void dht_pin_output(void)
{
    GPIOA_CRL &= ~DHT_CRL_MASK;
    GPIOA_CRL |=  DHT_OUT_OD;
}

static void dht_pin_input(void)
{
    GPIOA_CRL &= ~DHT_CRL_MASK;
    GPIOA_CRL |=  DHT_IN_FLOAT;
}

/* Wait until the pin equals "level".
   Return the waited time in us, or TIMEOUT_FAIL.            */
static uint16_t wait_level(uint8_t level, uint16_t timeout_us)
{
    uint16_t start = (uint16_t)TIM2_CNT;

    while (DHT_READ() != level)
    {
        if ((uint16_t)((uint16_t)TIM2_CNT - start) > timeout_us)
        {
            return TIMEOUT_FAIL;
        }
    }
    return (uint16_t)((uint16_t)TIM2_CNT - start);
}

void dht22_init(void)
{
    RCC_APB2ENR |= RCC_APB2ENR_IOPAEN;   /* clock ON for GPIOA          */
    dht_pin_output();
    DHT_HIGH();                          /* idle: line released (HIGH)  */
}

uint8_t dht22_read(int16_t *temp_x10, int16_t *hum_x10)
{
    uint8_t  data[5];
    uint8_t  i;
    uint16_t t;

    for (i = 0U; i < 5U; i++) { data[i] = 0U; }

    /* ---- 1. Start signal ---- */
    dht_pin_output();
    DHT_LOW();
    delay_ms(2);                         /* LOW at least 1 ms           */
    DHT_HIGH();                          /* release the line            */
    delay_us(30);
    dht_pin_input();

    /* ---- 2. Sensor reply: LOW 80 us, HIGH 80 us ---- */
    if (wait_level(0U, 100U) == TIMEOUT_FAIL) { return DHT22_ERR_NO_REPLY; }
    if (wait_level(1U, 120U) == TIMEOUT_FAIL) { return DHT22_ERR_NO_REPLY; }
    if (wait_level(0U, 120U) == TIMEOUT_FAIL) { return DHT22_ERR_NO_REPLY; }

    /* ---- 3. Read 40 bits ---- */
    for (i = 0U; i < 40U; i++)
    {
        if (wait_level(1U, 100U) == TIMEOUT_FAIL) { return DHT22_ERR_TIMEOUT; }
        t = wait_level(0U, 120U);
        if (t == TIMEOUT_FAIL) { return DHT22_ERR_TIMEOUT; }

        data[i / 8U] <<= 1;
        if (t > 40U)
        {
            data[i / 8U] |= 1U;          /* long HIGH = bit 1           */
        }
    }

    dht_pin_output();                    /* give the line back          */
    DHT_HIGH();

    /* ---- 4. Checksum ---- */
    if ((uint8_t)(data[0] + data[1] + data[2] + data[3]) != data[4])
    {
        return DHT22_ERR_CHECKSUM;
    }

    /* ---- 5. Convert ---- */
    *hum_x10 = (int16_t)(((uint16_t)data[0] << 8) | data[1]);

    *temp_x10 = (int16_t)((((uint16_t)data[2] & 0x7FU) << 8) | data[3]);
    if (data[2] & 0x80U)
    {
        *temp_x10 = (int16_t)(-(*temp_x10));   /* top bit = negative */
    }

    return DHT22_OK;
}
