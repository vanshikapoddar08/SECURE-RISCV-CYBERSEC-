#include "packet.h"
#include "uart.h"

uint8_t calculate_checksum(Packet *p)
{
    uint8_t sum = 0;

    sum ^= p->magic;
    sum ^= p->type;
    sum ^= p->length;

    for(int i=0;i<p->length;i++)
    {
        sum ^= p->payload[i];
    }

    return sum;
}

void packet_send(Packet *p)
{
    uart_putc(p->magic);
    uart_putc(p->type);
    uart_putc(p->length);

    for(int i=0;i<p->length;i++)
    {
        uart_putc(p->payload[i]);
    }

    uart_putc(p->checksum);
}

int packet_receive(Packet *p)
{
    p->magic = uart_getc();

    if(p->magic != MAGIC_BYTE)
    {
        return -1;
    }

    p->type = uart_getc();

    p->length = uart_getc();

    for(int i=0;i<p->length;i++)
    {
        p->payload[i] = uart_getc();
    }

    p->checksum = uart_getc();

    if(calculate_checksum(p) != p->checksum)
    {
        return -2;
    }

    return 0;
}