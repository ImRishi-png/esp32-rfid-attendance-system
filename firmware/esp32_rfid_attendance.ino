#include "config.h"
#include "rfid_reader.h"
#include "oled_ui.h"
#include "feedback.h"
#include "wifi_manager.h"
#include "sheets_logger.h"

void setup() {
  if (DEBUG_MODE) {
    Serial.begin(115200);
    delay(200);
    Serial.println("\n=== ESP32 RFID Attendance System Booting ===");
  }

  initFeedback();
  if (!initOLED()) {
    beepError();
  }

  showStatusScreen("RFID Attendance", "Connecting WiFi...");
  initRFID();

  if (connectWiFi()) {
    showStatusScreen("WiFi Connected", "Starting System...");
    beepSuccess();
  } else {
    showStatusScreen("WiFi Offline", "Check config.h");
    beepError();
  }

  delay(1200);
  showReadyScreen();
}

void loop() {
  String uid = readRFIDCard();
  if (uid.length() == 0) {
    return;
  }

  if (DEBUG_MODE) {
    Serial.println("[RFID] Card scanned: " + uid);
  }

  showScanningScreen(uid);

  bool logged = logAttendanceToSheets(uid);
  if (logged) {
    showResultScreen(true, "Logged: " + uid);
    beepSuccess();
  } else {
    showResultScreen(false, "Upload Failed");
    beepError();
  }

  delay(2000);
  showReadyScreen();
}
