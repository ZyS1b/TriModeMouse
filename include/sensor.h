
#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>

bool sensorBegin();

bool sensorReadMotion(
    int16_t &deltaX,
    int16_t &deltaY
);

uint8_t sensorReadRegister(uint8_t address);

void sensorWriteRegister(
    uint8_t address,
    uint8_t value
);

bool sensorSetResolution(uint16_t cpi);

#endif
