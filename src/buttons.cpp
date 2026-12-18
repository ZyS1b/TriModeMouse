
#include <Arduino.h>

#include "config.h"
#include "buttons.h"

struct ButtonState {
    uint8_t pin;
    bool stableState;
    bool lastReading;
    bool pressedEvent;
    unsigned long lastChange;
};

static ButtonState mouseButtons[] = {
    {PIN_BTN_LMB, HIGH, HIGH, false, 0},
    {PIN_BTN_RMB, HIGH, HIGH, false, 0},
    {PIN_BTN_MIDDLE, HIGH, HIGH, false, 0},
    {PIN_BTN_SIDE1, HIGH, HIGH, false, 0},
    {PIN_BTN_SIDE2, HIGH, HIGH, false, 0}
};

static ButtonState dpiUp = {
    PIN_BTN_DPI_UP, HIGH, HIGH, false, 0
};

static ButtonState dpiDown = {
    PIN_BTN_DPI_DOWN, HIGH, HIGH, false, 0
};

static uint8_t buttonMask = 0;

static void updateButton(ButtonState &button) {
    bool reading = digitalRead(button.pin);
    unsigned long now = millis();

    button.pressedEvent = false;

    if (reading != button.lastReading) {
        button.lastChange = now;
        button.lastReading = reading;
    }

    if (now - button.lastChange >= BUTTON_DEBOUNCE_MS) {
        if (reading != button.stableState) {
            button.stableState = reading;

            if (reading == BUTTON_PRESSED) {
                button.pressedEvent = true;
            }
        }
    }
}

void buttonsBegin() {
    for (auto &button : mouseButtons) {
        pinMode(button.pin, INPUT_PULLUP);
    }

    pinMode(dpiUp.pin, INPUT_PULLUP);
    pinMode(dpiDown.pin, INPUT_PULLUP);

    buttonMask = 0;

    Serial.println("Mouse buttons initialized.");
}

void buttonsUpdate() {
    buttonMask = 0;

    for (uint8_t i = 0; i < 5; i++) {
        updateButton(mouseButtons[i]);

        if (mouseButtons[i].stableState == BUTTON_PRESSED) {
            buttonMask |= (1 << i);
        }
    }

    updateButton(dpiUp);
    updateButton(dpiDown);
}

uint8_t buttonsGetMask() {
    return buttonMask;
}

bool buttonsDpiUpPressed() {
    return dpiUp.pressedEvent;
}

bool buttonsDpiDownPressed() {
    return dpiDown.pressedEvent;
}
