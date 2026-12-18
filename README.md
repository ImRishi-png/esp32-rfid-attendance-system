# ESP32 RFID Attendance & Cloud Logger

An embedded IoT attendance system built with **ESP32 DevKit V1**, **MFRC522 RFID reader**, **SSD1306 OLED display**, **buzzer/LED feedback**, and **Google Sheets cloud logging** via Google Apps Script.

## Features
- SPI-based MFRC522 RFID card scanning with duplicate cooldown
- Real-time status updates on 0.96" SSD1306 I2C OLED display
- Audio & visual feedback (passive buzzer + status LED)
- Non-blocking Wi-Fi reconnect & cloud logging to Google Sheets
- Clean modular C++ header architecture

## Folder Structure
- \irmware/\ — Modular ESP32 Arduino C++ code
- \hardware/\ — Wiring diagrams and Bill of Materials
- \cloud/\ — Google Apps Script webhook & sheet schema
- \docs/\ — Testing checklist and documentation
