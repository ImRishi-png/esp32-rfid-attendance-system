#ifndef RFID_READER_H
#define RFID_READER_H

#include <SPI.h>
#include <MFRC522.h>
#include "config.h"

MFRC522 mfrc522(RFID_SS_PIN, RFID_RST_PIN);

static String lastScannedUID = "";
static unsigned long lastScanTime = 0;

void initRFID() {
  SPI.begin(RFID_SCK_PIN, RFID_MISO_PIN, RFID_MOSI_PIN, RFID_SS_PIN);
  mfrc522.PCD_Init();
  if (DEBUG_MODE) {
    Serial.println("[RFID] MFRC522 initialized.");
  }
}

String readRFIDCard() {
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return "";
  }
  if (!mfrc522.PICC_ReadCardSerial()) {
    return "";
  }

  String uidString = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) {
      uidString += "0";
    }
    uidString += String(mfrc522.uid.uidByte[i], HEX);
  }
  uidString.toUpperCase();

  // Halt card to prevent lockups
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

  // Cooldown check to avoid duplicate rapid scans
  unsigned long now = millis();
  if (uidString == lastScannedUID && (now - lastScanTime) < SCAN_COOLDOWN_MS) {
    return "";
  }

  lastScannedUID = uidString;
  lastScanTime = now;
  return uidString;
}

#endif // RFID_READER_H
