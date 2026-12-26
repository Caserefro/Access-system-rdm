# Access System RDM

ESP32 RFID (`RDM6300`) access-control system with an SSD1306 OLED UI, offline SPIFFS tag database and binary search, WiFiManager provisioning, NTP time sync, and Firebase RTDB logging.

---

## Hardware & Libraries

- **MCU**: ESP32
- **Peripherals**: RDM6300 125 kHz RFID reader (UART), SSD1306 128x64 OLED (I2C), 3 push buttons (`32`, `23`, `25`), relay/buzzer output
- **Arduino Libraries**: `WiFiManager`, `FirebaseESP32`, `Adafruit_SSD1306`, `Adafruit_GFX`, `SoftwareSerial`

---

## Setup

1. Copy `Access_system_rdm/Credentials.example.h` to `Access_system_rdm/Credentials.h` and fill in your Firebase `API_KEY`, `USER_EMAIL`, `USER_PASSWORD`, and `DATABASE_URL`.
2. Open `Access_system_rdm/Access_system_rdm.ino` in Arduino IDE and flash to an ESP32.
3. On first boot, connect to the `ConnectWIFI` captive portal to configure Wi-Fi.
