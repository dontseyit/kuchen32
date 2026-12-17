// One kitchen timer: set, start, pause, and count up once it is over. No
// hardware and no clock of its own: the caller passes millis(), so it keeps
// counting whatever the screen shows. Host tests: test/test_countdown.
#pragma once

#include <stdint.h>

struct Countdown {
  static constexpr uint32_t MAX_MS = (99 * 60 + 59) * 1000;

  bool running = false;

  // The buttons set the time; while running they do nothing (pause first).
  void add(uint32_t ms) {
    if (running) return;
    _left = _left + ms < MAX_MS ? _left + ms : MAX_MS;
    _total = _left;
  }
  void start(uint32_t now) {
    if (running || _left == 0) return;
    running = true;
    _startedAt = now;
  }
  void pause(uint32_t now) {
    if (!running || done(now)) return;
    _left = remaining(now);
    running = false;
  }
  void reset() { *this = Countdown(); }

  bool empty() const { return _left == 0; }
  // Below zero once the time is up. Unsigned subtraction survives the millis() wrap.
  int32_t remaining(uint32_t now) const { return (int32_t)(running ? _left - (now - _startedAt) : _left); }
  bool done(uint32_t now) const { return running && remaining(now) <= 0; }
  // To show: seconds left, rounded up; once done, seconds since then.
  uint32_t seconds(uint32_t now) const {
    const int32_t ms = remaining(now);
    const uint32_t s = done(now) ? (uint32_t)-ms / 1000 : ((uint32_t)ms + 999) / 1000;
    return s < MAX_MS / 1000 ? s : MAX_MS / 1000;
  }
  // Share of the set time that is left, 255 = all of it.
  uint8_t level(uint32_t now) const {
    return _total == 0 || done(now) ? 0 : (uint8_t)((uint32_t)remaining(now) * 255 / _total);
  }

 private:
  uint32_t _left = 0;   // ms when it was last set, started or paused
  uint32_t _total = 0;  // ms that were set
  uint32_t _startedAt = 0;
};

// "MM:SS", for up to 99:59.
inline const char *mmss(char (&out)[6], uint32_t seconds) {
  const uint32_t m = seconds / 60, s = seconds % 60;
  out[0] = (char)('0' + m / 10 % 10);
  out[1] = (char)('0' + m % 10);
  out[2] = ':';
  out[3] = (char)('0' + s / 10);
  out[4] = (char)('0' + s % 10);
  out[5] = '\0';
  return out;
}
