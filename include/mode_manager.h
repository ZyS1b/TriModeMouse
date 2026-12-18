
#ifndef MODE_MANAGER_H
#define MODE_MANAGER_H

#include <Arduino.h>

enum MouseMode {
    MODE_USB,
    MODE_BLE,
    MODE_NRF24
};

void modeManagerBegin();
MouseMode modeManagerUpdate();
MouseMode modeManagerGetCurrent();

const char* modeManagerGetName(MouseMode mode);

#endif
