
#ifndef BUTTONS_H
#define BUTTONS_H

#include <Arduino.h>

void buttonsBegin();
void buttonsUpdate();

uint8_t buttonsGetMask();

bool buttonsDpiUpPressed();
bool buttonsDpiDownPressed();

#endif
