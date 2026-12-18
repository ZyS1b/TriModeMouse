
#ifndef USB_MOUSE_H
#define USB_MOUSE_H

#include <Arduino.h>

bool usbMouseBegin();

void usbMouseMove(
    int16_t deltaX,
    int16_t deltaY,
    int8_t scroll,
    uint8_t buttons
);

#endif
