
#ifndef RGB_LED_H
#define RGB_LED_H

#include <Arduino.h>

void rgbLedBegin();

void rgbLedSetColor(
    uint8_t red,
    uint8_t green,
    uint8_t blue
);

void rgbLedShowStartup();
void rgbLedShowReady();
void rgbLedShowSensorError();
void rgbLedShowRadioError();
void rgbLedShowSystemError();

#endif
