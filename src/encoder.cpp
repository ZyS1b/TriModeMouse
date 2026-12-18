
#include <Arduino.h>

#include "config.h"
#include "encoder.h"

static uint8_t previousState = 0;
static int8_t encoderPosition = 0;
static int8_t scrollDelta = 0;

static const int8_t encoderTable[16] = {
     0, -1,  1,  0,
     1,  0,  0, -1,
    -1,  0,  0,  1,
     0,  1, -1,  0
};

void encoderBegin() {
    pinMode(PIN_ENC_A, INPUT_PULLUP);
    pinMode(PIN_ENC_B, INPUT_PULLUP);

    previousState =
        (digitalRead(PIN_ENC_A) << 1) |
        digitalRead(PIN_ENC_B);

    encoderPosition = 0;
    scrollDelta = 0;

    Serial.println("Rotary encoder initialized.");
}

void encoderUpdate() {
    uint8_t currentState =
        (digitalRead(PIN_ENC_A) << 1) |
        digitalRead(PIN_ENC_B);

    uint8_t index = (previousState << 2) | currentState;

    encoderPosition += encoderTable[index];
    previousState = currentState;

    if (encoderPosition >= 4) {
        scrollDelta++;
        encoderPosition = 0;
    }
    else if (encoderPosition <= -4) {
        scrollDelta--;
        encoderPosition = 0;
    }
}

int8_t encoderGetScroll() {
    int8_t result = scrollDelta;
    scrollDelta = 0;

    return result;
}
