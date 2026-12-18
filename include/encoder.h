
#ifndef ENCODER_H
#define ENCODER_H

#include <Arduino.h>

void encoderBegin();
void encoderUpdate();

int8_t encoderGetScroll();

#endif
