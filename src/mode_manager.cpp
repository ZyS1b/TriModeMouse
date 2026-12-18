
#include <Arduino.h>

#include "config.h"
#include "mode_manager.h"

static MouseMode currentMode = MODE_BLE;

void modeManagerBegin() {
    pinMode(PIN_WIRELESS_MODE, INPUT);

    currentMode =
        digitalRead(PIN_WIRELESS_MODE) == WIRELESS_MODE_BLE
        ? MODE_BLE
        : MODE_NRF24;

    Serial.printf(
        "Selected mouse mode: %s\n",
        modeManagerGetName(currentMode)
    );
}

MouseMode modeManagerUpdate() {
    MouseMode selectedMode =
        digitalRead(PIN_WIRELESS_MODE) == WIRELESS_MODE_BLE
        ? MODE_BLE
        : MODE_NRF24;

    currentMode = selectedMode;

    return currentMode;
}

MouseMode modeManagerGetCurrent() {
    return currentMode;
}

const char* modeManagerGetName(MouseMode mode) {
    switch (mode) {
        case MODE_USB:
            return "USB";

        case MODE_BLE:
            return "BLE";

        case MODE_NRF24:
            return "NRF24";

        default:
            return "UNKNOWN";
    }
}
