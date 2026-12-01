# Smart Stay – RFID-Based Access Control System

## Overview
Smart Stay is an RFID-based access-control project using an ESP32
microcontroller and an MFRC522 (RC522) RFID reader. The system reads a
card UID, compares it with a configured allowlist, and reports whether
access is granted or denied.

## Current implementation in this repository
The included Arduino sketch demonstrates UID-based authorisation and
prints the result to the Arduino Serial Monitor.

**Important:** This repository's starter sketch does not control a
physical door lock, relay, servo, or buzzer. Do not describe those
features as implemented unless you add and test the corresponding
hardware and code.

## Hardware
- ESP32 development board
- MFRC522 / RC522 RFID reader
- Compatible RFID card or tag
- Jumper wires and breadboard as needed

## Typical wiring (ESP32 VSPI)
| RC522 pin | ESP32 pin |
|---|---|
| SDA / SS | GPIO 5 |
| SCK | GPIO 18 |
| MOSI | GPIO 23 |
| MISO | GPIO 19 |
| RST | GPIO 22 |
| 3.3V | 3V3 |
| GND | GND |

Power the RC522 from **3.3V**, not 5V. Confirm your particular ESP32
board's pin mapping before wiring.

## Software requirements
- Arduino IDE
- ESP32 board support package for Arduino
- `MFRC522` library (commonly listed as **MFRC522 by GithubCommunity**)

The sketch uses the standard `SPI` library supplied with the Arduino
platform and the `MFRC522` library.

## How to run
1. Install Arduino IDE and configure ESP32 board support.
2. Install the MFRC522 library using Library Manager.
3. Connect the RC522 module according to the wiring table.
4. Open `src/Smart_Stay_RFID.ino`.
5. Select the correct ESP32 board and serial port.
6. Upload the sketch and open Serial Monitor at **115200 baud**.
7. Scan a card and note the UID printed in the Serial Monitor.
8. Replace the example UID `DE AD BE EF` in `authorisedUIDs` with the
   UID of a card you are permitted to use. Keep real/private UIDs out
   of a public repository.
9. Upload again and test both an authorised and an unauthorised card.

## Limitations and security note
This is a learning/demo access-control implementation. A UID allowlist
is not strong authentication: some card UIDs can be copied or emulated.
Do not use this sketch as the sole security mechanism for a real
building or sensitive facility. Use stronger credentials, secure
card technologies, protected key management, and appropriate
physical-security design for production systems.

## Project status
Starter implementation provided for documentation and further testing.
Hardware operation must be verified on the actual ESP32 + RC522 setup
before claiming that the repository code has been tested.

## Author
Add your name and contribution details here only if you are comfortable
publishing them.
