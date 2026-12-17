// kuchen32 firmware: board bring-up (display, touch, power chip) next to esp-base
// (WiFi, time, web portal, OTA). Imu is available but not started (see Imu.h).
// The screen is a status page to build the real UI over.
// Display and touch code follows examples/06_LVGL_Arduino_v9.
#include <Arduino.h>
#include <Wire.h>
#include <lvgl.h>
#include <EspBase.h>
#include "Arduino_GFX_Library.h"
#include "Arduino_DriveBus_Library.h"
#include "pin_config.h"  // also selects the AXP2101 for XPowersLib: keep it above
#include "XPowersLib.h"
#include "SensorPCF85063.hpp"

using namespace espbase;

static constexpr uint32_t LVGL_BUFFER_LINES = 20;  // 410 * 20 * 2 = 16 KB of the C6's RAM
// Fast mode: touch, IMU, PMU and RTC share the bus. All four chips and the
// vendor BSP support it.
static constexpr uint32_t I2C_HZ = 400000;
// Safety net only: with the hardware reset below, attempt 1 should succeed.
// The boot log prints the attempt number.
static constexpr uint8_t TOUCH_INIT_TRIES = 5;
static constexpr uint32_t TOUCH_INIT_RETRY_MS = 200;
// The FT3168 pulses INT once when it finishes starting up, at least 70 ms after
// reset (datasheet 3.4, no maximum given). Interrupts this soon after init are
// that pulse, not a touch.
static constexpr uint32_t TOUCH_STARTUP_INT_MS = 200;
static constexpr uint32_t STATUS_MS = 500;  // status text refresh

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
static bool touchOk = false;
static uint32_t touchInitAt;
static lv_obj_t *statusLabel;  // null when there is no display

static SensorPCF85063 rtc;  // keeps UTC
static bool rtcOk = false;

// Call before base.begin(): TZ is still unset, so the driver's mktime() reads
// the chip as UTC, and esp-base takes a valid time over as source "rtc". The
// integrity flag is cleared by a write and set when the chip loses power.
static void rtcRestore() {
  rtcOk = rtc.begin(Wire, IIC_SDA, IIC_SCL);
  if (rtcOk && rtc.isClockIntegrityGuaranteed()) rtc.hwClockRead();
}

static void rtcWrite(time_t now) {
  if (!rtcOk) return;
  struct tm utc;
  gmtime_r(&now, &utc);
  rtc.setDateTime(utc);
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
}

static void uiBuild() {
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
  if (touchOk) {
    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, touchReadCb);
  }

  // Black background: on an AMOLED, black pixels are off.
  lv_obj_t *screen = lv_screen_active();
  lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(screen, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_text_color(screen, lv_color_white(), LV_PART_MAIN);

  statusLabel = lv_label_create(screen);
  lv_obj_set_style_text_font(statusLabel, &lv_font_montserrat_20, LV_PART_MAIN);
  lv_obj_align(statusLabel, LV_ALIGN_TOP_MID, 0, 20);
}

static void uiUpdate() {
  static uint32_t last = 0;
  if (millis() - last < STATUS_MS) return;
  last = millis();

  WifiManager &wifi = base.wifi();
  char net[96];
  if (wifi.isConnected()) {
    snprintf(net, sizeof(net), "%s\nhttp://%s", wifi.staSsid().c_str(), wifi.localIP().toString().c_str());
  } else if (wifi.apActive()) {
    snprintf(net, sizeof(net), "join %s\nhttp://%s", wifi.apSsid().c_str(), wifi.apIP().toString().c_str());
  } else {
    snprintf(net, sizeof(net), "wifi %s\n%s", wifi.stateName(), wifi.staSsid().c_str());
  }

  TimeSync &clock = base.timeSync();
  char now[24];
  char text[256];
  snprintf(text, sizeof(text), "%s\ntime source: %s\n\n%s\n\n%s\n\nfw %s, heap %lu KB",
           clock.format(now, sizeof(now)) ? now : "clock not set", TimeSync::sourceName(clock.source()), net, powerText,
           FW_VERSION, (unsigned long)(ESP.getFreeHeap() / 1024));
  lv_label_set_text(statusLabel, text);
}

void setup() {
  Serial.begin(115200);
  Serial.setTxTimeoutMs(0);  // USB CDC otherwise blocks every write while no host is attached

  cfg.hostname = "kuchen32";
  cfg.apSsidPrefix = "Kuchen32";
  cfg.apPassword = "santafixie";
  cfg.apLandingTab = "wifi";
  cfg.timezone = "CET-1CEST,M3.5.0,M10.5.0/3";  // Central European Time
  cfg.logOutput = &Serial;

  Wire.begin(IIC_SDA, IIC_SCL, I2C_HZ);
  rtcRestore();
  base.begin(cfg);
  base.onTimeSynced(rtcWrite);
  if (rtcOk) LOG_I("rtc ready, %s", base.timeSync().source() == TimeSource::Rtc ? "time restored" : "time not set");
  else LOG_W("rtc init failed, continuing without it");

  const bool displayOk = gfx->begin();
  if (displayOk) gfx->fillScreen(RGB565_BLACK);
  else LOG_E("display init failed, continuing without it");

  for (uint8_t attempt = 1; attempt <= TOUCH_INIT_TRIES && !touchOk; ++attempt) {
    touchOk = touch->begin(I2C_HZ);
    touchInitAt = millis();
    if (touchOk) LOG_I("touch ready on attempt %u", attempt);
    else delay(TOUCH_INIT_RETRY_MS);
  }
  if (!touchOk) LOG_W("touch init failed, continuing without it");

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

  if (displayOk) uiBuild();
}

void loop() {
  base.loop();
  base.console().poll(Serial);
  pmuPoll();
  if (statusLabel != nullptr) {
    uiUpdate();
    lv_timer_handler();
  }
}
