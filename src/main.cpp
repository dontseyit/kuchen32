// kuchen32 firmware: board bring-up (display, touch, power chip) next to esp-base
// (WiFi, time, web portal, OTA). Imu is available but not started (see Imu.h).
// The apps are in Apps.cpp, what they show in Screens.cpp.
// Display and touch code follows examples/06_LVGL_Arduino_v9.
#include <Arduino.h>
#include <Wire.h>
#include <lvgl.h>
#include <EspBase.h>
#include "Arduino_GFX_Library.h"
#include "Arduino_DriveBus_Library.h"
#include "pin_config.h"  // also selects the AXP2101 for XPowersLib: keep it above
#include "XPowersLib.h"
#include "Board.h"
#include "Screens.h"
#include "Sound.h"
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
// The FT3168 pulses INT for every report while it is touched. This long without
// one ends a touch whose release report was missed.
static constexpr uint32_t TOUCH_HOLD_MS = 100;
static constexpr uint8_t BOOT_BUTTON = 9;
static constexpr uint32_t DEBOUNCE_MS = 30;
static constexpr uint8_t BRIGHT = 0xD0;  // the display driver's own default
static constexpr uint8_t DIM = 0x40;
static constexpr uint32_t DIM_AFTER_MS = 60000;

static Arduino_DataBus *bus = new Arduino_ESP32QSPI(LCD_CS, LCD_SCLK, LCD_SDIO0, LCD_SDIO1, LCD_SDIO2, LCD_SDIO3);
static Arduino_CO5300 *gfx = new Arduino_CO5300(bus, LCD_RESET, 0, LCD_WIDTH, LCD_HEIGHT, 22, 0, 0, 0);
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
static bool uiOk = false;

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
static int battery = -1;

int Board::batteryPercent() { return battery; }

static void pmuPoll() {
  static uint32_t last = 0;
  if (!pmuOk || millis() - last < 1000) return;
  last = millis();
  static const char *const CHARGER[] = {"trickle", "pre", "CC", "CV", "done", "off"};
  const char *usb = pmu.isVbusIn() ? "usb in" : "no usb";
  battery = pmu.getBatteryPercent();  // -1 = no battery connected
  char text[48];
  if (battery < 0) {
    snprintf(text, sizeof(text), "no battery, %s", usb);
  } else {
    const uint8_t state = pmu.getChargerStatus();
    snprintf(text, sizeof(text), "%d%%, %u mV, charger %s, %s", battery, pmu.getBattVoltage(), state < 6 ? CHARGER[state] : "?", usb);
  }
  base.status().set("power", text);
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
  static bool down = false;
  static uint32_t lastReport = 0;
  static lv_point_t point;
  if (touch->IIC_Interrupt_Flag) {
    touch->IIC_Interrupt_Flag = false;
    if (millis() - touchInitAt >= TOUCH_STARTUP_INT_MS) {
      const int32_t fingers = touch->IIC_Read_Device_Value(touch->Arduino_IIC_Touch::Value_Information::TOUCH_FINGER_NUMBER);
      const int32_t x = touch->IIC_Read_Device_Value(touch->Arduino_IIC_Touch::Value_Information::TOUCH_COORDINATE_X);
      const int32_t y = touch->IIC_Read_Device_Value(touch->Arduino_IIC_Touch::Value_Information::TOUCH_COORDINATE_Y);
      if (fingers == 0) {
        down = false;
      } else if (x >= 0 && y >= 0) {  // the driver returns -1 for a failed read
        point = {x, y};
        down = true;
        lastReport = millis();
      }
    }
  } else if (down && millis() - lastReport > TOUCH_HOLD_MS) {
    down = false;
  }
  data->point = point;
  data->state = down ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

// The BOOT button goes back: one level in the units, else to the launcher. During
// an alarm it stops the sound, for hands too wet for the screen.
static void buttonPoll() {
  static bool pressed = false;
  static uint32_t changedAt = 0;
  const bool now = digitalRead(BOOT_BUTTON) == LOW;
  if (now == pressed || millis() - changedAt < DEBOUNCE_MS) return;
  pressed = now;
  changedAt = millis();
  if (!pressed) return;
  lv_display_trigger_activity(nullptr);
  if (Screens::ringing() >= 0) Screens::dismiss();
  else base.apps().key(InputCode::Back);
}

// Always on, but dimmed while nobody touches it.
static void backlight() {
  static uint8_t shown = BRIGHT;
  const bool idle = Screens::ringing() < 0 && lv_display_get_inactive_time(nullptr) > DIM_AFTER_MS;
  const uint8_t want = idle ? DIM : BRIGHT;
  if (want == shown) return;
  shown = want;
  gfx->setBrightness(want);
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

  Screens::begin();
  uiOk = true;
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

  base.status().add("power", "Power");
  Sound::begin(base);
  pinMode(BOOT_BUTTON, INPUT_PULLUP);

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
  if (uiOk) base.apps().start(nullptr, nullptr, "home");  // LVGL draws, so no Frame
}

void loop() {
  base.loop();
  base.console().poll(Serial);
  pmuPoll();
  if (uiOk) {
    buttonPoll();
    backlight();
    lv_timer_handler();
  }
}
