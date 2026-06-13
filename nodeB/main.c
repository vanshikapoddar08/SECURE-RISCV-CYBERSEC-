#include "../uart.h"
#include "../packet.h"

int main()
{
    Packet p;

    uart_puts("NODE B READY\n");

    while (1)
    {
        if (packet_receive(&p) == 0)
        {
            uart_puts("PACKET RECEIVED\n");

            if (p.type == PKT_HI)
            {
                uart_puts("TYPE = PKT_HI\n");

                Packet ack;

                ack.magic = MAGIC_BYTE;
                ack.type = PKT_ACK;

                ack.payload[0] = 'H';
                ack.payload[1] = 'E';
                ack.payload[2] = 'L';
                ack.payload[3] = 'L';
                ack.payload[4] = 'O';

                ack.length = 5;

                ack.checksum = calculate_checksum(&ack);

                packet_send(&ack);

                uart_puts("ACK SENT\n");
            }
        }
    }
}