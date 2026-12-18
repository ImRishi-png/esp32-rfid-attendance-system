# Hardware Wiring Diagram — ESP32 RFID Attendance System

All components are assembled on a solderless breadboard using the **ESP32 DevKit V1 (30-pin)**.

> **Power Warning:** MFRC522 is **3.3V only**. Do NOT connect VCC to 5V/VIN.

## MFRC522 RFID Reader (SPI)
| MFRC522 Pin | ESP32 Pin |
| :--- | :--- |
| 3.3V (VCC) | \3V3\ |
| GND | \GND\ |
| SDA (SS) | \GPIO 5\ |
| SCK | \GPIO 18\ |
| MOSI | \GPIO 23\ |
| MISO | \GPIO 19\ |
| RST | \GPIO 27\ |

## SSD1306 OLED Display (I2C)
| OLED Pin | ESP32 Pin |
| :--- | :--- |
| VCC | \3V3\ |
| GND | \GND\ |
| SDA | \GPIO 21\ |
| SCL | \GPIO 22\ |

## Feedback Peripherals
| Component | Positive (+) | Negative (-) |
| :--- | :--- | :--- |
| Passive Buzzer | \GPIO 25\ | \GND\ |
| Status LED | \GPIO 26\ via 220Ω resistor | \GND\ |
