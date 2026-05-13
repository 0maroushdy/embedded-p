/* uart.c */
#include "config.h"
#include "uart.h"

void uart_init(void)
{
    uint16_t ubrr = (uint16_t)(F_CPU / 16UL / UART_BAUD - 1UL);
    UBRRH = (uint8_t)(ubrr >> 8);
    UBRRL = (uint8_t)ubrr;
    UCSRB = (1 << RXEN) | (1 << TXEN);
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);   /* 8N1 */
}

void uart_putc(char c)
{
    while (!(UCSRA & (1 << UDRE))) ;
    UDR = (uint8_t)c;
}

void uart_puts(const char *s) { while (*s) uart_putc(*s++); }

void uart_put_u8(uint8_t v)
{
    char b[4]; uint8_t i = 0;
    if (v == 0) { uart_putc('0'); return; }
    while (v) { b[i++] = '0' + (v % 10); v /= 10; }
    while (i) uart_putc(b[--i]);
}

void uart_put_u16(uint16_t v)
{
    char b[6]; uint8_t i = 0;
    if (v == 0) { uart_putc('0'); return; }
    while (v) { b[i++] = '0' + (v % 10); v /= 10; }
    while (i) uart_putc(b[--i]);
}

int  uart_rx_ready(void) { return (UCSRA & (1 << RXC)) != 0; }
char uart_getc(void)     { while (!uart_rx_ready()); return (char)UDR; }
