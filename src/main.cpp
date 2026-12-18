
#include <Arduino.h>

#include "config.h"
#include "sensor.h"
#include "buttons.h"
#include "encoder.h"
#include "wireless.h"
#include "rgb_led.h"
#include "mode_manager.h"
#include "ble_mouse.h"
#include "usb_mouse.h"

static bool sensorReady = false;
static bool radioReady = false;
static bool bleReady = false;
static bool usbReady = false;

static uint16_t currentDPI = DEFAULT_DPI;
static uint8_t previousButtons = 0;
static uint8_t packetSequence = 0;

static MouseMode previousMode = MODE_BLE;

static void initializePeripherals() {
    Serial.println("\n--- PERIPHERAL INITIALIZATION ---");

    Serial.println("[1] Initializing PMW3360...");
    sensorReady = sensorBegin();

    if (sensorReady) {
        sensorSetResolution(currentDPI);
        Serial.println("PMW3360 ready.");
    } else {
        Serial.println("PMW3360 initialization failed.");
    }

    Serial.println("[2] Initializing NRF24L01...");
    radioReady = wirelessBegin();

    Serial.println("[3] Initializing BLE...");
    bleReady = bleMouseBegin();

    Serial.println("[4] Initializing USB HID...");
    usbReady = usbMouseBegin();

    Serial.println("--- INITIALIZATION RESULTS ---");
    Serial.printf("Sensor: %s\n", sensorReady ? "READY" : "FAILED");
    Serial.printf("NRF24: %s\n", radioReady ? "READY" : "FAILED");
    Serial.printf("BLE: %s\n", bleReady ? "READY" : "FAILED");
    Serial.printf("USB HID: %s\n", usbReady ? "READY" : "FAILED");
}

static void updateDPI() {
    if (buttonsDpiUpPressed() && currentDPI < MAX_DPI) {
        currentDPI = min(
            (uint16_t)(currentDPI + DPI_STEP),
            (uint16_t)MAX_DPI
        );

        if (sensorReady) {
            sensorSetResolution(currentDPI);
        }

        Serial.printf("DPI: %u\n", currentDPI);
    }

    if (buttonsDpiDownPressed() && currentDPI > MIN_DPI) {
        currentDPI = max(
            (int)(currentDPI - DPI_STEP),
            (int)MIN_DPI
        );

        if (sensorReady) {
            sensorSetResolution(currentDPI);
        }

        Serial.printf("DPI: %u\n", currentDPI);
    }
}

static void sendMouseReport(
    MouseMode mode,
    int16_t dx,
    int16_t dy,
    int8_t scroll,
    uint8_t buttons
) {
    if (mode == MODE_BLE && bleReady) {
        bleMouseMove(dx, dy, scroll, buttons);
    }
    else if (mode == MODE_NRF24 && radioReady) {
        MousePacket packet = {};

        packet.deltaX = dx;
        packet.deltaY = dy;
        packet.scroll = scroll;
        packet.buttons = buttons;
        packet.sequence = packetSequence++;

        wirelessTransmit(packet);
    }
    else if (mode == MODE_USB && usbReady) {
        usbMouseMove(dx, dy, scroll, buttons);
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("\n================================");
    Serial.println("       TRI-MODE MOUSE");
    Serial.println("       ESP32-S3 TRANSMITTER");
    Serial.println("================================");

    rgbLedBegin();
    rgbLedShowStartup();

    buttonsBegin();
    encoderBegin();
    modeManagerBegin();

    initializePeripherals();

    if (!sensorReady) {
        rgbLedShowSensorError();
    }
    else if (!radioReady && !bleReady) {
        rgbLedShowSystemError();
    }
    else if (!radioReady) {
        rgbLedShowRadioError();
    }
    else {
        rgbLedShowReady();
    }

    previousMode = modeManagerGetCurrent();

    Serial.println("\nTRANSMITTER INITIALIZATION COMPLETE.");
}

void loop() {
    buttonsUpdate();
    encoderUpdate();

    updateDPI();

    uint8_t buttons = buttonsGetMask();
    int8_t scroll = encoderGetScroll();

    int16_t dx = 0;
    int16_t dy = 0;

    if (sensorReady) {
        sensorReadMotion(dx, dy);
    }

    MouseMode mode = modeManagerUpdate();

    if (mode != previousMode) {
        previousButtons = 0;
        previousMode = mode;
    }

    bool inputChanged =
        dx != 0 ||
        dy != 0 ||
        scroll != 0 ||
        buttons != previousButtons;

    if (inputChanged) {
        sendMouseReport(mode, dx, dy, scroll, buttons);
        previousButtons = buttons;
    }

    delay(1);
}
