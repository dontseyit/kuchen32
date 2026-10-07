# ROADCOM

Bike computer firmware for the Waveshare ESP32-C6-Touch-AMOLED-2.06.
Pins and measured hardware data: [docs/hardware.md](docs/hardware.md).

## Build

`pio` is not on PATH; use `~/.platformio/penv/bin/pio`.

- `pio run` builds the firmware (env `roadcom`).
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
- **Display (CO5300, QSPI):** column offset 22. Redraw areas must be full width and cover even row pairs, or the panel shows artifacts.
- **Touch (FT3168):**
  - Hardware-reset it through `TP_RESET` (GPIO 10) before init. The vendor examples skip this; the chip then stays in monitor mode across MCU resets and init fails.
  - In monitor mode it does not answer I²C until a touch wakes it. Read it only after its interrupt.
  - It sends one interrupt pulse after reset that is not a touch. Ignore it.
  - The driver returns -1 for a failed read.
- **I²C:** touch, IMU, RTC and PMU share one bus (SDA 8, SCL 7, 100 kHz). The PMU interrupt is not wired to the MCU.
- **IMU (QMI8658, address 0x6B):**
  - Axes, looking at the screen: +X top edge, +Y left edge, +Z out of the screen. Right-handed; gyro follows the right-hand rule.
  - Raw bias is large (accelerometer about 0.11 g, gyro about 4.5 °/s). Use only the calibrated `acc` / `gyr` values.
  - `imu cal` in the console runs a six-face calibration and stores offsets in NVS namespace `imu`.
- **Verified on the device:** display, touch, IMU, WiFi AP, web console. **Not brought up:** RTC, PMU, audio.
