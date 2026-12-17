// The launcher, the timer and the alarm. LVGL only, no Arduino and no board:
// the host test (test/test_screens) taps through this same code.
#pragma once

#include <lvgl.h>

#include "Countdown.h"

namespace Screens {

struct Status {
  char clock[6] = "--:--";  // HH:MM
  int battery = -1;         // percent, -1 = no battery
  char notice[64] = "";     // shown on the launcher, for example how to join the WiFi
};

extern Countdown timers[2];
// Navigation belongs to the app framework: set both before begin().
extern void (*onOpenTimer)();
extern void (*onHome)();

// Once, after the display exists.
void begin();
void showLauncher();
void showTimer();
// About ten times a second: refreshes the visible screen and opens the alarm.
void update(const Status &status);

// The timer that is over and waits for a touch, or -1.
int ringing();
// Stops that alarm and sets its timer back to 0:00.
void dismiss();

}  // namespace Screens
