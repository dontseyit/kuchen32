// The launcher, the timer and the units as apps of esp-base's framework. They only switch
// screens (Screens.*). The service keeps the status bar fresh and rings the
// alarm, whichever app is open.
#include <EspBase.h>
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

class StatusService : public App {
 public:
  StatusService() : App({.id = "status", .name = "Status bar and alarm", .tickHz = 10, .flags = AppHidden}) {}

  void begin(EspBase &base) override {
    _base = &base;
    static AppManager *apps = &manager();
    Screens::onOpenTimer = []() { apps->push("timer"); };
    Screens::onOpenUnits = []() { apps->push("units"); };
    Screens::onHome = []() { apps->popToRoot(); };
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
    WifiManager &wifi = _base->wifi();
    if (!wifi.isConnected() && wifi.apActive()) snprintf(s.notice, sizeof(s.notice), "WiFi setup: join\n%s", wifi.apSsid().c_str());
    Screens::update(s);

    const bool ringing = Screens::ringing() >= 0;
    if (ringing == _ringing) return;
    _ringing = ringing;
    LOG_I("timer: %s", ringing ? "time is up" : "alarm stopped");
    if (ringing) Sound::start();
    else Sound::stop();
  }

 private:
  EspBase *_base = nullptr;
  bool _ringing = false;
};
REGISTER_APP(StatusService);
