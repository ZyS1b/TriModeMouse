
#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>

#include "config.h"
#include "wireless.h"

static RF24 radio(PIN_NRF_CE, PIN_NRF_CSN);

static bool radioInitialized = false;
static bool receiverAcknowledged = false;

bool wirelessBegin() {
    Serial.println("Initializing NRF24L01...");

    radioInitialized = false;
    receiverAcknowledged = false;

    // Use the same SPI pins as the PMW3360.
    SPI.begin(
        PIN_SPI_SCK,
        PIN_SPI_MISO,
        PIN_SPI_MOSI
    );

    if (!radio.begin()) {
        Serial.println("ERROR: NRF24 initialization failed.");
        return false;
    }

    if (!radio.isChipConnected()) {
        Serial.println("ERROR: NRF24 chip not detected.");
        return false;
    }

    radio.setChannel(NRF_CHANNEL);
    radio.setDataRate(RF24_1MBPS);
    radio.setPALevel(RF24_PA_LOW);

    radio.setAutoAck(true);
    radio.setRetries(3, 5);

    radio.setPayloadSize(sizeof(MousePacket));

    radio.openWritingPipe(NRF_ADDRESS);
    radio.stopListening();

    radioInitialized = true;

    Serial.println("NRF24L01 initialized successfully.");

    return true;
}

bool wirelessTransmit(const MousePacket &packet) {
    if (!radioInitialized) {
        return false;
    }

    receiverAcknowledged = radio.write(
        &packet,
        sizeof(MousePacket)
    );

    return receiverAcknowledged;
}

bool wirelessIsConnected() {
    return radioInitialized && receiverAcknowledged;
}
