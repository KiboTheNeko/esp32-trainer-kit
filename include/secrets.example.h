#pragma once
// Copy to include/secrets.h (gitignored) and fill in your own values.
#include <stdint.h>

#define WIFI_SSID       "YOUR_SSID"
#define WIFI_PASS       "YOUR_PASS"
#define TCP_SERVER_IP   "192.168.1.100"   // PC running tools/tcp_logger.py
#define TCP_SERVER_PORT 9000

// MAC of the ESP8266 remote (used by the main board)
static const uint8_t ESP8266_MAC[6] = {0x30, 0xC6, 0xF7, 0x05, 0x9F, 0x30};
// MAC of the ESP32 main board (used by the remote); broadcast works too
static const uint8_t ESP32_MAC[6]   = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
