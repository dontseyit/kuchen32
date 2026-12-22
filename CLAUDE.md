# kuchen32

Small kitchen utility tool on the Waveshare ESP32-C6-Touch-AMOLED-2.06. The repo started as a bike computer; what is left is the board bring-up and the drivers worth keeping.
Pins and measured hardware data: [docs/hardware.md](docs/hardware.md).

## Build

`pio` is not on PATH; use `~/.platformio/penv/bin/pio`.

- `pio run` builds the firmware (env `kuchen32`).
- `pio test -e native` runs host tests for hardware-free logic (`src/Countdown.h`, `src/Units.h`, `src/Sleep.h`, `src/Recipes.h`).
- `node test/recipes_page.js` checks the parser of the portal's Recipes page (`src/recipes.html`).
- `pio test -e screens` runs the real screens (`src/Screens.cpp`) on the host and taps through them. With `SCREENS_OUT=<folder>` it also saves a picture of each screen: look at them after every UI change.
- The user flashes the board and reports logs. Ask for device behaviour verification.
- Release: set `FW_VERSION` in `platformio.ini`, commit, then push the tag (`git tag v0.5.0 && git push origin v0.5.0`). `.github/workflows/flasher.yml` builds it and deploys the web flasher (`flasher/`) to https://dontseyit.github.io/kuchen32/. It stops if the tag is not `FW_VERSION`.

Setup in `platformio.ini`:

- pioarduino 55.03.311 (Arduino core 3.3.11).
- No board manifest exists: `esp32-c6-devkitc-1` overridden to 16 MB flash, two 3 MB OTA slots + 9.9 MB FAT.
- LVGL 9.6.1 from the PlatformIO registry, configured by `include/lv_conf.h` (the 9.6.1 template, content enabled, the Montserrat sizes in use). LVGL Pro Editor needs 9.4 or newer.
- Drivers and `pin_config.h` come from `examples/libraries`, linked one by one in `lib_deps` (that folder also holds the vendor's LVGL 9.3, which must not be pulled in). They are the vendor-shipped versions; do not edit them. The sketches in `examples/` are manufacturer reference code.

## Stack

- **esp-base 2.1.0** (the user's own library, everything in `namespace espbase`): WiFi with AP fallback, time sync, web portal, project settings (`base.settings()`), Device tab (`base.status()`), app framework (`base.apps()`), OTA, NVS `ConfigStore` (ints and strings only), `LOG_x`. Its docs are in `docs/wiki/` of https://github.com/dontseyit/esp-base.
- Everything runs cooperatively from `loop()` through `base.loop()`. Nothing in the loop may block.
- Console commands are added with `base.console().addCommand()` and run on the loop task. They work in the web portal and on the serial port.
- `Serial` is USB-Serial/JTAG. `Serial.setTxTimeoutMs(0)` is required, or the loop stalls with no host attached. Log lines from early boot are lost until the host connects.

## Screens from LVGL Pro Editor (`ui/`)

- `ui/` is an LVGL Pro Editor project (LVGL 9.6.0 schema, 410 x 502). The user designs in the editor and exports; `ui/AGENTS.md` is the editor's guide to its XML. Read it before writing XML.
- Exported files ending in `_gen.c`/`_gen.h` are rewritten on every export: never edit them. `ui/library.json` makes PlatformIO compile the exported C and nothing else in `ui/` (not `sim/`, not `tests/`).
- The firmware talks to the screens through the subjects in `ui/globals.xml` (it writes them) and the `event_cb` callbacks (it defines them, with C linkage).
- Check XML with the CLI: `lvglpro validate ui` works without signing in for up to 10 XML files. Generating C needs `lvglpro login` or the editor's export (Ctrl+E).
- Migration, one screen at a time. Done: launcher, timer, Settings and Units (`ui/screens/*.xml`). Recipes is shown in the Units screen. Still built by hand in `src/Screens.cpp`: the alarm and the idle screen, both on `lv_layer_top()`.
- The firmware fills three named areas, which stay empty in the XML: `digits` (it draws the numerals in the area's text color) and `disc` (it moves the edge between plum and steel) in `timer.xml`, `list` in `units.xml` (Units and Recipes).
- The CLI checks at most 10 XML files without signing in, and the project has more: to check a change, copy `project.xml`, `globals.xml`, `fonts/` and the changed files with what they use into a scratch folder and validate that.
- Settings and Units follow Apple's Human Interface Guidelines (dark mode, inset grouped cards, Inter in place of SF Pro). Units' list is filled by the firmware from `src/Units.h` with `info_row` cells (`link="true"` for rows that lead on). Recipes uses the lighter `link_row` and `ingredient_row`: every `info_row` owns a string subject with two 256-byte buffers, and 40 of them overflow LVGL's pool (the host test crashed at about 35).
- Every view is a screen of its own: `loadScreen()` shows it and deletes the one before. The idle screen and the alarm are on `lv_layer_top()` and cover any of them.
- `ui_init()` sets LVGL's simple theme; the hand-built views (alarm, idle screen) style everything themselves.
- A name in `ui/globals.xml` becomes an upper-case macro in `ui_gen.h` (`corner` → `CORNER`): do not use those names in C++.

## Structure

- `src/main.cpp`: board bring-up (display, touch, RTC, power chip, buttons, dimming). BOOT goes back one level, PWR goes to the launcher; both wake the idle clock and stop an alarm.
- `src/Sleep.h`: when the device dims, shows the idle clock, turns the screen off or powers off; also what counts as USB power and when WiFi stays on. `sleepLoop()` and `pmuPoll()` in `main.cpp` act on it. The times are portal settings (`clock_min`, `off_min`).
- `src/Screens.*`: everything that is drawn. LVGL only, no Arduino, so the host test can run it. Changes to the model call `refreshSoon()`; never rebuild a screen from inside an LVGL event.
- `src/Apps.cpp`: launcher, timer, Units, Recipes, Settings and the status service as esp-base apps. They only navigate, feed the screens and ring.
- `src/Recipes.h`: a recipe's text form (name, then `amount<TAB>name` lines), its limits and the Turkish alphabetical order.
- `src/RecipeStore.cpp`: a hidden service. One file per recipe in `/recipes` on the FAT partition, the portal page `/app/` (`src/recipes.html`, built in with `board_build.embed_txtfiles`) and `/api/recipes`. Design: [docs/superpowers/specs/2026-12-18-recipes-design.md](docs/superpowers/specs/2026-12-18-recipes-design.md).
- Device fonts: ASCII plus the 12 Turkish letters (`symbols` in `ui/globals.xml`, Inter body, details and title only). The Recipes page turns everything else into ASCII before saving.
- `src/Countdown.h`: the timer logic. It computes from `millis()`, so timers run whatever the screen shows.
- `src/Units.h`: the tables of the Units app. Never change a weight without a source: they are listed in [docs/superpowers/specs/2026-12-17-units-design.md](docs/superpowers/specs/2026-12-17-units-design.md), and `test/test_units` compares every value with Health Canada's table.
- `src/Sound.*`: the alarm beep, played by its own task.
- Design: [docs/superpowers/specs/2026-12-17-launcher-timer-design.md](docs/superpowers/specs/2026-12-17-launcher-timer-design.md).

## Web flasher (`flasher/`)

- One page with ESP Web Tools (pinned, from unpkg). The firmware files are only on the deployed page, not in git.
- It writes the four parts of the build, not `firmware.factory.bin`: that one also overwrites NVS (WiFi, settings). If the partition table changes, change the offsets in `flasher/manifest.json`.
- `examples/` is not in the repo, so the workflow takes the drivers from Waveshare's repo at a fixed commit, where they are identical (compared on 2026-12-22).
- GitHub settings it needs: Pages source "GitHub Actions", and a tag rule `v*` in the `github-pages` environment.

## Hardware facts

- **RAM:** no PSRAM. LVGL has a 96 KB pool (`LV_MEM_SIZE`); about 170 KB heap was free with a 64 KB pool, so expect about 138 KB now. A full LVGL pool fails silently: objects are just missing. `test_no_memory_is_lost` keeps 15 % of it free. A full framebuffer does not fit, so LVGL renders in partial mode with a 20-line buffer.
- **Flash:** any sector erase (filesystem write, NVS commit) stops every task for tens of milliseconds. The 9.9 MB `ffat` partition holds the recipes (`/recipes`). `RecipeStore.cpp` formats it only on a board where it never mounted (NVS key `ffat_ok` in esp-base's namespace is 0); a partition that mounted before and now does not is left alone, the Device tab shows it, and `/api/recipes` answers 500.
- **Display (CO5300, QSPI):** column offset 22. Redraw areas must be full width and cover even row pairs, or the panel shows artifacts.
- **Touch (FT3168):**
  - Hardware-reset it through `TP_RESET` (GPIO 10) before init. The vendor examples skip this; the chip then stays in monitor mode across MCU resets and init fails.
  - In monitor mode it does not answer I²C until a touch wakes it. Read it only after its interrupt.
  - It sends one interrupt pulse after reset that is not a touch. Ignore it.
  - The driver returns -1 for a failed read.
  - A touch ends when the chip reports 0 fingers, or after 100 ms without an interrupt (`TOUCH_HOLD_MS`).
  - If it does not start at boot, `touchRetry()` tries again once a minute; each try blocks for the reset (about 70 ms).
- **Sound (ES8311 codec, I²C 0x18, `src/Sound.*`):** I²S on MCLK 19, BCLK 20, LRCK 22, data 23; amplifier enable on GPIO 6, high = on. The register table only fits 16 kHz with MCLK = 256 x rate. I²C writes to the codec happen on the loop task only. `beep [volume]` in the console tests it; the portal has the alarm volume. A codec that did not take its setup is set up again at the next alarm; the Device tab shows the state ("Sound"). The microphone codec (ES7210) is not used.
- **I²C:** touch, IMU, RTC and PMU share one bus (SDA 8, SCL 7, 400 kHz). The PMU interrupt is not wired to the MCU.
- **IMU (QMI8658, address 0x6B):** not used. Its driver and six-face calibration were removed; they are in git history up to commit 17e35b3, the measured data is in [docs/hardware.md](docs/hardware.md).
- **PMU (AXP2101):** the firmware leaves charger and rail settings at the board defaults (charger 4200 mV, 200 mA). It sets the power-on press of the PWR button to 128 ms and switches the board off with `shutdown()`. Until it answers the device counts as on USB (`Sleep::Power`); `pmuPoll()` asks again every 10 s. Include `pin_config.h` before `XPowersLib.h`; it selects the chip. USB counts as plugged in on `isVbusGood()`: `isVbusIn()` also needs bit 3 of STATUS2 clear, which the library does not explain, and a wrong "no USB" let the board switch off on the charger.
- **Sleep** (wiring and figures in [docs/hardware.md](docs/hardware.md)):
  - No button and no touch can end deep sleep, so it is not used. On battery the chip naps in light sleep; with no timer running the power chip cuts all power, and only PWR or USB turns it on.
  - Light sleep lets go of every pin unless `gpio_sleep_sel_dis()` was called for it. An output that must hold its level needs that call.
  - Light sleep needs WiFi off first (`base.wifi().setEnabled(false)`, then wait until `enabled()` is false).
  - On USB power, or while somebody has the portal open, it never goes further than the idle clock and keeps WiFi on. The Recipes page counts as open for 30 s after each request; it asks every 20 s while in view.
- **Clock (PCF85063 RTC, in `main.cpp`):**
  - esp-base owns the time: NTP when connected as a station, else the clock of a browser that opens the portal (for AP mode), else `time set` in the console. `time` shows the time and its source. The zone is `cfg.timezone`; the stored key `tz` overrides it.
  - The project only reads the RTC at boot and writes it on every sync (`base.onTimeSynced()`).
  - The RTC holds UTC. Read it before `base.begin()`, which sets `TZ`: the driver converts with `mktime()`.
- **HTTP handlers** run on the async_tcp task: queue the value and apply it in `loop()`.

## Status

- **Firmware now (0.5.0):** launcher, timer (two timers, alarm with sound and flashing screen), Units, Recipes (entered in the portal), Settings; sleep in stages on battery.
- **Verified on the device:** display, touch, PMU, WiFi, portal and clock on esp-base 2.1.0, launcher, timer, alarm, speaker, sleep, LVGL 9.6.1.
- **Not verified on the device:** the Settings and Units screens from the editor (look, scrolling, LVGL memory in the portal's Device tab), the BOOT button, Recipes (portal page, FAT partition, Turkish letters), the recovery paths (codec set up again at an alarm, power chip and touch retries, the switch-off sent again, no format of a partition that mounted before), the web flasher.
- **Not brought up:** microphones.
