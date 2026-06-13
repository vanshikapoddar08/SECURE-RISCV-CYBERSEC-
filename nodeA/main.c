#include "../uart.h"
#include "../packet.h"

int main()
{
    Packet p;

    p.magic = MAGIC_BYTE;
    p.type = PKT_HI;

    p.payload[0] = 'H';
    p.payload[1] = 'I';

    p.length = 2;

    p.checksum = calculate_checksum(&p);

    packet_send(&p);

    uart_puts("PKT_HI SENT\n");

    Packet ack;

    while (packet_receive(&ack) != 0)
    {
    }

    if (ack.type == PKT_ACK)
    {
        uart_puts("ACK RECEIVED\n");
    }

    while (1)
    {
    }
}
    