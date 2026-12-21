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

// The stage after idle ms without a touch, with the power as p has it at now.
static Stage stageOf(const Sleep::Power &p, uint32_t now, uint32_t idle) {
  return Sleep::stageFor({.idleMs = idle, .batteryMs = p.batteryMs(now)}, LIMITS);
}

static void test_a_failed_power_chip_read_counts_as_usb() {
  Sleep::Power p;
  TEST_ASSERT_TRUE(p.usbIn);  // before the chip was asked
  p.update(1000, false, -1);  // no answer: no USB voltage, no battery
  TEST_ASSERT_TRUE(p.usbIn);
  TEST_ASSERT_EQUAL_UINT32(0, p.batteryMs(5 * HOUR));
  TEST_ASSERT_EQUAL_INT((int)Stage::Clock, (int)stageOf(p, 5 * HOUR, 5 * HOUR));
}

static void test_on_usb_it_stays_on_and_awake() {
  Sleep::Power p;
  for (uint32_t now = 0; now <= 48 * HOUR; now += MIN) {
    p.update(now, true, 80);
    const Stage stage = stageOf(p, now, now);  // nobody touched it either
    TEST_ASSERT_TRUE(stage <= Stage::Clock);
    TEST_ASSERT_TRUE(Sleep::radioOn(stage, p.usbIn, false));  // no nap
  }
  TEST_ASSERT_TRUE(Sleep::radioOn(Stage::Clock, true, false));
}

static void test_on_battery_the_radio_goes_with_the_idle_clock() {
  TEST_ASSERT_TRUE(Sleep::radioOn(Stage::Dimmed, false, false));
  TEST_ASSERT_FALSE(Sleep::radioOn(Stage::Clock, false, false));
  TEST_ASSERT_FALSE(Sleep::radioOn(Stage::ScreenOff, false, false));
  TEST_ASSERT_TRUE(Sleep::radioOn(Stage::Clock, false, true));  // the portal is open
}

static void test_unplugging_starts_the_wait_for_off() {
  Sleep::Power p;
  p.update(0, true, 80);
  const uint32_t unplugged = 48 * HOUR;
  p.update(unplugged, false, 80);
  TEST_ASSERT_FALSE(p.usbIn);
  TEST_ASSERT_EQUAL_INT((int)Stage::Clock, (int)stageOf(p, unplugged, unplugged));
  p.update(unplugged + 9 * MIN, false, 80);  // later answers do not move the start
  TEST_ASSERT_EQUAL_INT((int)Stage::Clock, (int)stageOf(p, unplugged + 9 * MIN, unplugged));
  TEST_ASSERT_EQUAL_INT((int)Stage::PowerOff, (int)stageOf(p, unplugged + 10 * MIN, unplugged));
  // Plugged in again and out again: the wait starts over.
  p.update(unplugged + 11 * MIN, true, 80);
  TEST_ASSERT_EQUAL_INT((int)Stage::Clock, (int)stageOf(p, unplugged + 11 * MIN, unplugged));
  p.update(unplugged + 12 * MIN, false, 80);
  TEST_ASSERT_EQUAL_INT((int)Stage::Clock, (int)stageOf(p, unplugged + 21 * MIN, unplugged));
  TEST_ASSERT_EQUAL_INT((int)Stage::PowerOff, (int)stageOf(p, unplugged + 22 * MIN, unplugged));
}

int main(int, char **) {
  UNITY_BEGIN();
  RUN_TEST(test_gets_quieter_step_by_step);
  RUN_TEST(test_never_powers_off_under_a_running_timer);
  RUN_TEST(test_usb_power_keeps_the_clock_on);
  RUN_TEST(test_an_open_portal_keeps_it_on);
  RUN_TEST(test_odd_settings);
  RUN_TEST(test_naps_end_in_time);
  RUN_TEST(test_a_failed_power_chip_read_counts_as_usb);
  RUN_TEST(test_on_usb_it_stays_on_and_awake);
  RUN_TEST(test_on_battery_the_radio_goes_with_the_idle_clock);
  RUN_TEST(test_unplugging_starts_the_wait_for_off);
  return UNITY_END();
}
