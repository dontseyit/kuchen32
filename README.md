# kuchen32

A kitchen wall device on the Waveshare ESP32-C6-Touch-AMOLED-2.06: two timers with alarm, a cup and spoon converter (Units) and Settings. It sleeps on battery and wakes with a button or a touch.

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
- [docs/superpowers/specs/](docs/superpowers/specs/): design decisions and sources of the Units values
