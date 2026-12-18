
#include <Arduino.h>
#include <USB.h>
#include <USBHIDMouse.h>

#include "usb_mouse.h"

static USBHIDMouse usbMouse;
static bool usbInitialized = false;

bool usbMouseBegin() {
    Serial.println("Initializing native USB HID...");

    usbMouse.begin();
    USB.begin();

    usbInitialized = true;

    Serial.println("USB HID initialized.");

    return true;
}

void usbMouseMove(
    int16_t deltaX,
    int16_t deltaY,
    int8_t scroll,
    uint8_t buttons
) {
    if (!usbInitialized) {
        return;
    }

    // Update mouse button state.
    usbMouse.buttons(buttons);

    int16_t remainingX = deltaX;
    int16_t remainingY = deltaY;

    bool firstReport = true;

    while (
        remainingX != 0 ||
        remainingY != 0 ||
        firstReport
    ) {
        int8_t x = constrain(remainingX, -127, 127);
        int8_t y = constrain(remainingY, -127, 127);

        int8_t wheel = firstReport ? scroll : 0;

        usbMouse.move(x, y, wheel);

        remainingX -= x;
        remainingY -= y;

        firstReport = false;
    }
}
