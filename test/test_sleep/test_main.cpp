// Host tests for when the device gets quieter: pio test -e native
#include <unity.h>

#include "Sleep.h"

using Sleep::Stage;

void setUp() {}
void tearDown() {}

static constexpr uint32_t MIN = 60000, HOUR = 60 * MIN;
static constexpr Sleep::Limits LIMITS = {2 * MIN, 10 * MIN};

#define EXPECT(stage, ...) TEST_ASSERT_EQUAL_INT((int)(stage), (int)Sleep::stageFor(__VA_ARGS__))

static Sleep::Now battery(uint32_t idle) { return {.idleMs = idle, .batteryMs = 5 * HOUR}; }
static Sleep::Now usb(uint32_t idle) { return {.idleMs = idle, .batteryMs = 0}; }

static void test_gets_quieter_step_by_step() {
  EXPECT(Stage::Awake, battery(0), LIMITS);
  EXPECT(Stage::Awake, battery(MIN - 1), LIMITS);
  EXPECT(Stage::Dimmed, battery(MIN), LIMITS);
  EXPECT(Stage::Clock, battery(2 * MIN), LIMITS);
  EXPECT(Stage::Clock, battery(10 * MIN - 1), LIMITS);
  EXPECT(Stage::PowerOff, battery(10 * MIN), LIMITS);
}

static void test_never_powers_off_under_a_running_timer() {
  Sleep::Now n = battery(10 * MIN);
  n.timerRunning = true;
  EXPECT(Stage::ScreenOff, n, LIMITS);
  n.idleMs = 5 * HOUR;
  EXPECT(Stage::ScreenOff, n, LIMITS);
  n.ringing = true;  // an alarm wakes it, however long nobody touched it
  EXPECT(Stage::Awake, n, LIMITS);
}

static void test_usb_power_keeps_the_clock_on() {
  EXPECT(Stage::Dimmed, usb(MIN), LIMITS);
  EXPECT(Stage::Clock, usb(48 * HOUR), LIMITS);
  // Unplugged after two days: the ten minutes start then, not two days ago.
  Sleep::Now n = usb(48 * HOUR);
  n.batteryMs = 1000;
  EXPECT(Stage::Clock, n, LIMITS);
  n.batteryMs = 10 * MIN;
  EXPECT(Stage::PowerOff, n, LIMITS);
}

static void test_an_open_portal_keeps_it_on() {
  Sleep::Now n = battery(HOUR);
  n.portalOpen = true;  // somebody changes settings or uploads a firmware
  EXPECT(Stage::Clock, n, LIMITS);
}

static void test_odd_settings() {
  // The clock after one minute: nothing to dim before it.
  EXPECT(Stage::Awake, battery(MIN - 1), {MIN, 10 * MIN});
  EXPECT(Stage::Clock, battery(MIN), {MIN, 10 * MIN});
  // Off is set earlier than the clock: straight from dimmed to off.
  EXPECT(Stage::Dimmed, battery(4 * MIN), {5 * MIN, 3 * MIN});
  EXPECT(Stage::PowerOff, battery(5 * MIN), {5 * MIN, 3 * MIN});
}

static void test_naps_end_in_time() {
  // The idle clock needs its next minute, or a running timer's next second.
  TEST_ASSERT_EQUAL_UINT32(20000, Sleep::napMs(Stage::Clock, 20000, Sleep::NO_ALARM));
  // A timer that is over sooner comes first, in both stages.
  TEST_ASSERT_EQUAL_UINT32(5000, Sleep::napMs(Stage::Clock, 20000, 5000));
  TEST_ASSERT_EQUAL_UINT32(5000, Sleep::napMs(Stage::ScreenOff, 20000, 5000));
  // With the screen off there is no minute to show, but USB is looked for once a minute.
  TEST_ASSERT_EQUAL_UINT32(60000, Sleep::napMs(Stage::ScreenOff, 20000, 90 * (int32_t)MIN));
  TEST_ASSERT_EQUAL_UINT32(0, Sleep::napMs(Stage::ScreenOff, 20000, 0));
  TEST_ASSERT_EQUAL_UINT32(0, Sleep::napMs(Stage::Awake, 20000, 5000));
}

int main(int, char **) {
  UNITY_BEGIN();
  RUN_TEST(test_gets_quieter_step_by_step);
  RUN_TEST(test_never_powers_off_under_a_running_timer);
  RUN_TEST(test_usb_power_keeps_the_clock_on);
  RUN_TEST(test_an_open_portal_keeps_it_on);
  RUN_TEST(test_odd_settings);
  RUN_TEST(test_naps_end_in_time);
  return UNITY_END();
}
