#include "battery.h"

namespace {
// Curva aproximada de descarga de una LiPo 1S en reposo.
struct Point { float v; uint8_t pct; };
const Point kCurve[] = {
    {3.30f, 0},  {3.45f, 5},  {3.55f, 10}, {3.65f, 20}, {3.70f, 30}, {3.75f, 40},
    {3.80f, 50}, {3.85f, 60}, {3.92f, 70}, {4.00f, 80}, {4.10f, 90}, {4.20f, 100},
};
constexpr size_t kPoints = sizeof(kCurve) / sizeof(kCurve[0]);
}  // namespace

void Battery::begin() {
  if (!enabled()) return;
  voltage_ = analogRead(PIN_BATTERY) / 1023.0f * BATTERY_FULL_SCALE_V;
  percent_ = toPercent(voltage_);
}

void Battery::update(uint32_t now) {
  // analogRead seguido interfiere con el WiFi del ESP8266: 1 lectura por segundo alcanza.
  if (!enabled() || now - lastRead_ < 1000) return;
  lastRead_ = now;

  float v = analogRead(PIN_BATTERY) / 1023.0f * BATTERY_FULL_SCALE_V;
  voltage_ = voltage_ * 0.8f + v * 0.2f;  // filtro EMA
  percent_ = toPercent(voltage_);

  if (!low_ && voltage_ < BATTERY_LOW_V) low_ = true;
  else if (low_ && voltage_ > BATTERY_LOW_V + 0.10f) low_ = false;
}

uint8_t Battery::toPercent(float v) {
  if (v <= kCurve[0].v) return 0;
  if (v >= kCurve[kPoints - 1].v) return 100;
  for (size_t i = 1; i < kPoints; i++) {
    if (v < kCurve[i].v) {
      const Point& a = kCurve[i - 1];
      const Point& b = kCurve[i];
      return a.pct + (uint8_t)((v - a.v) / (b.v - a.v) * (b.pct - a.pct));
    }
  }
  return 100;
}
