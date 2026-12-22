# kuchen32

2" kitchen touchscreen utility. Timers with alarm, unit reminder, recipe ingredient lists. Battery powered, efficient, user-friendly. 

Run on Waveshare ESP32-C6-Touch-AMOLED-2.06.

| Launcher | Timer | Alarm | Device |
| :-: | :-: | :-: | :-: |
| <img src="docs/screenshots/launcher.png" width="200" alt="Launcher: the Timer tile with two running timers, Units and Recipes below, the settings gear"> | <img src="docs/screenshots/timer.png" width="200" alt="A running timer: 00:40 on a draining disc, the other timer at the top, Stop and Pause"> | <img src="docs/screenshots/alarm.png" width="200" alt="The alarm: Timer 1, 00:01 since it finished, Touch to stop, flashing"> | <img src="docs/screenshots/watch.png" width="200" alt="kuchen32 on the device"> |

Recipes are pasted in the web portal:

<img src="docs/screenshots/portal-recipes.png" width="480" alt="The portal's Recipes page: a pasted pancake recipe, the device preview beside it, the saved recipes below">

## Install

Connect the board by USB and open https://dontseyit.github.io/kuchen32/ in Chrome or Edge.

## Build

```sh
~/.platformio/penv/bin/pio run -t upload    # firmware
~/.platformio/penv/bin/pio test -e native   # logic tests
~/.platformio/penv/bin/pio test -e screens  # screen tests
```

Portal: `http://kuchen32.local`, or join `Kuchen32-XXXX` to set up WiFi. Screens: LVGL Pro Editor project in `ui/`. Details: [CLAUDE.md](CLAUDE.md), [docs/hardware.md](docs/hardware.md), [docs/superpowers/specs/](docs/superpowers/specs/).
