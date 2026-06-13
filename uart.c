#include "uart.h"

#define UART_BASE 0x10000000L

#define UART_RHR (*(volatile unsigned char *)(UART_BASE + 0))
#define UART_THR (*(volatile unsigned char *)(UART_BASE + 0))
#define UART_LSR (*(volatile unsigned char *)(UART_BASE + 5))

void uart_putc(char c)
{
    while ((UART_LSR & 0x20) == 0)
    {
    }

    UART_THR = c;
}

void uart_puts(const char *s)
{
    while (*s)
    {
        uart_putc(*s++);
    }
}

char uart_getc(void)
{
    while ((UART_LSR & 0x01) == 0)
    {
    }

    return UART_RHR;
}