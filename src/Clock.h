// Wall-clock time for the project: restores the system time from the RTC at
// boot and keeps it set three ways: NTP while connected as a station, the
// browser's clock when http://<device>/time is opened (for AP mode), and the
// "clock set" console command.
//
// Everything here except the RTC read and write is a stand-in until esp-base
// has its own time sync. main.cpp only sees the three functions below.
#pragma once

#include <EspBase.h>

namespace Clock {

// Call once, after base.begin() and Wire.begin().
void begin(EspBase &base);
// Call from loop(); never blocks.
void loop();
// Local time as "YYYY-MM-DD HH:MM:SS". Returns false while the clock has never been set.
bool text(char *buf, size_t len);
// Seconds since 1970 (UTC), or 0 while the clock has never been set.
time_t utc();

}  // namespace Clock
