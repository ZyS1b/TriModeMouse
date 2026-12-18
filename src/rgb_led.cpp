
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#include "config.h"
#include "rgb_led.h"

#define MOUSE_RGB_BRIGHTNESS 40

static Adafruit_NeoPixel led(
    1,
    PIN_RGB_LED,
    NEO_GRB + NEO_KHZ800
);

void rgbLedBegin() {
    led.begin();
    led.setBrightness(MOUSE_RGB_BRIGHTNESS);
    led.clear();
    led.show();

    Serial.println("RGB LED initialized.");
}

void rgbLedSetColor(
    uint8_t red,
    uint8_t green,
    uint8_t blue
) {
    led.setPixelColor(
        0,
        led.Color(red, green, blue)
    );

    led.show();
}

void rgbLedShowStartup() {
    rgbLedSetColor(0, 0, 255);
}

void rgbLedShowReady() {
    rgbLedSetColor(0, 255, 0);
}

void rgbLedShowSensorError() {
    rgbLedSetColor(255, 0, 0);
}

void rgbLedShowRadioError() {
    rgbLedSetColor(255, 100, 0);
}

void rgbLedShowSystemError() {
    rgbLedSetColor(180, 0, 255);
}
