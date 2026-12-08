#pragma once
#include <Arduino.h>
#include "config.h"

// Lectura de la LiPo 1S por A0 (opcional, ver BATTERY_SENSE_ENABLED).
class Battery {
 public:
  void begin();
  void update(uint32_t now);

  bool enabled() const { return BATTERY_SENSE_ENABLED; }
  float voltage() const { return voltage_; }
  uint8_t percent() const { return percent_; }
  bool low() const { return low_; }
  bool critical() const { return enabled() && voltage_ > 1.0f && voltage_ < BATTERY_CUTOFF_V; }

 private:
  static uint8_t toPercent(float v);
  uint32_t lastRead_ = 0;
  float voltage_ = 0;
  uint8_t percent_ = 0;
  bool low_ = false;
};
