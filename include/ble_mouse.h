
#ifndef BLE_MOUSE_H
#define BLE_MOUSE_H

#include <Arduino.h>

bool bleMouseBegin();

void bleMouseMove(
    int16_t deltaX,
    int16_t deltaY,
    int8_t scroll,
    uint8_t buttons
);

bool bleMouseIsConnected();

#endif
