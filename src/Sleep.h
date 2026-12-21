// When the device gets quieter, what powers it, and for how long it may nap. No
// hardware: main.cpp acts on it. Host tests: test/test_sleep.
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

// Where the power comes from, from what the power chip says about once a second.
struct Power {
  bool usbIn = true;         // until the power chip says otherwise: never sleep on a guess
  uint32_t unpluggedAt = 0;  // the update() that saw USB go

  // battery: percent, -1 = none connected. A read that failed gives no USB and -1,
  // and counts as USB like a board without a battery: it has no other power.
  void update(uint32_t now, bool vbusGood, int battery) {
    const bool powered = vbusGood || battery < 0;
    if (usbIn && !powered) unpluggedAt = now;
    usbIn = powered;
  }
  // For Now::batteryMs: 0 while plugged in, 1 or more on battery.
  uint32_t batteryMs(uint32_t now) const { return usbIn ? 0 : now - unpluggedAt + 1; }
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

// WiFi stays on, and the chip does not nap: until the idle clock, on USB, and while
// somebody uses the portal.
inline bool radioOn(Stage stage, bool usbIn, bool portalOpen) { return stage < Stage::Clock || usbIn || portalOpen; }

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
