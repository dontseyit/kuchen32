#include "Imu.h"

#include <Wire.h>

#include <atomic>

#include "SensorQMI8658.hpp"
#include "pin_config.h"

float Imu::acc[3];
float Imu::gyr[3];

using namespace espbase;

namespace {

constexpr uint8_t ADDRESS = 0x6B;        // as in examples/04_LVGL_QMI8658_ui
constexpr int DATA_READY_PIN = 17;       // QMI8658 INT2
constexpr uint8_t REG_TIMESTAMP = 0x30;  // 3 bytes sample counter, 2 temperature, 6 accel, 6 gyro
constexpr uint32_t RING = 256;           // samples loop() may fall behind: a bit over one second
constexpr int CAL_EVERY = 4;             // ImuCal expects about 50 Hz: 224 / 4

SensorQMI8658 imu;  // used for setup only; the sampler reads the registers itself
bool imuOk = false;
ImuCal calibration;
ConfigStore store;  // NVS namespace "imu": offsets as micro-g and milli-deg/s
float measuredHz = 0;
uint32_t lostSamples = 0;

TaskHandle_t samplerTask = nullptr;
Imu::Sample ring[RING];
std::atomic<uint32_t> head{0};  // advanced by the sampler task
std::atomic<uint32_t> tail{0};  // advanced by loop()

void IRAM_ATTR onDataReady() {
  BaseType_t woken = pdFALSE;
  vTaskNotifyGiveFromISR(samplerTask, &woken);
  portYIELD_FROM_ISR(woken);
}

// Runs above every other application task so that a display refresh or a
// console command cannot delay a read past the next sample (4.5 ms away).
// It goes through the I2C HAL, not Wire: the HAL locks the bus per call and
// uses the caller's buffers, while Wire's buffers are shared with loop().
void sampler(void *) {
  const uint8_t reg = REG_TIMESTAMP;
  uint8_t b[17];
  uint32_t lastStamp = 0, seq = 0, stale = 0;
  for (;;) {
    // Woken by the data-ready edge. The timeout only makes a dead interrupt
    // line show up as a low sample rate instead of no data at all.
    ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(50));
    size_t got = 0;
    if (i2cWriteReadNonStop(0, ADDRESS, &reg, 1, b, sizeof(b), 20, &got) != ESP_OK || got != sizeof(b)) continue;
    const uint32_t ms = millis();
    const uint32_t stamp = b[0] | b[1] << 8 | (uint32_t)b[2] << 16;  // counts samples, 24 bits
    uint32_t step = (stamp - lastStamp) & 0xFFFFFF;
    if (step == 0) {
      // The same sample again. ponytail: if this chip's counter turns out not
      // to run, count reads instead after 100 of these; gaps then go unseen.
      if (++stale < 100) continue;
      step = 1;
    } else {
      stale = 0;
    }
    lastStamp = stamp;
    seq += step;
    const uint32_t h = head.load(std::memory_order_relaxed);
    if (h - tail.load(std::memory_order_relaxed) >= RING) continue;  // loop() is too far behind; shows as a gap in seq
    Imu::Sample &s = ring[h % RING];
    s.seq = seq;
    s.ms = ms;
    for (int k = 0; k < 6; ++k) s.v[k] = (int16_t)(b[5 + 2 * k] | b[6 + 2 * k] << 8);
    head.store(h + 1, std::memory_order_release);
  }
}

// Loads (save = false) or stores the calibration offsets.
void offsets(bool save) {
  char key[] = "acc_x";
  for (int k = 0; k < 6; ++k) {
    float &off = k < 3 ? calibration.accOff[k] : calibration.gyrOff[k - 3];
    const float unit = k < 3 ? 1e-6f : 1e-3f;
    memcpy(key, k < 3 ? "acc" : "gyr", 3);
    key[4] = 'x' + k % 3;
    if (save) store.setInt(key, lroundf(off / unit));
    else off = store.getInt(key, 0) * unit;
  }
}

void command(const CmdArgs &args, Print &out) {
  const ImuCal &c = calibration;
  if (!imuOk) {
    out.println("imu not available");
  } else if (args.is(0, "cal")) {
    calibration.start();
    out.println("calibrating: rest the device still on each of its six faces, about 2 s each, any order");
  } else {
    out.printf("acc %+.3f %+.3f %+.3f g, gyr %+.2f %+.2f %+.2f dps\r\n", Imu::acc[0], Imu::acc[1], Imu::acc[2], Imu::gyr[0],
               Imu::gyr[1], Imu::gyr[2]);
    out.printf("offsets: acc %+.3f %+.3f %+.3f g, gyr %+.2f %+.2f %+.2f dps%s\r\n", c.accOff[0], c.accOff[1], c.accOff[2], c.gyrOff[0],
               c.gyrOff[1], c.gyrOff[2], c.active ? " (calibration running)" : "");
    out.printf("sampling at %.1f Hz, %lu samples lost since boot\r\n", measuredHz, (unsigned long)lostSamples);
    out.println("usage: imu [cal]");
  }
}

}  // namespace

bool Imu::begin(EspBase &base) {
  imuOk = imu.begin(Wire, ADDRESS, IIC_SDA, IIC_SCL);
  if (!imuOk) {
    LOG_W("imu init failed, continuing without it");
    return false;
  }
  // 250 Hz is nominal: with the gyro on, both run at the gyro's 224.2 Hz.
  imu.configAccelerometer(SensorQMI8658::ACC_RANGE_16G, SensorQMI8658::ACC_ODR_250Hz, SensorQMI8658::LPF_OFF);
  imu.configGyroscope(SensorQMI8658::GYR_RANGE_1024DPS, SensorQMI8658::GYR_ODR_224_2Hz, SensorQMI8658::LPF_OFF);
  imu.enableAccelerometer();
  imu.enableGyroscope();
  imu.enableINT(SensorQMI8658::INTERRUPT_PIN_2);  // data-ready pulses on INT2 once per sample
  imu.enableDataReadyINT();
  LOG_I("imu ready, chip id 0x%02X", imu.getChipID());

  store.begin("imu");
  offsets(false);
  base.console().addCommand("imu", command, "imu [cal]");

  pinMode(DATA_READY_PIN, INPUT);
  xTaskCreate(sampler, "imu", 4096, nullptr, configMAX_PRIORITIES - 5, &samplerTask);
  attachInterrupt(DATA_READY_PIN, onDataReady, RISING);
  return true;
}

void Imu::loop() {
  static uint32_t lastSeq = 0, received = 0, counted = 0, rateAt = 0;
  uint32_t t = tail.load(std::memory_order_relaxed);
  const uint32_t h = head.load(std::memory_order_acquire);
  for (; t != h; ++t) {
    const Sample &s = ring[t % RING];
    if (received != 0) lostSamples += s.seq - lastSeq - 1;
    lastSeq = s.seq;
    float a[3], g[3];
    for (int k = 0; k < 3; ++k) {
      a[k] = s.v[k] / kAccLsbPerG;
      g[k] = s.v[3 + k] / kGyrLsbPerDps;
    }
    if (++received % CAL_EVERY == 0 && calibration.feed(a, g)) {
      offsets(true);
      const ImuCal &c = calibration;
      LOG_I("imu calibrated: acc offset %+.3f %+.3f %+.3f g, scale %.3f %.3f %.3f, gyro offset %+.2f %+.2f %+.2f dps", c.accOff[0],
            c.accOff[1], c.accOff[2], c.accScale[0], c.accScale[1], c.accScale[2], c.gyrOff[0], c.gyrOff[1], c.gyrOff[2]);
    }
    for (int k = 0; k < 3; ++k) {
      acc[k] = a[k] - calibration.accOff[k];
      gyr[k] = g[k] - calibration.gyrOff[k];
    }
  }
  tail.store(t, std::memory_order_release);

  const uint32_t now = millis();
  if (now - rateAt >= 1000) {
    measuredHz = (received - counted) * 1000.0f / (now - rateAt);
    counted = received;
    rateAt = now;
  }
}

bool Imu::ok() { return imuOk; }
float Imu::rateHz() { return measuredHz; }
uint32_t Imu::lost() { return lostSamples; }
const ImuCal &Imu::cal() { return calibration; }
