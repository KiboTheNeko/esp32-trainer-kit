#pragma once
// Hardware-independent logic shared by the firmware and the native unit tests.
#include <stdint.h>

namespace logic {

// Move a menu cursor by delta and wrap around [0, count).
inline int menuWrap(int index, int delta, int count) {
  return ((index + delta) % count + count) % count;
}

// Distance -> 8-LED bar (MSB first). Closer = more LEDs.
// cm <= 0 means no echo (pulseIn timeout), so all LEDs stay off.
inline uint8_t ledBarMask(long cm, long maxCm = 200) {
  if (cm <= 0 || cm >= maxCm) return 0;
  int lit = 8 - static_cast<int>(cm * 8 / maxCm);
  return static_cast<uint8_t>(0xFF << (8 - lit));
}

// ESP8266 joystick ADC (0..1024) -> 8-bit PWM duty.
inline uint8_t joyToPwm(int x) {
  if (x < 0) x = 0;
  if (x > 1023) x = 1023;
  return static_cast<uint8_t>(x * 255 / 1023);
}

// Time-based debouncer for an active-low button.
// update() returns true once per debounced press.
struct Debouncer {
  bool stable = true;     // true = released (pull-up)
  bool lastRaw = true;
  uint32_t changedAt = 0;

  bool update(bool raw, uint32_t nowMs, uint32_t debounceMs = 30) {
    if (raw != lastRaw) { lastRaw = raw; changedAt = nowMs; }
    if (raw != stable && nowMs - changedAt >= debounceMs) {
      stable = raw;
      return !stable;
    }
    return false;
  }
};

}  // namespace logic
