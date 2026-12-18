// The launcher, the timer, the units, the recipes and the settings as apps of esp-base's framework. They
// only switch screens (Screens.*). The service keeps the status bar fresh and rings
// the alarm, whichever app is open. The recipes' storage is RecipeStore.cpp.
#include <EspBase.h>
#include <esp_timer.h>
#include <time.h>

#include "Board.h"
#include "Screens.h"
#include "Sound.h"

using namespace espbase;

class LauncherApp : public App {
 public:
  LauncherApp() : App({.id = "home", .name = "Launcher", .order = 0}) {}
  void open(const String &) override { Screens::showLauncher(); }
  void resume(int) override { Screens::showLauncher(); }
};
REGISTER_APP(LauncherApp);

class TimerApp : public App {
 public:
  TimerApp() : App({.id = "timer", .name = "Timer", .order = 10}) {}
  void open(const String &) override { Screens::showTimer(); }
};
REGISTER_APP(TimerApp);

class UnitsApp : public App {
 public:
  UnitsApp() : App({.id = "units", .name = "Units", .order = 20}) {}
  void open(const String &) override { Screens::showUnits(); }
  // BOOT goes up one level at a time; unconsumed at the top, it closes the app.
  bool input(const InputEvent &ev) override { return ev.type == InputEvent::Press && ev.code == InputCode::Back && Screens::unitsBack(); }
};
REGISTER_APP(UnitsApp);

class RecipesApp : public App {
 public:
  RecipesApp() : App({.id = "recipes", .name = "Recipes", .order = 25}) {}
  void open(const String &) override { Screens::showRecipes(); }
  // BOOT goes from a recipe to the list; unconsumed on the list, it closes the app.
  bool input(const InputEvent &ev) override { return ev.type == InputEvent::Press && ev.code == InputCode::Back && Screens::recipesBack(); }
};
REGISTER_APP(RecipesApp);

class SettingsApp : public App {
 public:
  SettingsApp() : App({.id = "settings", .name = "Settings", .order = 30}) {}
  void open(const String &) override { Screens::showSettings(); }
};
REGISTER_APP(SettingsApp);

class StatusService : public App {
 public:
  StatusService() : App({.id = "status", .name = "Status bar and alarm", .tickHz = 10, .flags = AppHidden}) {}

  void begin(EspBase &base) override {
    _base = &base;
    static AppManager *apps = &manager();
    Screens::onOpenTimer = []() { apps->push("timer"); };
    Screens::onOpenUnits = []() { apps->push("units"); };
    Screens::onOpenRecipes = []() { apps->push("recipes"); };
    Screens::onOpenSettings = []() { apps->push("settings"); };
    Screens::onHome = []() { apps->popToRoot(); };
    Screens::onTestSound = []() { Sound::test(); };

    // The settings screen and the portal change the same settings.
    static EspBase *b = &base;
    Screens::bindSettings([](const char *key) { return (int)b->settings().getInt(key); }, [](const char *key, int value) {
      if (b->settings().getInt(key) == value) return;
      String err;
      if (!b->settings().set(key, String(value), err)) LOG_W("settings: %s", err.c_str());
    });
    base.settings().onChange([](const char *key) { Screens::settingChanged(key, (int)b->settings().getInt(key)); });
  }

  void tick(uint32_t) override {
    Screens::Status s;
    if (_base->timeSync().source() != TimeSource::None) {
      const time_t now = time(nullptr);
      struct tm local;
      localtime_r(&now, &local);
      strftime(s.clock, sizeof(s.clock), "%H:%M", &local);
    }
    s.battery = Board::batteryPercent();
    s.charging = Board::charging();
    s.firmware = FW_VERSION;
    slowFields(s);
    Screens::update(s);

    const bool ringing = Screens::ringing() >= 0;
    if (ringing == _ringing) return;
    _ringing = ringing;
    LOG_I("timer: %s", ringing ? "time is up" : "alarm stopped");
    if (ringing) Sound::start();
    else Sound::stop();
  }

 private:
  // Once a second is plenty for these, and the network name is read from flash.
  void slowFields(Screens::Status &s) {
    if (millis() - _slowAt >= 1000 || _slow.network[0] == '\0') {
      _slowAt = millis();
      WifiManager &wifi = _base->wifi();
      _slow.wifi = wifi.isConnected();
      strlcpy(_slow.network, wifi.staSsid().c_str(), sizeof(_slow.network));
      strlcpy(_slow.address, wifi.localIP().toString().c_str(), sizeof(_slow.address));
      const int mv = Board::batteryMillivolts();
      if (s.battery < 0) {
        snprintf(_slow.device, sizeof(_slow.device), "On USB");
        snprintf(_slow.voltage, sizeof(_slow.voltage), "-");
      } else {
        snprintf(_slow.device, sizeof(_slow.device), "%d %%%s", s.battery, s.charging ? ", charging" : "");
        snprintf(_slow.voltage, sizeof(_slow.voltage), "%d.%02d V", mv / 1000, mv % 1000 / 10);
      }
      const uint32_t minutes = (uint32_t)(esp_timer_get_time() / 60000000);  // 64 bit: millis() wraps after 49 days
      if (minutes < 60) snprintf(_slow.uptime, sizeof(_slow.uptime), "%u min", (unsigned)minutes);
      else if (minutes < 24 * 60) snprintf(_slow.uptime, sizeof(_slow.uptime), "%u h %u min", (unsigned)(minutes / 60), (unsigned)(minutes % 60));
      else snprintf(_slow.uptime, sizeof(_slow.uptime), "%u d %u h", (unsigned)(minutes / 1440), (unsigned)(minutes / 60 % 24));
    }
    s.wifi = _slow.wifi;
    memcpy(s.network, _slow.network, sizeof(s.network));
    memcpy(s.address, _slow.address, sizeof(s.address));
    memcpy(s.device, _slow.device, sizeof(s.device));
    memcpy(s.voltage, _slow.voltage, sizeof(s.voltage));
    memcpy(s.uptime, _slow.uptime, sizeof(s.uptime));
  }

  EspBase *_base = nullptr;
  bool _ringing = false;
  Screens::Status _slow;
  uint32_t _slowAt = 0;
};
REGISTER_APP(StatusService);
