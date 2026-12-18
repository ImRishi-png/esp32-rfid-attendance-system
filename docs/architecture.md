# System Architecture - ESP32 RFID Attendance System

## Data Flow

[RFID Card/Tag]
      |
      v (13.56 MHz)
[MFRC522 Reader] --(SPI: GPIO 5, 18, 19, 23, 27)--> [ESP32 DevKit V1]
                                                       |    |    |
            +------------------------------------------+    |    +--------------------+
            |                                               |                         |
            v (I2C: GPIO 21, 22)                            v (GPIO 25, 26)           v (HTTPS GET + 302)
    [SSD1306 OLED]                                  [Buzzer + Status LED]     [Google Apps Script]
    (Live UI States)                                (Audio/Visual Alerts)             |
                                                                                      v
                                                                              [Google Sheets Log]

## Module Breakdown
- `config.h` - Pin mappings, Wi-Fi credentials, and timing constants (gitignored)
- `rfid_reader.h` - SPI init, UID hex formatting, card halt, and 2s debounce timer
- `oled_ui.h` - SSD1306 status screens (Boot, Ready, Scanning, OK/Error)
- `feedback.h` - Success double-beep and error long-beep patterns
- `wifi_manager.h` - Non-blocking Wi-Fi station connect and auto-reconnect
- `sheets_logger.h` - HTTPS client with Google 302 redirect handling and 3 retries
