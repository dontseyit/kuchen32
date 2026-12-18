// What the apps need from the hardware set up in main.cpp.
#pragma once

namespace Board {

int batteryPercent();  // -1 = no battery connected, or no answer from the power chip
bool charging();
int batteryMillivolts();

}  // namespace Board
