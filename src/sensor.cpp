
#include <Arduino.h>
#include <SPI.h>

#include "config.h"
#include "sensor.h"
#include "pmw3360_srom.h"

// SPI: maximum 2 MHz, Mode 3
static SPISettings sensorSPI(2000000, MSBFIRST, SPI_MODE3);

// PMW3360 registers
#define REG_PRODUCT_ID       0x00
#define REG_REVISION_ID      0x01
#define REG_MOTION           0x02
#define REG_DELTA_X_L        0x03
#define REG_DELTA_X_H        0x04
#define REG_DELTA_Y_L        0x05
#define REG_DELTA_Y_H        0x06
#define REG_CONFIG2          0x10
#define REG_SROM_ENABLE      0x13
#define REG_SROM_ID          0x2A
#define REG_POWER_UP_RESET   0x3A
#define REG_INVERSE_PRODUCT  0x3F
#define REG_MOTION_BURST     0x50
#define REG_SROM_LOAD_BURST  0x62

static void selectSensor() {
    digitalWrite(PIN_PMW_NCS, LOW);
    delayMicroseconds(1);
}

static void deselectSensor() {
    digitalWrite(PIN_PMW_NCS, HIGH);
}

uint8_t sensorReadRegister(uint8_t address) {
    SPI.beginTransaction(sensorSPI);

    selectSensor();
    SPI.transfer(address & 0x7F);

    delayMicroseconds(160);

    uint8_t value = SPI.transfer(0x00);

    deselectSensor();
    SPI.endTransaction();

    delayMicroseconds(20);
    return value;
}

void sensorWriteRegister(uint8_t address, uint8_t value) {
    SPI.beginTransaction(sensorSPI);

    selectSensor();

    SPI.transfer(address | 0x80);
    SPI.transfer(value);

    delayMicroseconds(35);
    deselectSensor();

    SPI.endTransaction();

    delayMicroseconds(180);
}

// Required power-up register reads
static void clearStartupMotion() {
    sensorReadRegister(REG_MOTION);
    sensorReadRegister(REG_DELTA_X_L);
    sensorReadRegister(REG_DELTA_X_H);
    sensorReadRegister(REG_DELTA_Y_L);
    sensorReadRegister(REG_DELTA_Y_H);
}

// Upload the SROM firmware
static bool loadSROM() {
    Serial.println("Starting PMW3360 SROM upload...");

    // Disable Rest mode
    uint8_t config2 = sensorReadRegister(REG_CONFIG2);
    sensorWriteRegister(REG_CONFIG2, config2 & 0xDF);

    // Initialize SROM loading
    sensorWriteRegister(REG_SROM_ENABLE, 0x1D);
    delay(10);

    // Start SROM download
    sensorWriteRegister(REG_SROM_ENABLE, 0x18);

    // Transfer firmware through SROM_Load_Burst
    SPI.beginTransaction(sensorSPI);

    selectSensor();

    SPI.transfer(REG_SROM_LOAD_BURST | 0x80);

    for (uint16_t i = 0; i < PMW3360_SROM_LENGTH; i++) {
        uint8_t data = pgm_read_byte(&pmw3360_srom[i]);
        SPI.transfer(data);
    }

    deselectSensor();

    SPI.endTransaction();

    delayMicroseconds(180);

    // Verify SROM ID before accessing other registers
    uint8_t sromID = sensorReadRegister(REG_SROM_ID);

    Serial.printf("SROM ID: 0x%02X\n", sromID);

    if (sromID == 0x00) {
        Serial.println("SROM upload FAILED.");
        return false;
    }

    Serial.println("SROM upload successful.");

    // Wired mouse configuration
    sensorWriteRegister(REG_CONFIG2, 0x00);

    return true;
}

bool sensorBegin() {
    pinMode(PIN_PMW_NCS, OUTPUT);
    pinMode(PIN_PMW_RESET, OUTPUT);

    digitalWrite(PIN_PMW_NCS, HIGH);
    digitalWrite(PIN_PMW_RESET, HIGH);

    SPI.begin(
        PIN_SPI_SCK,
        PIN_SPI_MISO,
        PIN_SPI_MOSI,
        PIN_PMW_NCS
    );

    // Hardware reset
    digitalWrite(PIN_PMW_RESET, LOW);
    delay(1);
    digitalWrite(PIN_PMW_RESET, HIGH);

    delay(50);

    // Power-up reset command
    sensorWriteRegister(REG_POWER_UP_RESET, 0x5A);
    delay(50);

    // Read startup motion registers as required
    clearStartupMotion();

    // Verify sensor identity
    uint8_t productID = sensorReadRegister(REG_PRODUCT_ID);
    uint8_t revisionID = sensorReadRegister(REG_REVISION_ID);
    uint8_t inverseID = sensorReadRegister(REG_INVERSE_PRODUCT);

    Serial.println("\n--- PMW3360 IDENTIFICATION ---");
    Serial.printf("Product ID: 0x%02X\n", productID);
    Serial.printf("Revision ID: 0x%02X\n", revisionID);
    Serial.printf("Inverse ID: 0x%02X\n", inverseID);

    if (productID != 0x42 || inverseID != 0xBD) {
        Serial.println("PMW3360 identification FAILED.");
        return false;
    }

    Serial.println("PMW3360 detected.");

    // Load tracking firmware
    if (!loadSROM()) {
        return false;
    }

    Serial.println("PMW3360 initialization complete.");
    return true;
}

// Read motion using Motion Burst
bool sensorReadMotion(int16_t &deltaX, int16_t &deltaY) {
    uint8_t data[6];

    SPI.beginTransaction(sensorSPI);

    selectSensor();

    SPI.transfer(REG_MOTION_BURST);
    delayMicroseconds(35);

    for (int i = 0; i < 6; i++) {
        data[i] = SPI.transfer(0x00);
    }

    deselectSensor();

    SPI.endTransaction();

    delayMicroseconds(1);

    // Bit 7 indicates motion detected
    if (!(data[0] & 0x80)) {
        return false;
    }

    // Signed 16-bit displacement values
    deltaX = (int16_t)((data[3] << 8) | data[2]);
    deltaY = (int16_t)((data[5] << 8) | data[4]);

    return true;
}

bool sensorSetResolution(uint16_t cpi) {
    // PMW3360 supports 100–12000 CPI,
    // in increments of 100 CPI.
    if (cpi < 100 || cpi > 12000 || cpi % 100 != 0) {
        return false;
    }

    // Config1 (0x0F) stores resolution.
    // Register value = (CPI / 100) - 1.
    uint8_t resolutionValue = (cpi / 100) - 1;

    sensorWriteRegister(0x0F, resolutionValue);

    uint8_t readBack = sensorReadRegister(0x0F);

    return readBack == resolutionValue;
}
