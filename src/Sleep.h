// When the device gets quieter, and for how long it may nap. No hardware:
// main.cpp acts on it. Host tests: test/test_sleep.
#pragma once

#include <stdint.h>

namespace Sleep {

enum class Stage : uint8_t {
  Awake,
  Dimmed,
  Clock,      // the idle clock; on battery the chip naps between its minutes
  ScreenOff,  // a timer is running: naps, and wakes up to ring
  PowerOff,   // nothing to wait for: only the PWR button or USB turns it on again
};

struct Now {
  uint32_t idleMs = 0;     // since the last touch or button
  uint32_t batteryMs = 0;  // since USB was unplugged, 0 while it is plugged in
  bool timerRunning = false;
  bool ringing = false;
  bool portalOpen = false;  // somebody uses the web portal
};

struct Limits {
  uint32_t clockMs;
  uint32_t offMs;
};

constexpr uint32_t DIM_MS = 60000;
constexpr uint32_t NAP_MAX_MS = 60000;  // looks for USB at least this often
constexpr int32_t NO_ALARM = INT32_MAX;

inline Stage stageFor(const Now &n, const Limits &l) {
  if (n.ringing) return Stage::Awake;
  if (n.idleMs < l.clockMs) return n.idleMs < DIM_MS ? Stage::Awake : Stage::Dimmed;
  // Time on USB does not count: unplugging it starts the wait.
  const uint32_t quiet = n.idleMs < n.batteryMs ? n.idleMs : n.batteryMs;
  if (n.batteryMs == 0 || quiet < l.offMs || n.portalOpen) return Stage::Clock;
  return n.timerRunning ? Stage::ScreenOff : Stage::PowerOff;
}

// toChange: ms until the idle clock shows something new (a minute, a timer's second).
// toAlarm: ms until the next timer is over, NO_ALARM when none runs.
inline uint32_t napMs(Stage stage, uint32_t toChange, int32_t toAlarm) {
  if (stage < Stage::Clock || toAlarm <= 0) return 0;
  uint32_t ms = NAP_MAX_MS;
  if (stage == Stage::Clock && toChange < ms) ms = toChange;
  if ((uint32_t)toAlarm < ms) ms = (uint32_t)toAlarm;
  return ms;
}

}  // namespace Sleep
