#include "Clock.h"

#include <Wire.h>
#include <esp_sntp.h>

#include "SensorPCF85063.hpp"
#include "pin_config.h"

namespace {

// The RTC keeps UTC; the zone only affects what is shown and typed.
constexpr char TIME_ZONE[] = "CET-1CEST,M3.5.0,M10.5.0/3";  // Central European Time
constexpr char NTP_SERVER[] = "pool.ntp.org";
constexpr time_t VALID_AFTER = 1767225600;  // 2026-01-01 UTC; earlier means never set

SensorPCF85063 rtc;
bool rtcOk = false;
volatile bool ntpSynced = false;      // set on the SNTP task, handled in loop()
bool ntpEver = false;                 // once NTP has synced this boot, browser time is ignored
volatile uint32_t browserEpoch = 0;   // UTC seconds queued by POST /api/time, applied in loop()

// Served at /time: sends the browser's clock to the device.
constexpr char TIME_PAGE[] = R"(<!doctype html>
<meta name=viewport content="width=device-width,initial-scale=1">
<title>Set clock</title>
<body style="font:20px sans-serif;margin:2em">
<p id=status>Sending time...</p>
<script>
const show = t => document.getElementById('status').textContent = t;
fetch('/api/time?ms=' + Date.now(), {method: 'POST'}).then(r => r.text()).then(show).catch(e => show('Failed: ' + e));
</script>)";

void rtcWrite() {
  if (!rtcOk) return;
  const time_t now = time(nullptr);
  struct tm utc;
  gmtime_r(&now, &utc);
  rtc.setDateTime(utc);
}

void command(const CmdArgs &args, Print &out) {
  if (args.is(0, "set")) {
    struct tm local = {};
    if (sscanf(args[1].c_str(), "%d-%d-%d", &local.tm_year, &local.tm_mon, &local.tm_mday) != 3 ||
        sscanf(args[2].c_str(), "%d:%d:%d", &local.tm_hour, &local.tm_min, &local.tm_sec) != 3) {
      out.println("usage: clock set YYYY-MM-DD HH:MM:SS (local time)");
      return;
    }
    local.tm_year -= 1900;
    local.tm_mon -= 1;
    local.tm_isdst = -1;
    const struct timeval tv = {mktime(&local), 0};
    if (tv.tv_sec < VALID_AFTER) {
      out.println("rejected: date is before 2026");
      return;
    }
    settimeofday(&tv, nullptr);
    rtcWrite();
  }
  char now[24];
  out.printf("%s, rtc %s\r\n", Clock::text(now, sizeof(now)) ? now : "clock not set", rtcOk ? "ok" : "FAILED");
}

}  // namespace

void Clock::begin(EspBase &base) {
  rtcOk = rtc.begin(Wire, IIC_SDA, IIC_SCL);
  // TZ is still unset here, so the driver's mktime() reads the RTC as UTC.
  if (rtcOk) LOG_I("rtc ready, %s", rtc.hwClockRead() >= VALID_AFTER ? "time restored" : "time not set");
  else LOG_W("rtc init failed, continuing without it");
  setenv("TZ", TIME_ZONE, 1);
  tzset();

  sntp_set_time_sync_notification_cb([](struct timeval *) { ntpSynced = true; });
  // NTP needs internet, so it only runs as a station.
  base.wifi().onConnected([]() { configTzTime(TIME_ZONE, NTP_SERVER); });

  // AP mode: opening http://<device>/time in a browser sends that browser's
  // clock. Handlers run on the async_tcp task, so the value is only queued here.
  base.web().on("/time", HTTP_GET, [](AsyncWebServerRequest *request) { request->send(200, "text/html", TIME_PAGE); });
  base.web().on("/api/time", HTTP_POST, [](AsyncWebServerRequest *request) {
    const uint64_t utc = request->hasParam("ms") ? strtoull(request->getParam("ms")->value().c_str(), nullptr, 10) / 1000 : 0;
    if (utc < (uint64_t)VALID_AFTER || utc > UINT32_MAX) {
      request->send(400, "text/plain", "Rejected: not a valid time");
    } else if (ntpEver) {
      request->send(200, "text/plain", "Not needed: the clock is already synced from NTP");
    } else {
      browserEpoch = utc;
      request->send(200, "text/plain", "Clock set from this browser");
    }
  });
  base.console().addCommand("clock", command, "clock [set YYYY-MM-DD HH:MM:SS]");
}

void Clock::loop() {
  if (ntpSynced) {
    ntpSynced = false;
    ntpEver = true;
    rtcWrite();
    LOG_I("clock: synced from NTP");
  }
  if (const uint32_t utc = browserEpoch) {
    browserEpoch = 0;
    const struct timeval tv = {(time_t)utc, 0};
    settimeofday(&tv, nullptr);
    rtcWrite();
    LOG_I("clock: set from browser");
  }
}

time_t Clock::utc() {
  const time_t now = time(nullptr);
  return now < VALID_AFTER ? 0 : now;
}

bool Clock::text(char *buf, size_t len) {
  const time_t now = utc();
  if (now == 0) return false;
  struct tm local;
  localtime_r(&now, &local);
  strftime(buf, len, "%Y-%m-%d %H:%M:%S", &local);
  return true;
}
