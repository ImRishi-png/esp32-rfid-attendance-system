#ifndef OLED_UI_H
#define OLED_UI_H

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

bool initOLED() {
  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR)) {
    if (DEBUG_MODE) {
      Serial.println("[OLED] SSD1306 allocation failed!");
    }
    return false;
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.display();
  return true;
}

void showStatusScreen(const String& line1, const String& line2 = "") {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 12);
  display.println(line1);
  if (line2.length() > 0) {
    display.setCursor(0, 32);
    display.println(line2);
  }
  display.display();
}

void showReadyScreen() {
  showStatusScreen("RFID Attendance", "Ready to Scan...");
}

void showScanningScreen(const String& uid) {
  showStatusScreen("Card Detected:", uid);
}

void showResultScreen(bool success, const String& message) {
  showStatusScreen(success ? "STATUS: OK" : "STATUS: ERROR", message);
}

#endif // OLED_UI_H
