#pragma once
#include <stdint.h>

// ESP-NOW packet sent by the ESP8266 remote and received by the ESP32 board.
// Fixed-width + packed so both architectures agree on the wire layout.
struct __attribute__((packed)) JoyData {
  int16_t x;    // joystick X, 0..1024 (ESP8266 ADC)
  uint8_t btn;  // 1 = pressed
};

static_assert(sizeof(JoyData) == 3, "JoyData must be 3 bytes on ESP32 and ESP8266");
