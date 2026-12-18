# ESP32 RFID Attendance & Cloud Logger

An embedded IoT attendance system built with **ESP32 DevKit V1**, **MFRC522 RFID reader**, **SSD1306 OLED display**, **buzzer/LED feedback**, and **Google Sheets cloud logging** via Google Apps Script.

## Features
- SPI-based MFRC522 RFID card scanning with 2-second duplicate cooldown
- Real-time status updates on 0.96" SSD1306 I2C OLED display
- Audio & visual feedback (passive buzzer + status LED)
- Non-blocking Wi-Fi reconnect & retry logic (up to 3 attempts)
- Daily duplicate check directly inside Google Apps Script

## Required Arduino Libraries
Install these via **Arduino IDE -> Library Manager**:
- `MFRC522` by GithubCommunity
- `Adafruit SSD1306` by Adafruit
- `Adafruit GFX Library` by Adafruit

## Quick Setup
1. Copy `firmware/config.example.h` to `firmware/config.h` (never commit `config.h`).
2. Fill in your Wi-Fi SSID, password, and deployed Google Apps Script Web App URL.
3. Follow `hardware/wiring_diagram.md` to wire the ESP32, MFRC522 (3.3V only!), OLED, LED, and buzzer.
4. Deploy `cloud/apps_script.gs` following `cloud/sheet_schema.md`.
5. Open `firmware/esp32_rfid_attendance.ino` in Arduino IDE, select **ESP32 Dev Module**, and upload.

## Documentation
- [Hardware Wiring Diagram](hardware/wiring_diagram.md)
- [Bill of Materials](hardware/bom.csv)
- [System Architecture](docs/architecture.md)
- [Testing Checklist](docs/testing_checklist.md)
- [Google Sheet Schema](cloud/sheet_schema.md)
