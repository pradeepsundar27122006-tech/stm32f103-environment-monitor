#include "main.h"
#include "oled.h"

extern I2C_HandleTypeDef hi2c1;

#define OLED_ADDR_8BIT   (0x3CU << 1)    /* HAL wants the 7-bit address shifted left */
#define OLED_TIMEOUT_MS  100U

/* ---------- 5x7 font: only the characters this project needs ---------- */
static const char font_chars[] = " -.%0123456789:CDEHIMNOPRTU";

static const uint8_t font5x7[27][5] =
{
    {0x00,0x00,0x00,0x00,0x00}, /* space */
    {0x08,0x08,0x08,0x08,0x08}, /* -     */
    {0x00,0x60,0x60,0x00,0x00}, /* .     */
    {0x23,0x13,0x08,0x64,0x62}, /* %     */
    {0x3E,0x51,0x49,0x45,0x3E}, /* 0     */
    {0x00,0x42,0x7F,0x40,0x00}, /* 1     */
    {0x42,0x61,0x51,0x49,0x46}, /* 2     */
    {0x21,0x41,0x45,0x4B,0x31}, /* 3     */
    {0x18,0x14,0x12,0x7F,0x10}, /* 4     */
    {0x27,0x45,0x45,0x45,0x39}, /* 5     */
    {0x3C,0x4A,0x49,0x49,0x30}, /* 6     */
    {0x01,0x71,0x09,0x05,0x03}, /* 7     */
    {0x36,0x49,0x49,0x49,0x36}, /* 8     */
    {0x06,0x49,0x49,0x29,0x1E}, /* 9     */
    {0x00,0x36,0x36,0x00,0x00}, /* :     */
    {0x3E,0x41,0x41,0x41,0x22}, /* C     */
    {0x7F,0x41,0x41,0x41,0x3E}, /* D     */
    {0x7F,0x49,0x49,0x49,0x41}, /* E     */
    {0x7F,0x08,0x08,0x08,0x7F}, /* H     */
    {0x00,0x41,0x7F,0x41,0x00}, /* I     */
    {0x7F,0x02,0x0C,0x02,0x7F}, /* M     */
    {0x7F,0x04,0x08,0x10,0x7F}, /* N     */
    {0x3E,0x41,0x41,0x41,0x3E}, /* O     */
    {0x7F,0x09,0x09,0x09,0x06}, /* P     */
    {0x7F,0x09,0x19,0x29,0x46}, /* R     */
    {0x01,0x01,0x7F,0x01,0x01}, /* T     */
    {0x3F,0x40,0x40,0x40,0x3F}  /* U     */
};

/* ---------- SSD1306 over HAL I2C ---------- */

static void oled_cmd(uint8_t c)
{
    uint8_t buf[2];

    buf[0] = 0x00U;                      /* control: command */
    buf[1] = c;
    (void)HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDR_8BIT, buf, 2U, OLED_TIMEOUT_MS);
}

void oled_init(void)
{
    HAL_Delay(100);                      /* let the OLED power up */

    oled_cmd(0xAE);                      /* display OFF                 */
    oled_cmd(0xD5); oled_cmd(0x80);      /* clock divide                */
    oled_cmd(0xA8); oled_cmd(0x3F);      /* 64 rows                     */
    oled_cmd(0xD3); oled_cmd(0x00);      /* no display offset           */
    oled_cmd(0x40);                      /* start line 0                */
    oled_cmd(0x8D); oled_cmd(0x14);      /* charge pump ON              */
    oled_cmd(0x20); oled_cmd(0x02);      /* page addressing mode        */
    oled_cmd(0xA1);                      /* column 127 = segment 0      */
    oled_cmd(0xC8);                      /* scan from COM63 to COM0     */
    oled_cmd(0xDA); oled_cmd(0x12);      /* COM pin layout              */
    oled_cmd(0x81); oled_cmd(0xCF);      /* contrast                    */
    oled_cmd(0xD9); oled_cmd(0xF1);      /* pre-charge                  */
    oled_cmd(0xDB); oled_cmd(0x40);      /* VCOMH level                 */
    oled_cmd(0xA4);                      /* show RAM content            */
    oled_cmd(0xA6);                      /* normal (not inverted)       */
    oled_cmd(0xAF);                      /* display ON                  */

    oled_clear();
}

void oled_set_cursor(uint8_t page, uint8_t col)
{
    oled_cmd((uint8_t)(0xB0U | (page & 0x07U)));   /* page            */
    oled_cmd((uint8_t)(col & 0x0FU));              /* column low  4   */
    oled_cmd((uint8_t)(0x10U | (col >> 4)));       /* column high 4   */
}

void oled_clear_page(uint8_t page)
{
    uint8_t buf[129];
    uint8_t i;

    oled_set_cursor(page, 0U);

    buf[0] = 0x40U;                      /* control: pixel data */
    for (i = 1U; i < 129U; i++)
    {
        buf[i] = 0x00U;
    }
    (void)HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDR_8BIT, buf, 129U, OLED_TIMEOUT_MS);
}

void oled_clear(void)
{
    uint8_t p;

    for (p = 0U; p < 8U; p++)
    {
        oled_clear_page(p);
    }
}

void oled_putc(char c)
{
    uint8_t buf[7];
    uint8_t i = 0U;
    uint8_t k;

    while ((font_chars[i] != '\0') && (font_chars[i] != c)) { i++; }
    if (font_chars[i] == '\0') { i = 0U; }         /* unknown = space */

    buf[0] = 0x40U;                      /* control: pixel data */
    for (k = 0U; k < 5U; k++)
    {
        buf[1U + k] = font5x7[i][k];
    }
    buf[6] = 0x00U;                      /* 1 blank column between letters */

    (void)HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDR_8BIT, buf, 7U, OLED_TIMEOUT_MS);
}

void oled_print(const char *s)
{
    while (*s != '\0')
    {
        oled_putc(*s);
        s++;
    }
}

void oled_print_x10(int16_t value)
{
    uint16_t v;
    uint16_t ip;

    if (value < 0)
    {
        oled_putc('-');
        v = (uint16_t)(-value);
    }
    else
    {
        v = (uint16_t)value;
    }

    ip = v / 10U;                                   /* integer part */
    if (ip >= 100U) { oled_putc((char)('0' + (ip / 100U))); }
    if (ip >= 10U)  { oled_putc((char)('0' + ((ip / 10U) % 10U))); }
    oled_putc((char)('0' + (ip % 10U)));
    oled_putc('.');
    oled_putc((char)('0' + (v % 10U)));             /* one decimal */
}
