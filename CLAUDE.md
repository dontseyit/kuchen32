# kuchen32

Small kitchen utility tool on the Waveshare ESP32-C6-Touch-AMOLED-2.06. The repo started as a bike computer; what is left is the board bring-up and the drivers worth keeping.
Pins and measured hardware data: [docs/hardware.md](docs/hardware.md).

## Build

`pio` is not on PATH; use `~/.platformio/penv/bin/pio`.

- `pio run` builds the firmware (env `kuchen32`).
- `pio test -e native` runs host tests for hardware-free logic (`src/ImuCal.h`).
- The user flashes the board and reports logs. Ask for device behaviour verification.

Setup in `platformio.ini`:

- pioarduino 55.03.311 (Arduino core 3.3.11).
- No board manifest exists: `esp32-c6-devkitc-1` overridden to 16 MB flash, two 3 MB OTA slots + 9.9 MB FAT.
- Drivers, LVGL 9.3, `lv_conf.h` and `pin_config.h` come from `examples/libraries` via `lib_extra_dirs`. They are the vendor-shipped versions; do not edit them. The sketches in `examples/` are manufacturer reference code.

## Stack

- **esp-base 1.2.0** (the user's own library): WiFi with AP fallback, web console, OTA, NVS `ConfigStore` (ints and strings only), `LOG_x`.
- Everything runs cooperatively from `loop()` through `base.loop()`. Nothing in the loop may block.
- Console commands are added with `base.console().addCommand()` and run on the loop task.
- `Serial` is USB-Serial/JTAG. `Serial.setTxTimeoutMs(0)` is required, or the loop stalls with no host attached. Log lines from early boot are lost until the host connects.

## Hardware facts

- **RAM:** no PSRAM. About 170 KB heap is free with WiFi AP and LVGL (64 KB pool) running. A full framebuffer does not fit, so LVGL renders in partial mode with a 20-line buffer.
- **Flash:** any sector erase (filesystem write, NVS commit) stops every task for tens of milliseconds. The 9.9 MB `ffat` partition holds leftover raw data from the old ride log and no filesystem; `FFat.begin(true)` formats it on first mount.
- **Display (CO5300, QSPI):** column offset 22. Redraw areas must be full width and cover even row pairs, or the panel shows artifacts.
- **Touch (FT3168):**
  - Hardware-reset it through `TP_RESET` (GPIO 10) before init. The vendor examples skip this; the chip then stays in monitor mode across MCU resets and init fails.
  - In monitor mode it does not answer I²C until a touch wakes it. Read it only after its interrupt.
  - It sends one interrupt pulse after reset that is not a touch. Ignore it.
  - The driver returns -1 for a failed read.
- **I²C:** touch, IMU, RTC and PMU share one bus (SDA 8, SCL 7, 400 kHz). The PMU interrupt is not wired to the MCU.
- **IMU (QMI8658, address 0x6B, `src/Imu.*`, `src/ImuCal.h`):**
  - Compiled but not started: `main.cpp` does not call `Imu::begin()`. Add `Imu::begin(base)` after `Wire.begin()` and `Imu::loop()` in `loop()`; the task then samples 224 times a second.
  - Axes, looking at the screen: +X top edge, +Y left edge, +Z out of the screen. Right-handed; gyro follows the right-hand rule.
  - Raw bias is large (accelerometer about 0.11 g, gyro about 4.5 °/s). Use only the calibrated `acc` / `gyr` values.
  - `imu cal` in the console runs a six-face calibration and stores offsets in NVS namespace `imu`.
  - Set to 224.2 Hz, ±16 g, ±1024 °/s, about 30 Hz bandwidth. The real rate on the first unit is 218.1 Hz; take time from the MCU timestamp of each sample, not the nominal rate.
  - A high-priority task reads each sample on the data-ready edge (INT2, GPIO 17) and queues it for `loop()`. It uses the I²C HAL (`i2cWriteReadNonStop`), never `Wire`, whose buffers belong to the loop task. After `Imu::begin()` nothing else may talk to the sensor.
  - Do not use the sensor's FIFO: samples arriving while it is read are discarded (datasheet 8.7).
- **PMU (AXP2101):** the firmware only reads it and leaves charger and rail settings at the board defaults (charger 4200 mV, 200 mA). Include `pin_config.h` before `XPowersLib.h`; it selects the chip.
- **Clock (PCF85063 RTC, `src/Clock.*`):**
  - esp-base has no time handling, so the project does it: RTC restore at boot, NTP when connected as a station, browser time via `http://<device>/time` (for AP mode, where NTP is unreachable), and the `clock set` console command.
  - The RTC holds UTC. It must be read before `TZ` is set, because the driver converts with `mktime()`.
  - HTTP handlers run on the async_tcp task: queue the value and apply it in `loop()`.

## Status

- **Firmware now:** a status screen (clock, WiFi, battery, firmware version, free heap). No application yet.
- **Verified on the device** (with the earlier firmware): display, touch, IMU sampling and calibration, PMU (battery, charging, USB detect), RTC set from the browser, WiFi AP, web console. **Not verified:** NTP sync, RTC keeping time while powered off. **Not brought up:** audio.
