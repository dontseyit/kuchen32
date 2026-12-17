// Host tests for the kitchen timer's countdown: pio test -e native
#include <unity.h>

#include "Countdown.h"

void setUp() {}
void tearDown() {}

static constexpr uint32_t MIN = 60000;

static void test_buttons_add_up_from_zero() {
  Countdown t;
  TEST_ASSERT_EQUAL_UINT32(0, t.seconds(0));
  t.start(0);  // nothing set: stays stopped
  TEST_ASSERT_FALSE(t.running);
  t.add(10 * MIN);
  t.add(5 * MIN);
  t.add(1 * MIN);
  t.add(30000);
  TEST_ASSERT_EQUAL_UINT32(16 * 60 + 30, t.seconds(0));
}

static void test_caps_at_99_59() {
  Countdown t;
  for (int i = 0; i < 12; ++i) t.add(10 * MIN);
  TEST_ASSERT_EQUAL_UINT32(99 * 60 + 59, t.seconds(0));
}

static void test_counts_down_then_up_past_zero() {
  Countdown t;
  t.add(30000);
  t.start(1000);
  TEST_ASSERT_EQUAL_UINT32(30, t.seconds(1000));
  TEST_ASSERT_EQUAL_UINT32(30, t.seconds(1001));  // a second shows until it is over
  TEST_ASSERT_EQUAL_UINT32(29, t.seconds(2000));
  TEST_ASSERT_FALSE(t.done(30999));
  TEST_ASSERT_TRUE(t.done(31000));
  TEST_ASSERT_EQUAL_UINT32(0, t.seconds(31999));
  TEST_ASSERT_EQUAL_UINT32(14, t.seconds(45000));
  TEST_ASSERT_EQUAL_UINT32(5999, t.seconds(31000 + 200 * MIN));
  t.reset();
  TEST_ASSERT_FALSE(t.done(45000));
  TEST_ASSERT_EQUAL_UINT32(0, t.seconds(45000));
}

static void test_pause_keeps_the_time_and_allows_adding() {
  Countdown t;
  t.add(5 * MIN);
  t.start(0);
  t.add(1 * MIN);  // ignored while running
  t.pause(60000);
  TEST_ASSERT_EQUAL_UINT32(240, t.seconds(999999));
  t.add(1 * MIN);
  t.start(1000000);
  TEST_ASSERT_EQUAL_UINT32(299, t.seconds(1001000));
}

// millis() wraps every 49.7 days and this device is always on.
static void test_survives_the_millis_wrap() {
  Countdown t;
  t.add(1 * MIN);
  const uint32_t start = UINT32_MAX - 9999;  // 10 s before the wrap
  t.start(start);
  TEST_ASSERT_EQUAL_UINT32(40, t.seconds(start + 20000));
  TEST_ASSERT_FALSE(t.done(start + 59999));
  TEST_ASSERT_TRUE(t.done(start + 60000));
}

static void test_level_and_format() {
  Countdown t;
  TEST_ASSERT_EQUAL_UINT8(0, t.level(0));
  t.add(10 * MIN);
  TEST_ASSERT_EQUAL_UINT8(255, t.level(0));
  t.start(0);
  TEST_ASSERT_EQUAL_UINT8(127, t.level(5 * MIN));
  TEST_ASSERT_EQUAL_UINT8(0, t.level(11 * MIN));
  char text[6];
  TEST_ASSERT_EQUAL_STRING("05:30", mmss(text, 330));
  TEST_ASSERT_EQUAL_STRING("99:59", mmss(text, 5999));
}

int main(int, char **) {
  UNITY_BEGIN();
  RUN_TEST(test_buttons_add_up_from_zero);
  RUN_TEST(test_caps_at_99_59);
  RUN_TEST(test_counts_down_then_up_past_zero);
  RUN_TEST(test_pause_keeps_the_time_and_allows_adding);
  RUN_TEST(test_survives_the_millis_wrap);
  RUN_TEST(test_level_and_format);
  return UNITY_END();
}
