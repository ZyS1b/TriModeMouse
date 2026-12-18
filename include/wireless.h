
#ifndef WIRELESS_H
#define WIRELESS_H

#include <Arduino.h>

struct __attribute__((packed)) MousePacket {
    int16_t deltaX;
    int16_t deltaY;
    int8_t scroll;
    uint8_t buttons;
    uint8_t sequence;
};

static_assert(sizeof(MousePacket) == 7,
              "MousePacket must be exactly 7 bytes.");

bool wirelessBegin();
bool wirelessTransmit(const MousePacket &packet);
bool wirelessIsConnected();

#endif
