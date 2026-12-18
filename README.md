# Tri-Mode Wireless Mouse

A DIY wireless mouse built around the **ESP32-S3**, featuring three connectivity modes: Native USB HID, Bluetooth Low Energy (BLE), and 2.4 GHz wireless communication using the NRF24L01 transceiver.

The project aims to develop a customizable mouse with adjustable DPI, programmable buttons, rotary scrolling, and a dedicated wireless receiver.

> **Project Status: Under Development**
>
> Hardware integration, firmware development, and connectivity testing are ongoing. Some features may not yet be fully operational.

## Features

- **Three Connectivity Modes**
  - Native USB HID – Wired connection through the ESP32-S3 USB interface.
  - Bluetooth Low Energy (BLE) – Wireless connection to compatible devices.
  - 2.4 GHz Wireless – NRF24L01 communication with a dedicated USB receiver.
- **Optical Tracking** – PMW3360 optical motion sensor.
- **Adjustable DPI** – Dedicated DPI buttons for changing cursor sensitivity.
- **Programmable Buttons** – Left click, right click, middle click, and two additional side buttons.
- **Rotary Scroll Wheel** – Quadrature rotary encoder for vertical scrolling.
- **RGB Status Indicator** – Displays system and connectivity status.
- **Custom Firmware** – Modular firmware architecture built using PlatformIO and the Arduino framework.

## System Architecture

The project uses two ESP32-S3 microcontrollers:

| Component | Function |
|---|---|
| ESP32-S3 N16R8 | Main mouse controller and transmitter |
| ESP32-S3 SuperMini | Wireless receiver and USB HID interface |
| PMW3360 | Optical motion tracking |
| NRF24L01 | 2.4 GHz wireless communication |
| Rotary Encoder | Scroll wheel input |
| Mechanical Switches | Mouse buttons and DPI controls |
| RGB LED | Status indication |

### Communication Overview

```text
                 MOUSE TRANSMITTER
               ESP32-S3 N16R8
                       |
          +------------+------------+
          |            |            |
       PMW3360      Buttons      Encoder
          |            |            |
          +------------+------------+
                       |
                 Mode Selection
                       |
          +------------+------------+
          |            |            |
       USB HID      BLE HID       NRF24L01
          |            |            |
          PC       Bluetooth      2.4 GHz
                                  Wireless
                                      |
                                      v
                              ESP32-S3 SuperMini
                                      |
                                  USB HID
                                      |
                                      v
                                     PC
```

## Hardware Components

| Component | Description |
|---|---|
| ESP32-S3 N16R8 | Main microcontroller |
| ESP32-S3 SuperMini | Dedicated wireless receiver |
| PMW3360DM-T2QU | Optical mouse sensor |
| LM19-LSI | PMW3360 sensor lens |
| NRF24L01 | 2.4 GHz wireless transceiver |
| Rotary Encoder | Scroll wheel mechanism |
| Mechanical Switches | Mouse button inputs |
| LiPo Battery | Rechargeable power source |
| RGB LED | Visual status indicator |
| Voltage Regulators | Power regulation for peripherals |

## Software and Development Tools

- **PlatformIO** – Embedded development environment.
- **Arduino Framework** – Firmware development.
- **C++** – Main programming language.
- **RF24 Library** – NRF24L01 wireless communication.
- **Adafruit NeoPixel** – RGB LED control.
- **ESP32 BLE HID** – Bluetooth mouse functionality.
- **USB HID** – Native USB mouse functionality.

## Project Structure

```text
TriModeMouse/
│
├── include/
│   ├── config.h
│   ├── sensor.h
│   ├── buttons.h
│   ├── encoder.h
│   ├── wireless.h
│   ├── rgb_led.h
│   ├── mode_manager.h
│   ├── usb_mouse.h
│   └── ble_mouse.h
│
├── lib/
│   └── PMW3360/
│       └── pmw3360_srom.h
│
├── src/
│   ├── main.cpp
│   ├── sensor.cpp
│   ├── buttons.cpp
│   ├── encoder.cpp
│   ├── wireless.cpp
│   ├── rgb_led.cpp
│   ├── mode_manager.cpp
│   ├── usb_mouse.cpp
│   └── ble_mouse.cpp
│
├── platformio.ini
└── README.md
```

## Getting Started

### Requirements

- Visual Studio Code
- PlatformIO IDE extension
- Git
- ESP32-S3 development boards
- Required hardware components

### Installation

1. Clone the repository:

   ```bash
   git clone https://github.com/YOUR_USERNAME/TriModeMouse.git
   ```

2. Open the project folder in Visual Studio Code.
3. Install the PlatformIO IDE extension if it is not already installed.
4. Connect the ESP32-S3 transmitter to the computer.
5. Build and upload the firmware using PlatformIO.

### Wireless Receiver

The NRF24L01 wireless mode requires a separate ESP32-S3 SuperMini receiver. The receiver firmware must also be compiled and uploaded to the receiver board.

## Notes

- The PMW3360 requires appropriate power regulation and correct SPI configuration.
- The NRF24L01 transmitter and receiver must use matching communication settings, including channel, data rate, and address.
- The receiver is required for the NRF24L01 wireless mode.
- Hardware pin assignments and firmware configurations are maintained in the project's configuration files.
- This project is intended for educational purposes, experimentation, and custom hardware development.

## License

No license has been assigned yet. All rights and permissions remain with the repository owner unless a license is added.