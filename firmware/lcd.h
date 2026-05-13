/* lcd.h — HD44780 driver, 4-bit mode, all pins on PORTC */
#ifndef LCD_H
#define LCD_H
#include <stdint.h>

void lcd_init(void);
void lcd_clear(void);
void lcd_goto(uint8_t row, uint8_t col);
void lcd_putc(char c);
void lcd_puts(const char *s);

#endif
