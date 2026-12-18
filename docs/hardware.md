# ESP32-C6-Touch-AMOLED-2.06 

The board combines an ESP32-C6 with a high-resolution AMOLED display, capacitive touch, motion sensing, real-time clock, power management, and audio interfaces in a compact watch-style development platform.

## Hardware Overview

| Feature | Device / interface |
| --- | --- |
| MCU | ESP32-C6, 32-bit RISC-V processor up to 160 MHz |
| Wireless | 2.4 GHz Wi-Fi 6, Bluetooth 5, Zigbee 3.0, and Thread |
| Memory | 16 MB external flash |
| Display | 2.06-inch 410 × 502 QSPI AMOLED using CO5300 |
| Touch | FT3168 capacitive touch controller over I²C |
| Power management | AXP2101 with battery charging support |
| Motion sensor | QMI8658 six-axis IMU |
| Real-time clock | PCF85063 |
| Audio | Onboard audio codec, microphone input, and speaker output |
| Board support | Managed component: [`waveshare/esp32_c6_touch_amoled_2_06`](https://components.espressif.com/components/waveshare/esp32_c6_touch_amoled_2_06) |

## Hardware pin audit


### Display and touch

| Function | ESP32-C6 GPIO |
| --- | ---: |
| AMOLED QSPI clock | 0 |
| AMOLED QSPI data 0 | 1 |
| AMOLED QSPI data 1 | 2 |
| AMOLED QSPI data 2 | 3 |
| AMOLED QSPI data 3 | 4 |
| AMOLED chip select | 5 |
| AMOLED reset | 11 |
| Touch I²C SDA | 8 |
| Touch I²C SCL | 7 |
| Touch reset | 10 |
| Touch interrupt | 15 |

The panel resolution is 410 × 502 pixels. The Arduino definitions in
`examples/libraries/Mylibrary/pin_config.h` match this table.

### Shared I²C and motion sensor

| Function | ESP32-C6 GPIO |
| --- | ---: |
| Shared I²C SDA | 8 |
| Shared I²C SCL | 7 |
| QMI8658 interrupt 1 | 16 |
| QMI8658 interrupt 2 | 17 |

The touch controller, AXP2101 PMU, QMI8658 IMU, and RTC share the board I²C bus.
The AXP2101 example configures GPIO 7/8 and treats the PMU interrupt as not
connected (`-1`), matching its current application behavior.

### IMU axis orientation

The firmware does not use the IMU. Its driver and calibration code are in git history up to commit 17e35b3.

Measured on the device on 2026-10-07 with the QMI8658 at I²C address `0x6B`,
looking at the screen:

| Chip axis | Points toward |
| --- | --- |
| +X | Top edge of the screen |
| +Y | Left edge of the screen |
| +Z | Out of the screen, toward the viewer |

The frame is right-handed. At rest the accelerometer reads +1 g on the axis that
points up. The gyro uses the same frame with the right-hand rule: a positive rate
is counter-clockwise when seen from the positive end of the axis.

### IMU calibration

The raw sensor needs per-device offsets; uncorrected, the accelerometer bias
below is roughly 6° of tilt error. Run `imu cal` in the console and rest the
device still on each of its six faces. The offsets are stored in NVS (namespace
`imu`) and subtracted from every reading; `imu` prints them.

First unit, calibrated on 2026-10-07:

| | X | Y | Z |
| --- | ---: | ---: | ---: |
| Accelerometer offset (g) | +0.117 | +0.106 | -0.020 |
| Accelerometer scale | 0.997 | 0.990 | 1.011 |
| Gyro offset (°/s) | +4.55 | +0.97 | -0.04 |

Scale is reported only, not applied. The gyro offset is a one-time value and
drifts with temperature.

### IMU sample rate

`src/Imu.*` sets 224.2 Hz. The first unit actually delivers 218.1 Hz (2.7%
slow, the same in two recordings), because the rate comes from the sensor's
own oscillator. Never turn sample counts into time with the nominal rate: take
time from the MCU timestamp stored with each sample (`Imu::Sample::ms`), or fit
the real rate.

### Buttons

| Button | ESP32-C6 GPIO | Notes |
| --- | ---: | --- |
| BOOT | 9 | Closes to GND: `INPUT_PULLUP`, pressed = LOW |
| PWR | 18 (`SYS_OUT`) | Also the power key of the AXP2101 (`PWRON`). Inverted by a transistor: pressed = HIGH |

### Sleep and wake-up

From the schematic V1.0, the AXP2101 datasheet V1.0 and the ESP32-C6 datasheet v1.6. Nothing here is measured on the board yet.

- **Deep sleep** can only be ended by GPIO 0 to 7 or the chip's timer. No button and no touch is on those pins, so it would not react to the user.
- **Light sleep** can be ended by any GPIO: BOOT (9), PWR (18), touch interrupt (15), or the timer. RAM and `millis()` survive. Chip alone: 35 to 180 uA.
- **Power off** through the AXP2101 (`shutdown()`): everything loses power except the RTC. About 40 uA from the battery. Only the PWR button (held for `ONLEVEL`, 128 ms to 2 s) or plugging in USB turns the board on again, with a full boot.
- The RTC's alarm output (`RTC_INT`) and the AXP2101's interrupt are not connected to the MCU or to each other, so nothing can turn the board on at a set time.
- `ALDO1` supplies the analog side of the audio chips (`A3V3`), `ALDO2` is tied to the panel's power enable (`DSI_PWR_EN`). Everything else hangs on `DCDC1` (3.3 V).

### Audio

| Function | ESP32-C6 GPIO | Direction at ESP32-C6 |
| --- | ---: | --- |
| I²S MCLK | 19 | Output |
| I²S BCLK/SCLK | 20 | Output |
| Codec/ADC data (`ASDOUT`) | 21 | Input |
| I²S LRCK | 22 | Output |
| Codec DAC data (`DSDIN`) | 23 | Output |
| Power-amplifier control | 6 | Output |

These directions are important: the codec's `ASDOUT` signal is data into the MCU,
while `DSDIN` is playback data from the MCU.

### Configuration cleanup

ESP32-C6 has no external octal PSRAM on this board and its supported CPU frequency
does not use the stale ESP32-S3 240 MHz setting. The application defaults therefore
set `CONFIG_IDF_TARGET="esp32c6"` and omit inherited S3/PSRAM/240 MHz options.

### Validation boundary

The pin audit establishes consistency among schematic, BSP, and source definitions.
CI verifies compilation only. Validate display output, touch, IMU orientation,
microphones, speaker, PMU behavior, and charging on the physical board before a
production release.
