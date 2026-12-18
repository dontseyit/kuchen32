// The launcher, the timer, the units, the idle clock and the alarm. LVGL only, no Arduino and no board:
// the host test (test/test_screens) taps through this same code.
#pragma once

#include <lvgl.h>

#include "Countdown.h"
#include "Sleep.h"

namespace Screens {

struct Status {
  char clock[6] = "--:--";  // HH:MM
  int battery = -1;         // percent, -1 = no battery
  bool charging = false;    // shows a bolt on the left of the percentage
  char notice[64] = "";     // shown on the launcher, for example how to join the WiFi
};

extern Countdown timers[2];
// Navigation between apps belongs to the app framework: set these before begin().
extern void (*onOpenTimer)();
extern void (*onOpenUnits)();
extern void (*onHome)();

// Once, after the display exists.
void begin();
void showLauncher();
void showTimer();
void showUnits();  // from the list of categories
// One level up in the units. false = it is at the top already.
bool unitsBack();
// About ten times a second: refreshes the visible screen and opens the alarm.
void update(const Status &status);

// The idle clock covers whatever is open. The touch that wakes it does nothing else.
void showIdle(bool on);
bool idleShown();

// ms until the next running timer is over, or NO_ALARM.
using Sleep::NO_ALARM;
int32_t nextAlarm();

// The timer that is over and waits for a touch, or -1.
int ringing();
// Stops that alarm and sets its timer back to 0:00.
void dismiss();

}  // namespace Screens
