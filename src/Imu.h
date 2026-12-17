// The QMI8658 motion sensor: setup, gap-free sampling and calibration.
//
// A high-priority task reads every sample the moment the sensor raises its
// data-ready line, and queues it. loop() hands the queue on: to the calibrated
// acc/gyr values and to a running calibration.
// After begin() nothing else may talk to the sensor.
//
// Not started by main.cpp (the task samples 224 times a second and costs power).
// To use it: Imu::begin(base) after Wire.begin(), Imu::loop() from loop().
#pragma once

#include <EspBase.h>

#include "ImuCal.h"

namespace Imu {

// Sensor setup.
constexpr float kOdrHz = 224.2f;            // both sensors; the nearest rate to 200 Hz the chip offers
constexpr float kAccLsbPerG = 2048;         // +-16 g, so bumps cannot clip
constexpr float kGyrLsbPerDps = 32;         // +-1024 deg/s
// Bandwidth with the optional low-pass filter off: 27.5 % of the rate, about
// 60 Hz. Switching that filter on can only narrow it (13.37 % at most).
constexpr float kBandwidthPercentOfOdr = 27.5f;

struct Sample {
  uint32_t seq;  // the sensor's own sample counter; a jump means samples were missed
  uint32_t ms;   // millis() when the sample was read
  int16_t v[6];  // ax ay az gx gy gz in sensor LSB, chip axes, uncalibrated
};

// Call once, after base.begin() and Wire.begin(). Adds the "imu" console command.
bool begin(espbase::EspBase &base);
// Call from loop(); never blocks.
void loop();
bool ok();
float rateHz();   // measured over the last second
uint32_t lost();  // samples missed since boot
const ImuCal &cal();

extern float acc[3];  // g, latest sample, offsets removed
extern float gyr[3];  // deg/s, latest sample, offsets removed

}  // namespace Imu
