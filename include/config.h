
#ifndef CONFIG_H
#define CONFIG_H

// ==========================================
// ROTARY ENCODER
// ==========================================
#define PIN_ENC_A 1
#define PIN_ENC_B 2

// ==========================================
// PMW3360 OPTICAL SENSOR
// ==========================================
#define PIN_PMW_NCS 42
#define PIN_SPI_MISO 41
#define PIN_SPI_MOSI 40
#define PIN_SPI_SCK 47

#define PIN_PMW_MOTION 21
#define PIN_PMW_RESET 13

// ==========================================
// NRF24L01 WIRELESS MODULE
// ==========================================
#define PIN_NRF_CSN 39
#define PIN_NRF_CE 38

#define NRF_CHANNEL 76
#define NRF_ADDRESS 0x4D4F555345LL

// ==========================================
// MOUSE BUTTONS
// ==========================================
#define PIN_BTN_DPI_DOWN 4
#define PIN_BTN_DPI_UP 5

#define PIN_BTN_SIDE1 6
#define PIN_BTN_SIDE2 7

#define PIN_BTN_LMB 15
#define PIN_BTN_RMB 16
#define PIN_BTN_MIDDLE 17

// ==========================================
// WIRELESS MODE SELECTOR
// ==========================================
#define PIN_WIRELESS_MODE 14

// LOW  = BLE
// HIGH = NRF24
#define WIRELESS_MODE_BLE LOW
#define WIRELESS_MODE_NRF HIGH

// ==========================================
// RGB LED
// ==========================================
#define PIN_RGB_LED 48

// ==========================================
// DPI SETTINGS
// ==========================================
#define DEFAULT_DPI 1600
#define MIN_DPI 400
#define MAX_DPI 12000
#define DPI_STEP 400

// ==========================================
// BLE SETTINGS
// ==========================================
#define BLE_DEVICE_NAME "Tri-Mode Mouse"
#define BLE_MANUFACTURER "DIY Mouse Project"

// ==========================================
// BUTTON SETTINGS
// ==========================================
#define BUTTON_DEBOUNCE_MS 20
#define BUTTON_PRESSED LOW

// ==========================================
// HARDWARE SETTINGS
// ==========================================
// Native USB D- and D+ are reserved:
// GPIO19 = USB D-
// GPIO20 = USB D+

#endif
