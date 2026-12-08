#pragma once
#include <Arduino.h>
#include "config.h"

enum class ButtonEvent : uint8_t { None, Short, Long };

// Push button to GND with internal pull-up. The long press fires as soon as
// BUTTON_LONG_MS is reached, without waiting for release, so RAGE is instant.
class Button {
 public:
  void begin() {
#if BUTTON_ENABLED
    pinMode(PIN_BUTTON, INPUT_PULLUP);
#endif
  }

  ButtonEvent poll(uint32_t now) {
#if BUTTON_ENABLED
    bool raw = digitalRead(PIN_BUTTON) == LOW;
    if (raw != lastRaw_) {
      lastRaw_ = raw;
      changedAt_ = now;
    }
    if (now - changedAt_ < 30) return ButtonEvent::None;  // debounce

    if (raw && !down_) {
      down_ = true;
      downAt_ = now;
      longFired_ = false;
    } else if (raw && down_ && !longFired_ && now - downAt_ >= BUTTON_LONG_MS) {
      longFired_ = true;
      return ButtonEvent::Long;
    } else if (!raw && down_) {
      down_ = false;
      if (!longFired_) return ButtonEvent::Short;
    }
#endif
    return ButtonEvent::None;
  }

 private:
  bool lastRaw_ = false;
  bool down_ = false;
  bool longFired_ = false;
  uint32_t changedAt_ = 0;
  uint32_t downAt_ = 0;
};
