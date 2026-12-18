# kuchen32

2" kitchen touchscreen utility. Timers with alarm, unit reminder, recipe ingredient lists. Battery powered, efficient, user-friendly. 

Run on Waveshare ESP32-C6-Touch-AMOLED-2.06.

## Screens

| Launcher | Timer | Alarm | Idle clock |
| :-: | :-: | :-: | :-: |
| <img src="docs/screenshots/launcher.png" width="200" alt="Launcher: the Timer tile with two running timers, Units and Recipes below, the settings gear"> | <img src="docs/screenshots/timer.png" width="200" alt="A running timer: 00:40 on a draining disc, the other timer at the top, Stop and Pause"> | <img src="docs/screenshots/alarm.png" width="200" alt="The alarm: Timer 1, 00:01 since it finished, Touch to stop, flashing"> | <img src="docs/screenshots/idle-clock.png" width="200" alt="The idle clock with a running timer, the time small below"> |


Recipes are pasted into the web portal, which shows how kuchen32 will display them before they are saved:

<img src="docs/screenshots/portal-recipes.png" width="480" alt="The portal's Recipes page: a pasted pancake recipe, the device preview beside it, the saved recipes below">

The device pictures come from the screen test (`SCREENS_OUT=<folder> pio test -e screens`), so they show the real firmware screens.

## Build and flash

```sh
~/.platformio/penv/bin/pio run -t upload    # firmware
~/.platformio/penv/bin/pio test -e native   # logic tests
~/.platformio/penv/bin/pio test -e screens  # screen tests
```

The web portal is at `http://kuchen32.local` (or join the `Kuchen32-XXXX` network to set up WiFi). Firmware updates work from its Update tab.

## Design

The screens are made in LVGL Pro Editor: open `ui/`, change them, export (Ctrl+E), build. See [ui/README.md](ui/README.md).

## More

- [CLAUDE.md](CLAUDE.md): how the firmware is built, for developers and AI assistants
- [docs/hardware.md](docs/hardware.md): pins and measured hardware data
- [docs/superpowers/specs/](docs/superpowers/specs/): design decisions, the sources of the Units values and the Recipes format
