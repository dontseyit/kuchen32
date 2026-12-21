// kuchen32 firmware: board bring-up (display, touch, power chip) next to esp-base
// (WiFi, time, web portal, OTA).
// The apps are in Apps.cpp, what they show in Screens.cpp.
// Display and touch code follows examples/06_LVGL_Arduino_v9.
#include <Arduino.h>
#include <driver/gpio.h>
#include <esp_sleep.h>
#include <sys/time.h>
#include <Wire.h>
#include <lvgl.h>
#include <EspBase.h>
#include "Arduino_GFX_Library.h"
#include "Arduino_DriveBus_Library.h"
#include "pin_config.h"  // also selects the AXP2101 for XPowersLib: keep it above
#include "XPowersLib.h"
#include "Board.h"
#include "Screens.h"
#include "Sleep.h"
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
// A chip that did not start at boot is asked again while the device runs. Each try
// for the touch chip blocks for its reset (about 70 ms).
static constexpr uint32_t TOUCH_RETRY_MS = 60000, PMU_RETRY_MS = 10000;
// The FT3168 pulses INT once when it finishes starting up, at least 70 ms after
// reset (datasheet 3.4, no maximum given). Interrupts this soon after init are
// that pulse, not a touch.
static constexpr uint32_t TOUCH_STARTUP_INT_MS = 200;
// The FT3168 pulses INT for every report while it is touched. This long without
// one ends a touch whose release report was missed.
static constexpr uint32_t TOUCH_HOLD_MS = 100;
static constexpr uint8_t BOOT_BUTTON = 9;  // pressed = LOW
static constexpr uint8_t PWR_BUTTON = 18;  // pressed = HIGH; also the power chip's own key
static constexpr uint32_t DEBOUNCE_MS = 30;
// After a nap: long enough to draw what changed, longer when a finger may be on its way.
static constexpr uint32_t STAY_UP_MS = 60, STAY_UP_TOUCHED_MS = 1000;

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
// Not "charging": inside Board::charging() that name is the function, and its address is always true.
static bool batteryCharging = false;
static int batteryMv = 0;
static Sleep::Power power;

int Board::batteryPercent() { return battery; }
bool Board::charging() { return batteryCharging; }
int Board::batteryMillivolts() { return batteryMv; }

// Charger and rail settings stay as the board ships them; the log shows what
// they are. Only the PWR button is set: a short press turns the board on.
static bool pmuBegin() {
  if (!pmu.begin(Wire, AXP2101_SLAVE_ADDRESS, IIC_SDA, IIC_SCL)) return false;
  pmu.setPowerKeyPressOnTime(XPOWERS_POWERON_128MS);
  pmu.enableBattDetection();
  pmu.enableBattVoltageMeasure();
  pmu.enableVbusVoltageMeasure();
  static const uint16_t TARGET_MV[] = {0, 4000, 4100, 4200, 4350, 4400};
  const uint8_t target = pmu.getChargeTargetVoltage();
  const uint8_t current = pmu.getChargerConstantCurr();
  LOG_I("pmu ready, charger set to %u mV, %u mA", target < 6 ? TARGET_MV[target] : 0,
        current <= 8 ? current * 25 : 200 + (current - 8) * 100);
  return true;
}

static void pmuPoll() {
  static uint32_t last = 0;
  if (millis() - last < (pmuOk ? 1000 : PMU_RETRY_MS)) return;
  last = millis();
  if (!pmuOk) {  // without the power chip the device counts as on USB and never switches off on battery
    pmuOk = pmuBegin();
    if (!pmuOk) return;
  }
  static const char *const CHARGER[] = {"trickle", "pre", "CC", "CV", "done", "off"};
  // USB voltage present. Not isVbusIn(): it also needs bit 3 of STATUS2 clear, which the
  // library does not explain, and a wrong "no USB" lets the board switch off on the charger.
  const bool vbus = pmu.isVbusGood();
  const char *usb = vbus ? "usb in" : "no usb";
  battery = pmu.getBatteryPercent();  // -1 = no battery connected
  batteryCharging = battery >= 0 && pmu.isCharging();
  batteryMv = pmu.getBattVoltage();
  power.update(last, vbus, battery);
  char text[48];
  if (battery < 0) {
    snprintf(text, sizeof(text), "no battery, %s", usb);
  } else {
    const uint8_t state = pmu.getChargerStatus();
    snprintf(text, sizeof(text), "%d%%, %u mV, charger %s, %s", battery, pmu.getBattVoltage(), state < 6 ? CHARGER[state] : "?", usb);
  }
  base.status().set("power", text);
  if (uiOk) {
    lv_mem_monitor_t m;
    lv_mem_monitor(&m);
    snprintf(text, sizeof(text), "%u of %u KB used, %u KB at most", (unsigned)((m.total_size - m.free_size) / 1024),
             (unsigned)(m.total_size / 1024), (unsigned)(m.max_used / 1024));
    base.status().set("lvgl", text);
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

static void touchIndev() {
  lv_indev_t *indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, touchReadCb);
}

// Without touch the device has only its two buttons, for weeks.
static void touchRetry() {
  static uint32_t triedAt = 0;
  if (touchOk || millis() - triedAt < TOUCH_RETRY_MS) return;
  triedAt = millis();
  touchOk = touch->begin(I2C_HZ);
  touchInitAt = millis();
  if (!touchOk) return;
  LOG_I("touch ready after all");
  touchIndev();
}

// BOOT goes back: one level in the units or recipes, else to the launcher. PWR goes
// to the launcher from any app. Both buttons wake the idle clock and stop an alarm,
// for hands too wet for the screen, and that press does nothing else.
static void buttonPoll() {
  static bool pressed = false;
  static uint32_t changedAt = 0;
  const bool boot = digitalRead(BOOT_BUTTON) == LOW;
  const bool now = boot || digitalRead(PWR_BUTTON) == HIGH;
  if (now == pressed || millis() - changedAt < DEBOUNCE_MS) return;
  pressed = now;
  changedAt = millis();
  if (!pressed) return;
  lv_display_trigger_activity(nullptr);
  if (Screens::ringing() >= 0) Screens::dismiss();
  else if (Screens::idleShown()) return;
  else if (boot) base.apps().key(InputCode::Back);
  else base.apps().popToRoot();  // nothing happens on the launcher itself
}

// ---- Getting quieter (Sleep.h decides when) ---------------------------------------

static const SettingDef CLOCK_AFTER = {
    .key = "clock_min", .label = "Idle clock after (minutes)", .kind = SettingKind::Number, .def = "2", .min = 1, .max = 60};
static const SettingDef OFF_AFTER = {
    .key = "off_min", .label = "On battery: switch off after (minutes)", .kind = SettingKind::Number, .def = "10", .min = 1, .max = 240};
static const SettingDef BRIGHTNESS = {
    .key = "bright", .label = "Brightness (%)", .kind = SettingKind::Number, .def = "80", .min = 10, .max = 100};
static const SettingDef DIMMED = {
    .key = "dim", .label = "Brightness when dimmed (%)", .kind = SettingKind::Number, .def = "25", .min = 5, .max = 100};
extern volatile uint32_t recipesPageSeenAt;  // RecipeStore.cpp: the Recipes page asks every 20 s while in view
static constexpr uint32_t RECIPES_PAGE_MS = 30000;
static Sleep::Limits limits;
static uint8_t bright, dimmed;  // panel brightness, 0..255
static Sleep::Stage stage = Sleep::Stage::Awake;

static void applyBrightness() {
  if (stage < Sleep::Stage::ScreenOff) gfx->setBrightness(stage == Sleep::Stage::Awake ? bright : dimmed);
}

// Read once and on every change: each read is an NVS lookup.
static void readSettings() {
  limits = {(uint32_t)base.settings().getInt(CLOCK_AFTER.key) * 60000, (uint32_t)base.settings().getInt(OFF_AFTER.key) * 60000};
  bright = (uint8_t)(base.settings().getInt(BRIGHTNESS.key) * 255 / 100);
  dimmed = (uint8_t)(base.settings().getInt(DIMMED.key) * 255 / 100);
}

static void sleepBegin() {
  base.settings().add(CLOCK_AFTER);
  base.settings().add(OFF_AFTER);
  base.settings().add(BRIGHTNESS);
  base.settings().add(DIMMED);
  base.settings().onChange([](const char *) {
    readSettings();
    applyBrightness();
  });
  readSettings();
  pinMode(BOOT_BUTTON, INPUT_PULLUP);
  pinMode(PWR_BUTTON, INPUT);
  // Light sleep lets go of every pin by default. These must hold their level, or
  // the panel and the touch chip are reset, or the panel reads noise as commands.
  for (const int pin : {LCD_CS, LCD_SCLK, LCD_RESET, TP_RESET}) gpio_sleep_sel_dis((gpio_num_t)pin);
}

// Light sleep until something needs the chip. RAM, millis() and the time go on.
// Returns how long to stay up now.
static uint32_t nap(Sleep::Stage stage) {
  struct timeval tv;
  gettimeofday(&tv, nullptr);
  uint32_t toChange = 60000 - (uint32_t)(tv.tv_sec % 60) * 1000 - (uint32_t)(tv.tv_usec / 1000) + 10;  // the next minute
  for (const Countdown &t : Screens::timers) {  // a running timer shows its next second sooner
    const int32_t inSecond = t.running ? t.remaining(lv_tick_get()) % 1000 : 0;
    const uint32_t next = (inSecond > 0 ? (uint32_t)inSecond : 1000) + 5;
    if (t.running && next < toChange) toChange = next;
  }
  const uint32_t ms = Sleep::napMs(stage, toChange, Screens::nextAlarm());
  if (ms < STAY_UP_MS) return ms;  // not worth it

  gpio_wakeup_enable((gpio_num_t)BOOT_BUTTON, GPIO_INTR_LOW_LEVEL);
  gpio_wakeup_enable((gpio_num_t)PWR_BUTTON, GPIO_INTR_HIGH_LEVEL);
  // With the screen off only the buttons wake it.
  if (stage == Sleep::Stage::Clock && touchOk) gpio_wakeup_enable((gpio_num_t)TP_INT, GPIO_INTR_LOW_LEVEL);
  esp_sleep_enable_gpio_wakeup();
  esp_sleep_enable_timer_wakeup((uint64_t)ms * 1000);
  esp_light_sleep_start();
  for (const int pin : {(int)BOOT_BUTTON, (int)PWR_BUTTON, TP_INT}) gpio_wakeup_disable((gpio_num_t)pin);
  gpio_set_intr_type((gpio_num_t)TP_INT, GPIO_INTR_NEGEDGE);  // waking needs a level, the driver's interrupt an edge
  return esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_GPIO ? STAY_UP_TOUCHED_MS : STAY_UP_MS;
}

static void enterStage(Sleep::Stage from, Sleep::Stage to) {
  using Sleep::Stage;
  static const char *const NAMES[] = {"awake", "dimmed", "idle clock", "screen off, a timer is running", "off"};
  LOG_I("sleep: %s", NAMES[(int)to]);
  const bool wasOff = from >= Stage::ScreenOff, off = to >= Stage::ScreenOff;
  Screens::showIdle(to >= Stage::Clock);
  if (off && !wasOff) gfx->displayOff();
  if (!off && wasOff) {
    lv_refr_now(nullptr);  // the new picture first, then the light
    gfx->displayOn();
  }
  stage = to;
  applyBrightness();
  if (to == Stage::PowerOff) {
    pmu.shutdown();  // everything but the RTC loses power here
    delay(500);
    LOG_E("sleep: the power chip did not switch off, trying again before every nap");
  }
}

static void sleepLoop() {
  using Sleep::Stage;
  static uint32_t upSince = 0, stayUp = 0, checkedAt = 0;
  static bool portalOpen = false;
  if (millis() - checkedAt >= 100) {  // asking the WiFi driver for its clients is not free
    checkedAt = millis();
    portalOpen = base.webConsole().clients() > 0 || base.wifi().apClients() > 0 || millis() - recipesPageSeenAt < RECIPES_PAGE_MS;
  }
  const int32_t alarm = Screens::nextAlarm();
  const Sleep::Now now = {.idleMs = lv_display_get_inactive_time(nullptr),
                          .batteryMs = power.batteryMs(millis()),
                          .timerRunning = alarm != Screens::NO_ALARM,
                          .ringing = Screens::ringing() >= 0,
                          .portalOpen = portalOpen};
  const Stage want = Sleep::stageFor(now, limits);
  if (want != stage) {
    // pmuPoll looks once a second. USB plugged in since then must not get the board
    // switched off on the charger: look again.
    if (want == Stage::PowerOff && pmu.isVbusGood()) {
      power.usbIn = true;
      return;
    }
    enterStage(stage, want);  // sets stage
    upSince = millis();
    stayUp = STAY_UP_TOUCHED_MS;
  }
  const bool radio = Sleep::radioOn(stage, power.usbIn, portalOpen);
  base.wifi().setEnabled(radio);
  const bool held = digitalRead(BOOT_BUTTON) == LOW || digitalRead(PWR_BUTTON) == HIGH;
  if (radio || base.wifi().enabled() || held || millis() - upSince < stayUp) return;
  if (stage == Stage::PowerOff) pmu.shutdown();  // still running: the write in enterStage() did not get through
  stayUp = nap(stage);
  upSince = millis();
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
  if (touchOk) touchIndev();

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
  cfg.appPage = "/app/";  // the Recipes page (RecipeStore.cpp), linked from the console's tab bar
  cfg.appPageTitle = "Recipes";
  cfg.logOutput = &Serial;

  Wire.begin(IIC_SDA, IIC_SCL, I2C_HZ);
  rtcRestore();
  base.begin(cfg);
  base.onTimeSynced(rtcWrite);
  if (rtcOk) LOG_I("rtc ready, %s", base.timeSync().source() == TimeSource::Rtc ? "time restored" : "time not set");
  else LOG_W("rtc init failed, continuing without it");

  base.status().add("power", "Power");
  base.status().add("lvgl", "LVGL memory");
  Sound::begin(base);
  sleepBegin();

  const bool displayOk = gfx->begin();
  if (displayOk) gfx->fillScreen(RGB565_BLACK);
  else LOG_E("display init failed, continuing without it");

  for (uint8_t attempt = 1; attempt <= TOUCH_INIT_TRIES && !touchOk; ++attempt) {
    touchOk = touch->begin(I2C_HZ);
    touchInitAt = millis();
    if (touchOk) LOG_I("touch ready on attempt %u", attempt);
    else delay(TOUCH_INIT_RETRY_MS);
  }
  if (!touchOk) LOG_W("touch init failed, trying again once a minute");

  pmuOk = pmuBegin();
  if (!pmuOk) LOG_W("pmu init failed, trying again every 10 s");

  if (displayOk) uiBuild();
  if (uiOk) base.apps().start(nullptr, nullptr, "home");  // LVGL draws, so no Frame
  LOG_I("started in %lu ms", (unsigned long)millis());
}

void loop() {
  base.loop();
  base.console().poll(Serial);
  pmuPoll();
  if (uiOk) {
    touchRetry();
    buttonPoll();
    lv_timer_handler();
    sleepLoop();
  }
}
