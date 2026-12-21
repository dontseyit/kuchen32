#include "Sound.h"

#include <ESP_I2S.h>
#include <Wire.h>
#include <driver/gpio.h>

#include <atomic>

using namespace espbase;

namespace {

constexpr int PIN_MCLK = 19, PIN_BCLK = 20, PIN_LRCK = 22, PIN_DOUT = 23, PIN_AMP = 6;
constexpr uint8_t ES8311 = 0x18;  // I2C address
constexpr uint8_t REG_RESET = 0x00, REG_VOLUME = 0x32;

constexpr uint32_t RATE = 16000;     // the clock registers below belong to this rate with MCLK = 256 x RATE
constexpr uint32_t TONE_HZ = 2000;   // small speakers are loudest at a few kHz; older ears hear 2 kHz better than 4
constexpr int16_t AMPLITUDE = 16000;
constexpr size_t CHUNK = RATE / 50;  // 20 ms
constexpr int STEP_CHUNKS = 5;       // 100 ms
constexpr bool PATTERN[] = {true, false, true, false, true, false, false, false};
constexpr int FOREVER = -1;

// Playback setup after a reset: 16 bit I2S, codec as slave. Values from
// Espressif's es8311 driver (esp-bsp) for MCLK 4.096 MHz and 16 kHz.
constexpr uint8_t SETUP[][2] = {
    {0x01, 0x3F}, {0x02, 0x00}, {0x03, 0x10}, {0x04, 0x10}, {0x05, 0x00}, {0x06, 0x03}, {0x07, 0x00}, {0x08, 0xFF},  // clocks
    {0x09, 0x0C}, {0x0A, 0x0C},                                                                                      // 16 bit
    {0x0D, 0x01}, {0x0E, 0x02}, {0x12, 0x00}, {0x13, 0x10}, {0x1C, 0x6A}, {0x37, 0x08},                              // power, DAC, output
};

const SettingDef VOLUME = {
    .key = "alarm_vol", .label = "Alarm volume (%)", .kind = SettingKind::Number, .def = "75", .min = 0, .max = 100};

EspBase *base = nullptr;
I2SClass i2s;
TaskHandle_t player = nullptr;  // null when I2S or the task did not start: no sound until a reboot
bool codecOk = false;           // false: ring() sets the codec up again
std::atomic<int> rounds{0};     // patterns left to play, FOREVER, or 0 = silent

bool writeReg(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(ES8311);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

// Loop task only. Needs MCLK running, and waits 20 ms for the reset.
bool setupCodec() {
  bool ok = writeReg(REG_RESET, 0x1F);
  delay(20);
  ok = ok && writeReg(REG_RESET, 0x00) && writeReg(REG_RESET, 0x80);
  for (const auto &r : SETUP) ok = ok && writeReg(r[0], r[1]);
  return ok;
}

void report() {
  base->status().set("sound", player == nullptr ? "I2S or its task did not start" : codecOk ? "ready" : "codec does not answer");
}

// Its own task: i2s.write() waits for the hardware, and the loop must not.
void play(void *) {
  static int16_t tone[CHUNK * 2], silence[CHUNK * 2];
  for (size_t i = 0; i < CHUNK; ++i) tone[i * 2] = tone[i * 2 + 1] = i * TONE_HZ * 2 / RATE % 2 == 0 ? AMPLITUDE : -AMPLITUDE;
  for (;;) {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    digitalWrite(PIN_AMP, HIGH);
    while (rounds != 0) {
      for (const bool on : PATTERN) {
        for (int i = 0; i < STEP_CHUNKS && rounds != 0; ++i) i2s.write((const uint8_t *)(on ? tone : silence), sizeof(tone));
      }
      int left = rounds;
      if (left > 0) rounds.compare_exchange_strong(left, left - 1);
    }
    digitalWrite(PIN_AMP, LOW);  // no hiss while silent
  }
}

void ring(int count, long volume) {
  if (player == nullptr) return;
  volume = constrain(volume, 0L, 100L);
  const uint8_t level = volume == 0 ? 0 : volume * 256 / 100 - 1;  // 0.5 dB steps, 75 % = 0 dB
  // One missed answer must not silence every alarm until the next reboot: a codec
  // that did not take its setup, or the volume now, is set up again.
  if (!codecOk || !writeReg(REG_VOLUME, level)) {
    codecOk = setupCodec() && writeReg(REG_VOLUME, level);
    if (codecOk) LOG_I("sound: codec set up again");
    else LOG_E("sound: the codec does not answer, no sound this time");
    report();
  }
  rounds = count;
  xTaskNotifyGive(player);
}

void command(const CmdArgs &args, Print &out) {
  const long volume = args.toInt(0, base->settings().getInt(VOLUME.key));
  ring(2, volume);
  if (player == nullptr) out.println("no sound: I2S or its task did not start at boot");
  else if (!codecOk) out.println("no sound: the codec does not answer");
  else out.printf("beep at %ld %%\r\n", volume);
}

}  // namespace

bool Sound::begin(EspBase &b) {
  base = &b;
  base->settings().add(VOLUME);
  base->console().addCommand("beep", command, "beep [volume 0-100]");
  base->status().add("sound", "Sound");

  pinMode(PIN_AMP, OUTPUT);
  digitalWrite(PIN_AMP, LOW);
  gpio_sleep_sel_dis((gpio_num_t)PIN_AMP);  // stays off in light sleep too
  i2s.setPins(PIN_BCLK, PIN_LRCK, PIN_DOUT, -1, PIN_MCLK);
  // The codec needs MCLK running while it is set up, and it stays on.
  // The player does not wait for the codec: ring() sets up one that is silent now.
  if (i2s.begin(I2S_MODE_STD, RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
    if (xTaskCreate(play, "sound", 3072, nullptr, 5, &player) != pdPASS) player = nullptr;
    codecOk = setupCodec();
  }
  if (player == nullptr) LOG_E("sound: I2S or its task did not start, alarms only flash");
  else if (!codecOk) LOG_W("sound: the codec does not answer, the next alarm tries again");
  else LOG_I("sound ready");
  report();
  return player != nullptr && codecOk;
}

void Sound::start() { ring(FOREVER, base->settings().getInt(VOLUME.key)); }
void Sound::stop() { rounds = 0; }
void Sound::test() { ring(2, base->settings().getInt(VOLUME.key)); }
