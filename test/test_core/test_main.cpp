#include <string.h>
#include <unity.h>

#include "protocol.h"
#include "trainer_logic.h"

using namespace logic;

void setUp() {}
void tearDown() {}

void test_menu_wraps_both_ways() {
  TEST_ASSERT_EQUAL(4, menuWrap(0, -1, 5));
  TEST_ASSERT_EQUAL(0, menuWrap(4, +1, 5));
  TEST_ASSERT_EQUAL(2, menuWrap(1, +1, 5));
}

void test_led_bar_mask() {
  TEST_ASSERT_EQUAL_HEX8(0x00, ledBarMask(0));    // no echo -> off
  TEST_ASSERT_EQUAL_HEX8(0xFF, ledBarMask(1));    // very close -> all on
  TEST_ASSERT_EQUAL_HEX8(0xF0, ledBarMask(100));  // half range -> 4 LEDs
  TEST_ASSERT_EQUAL_HEX8(0x80, ledBarMask(199));  // edge -> 1 LED
  TEST_ASSERT_EQUAL_HEX8(0x00, ledBarMask(200));  // out of range -> off
  TEST_ASSERT_EQUAL_HEX8(0x00, ledBarMask(500));
}

void test_joy_to_pwm_clamps() {
  TEST_ASSERT_EQUAL_UINT8(0, joyToPwm(-5));
  TEST_ASSERT_EQUAL_UINT8(0, joyToPwm(0));
  TEST_ASSERT_EQUAL_UINT8(255, joyToPwm(1023));
  TEST_ASSERT_EQUAL_UINT8(255, joyToPwm(1024));  // ESP8266 ADC can return 1024
}

void test_debouncer_ignores_bounce() {
  Debouncer d;
  TEST_ASSERT_FALSE(d.update(false, 0));   // press starts
  TEST_ASSERT_FALSE(d.update(true, 5));    // bounce
  TEST_ASSERT_FALSE(d.update(false, 10));  // bounce
  TEST_ASSERT_FALSE(d.update(false, 30));  // not stable for 30 ms yet
  TEST_ASSERT_TRUE(d.update(false, 40));   // stable -> one press
  TEST_ASSERT_FALSE(d.update(false, 100)); // held -> no repeat
}

void test_debouncer_needs_release_before_next_press() {
  Debouncer d;
  d.update(false, 0);
  TEST_ASSERT_TRUE(d.update(false, 30));
  TEST_ASSERT_FALSE(d.update(true, 40));   // released
  TEST_ASSERT_FALSE(d.update(true, 70));   // release committed
  TEST_ASSERT_FALSE(d.update(false, 80));
  TEST_ASSERT_TRUE(d.update(false, 110));  // second press
}

void test_joydata_wire_layout() {
  TEST_ASSERT_EQUAL(3, sizeof(JoyData));
  const uint8_t wire[3] = {0x00, 0x02, 0x01};  // x = 512 (little endian), btn = 1
  JoyData j;
  memcpy(&j, wire, sizeof j);
  TEST_ASSERT_EQUAL_INT16(512, j.x);
  TEST_ASSERT_EQUAL_UINT8(1, j.btn);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_menu_wraps_both_ways);
  RUN_TEST(test_led_bar_mask);
  RUN_TEST(test_joy_to_pwm_clamps);
  RUN_TEST(test_debouncer_ignores_bounce);
  RUN_TEST(test_debouncer_needs_release_before_next_press);
  RUN_TEST(test_joydata_wire_layout);
  return UNITY_END();
}
