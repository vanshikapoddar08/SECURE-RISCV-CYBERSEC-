#ifndef PACKET_H
#define PACKET_H

#include <stdint.h>

#define MAGIC_BYTE 0xAB

#define PKT_HI   0x01
#define PKT_ACK  0x02
#define PKT_DATA 0x03

typedef struct
{
    uint8_t magic;
    uint8_t type;
    uint8_t length;
    uint8_t payload[16];
    uint8_t checksum;
} Packet;

uint8_t calculate_checksum(Packet *p);
void packet_send(Packet *p);
int packet_receive(Packet *p);
#endif