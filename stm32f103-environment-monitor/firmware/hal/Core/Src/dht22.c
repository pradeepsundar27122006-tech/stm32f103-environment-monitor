#include "main.h"
#include "timer_us.h"
#include "dht22.h"

#define TIMEOUT_FAIL    0xFFFFU

#define DHT_LOW()   HAL_GPIO_WritePin(DHT22_DATA_GPIO_Port, DHT22_DATA_Pin, GPIO_PIN_RESET)
#define DHT_HIGH()  HAL_GPIO_WritePin(DHT22_DATA_GPIO_Port, DHT22_DATA_Pin, GPIO_PIN_SET)
#define DHT_READ()  ((uint8_t)HAL_GPIO_ReadPin(DHT22_DATA_GPIO_Port, DHT22_DATA_Pin))

static void dht_pin_output(void)
{
    GPIO_InitTypeDef g = {0};

    g.Pin   = DHT22_DATA_Pin;
    g.Mode  = GPIO_MODE_OUTPUT_OD;       /* output open-drain */
    g.Pull  = GPIO_NOPULL;               /* external 4.7 k pull-up */
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(DHT22_DATA_GPIO_Port, &g);
}

static void dht_pin_input(void)
{
    GPIO_InitTypeDef g = {0};

    g.Pin  = DHT22_DATA_Pin;
    g.Mode = GPIO_MODE_INPUT;            /* input floating */
    g.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(DHT22_DATA_GPIO_Port, &g);
}

/* Wait until the pin equals "level".
   Return the waited time in us, or TIMEOUT_FAIL.            */
static uint16_t wait_level(uint8_t level, uint16_t timeout_us)
{
    uint16_t start = timer_us_now();

    while (DHT_READ() != level)
    {
        if ((uint16_t)(timer_us_now() - start) > timeout_us)
        {
            return TIMEOUT_FAIL;
        }
    }
    return (uint16_t)(timer_us_now() - start);
}

/* Sensor reply and 40 data bits. Interrupts are OFF while this runs. */
static uint8_t read_frame(uint8_t data[5])
{
    uint8_t  i;
    uint16_t t;

    if (wait_level(0U, 100U) == TIMEOUT_FAIL) { return DHT22_ERR_NO_REPLY; }
    if (wait_level(1U, 120U) == TIMEOUT_FAIL) { return DHT22_ERR_NO_REPLY; }
    if (wait_level(0U, 120U) == TIMEOUT_FAIL) { return DHT22_ERR_NO_REPLY; }

    for (i = 0U; i < 40U; i++)
    {
        if (wait_level(1U, 100U) == TIMEOUT_FAIL) { return DHT22_ERR_TIMEOUT; }
        t = wait_level(0U, 120U);
        if (t == TIMEOUT_FAIL) { return DHT22_ERR_TIMEOUT; }

        data[i / 8U] <<= 1;
        if (t > 40U)
        {
            data[i / 8U] |= 1U;          /* long HIGH = bit 1 */
        }
    }
    return DHT22_OK;
}

void dht22_init(void)
{
    dht_pin_output();
    DHT_HIGH();                          /* idle: line released */
}

uint8_t dht22_read(int16_t *temp_x10, int16_t *hum_x10)
{
    uint8_t data[5];
    uint8_t i;
    uint8_t result;

    for (i = 0U; i < 5U; i++) { data[i] = 0U; }

    /* ---- 1. Start signal (interrupts still ON: HAL_Delay needs SysTick) ---- */
    dht_pin_output();
    DHT_LOW();
    HAL_Delay(2);                        /* LOW at least 1 ms */

    /* ---- 2 and 3. Reply and data, interrupts OFF ---- */
    __disable_irq();
    DHT_HIGH();                          /* release the line */
    delay_us(30);
    dht_pin_input();
    result = read_frame(data);
    __enable_irq();

    dht_pin_output();                    /* give the line back */
    DHT_HIGH();

    if (result != DHT22_OK)
    {
        return result;
    }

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
        *temp_x10 = (int16_t)(-(*temp_x10));
    }

    return DHT22_OK;
}
