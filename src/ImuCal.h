// Six-face IMU calibration, free of hardware dependencies (see test/test_imu_cal).
//
// Feed raw samples while active. Each time the device has rested on one of its
// six faces for a full window, the reading of the axis pointing up or down is
// captured. Once all six are in:
//   accelerometer offset = (up reading + down reading) / 2, per axis
//   gyro offset          = mean rate over the six still windows
#pragma once

#include <math.h>
#include <stdint.h>

struct ImuCal {
  // Tuning. All of these depend on the sensor and on how steadily it is held.
  static constexpr int kWindow = 50;           // samples per window: 1 s at 50 Hz
  static constexpr float kStillAccG = 0.03f;   // max peak-to-peak per axis inside a window
  static constexpr float kStillGyrDps = 3.0f;
  static constexpr float kAxisMinG = 0.8f;     // on a face: the vertical axis reads at least this...
  // ponytail: ...and the other two at most this, bias included, so a pose may be
  // up to ~15 deg off and still count. That bounds the offset error to about
  // (1 - cos 15 deg) / 2 = 0.02 g. Fit a sphere to the six means if that matters.
  static constexpr float kCrossMaxG = 0.3f;

  float accOff[3] = {0, 0, 0};    // g, subtract from raw
  float gyrOff[3] = {0, 0, 0};    // deg/s, subtract from raw
  float accScale[3] = {1, 1, 1};  // g per true g; reported as a sanity check, not applied
  uint8_t faces = 0;              // bit (axis * 2 + isNegative) is set once that face is captured
  bool active = false;

  void start() {
    faces = 0;
    active = true;
    _n = 0;
    _gyrSum[0] = _gyrSum[1] = _gyrSum[2] = 0;
  }

  // Returns true on the sample that completes the sixth face; the offsets are
  // then final and active is false.
  bool feed(const float acc[3], const float gyr[3]) {
    if (!active) return false;
    const float v[6] = {acc[0], acc[1], acc[2], gyr[0], gyr[1], gyr[2]};
    for (int k = 0; k < 6; ++k) {
      if (_n == 0) {
        _sum[k] = 0;
        _min[k] = _max[k] = v[k];
      }
      _sum[k] += v[k];
      _min[k] = fminf(_min[k], v[k]);
      _max[k] = fmaxf(_max[k], v[k]);
    }
    if (++_n < kWindow) return false;
    _n = 0;

    float mean[6];
    for (int k = 0; k < 6; ++k) {
      if (_max[k] - _min[k] > (k < 3 ? kStillAccG : kStillGyrDps)) return false;  // it moved
      mean[k] = _sum[k] / kWindow;
    }
    int vertical = 0;
    for (int k = 1; k < 3; ++k) {
      if (fabsf(mean[k]) > fabsf(mean[vertical])) vertical = k;
    }
    for (int k = 0; k < 3; ++k) {
      const float g = fabsf(mean[k]);
      if (k == vertical ? g < kAxisMinG : g > kCrossMaxG) return false;  // not resting on a face
    }
    const int face = vertical * 2 + (mean[vertical] < 0);
    if (faces & (1 << face)) return false;  // already have this one
    faces |= 1 << face;
    _face[face] = mean[vertical];
    for (int k = 0; k < 3; ++k) _gyrSum[k] += mean[3 + k];
    if (faces != 0x3F) return false;

    for (int k = 0; k < 3; ++k) {
      accOff[k] = (_face[k * 2] + _face[k * 2 + 1]) / 2;
      accScale[k] = (_face[k * 2] - _face[k * 2 + 1]) / 2;
      gyrOff[k] = _gyrSum[k] / 6;
    }
    active = false;
    return true;
  }

 private:
  int _n = 0;
  float _sum[6], _min[6], _max[6];
  float _face[6];
  float _gyrSum[3];
};
