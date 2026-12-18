
#include <Arduino.h>
#include <BLE.h>

#include "config.h"
#include "ble_mouse.h"

// ==========================================
// BLE HID OBJECTS
// ==========================================

static BLEServer bleServer;
static BLEHIDDevice* hidDevice = nullptr;

static BLECharacteristic mouseInputReport;

static bool bleInitialized = false;

// ==========================================
// MOUSE HID REPORT DESCRIPTOR
// 5 BUTTONS + X + Y + SCROLL
// ==========================================

static const uint8_t mouseReportDescriptor[] = {
    0x05, 0x01,
    0x09, 0x02,
    0xA1, 0x01,

    0x09, 0x01,
    0xA1, 0x00,

    // Five mouse buttons
    0x05, 0x09,
    0x19, 0x01,
    0x29, 0x05,
    0x15, 0x00,
    0x25, 0x01,
    0x95, 0x05,
    0x75, 0x01,
    0x81, 0x02,

    // Three padding bits
    0x95, 0x01,
    0x75, 0x03,
    0x81, 0x03,

    // X and Y movement
    0x05, 0x01,
    0x09, 0x30,
    0x09, 0x31,
    0x15, 0x81,
    0x25, 0x7F,
    0x75, 0x08,
    0x95, 0x02,
    0x81, 0x06,

    // Scroll wheel
    0x09, 0x38,
    0x15, 0x81,
    0x25, 0x7F,
    0x75, 0x08,
    0x95, 0x01,
    0x81, 0x06,

    0xC0,
    0xC0
};

// ==========================================
// SEND MOUSE REPORT
// ==========================================

static void sendMouseReport(
    uint8_t buttons,
    int8_t x,
    int8_t y,
    int8_t wheel
) {
    uint8_t report[4] = {
        (uint8_t)(buttons & 0x1F),
        (uint8_t)x,
        (uint8_t)y,
        (uint8_t)wheel
    };

    mouseInputReport.setValue(report, sizeof(report));
    mouseInputReport.notify();
}

// ==========================================
// INITIALIZE BLE HID
// ==========================================

bool bleMouseBegin() {
    Serial.println("\n--- NATIVE BLE HID INITIALIZATION ---");

    bleInitialized = false;

    // Initialize BLE stack
    if (!BLE.begin(BLE_DEVICE_NAME)) {
        Serial.println("BLE initialization failed.");
        return false;
    }

    // Obtain BLE server handle
    bleServer = BLE.createServer();

    // Create HID device
    hidDevice = new BLEHIDDevice(bleServer);

    if (hidDevice == nullptr) {
        Serial.println("BLE HID allocation failed.");
        return false;
    }

    // Manufacturer information
    hidDevice->manufacturer(BLE_MANUFACTURER);

    // Plug and Play information
    hidDevice->pnp(0x02, 0x1234, 0x5678, 0x0110);

    // HID information
    hidDevice->hidInfo(0x00, 0x01);

    // Register mouse report descriptor
    hidDevice->reportMap(
        mouseReportDescriptor,
        sizeof(mouseReportDescriptor)
    );

    // Create mouse input report
    mouseInputReport = hidDevice->inputReport(1);

    // Start BLE server
    bleServer.start();

    // Keep the advertising object alive as an lvalue for the BLE API.
    BLEAdvertising advertising = BLE.getAdvertising();
    advertising.start();

    bleInitialized = true;

    Serial.println("Native BLE HID initialized.");
    Serial.println("BLE mouse advertising started.");

    return true;
}

// ==========================================
// CONNECTION STATUS
// ==========================================

bool bleMouseIsConnected() {
    if (!bleInitialized) {
        return false;
    }

    return bleServer.getConnectedCount() > 0;
}

// ==========================================
// MOUSE MOVEMENT
// ==========================================

void bleMouseMove(
    int16_t deltaX,
    int16_t deltaY,
    int8_t scroll,
    uint8_t buttons
) {
    if (!bleMouseIsConnected()) {
        return;
    }

    int16_t remainingX = deltaX;
    int16_t remainingY = deltaY;

    bool firstReport = true;

    // Split movement into signed 8-bit reports
    while (
        remainingX != 0 ||
        remainingY != 0 ||
        firstReport
    ) {
        int8_t x = (int8_t)constrain(
            remainingX, -127, 127
        );

        int8_t y = (int8_t)constrain(
            remainingY, -127, 127
        );

        int8_t wheel = firstReport ? scroll : 0;

        sendMouseReport(buttons, x, y, wheel);

        remainingX -= x;
        remainingY -= y;

        firstReport = false;
    }
}
