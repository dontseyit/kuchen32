# kuchen32

Small kitchen utility tool on the Waveshare ESP32-C6-Touch-AMOLED-2.06. The repo started as a bike computer; what is left is the board bring-up and the drivers worth keeping.
Pins and measured hardware data: [docs/hardware.md](docs/hardware.md).

## Build

`pio` is not on PATH; use `~/.platformio/penv/bin/pio`.

- `pio run` builds the firmware (env `kuchen32`).
- `pio test -e native` runs host tests for hardware-free logic (`src/ImuCal.h`, `src/Countdown.h`, `src/Units.h`, `src/Sleep.h`).
- `pio test -e screens` runs the real screens (`src/Screens.cpp`) on the host and taps through them. With `SCREENS_OUT=<folder>` it also saves a picture of each screen: look at them after every UI change.
- The user flashes the board and reports logs. Ask for device behaviour verification.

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
- Migration, one screen at a time. Done: launcher, timer, Settings and Units (`ui/screens/*.xml`). Still built by hand in `src/Screens.cpp`: the alarm and the idle screen, both on `lv_layer_top()`.
- The timer screen has two areas the firmware fills: `digits` (it draws the numerals in the area's text color) and `disc` (it moves the edge between plum and steel). The sample inside `digits` is for the editor's preview.
- The CLI checks at most 10 XML files without signing in, and the project has more: to check a change, copy `project.xml`, `globals.xml`, `fonts/` and the changed files with what they use into a scratch folder and validate that.
- Settings and Units follow Apple's Human Interface Guidelines (dark mode, inset grouped cards, Inter in place of SF Pro). Units' list is filled by the firmware from `src/Units.h` with `info_row` cells (`link="true"` for rows that lead on); the rows in `units.xml` are samples for the editor's preview.
- Every view is a screen of its own: `loadScreen()` shows it and deletes the one before. The idle screen and the alarm are on `lv_layer_top()` and cover any of them.
- `ui_init()` sets LVGL's simple theme; the hand-built views style everything themselves.
- A name in `ui/globals.xml` becomes an upper-case macro in `ui_gen.h` (`corner` → `CORNER`): do not use those names in C++.

## Structure

- `src/main.cpp`: board bring-up (display, touch, RTC, power chip, BOOT button, dimming).
- `src/Sleep.h`: when the device dims, shows the idle clock, turns the screen off or powers off. `sleepLoop()` in `main.cpp` acts on it. The times are portal settings (`clock_min`, `off_min`).
- `src/Screens.*`: everything that is drawn. LVGL only, no Arduino, so the host test can run it. Changes to the model call `refreshSoon()`; never rebuild a screen from inside an LVGL event.
- `src/Apps.cpp`: launcher, timer, units and the status service as esp-base apps. They only navigate, feed the status bar and ring.
- `src/Countdown.h`: the timer logic. It computes from `millis()`, so timers run whatever the screen shows.
- `src/Units.h`: the tables of the Units app. Never change a weight without a source: they are listed in [docs/superpowers/specs/2026-12-17-units-design.md](docs/superpowers/specs/2026-12-17-units-design.md), and `test/test_units` compares every value with Health Canada's table.
- `src/Sound.*`: the alarm beep, played by its own task.
- Design: [docs/superpowers/specs/2026-12-17-launcher-timer-design.md](docs/superpowers/specs/2026-12-17-launcher-timer-design.md).

## Hardware facts

- **RAM:** no PSRAM. LVGL has a 96 KB pool (`LV_MEM_SIZE`); about 170 KB heap was free with a 64 KB pool, so expect about 138 KB now. A full LVGL pool fails silently: objects are just missing. `test_no_memory_is_lost` keeps 15 % of it free. A full framebuffer does not fit, so LVGL renders in partial mode with a 20-line buffer.
- **Flash:** any sector erase (filesystem write, NVS commit) stops every task for tens of milliseconds. The 9.9 MB `ffat` partition holds leftover raw data from the old ride log and no filesystem; `FFat.begin(true)` formats it on first mount.
- **Display (CO5300, QSPI):** column offset 22. Redraw areas must be full width and cover even row pairs, or the panel shows artifacts.
- **Touch (FT3168):**
  - Hardware-reset it through `TP_RESET` (GPIO 10) before init. The vendor examples skip this; the chip then stays in monitor mode across MCU resets and init fails.
  - In monitor mode it does not answer I²C until a touch wakes it. Read it only after its interrupt.
  - It sends one interrupt pulse after reset that is not a touch. Ignore it.
  - The driver returns -1 for a failed read.
  - A touch ends when the chip reports 0 fingers, or after 100 ms without an interrupt (`TOUCH_HOLD_MS`).
- **Sound (ES8311 codec, I²C 0x18, `src/Sound.*`):** I²S on MCLK 19, BCLK 20, LRCK 22, data 23; amplifier enable on GPIO 6, high = on. The register table only fits 16 kHz with MCLK = 256 x rate. I²C writes to the codec happen on the loop task only. `beep [volume]` in the console tests it; the portal has the alarm volume. The microphone codec (ES7210) is not used.
- **I²C:** touch, IMU, RTC and PMU share one bus (SDA 8, SCL 7, 400 kHz). The PMU interrupt is not wired to the MCU.
- **IMU (QMI8658, address 0x6B, `src/Imu.*`, `src/ImuCal.h`):**
  - Compiled but not started: `main.cpp` does not call `Imu::begin()`. Add `Imu::begin(base)` after `Wire.begin()` and `Imu::loop()` in `loop()`; the task then samples 224 times a second.
  - Axes, looking at the screen: +X top edge, +Y left edge, +Z out of the screen. Right-handed; gyro follows the right-hand rule.
  - Raw bias is large (accelerometer about 0.11 g, gyro about 4.5 °/s). Use only the calibrated `acc` / `gyr` values.
  - `imu cal` in the console runs a six-face calibration and stores offsets in NVS namespace `imu`.
  - Set to 224.2 Hz, ±16 g, ±1024 °/s, about 30 Hz bandwidth. The real rate on the first unit is 218.1 Hz; take time from the MCU timestamp of each sample, not the nominal rate.
  - A high-priority task reads each sample on the data-ready edge (INT2, GPIO 17) and queues it for `loop()`. It uses the I²C HAL (`i2cWriteReadNonStop`), never `Wire`, whose buffers belong to the loop task. After `Imu::begin()` nothing else may talk to the sensor.
  - Do not use the sensor's FIFO: samples arriving while it is read are discarded (datasheet 8.7).
- **PMU (AXP2101):** the firmware leaves charger and rail settings at the board defaults (charger 4200 mV, 200 mA). It sets the power-on press of the PWR button to 128 ms and switches the board off with `shutdown()`. Include `pin_config.h` before `XPowersLib.h`; it selects the chip.
- **Sleep** (wiring and figures in [docs/hardware.md](docs/hardware.md)):
  - No button and no touch can end deep sleep, so it is not used. On battery the chip naps in light sleep; with no timer running the power chip cuts all power, and only PWR or USB turns it on.
  - Light sleep lets go of every pin unless `gpio_sleep_sel_dis()` was called for it. An output that must hold its level needs that call.
  - Light sleep needs WiFi off first (`base.wifi().setEnabled(false)`, then wait until `enabled()` is false).
  - On USB power, or while somebody has the portal open, it never goes further than the idle clock and keeps WiFi on.
- **Clock (PCF85063 RTC, in `main.cpp`):**
  - esp-base owns the time: NTP when connected as a station, else the clock of a browser that opens the portal (for AP mode), else `time set` in the console. `time` shows the time and its source. The zone is `cfg.timezone`; the stored key `tz` overrides it.
  - The project only reads the RTC at boot and writes it on every sync (`base.onTimeSynced()`).
  - The RTC holds UTC. Read it before `base.begin()`, which sets `TZ`: the driver converts with `mktime()`.
- **HTTP handlers** run on the async_tcp task: queue the value and apply it in `loop()`.

## Status

- **Firmware now (0.3.0):** launcher with two apps: the kitchen timer (two timers, alarm with sound and flashing screen) and Units (what cups and spoons hold and weigh). Two tiles fill the launcher; a third and fourth app need half-width tiles.
- **Verified on the device:** display, touch, IMU sampling and calibration, PMU, WiFi, portal and clock on esp-base 2.1.0, launcher, timer, alarm and speaker.
- **Not verified on the device:** all of sleep: idle clock, naps and waking from them, alarm out of a nap, power off and PWR; the Units app, above all how smoothly its lists scroll; the timer layout with the corners as buttons (2026-12-17), legibility of the "Retrotronic DX" colours when dimmed, BOOT button.
- **Not brought up:** microphones.
