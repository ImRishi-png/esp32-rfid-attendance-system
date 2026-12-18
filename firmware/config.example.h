#ifndef CONFIG_H
#define CONFIG_H

#define DEBUG_MODE true

// Wi-Fi Credentials (Replace locally in config.h)
#define WIFI_SSID       "YOUR_WIFI_SSID"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"
#define WIFI_TIMEOUT_MS 15000

// Google Apps Script Endpoint
#define GOOGLE_SCRIPT_URL "https://script.google.com/macros/s/YOUR_SCRIPT_ID/exec"

// MFRC522 RFID Reader Pins (SPI)
#define RFID_SS_PIN   5
#define RFID_RST_PIN  27
#define RFID_SCK_PIN  18
#define RFID_MOSI_PIN 23
#define RFID_MISO_PIN 19

// SSD1306 OLED Display Pins (I2C)
#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT  64
#define OLED_RESET     -1
#define OLED_I2C_ADDR  0x3C
#define OLED_SDA_PIN   21
#define OLED_SCL_PIN   22

// Feedback Peripherals
#define BUZZER_PIN     25
#define STATUS_LED_PIN 26

// Timing Constants
#define SCAN_COOLDOWN_MS 2000

#endif // CONFIG_H
