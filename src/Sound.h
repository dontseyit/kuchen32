// The alarm sound: ES8311 codec and the on-board amplifier and speaker.
// Adds the "beep" console command and the "Alarm volume" setting of the portal.
#pragma once

#include <EspBase.h>

namespace Sound {

// Call once, after base.begin() and Wire.begin(). false when the codec does not answer;
// each alarm then tries it again. The Device tab shows the state ("Sound").
bool begin(espbase::EspBase &base);
// Loop task only (the codec shares the I2C bus). Beeps until stop(); neither blocks.
void start();
void stop();
// Two rounds of the alarm at the set volume.
void test();

}  // namespace Sound
