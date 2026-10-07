// Bring-up smoke test: AMOLED + touch + IMU + PMU + RTC + LVGL next to esp-base (WiFi, web
// console, OTA). Display/touch code follows examples/06_LVGL_Arduino_v9.
#include <Arduino.h>
#include <Wire.h>
#include <lvgl.h>
#include <EspBase.h>
#include "Arduino_GFX_Library.h"
#include "Arduino_DriveBus_Library.h"
#include "SensorQMI8658.hpp"
#include "ImuCal.h"
#include "Clock.h"
#include "pin_config.h"  // also selects the AXP2101 for XPowersLib: keep it above
#include "XPowersLib.h"

static constexpr uint32_t LVGL_BUFFER_LINES = 20;  // 410 * 20 * 2 = 16 KB of the C6's RAM
// Safety net only: with the hardware reset below, attempt 1 should succeed.
// The boot log prints the attempt number.
static constexpr uint8_t TOUCH_INIT_TRIES = 5;
static constexpr uint32_t TOUCH_INIT_RETRY_MS = 200;
// The FT3168 pulses INT once when it finishes starting up, at least 70 ms after
// reset (datasheet 3.4, no maximum given). Interrupts this soon after init are
// that pulse, not a touch.
static constexpr uint32_t TOUCH_STARTUP_INT_MS = 200;
static constexpr int32_t TOUCH_DOT_PX = 24;
static constexpr uint8_t IMU_ADDRESS = 0x6B;        // as in examples/04_LVGL_QMI8658_ui
static constexpr float IMU_ROTATING_DPS = 30.0f;    // below this the gyro axis readout keeps its last value
static constexpr uint32_t IMU_SAMPLE_MS = 20;       // 50 Hz; ImuCal::kWindow counts these samples

static Arduino_DataBus *bus = new Arduino_ESP32QSPI(LCD_CS, LCD_SCLK, LCD_SDIO0, LCD_SDIO1, LCD_SDIO2, LCD_SDIO3);
static Arduino_GFX *gfx = new Arduino_CO5300(bus, LCD_RESET, 0, LCD_WIDTH, LCD_HEIGHT, 22, 0, 0, 0);
static std::shared_ptr<Arduino_IIC_DriveBus> i2cBus = std::make_shared<Arduino_HWIIC>(IIC_SDA, IIC_SCL, &Wire);
static void touchIsr();
// TP_RESET is passed so begin() hardware-resets the FT3168, as the official BSP
// does. An MCU reset leaves the chip in monitor mode from the previous run, and
// in monitor mode it may not answer I2C until a touch wakes it (datasheet 2.3).
static std::unique_ptr<Arduino_IIC> touch(new Arduino_FT3x68(i2cBus, FT3168_DEVICE_ADDRESS, TP_RESET, TP_INT, touchIsr));
static void touchIsr() { touch->IIC_Interrupt_Flag = true; }

static EspBaseConfig cfg;
static EspBase base;
static lv_obj_t *statusLabel;
static lv_obj_t *touchDot;
static bool touchOk = false;
static uint32_t touchInitAt;
static lv_point_t lastTouch = {-1, -1};
static SensorQMI8658 imu;
static bool imuOk = false;
static float acc[3];  // g, chip axes, offsets removed
static float gyr[3];  // deg/s, chip axes, offsets removed
static ImuCal cal;
static ConfigStore imuStore;  // NVS namespace "imu": offsets as micro-g and milli-deg/s
static const char *const AXIS_NAMES[] = {"+X", "-X", "+Y", "-Y", "+Z", "-Z"};  // index = axis * 2 + isNegative

// Name of the axis with the largest magnitude. For the accelerometer at rest
// this is the chip axis pointing up; for the gyro, the rotation axis.
static const char *dominantAxis(const float v[3]) {
  int i = 0;
  for (int k = 1; k < 3; ++k) {
    if (fabsf(v[k]) > fabsf(v[i])) i = k;
  }
  return AXIS_NAMES[i * 2 + (v[i] < 0)];
}

// Loads (save = false) or stores the calibration offsets.
static void imuOffsets(bool save) {
  char key[] = "acc_x";
  for (int k = 0; k < 6; ++k) {
    float &off = k < 3 ? cal.accOff[k] : cal.gyrOff[k - 3];
    const float unit = k < 3 ? 1e-6f : 1e-3f;
    memcpy(key, k < 3 ? "acc" : "gyr", 3);
    key[4] = 'x' + k % 3;
    if (save) imuStore.setInt(key, lroundf(off / unit));
    else off = imuStore.getInt(key, 0) * unit;
  }
}

static void imuPoll() {
  static uint32_t last = 0;
  if (!imuOk || millis() - last < IMU_SAMPLE_MS) return;
  last = millis();
  float rawAcc[3], rawGyr[3];
  if (!imu.getAccelerometer(rawAcc[0], rawAcc[1], rawAcc[2]) || !imu.getGyroscope(rawGyr[0], rawGyr[1], rawGyr[2])) return;
  if (cal.feed(rawAcc, rawGyr)) {
    imuOffsets(true);
    LOG_I("imu calibrated: acc offset %+.3f %+.3f %+.3f g, scale %.3f %.3f %.3f, gyro offset %+.2f %+.2f %+.2f dps",
          cal.accOff[0], cal.accOff[1], cal.accOff[2], cal.accScale[0], cal.accScale[1], cal.accScale[2],
          cal.gyrOff[0], cal.gyrOff[1], cal.gyrOff[2]);
  }
  for (int k = 0; k < 3; ++k) {
    acc[k] = rawAcc[k] - cal.accOff[k];
    gyr[k] = rawGyr[k] - cal.gyrOff[k];
  }
}

static XPowersPMU pmu;
static bool pmuOk = false;
static char powerText[48] = "pmu FAILED";

static void pmuPoll() {
  static uint32_t last = 0;
  if (!pmuOk || millis() - last < 1000) return;
  last = millis();
  static const char *const CHARGER[] = {"trickle", "pre", "CC", "CV", "done", "off"};
  const char *usb = pmu.isVbusIn() ? "usb in" : "no usb";
  const int percent = pmu.getBatteryPercent();  // -1 = no battery connected
  if (percent < 0) {
    snprintf(powerText, sizeof(powerText), "bat none, %s", usb);
  } else {
    const uint8_t state = pmu.getChargerStatus();
    snprintf(powerText, sizeof(powerText), "bat %d%% %u mV\nchg %s, %s", percent, pmu.getBattVoltage(),
             state < 6 ? CHARGER[state] : "?", usb);
  }
}

static void imuCommand(const CmdArgs &args, Print &out) {
  if (!imuOk) {
    out.println("imu not available");
  } else if (args.is(0, "cal")) {
    cal.start();
    out.println("calibrating: rest the device still on each of its six faces, about 2 s each, any order");
  } else {
    out.printf("acc %+.3f %+.3f %+.3f g, gyr %+.2f %+.2f %+.2f dps\r\n", acc[0], acc[1], acc[2], gyr[0], gyr[1], gyr[2]);
    out.printf("offsets: acc %+.3f %+.3f %+.3f g, gyr %+.2f %+.2f %+.2f dps%s\r\n", cal.accOff[0], cal.accOff[1], cal.accOff[2],
               cal.gyrOff[0], cal.gyrOff[1], cal.gyrOff[2], cal.active ? " (calibration running)" : "");
    out.println("usage: imu [cal]");
  }
}

static void flushCb(lv_display_t *disp, const lv_area_t *area, uint8_t *px) {
  gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)px, lv_area_get_width(area), lv_area_get_height(area));
  lv_display_flush_ready(disp);
}

// CO5300 QSPI needs even row pairs, and partial-width updates leave artifacts
// at the left edge: always refresh full-width strips.
static void rounderCb(lv_event_t *e) {
  lv_area_t *area = (lv_area_t *)lv_event_get_param(e);
  area->x1 = 0;
  area->x2 = LCD_WIDTH - 1;
  area->y1 &= ~1;
  area->y2 = min<int32_t>(area->y2 | 1, LCD_HEIGHT - 1);
}

static void touchReadCb(lv_indev_t *, lv_indev_data_t *data) {
  data->state = LV_INDEV_STATE_RELEASED;
  if (!touch->IIC_Interrupt_Flag) return;
  touch->IIC_Interrupt_Flag = false;
  if (millis() - touchInitAt < TOUCH_STARTUP_INT_MS) return;
  const int32_t x = touch->IIC_Read_Device_Value(touch->Arduino_IIC_Touch::Value_Information::TOUCH_COORDINATE_X);
  const int32_t y = touch->IIC_Read_Device_Value(touch->Arduino_IIC_Touch::Value_Information::TOUCH_COORDINATE_Y);
  if (x < 0 || y < 0) return;  // read failed (driver returns -1): not a press
  data->point.x = x;
  data->point.y = y;
  data->state = LV_INDEV_STATE_PRESSED;
  lastTouch = data->point;
  lv_obj_remove_flag(touchDot, LV_OBJ_FLAG_HIDDEN);
  lv_obj_set_pos(touchDot, lastTouch.x - TOUCH_DOT_PX / 2, lastTouch.y - TOUCH_DOT_PX / 2);
}

void setup() {
  Serial.begin(115200);
  Serial.setTxTimeoutMs(0);  // USB CDC otherwise blocks every write while no host is attached

  cfg.hostname = "roadcom";
  cfg.apSsidPrefix = "Roadcom";
  cfg.apPassword = "santafixie";
  cfg.logOutput = &Serial;
  base.begin(cfg);

  if (!gfx->begin()) {
    LOG_E("display init failed");
    return;
  }
  gfx->fillScreen(RGB565_BLACK);

  Wire.begin(IIC_SDA, IIC_SCL);
  for (uint8_t attempt = 1; attempt <= TOUCH_INIT_TRIES && !touchOk; ++attempt) {
    touchOk = touch->begin();
    touchInitAt = millis();
    if (touchOk) LOG_I("touch ready on attempt %u", attempt);
    else delay(TOUCH_INIT_RETRY_MS);
  }
  if (!touchOk) LOG_W("touch init failed, continuing without it");

  imuOk = imu.begin(Wire, IMU_ADDRESS, IIC_SDA, IIC_SCL);
  if (imuOk) {
    imu.configAccelerometer(SensorQMI8658::ACC_RANGE_4G, SensorQMI8658::ACC_ODR_125Hz, SensorQMI8658::LPF_MODE_0);
    imu.configGyroscope(SensorQMI8658::GYR_RANGE_512DPS, SensorQMI8658::GYR_ODR_112_1Hz, SensorQMI8658::LPF_MODE_0);
    imu.enableAccelerometer();
    imu.enableGyroscope();
    imuStore.begin("imu");
    imuOffsets(false);
    base.console().addCommand("imu", imuCommand, "imu [cal]");
    LOG_I("imu ready, chip id 0x%02X", imu.getChipID());
  } else {
    LOG_W("imu init failed, continuing without it");
  }

  // The AXP2101 is only read: measurements are switched on, charger and rail
  // settings stay as the board ships them. The boot log shows what they are.
  pmuOk = pmu.begin(Wire, AXP2101_SLAVE_ADDRESS, IIC_SDA, IIC_SCL);
  if (pmuOk) {
    pmu.enableBattDetection();
    pmu.enableBattVoltageMeasure();
    pmu.enableVbusVoltageMeasure();
    static const uint16_t TARGET_MV[] = {0, 4000, 4100, 4200, 4350, 4400};
    const uint8_t target = pmu.getChargeTargetVoltage();
    const uint8_t current = pmu.getChargerConstantCurr();
    LOG_I("pmu ready, charger set to %u mV, %u mA", target < 6 ? TARGET_MV[target] : 0,
          current <= 8 ? current * 25 : 200 + (current - 8) * 100);
  } else {
    LOG_W("pmu init failed, continuing without it");
  }

  Clock::begin(base);

  lv_init();
  lv_tick_set_cb([]() -> uint32_t { return millis(); });
  const size_t bufBytes = LCD_WIDTH * LVGL_BUFFER_LINES * 2;
  void *buf = malloc(bufBytes);
  lv_display_t *disp = lv_display_create(LCD_WIDTH, LCD_HEIGHT);
  if (!buf || !disp) {
    LOG_E("lvgl display setup failed");
    return;
  }
  lv_display_set_flush_cb(disp, flushCb);
  lv_display_set_buffers(disp, buf, nullptr, bufBytes, LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_add_event_cb(disp, rounderCb, LV_EVENT_INVALIDATE_AREA, nullptr);
  // The dot may hang over the screen edge; that must not make the screen scroll.
  lv_obj_remove_flag(lv_screen_active(), LV_OBJ_FLAG_SCROLLABLE);
  touchDot = lv_obj_create(lv_screen_active());
  lv_obj_remove_style_all(touchDot);
  lv_obj_set_size(touchDot, TOUCH_DOT_PX, TOUCH_DOT_PX);
  lv_obj_set_style_radius(touchDot, LV_RADIUS_CIRCLE, LV_PART_MAIN);
  lv_obj_set_style_bg_color(touchDot, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(touchDot, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_add_flag(touchDot, LV_OBJ_FLAG_HIDDEN);  // until the first touch
  if (touchOk) {
    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, touchReadCb);
  }

  statusLabel = lv_label_create(lv_screen_active());
  lv_obj_set_style_text_font(statusLabel, &lv_font_montserrat_20, LV_PART_MAIN);
  lv_obj_center(statusLabel);
}

void loop() {
  base.loop();
  if (!statusLabel) return;
  imuPoll();
  pmuPoll();
  Clock::loop();
  lv_timer_handler();

  static uint32_t last = 0;
  if (millis() - last >= 200) {
    last = millis();
    static const char *rotAxis = "-";
    if (max(max(fabsf(gyr[0]), fabsf(gyr[1])), fabsf(gyr[2])) >= IMU_ROTATING_DPS) rotAxis = dominantAxis(gyr);
    char calLine[40] = "";
    if (cal.active) {
      strcpy(calLine, "\ncal");
      for (int f = 0; f < 6; ++f) strcat(strcat(calLine, " "), cal.faces & (1 << f) ? AXIS_NAMES[f] : "..");
    }
    char now[24];
    char text[360];
    snprintf(text, sizeof(text),
             "ROADCOM %s\n%s\n%s\nheap %lu KB (min %lu)\ntouch %s %d,%d\n"
             "acc %+.2f %+.2f %+.2f g\nup %s\ngyr %+.0f %+.0f %+.0f dps\nrot %s%s\n%s",
             FW_VERSION, Clock::text(now, sizeof(now)) ? now : "clock not set", base.wifi().isConnected() ? base.wifi().localIP().toString().c_str() : base.wifi().apSsid().c_str(),
             (unsigned long)(ESP.getFreeHeap() / 1024), (unsigned long)(ESP.getMinFreeHeap() / 1024),
             touchOk ? "ok" : "FAILED", (int)lastTouch.x, (int)lastTouch.y,
             acc[0], acc[1], acc[2], imuOk ? dominantAxis(acc) : "IMU FAILED", gyr[0], gyr[1], gyr[2], rotAxis, calLine, powerText);
    lv_label_set_text(statusLabel, text);
  }
}
