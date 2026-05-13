/* lcd.c
 * HD44780 driver in 4-bit mode.  All LCD pins live on PORTC:
 *
 *   PC0 -> E   (Enable)
 *   PC1 -> R/W (driven LOW always: write-only mode)
 *   PC2 -> RS  (0 = command, 1 = data)
 *   PC4 -> D4
 *   PC5 -> D5
 *   PC6 -> D6
 *   PC7 -> D7
 *
 * PC3 is left unused (input, no pull-up).  LCD pins D0..D3 are NOT connected.
 *
 * No busy-flag polling — every operation is timed with delays sized for
 * worst-case HD44780 specs at 11.0592 MHz.
 */
#include "config.h"
#include "lcd.h"
#include <util/delay.h>

static void pulse_e(void)
{
    LCD_PORT |=  (1 << LCD_EN_BIT);
    _delay_us(2);
    LCD_PORT &= ~(1 << LCD_EN_BIT);
    _delay_us(50);              /* command/data settle time */
}

/* Push a 4-bit nibble onto PC4..PC7 without disturbing PC0..PC3 (control) */
static void send_nibble(uint8_t nibble)
{
    LCD_PORT = (LCD_PORT & ~LCD_DATA_MASK) | ((nibble & 0x0F) << 4);
    pulse_e();
}

/* Send a full byte as two nibbles (high first), with RS chosen by caller */
static void send(uint8_t value, uint8_t is_data)
{
    if (is_data) LCD_PORT |=  (1 << LCD_RS_BIT);
    else         LCD_PORT &= ~(1 << LCD_RS_BIT);
    /* Write mode always */
    LCD_PORT &= ~(1 << LCD_RW_BIT);

    send_nibble(value >> 4);
    send_nibble(value & 0x0F);
    _delay_us(50);
}

void lcd_init(void)
{
    /* All control + data pins are outputs */
    LCD_DDR |= (1 << LCD_RS_BIT) | (1 << LCD_RW_BIT) | (1 << LCD_EN_BIT)
             | LCD_DATA_MASK;

    /* Idle low */
    LCD_PORT &= ~((1 << LCD_RS_BIT) | (1 << LCD_RW_BIT) | (1 << LCD_EN_BIT)
                | LCD_DATA_MASK);

    _delay_ms(50);                /* power-on stabilisation (>40 ms) */

    /* HD44780 4-bit init magic dance — three 0x3 nibbles wake the controller
     * out of whatever state it powered up in, then a single 0x2 nibble
     * switches it into 4-bit mode.
     */
    send_nibble(0x03);  _delay_ms(5);
    send_nibble(0x03);  _delay_us(150);
    send_nibble(0x03);  _delay_us(150);
    send_nibble(0x02);  _delay_us(150);   /* now in 4-bit mode */

    /* From here on the controller expects full 8-bit commands sent as two
     * nibbles each.  Configure for our use:
     */
    send(0x28, 0);  /* function set: 4-bit interface, 2 lines, 5x8 font  */
    send(0x08, 0);  /* display off                                       */
    send(0x01, 0);  _delay_ms(2);  /* clear display                      */
    send(0x06, 0);  /* entry mode: cursor moves right, no display shift  */
    send(0x0C, 0);  /* display on, cursor off, blink off                 */
}

void lcd_clear(void)
{
    send(0x01, 0);
    _delay_ms(2);
}

void lcd_goto(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? 0x00 : 0x40;
    send(0x80 | (addr + col), 0);
}

void lcd_putc(char c)            { send((uint8_t)c, 1); }

void lcd_puts(const char *s)     { while (*s) lcd_putc(*s++); }
