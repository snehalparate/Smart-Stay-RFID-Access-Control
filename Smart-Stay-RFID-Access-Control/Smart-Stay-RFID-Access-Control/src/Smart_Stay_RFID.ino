/*
  Smart Stay - RFID-Based Access Control (ESP32 + MFRC522)

  IMPORTANT:
  - This starter implementation checks RFID card UIDs and reports
    ACCESS GRANTED / ACCESS DENIED in the Serial Monitor.
  - It does NOT operate a physical door lock, relay, servo, or buzzer.
  - Add only hardware you actually used, and test on your own setup.

  Typical ESP32 <-> RC522 wiring:
    RC522 SDA/SS  -> GPIO 5
    RC522 SCK     -> GPIO 18
    RC522 MOSI    -> GPIO 23
    RC522 MISO    -> GPIO 19
    RC522 RST     -> GPIO 22
    RC522 3.3V    -> ESP32 3V3
    RC522 GND     -> ESP32 GND

  Use 3.3V for the RC522. Do not connect its VCC to 5V.
*/

#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN   5
#define RST_PIN  22

MFRC522 rfid(SS_PIN, RST_PIN);

// Replace these example values with the UID(s) of cards you are
// authorised to use. Find a card UID in the Serial Monitor first.
// Do not publish personal or sensitive card identifiers in a public repo.
const char* authorisedUIDs[] = {
  "DE AD BE EF"
};

const byte authorisedUIDCount =
  sizeof(authorisedUIDs) / sizeof(authorisedUIDs[0]);

String readCardUID() {
  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      uid += "0";
    }
    uid += String(rfid.uid.uidByte[i], HEX);

    if (i < rfid.uid.size - 1) {
      uid += " ";
    }
  }

  uid.toUpperCase();
  return uid;
}

bool isAuthorised(const String& scannedUID) {
  for (byte i = 0; i < authorisedUIDCount; i++) {
    String allowedUID = String(authorisedUIDs[i]);
    allowedUID.toUpperCase();

    if (scannedUID == allowedUID) {
      return true;
    }
  }

  return false;
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    ; // Wait for Serial on boards that require it.
  }

  SPI.begin();                 // ESP32 default VSPI pins
  rfid.PCD_Init();

  Serial.println();
  Serial.println("Smart Stay RFID Access Control");
  Serial.println("Place an RFID card near the RC522 reader.");
}

void loop() {
  // Wait until a new card is present and readable.
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  String scannedUID = readCardUID();

  Serial.print("Card UID: ");
  Serial.println(scannedUID);

  if (isAuthorised(scannedUID)) {
    Serial.println("ACCESS GRANTED");
  } else {
    Serial.println("ACCESS DENIED");
  }

  Serial.println("------------------------------");

  // Stop communication with this card before reading another.
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(700);
}
