/* uart.h — 9600 8N1 polled UART (stdio-friendly) */
#ifndef UART_H
#define UART_H
#include <stdint.h>

void uart_init(void);
void uart_putc(char c);
void uart_puts(const char *s);
void uart_put_u8(uint8_t v);
void uart_put_u16(uint16_t v);
int  uart_rx_ready(void);
char uart_getc(void);

#endif
