#pragma once
#include <Arduino.h>

// LittleFS persistence (/settings.json).
// Stores the eye settings and the mist pulse. The mist ALWAYS boots off:
// no surprise smoke when the mask is switched on.
namespace settings {
bool load();
bool save();
}  // namespace settings
