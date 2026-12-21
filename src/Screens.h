// The launcher, the timer, the units, the recipes, the settings, the idle clock and the alarm. LVGL only, no
// Arduino and no board: the host test (test/test_screens) taps through this same code.
#pragma once

#include <lvgl.h>

#include "Countdown.h"
#include "Recipes.h"
#include "Sleep.h"

namespace Screens {

struct Status {
  char clock[6] = "--:--";  // HH:MM
  int battery = -1;         // percent, -1 = no battery
  bool charging = false;    // shows a bolt on the left of the percentage
  bool wifi = false;        // connected to a network
  char network[33] = "";    // its name
  char address[16] = "";    // the device's address on it
  char device[48] = "";     // battery level and charging
  char voltage[16] = "";    // battery voltage
  char uptime[24] = "";
  const char *firmware = "";
};

extern Countdown timers[2];
// The recipes on the flash, sorted. RecipeStore.cpp keeps them; read here on the loop task.
extern Recipes::Index recipes;
// The stored text of one recipe into buf, 0-terminated. false = it is gone.
extern bool (*loadRecipe)(int id, char *buf, size_t size);
// Navigation between apps belongs to the app framework: set these before begin().
extern void (*onOpenTimer)();
extern void (*onOpenUnits)();
extern void (*onOpenRecipes)();
extern void (*onOpenSettings)();
extern void (*onHome)();
extern void (*onTestSound)();

// Once, after the display exists.
void begin();
void showLauncher();
void showTimer();
void showUnits();  // from the list of categories
void showSettings();

// The settings screen changes these settings (keys of the portal): alarm_vol,
// bright, dim, clock_min, off_min. get reads one, set stores one; both are called
// on the loop task. A change made elsewhere comes back through settingChanged().
void bindSettings(int (*get)(const char *key), void (*set)(const char *key, int value));
void settingChanged(const char *key, int value);
// One level up in the units. false = it is at the top already.
bool unitsBack();
void showRecipes();  // from the list
// From a recipe back to the list. false = the list is shown already.
bool recipesBack();
// The portal saved or deleted recipe id: a list or that recipe on screen is built again.
void recipesChanged(int id);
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
