#pragma once
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "config.h"

enum class EyeMode : uint8_t {
  Off = 0,
  Solid,
  Breathe,
  Blink,
  Flicker,
  Heartbeat,
  Strobe,
  Rainbow,
  Siren,
  Glitch,
  Count
};

const char* eyeModeName(EyeMode m);
bool eyeModeFromName(const char* name, EyeMode& out);

// Motor de efectos para los dos WS2812B que hacen de ojos.
// Todo es no bloqueante: update() se llama en cada vuelta del loop.
class Eyes {
 public:
  void begin();
  void update(uint32_t now);

  void setMode(EyeMode m);
  void nextMode();
  void setColor(uint32_t rgb) { color_ = rgb & 0xFFFFFF; }
  void setBrightness(uint8_t b) { brightness_ = b; }
  void setSpeed(uint8_t s) { speed_ = constrain(s, 1, 100); }
  void setPowerCap(uint8_t cap) { cap_ = cap; }

  void playBoot();
  void rage(uint32_t durationMs);
  bool raging(uint32_t now) const { return rageUntil_ && (int32_t)(rageUntil_ - now) > 0; }

  EyeMode mode() const { return mode_; }
  uint32_t color() const { return color_; }
  uint8_t brightness() const { return brightness_; }
  uint8_t speed() const { return speed_; }

 private:
  void render(uint32_t now);
  void renderBoot(uint32_t t, float* lv);
  void renderRage(uint32_t now, uint32_t* col, float* lv);
  void renderMode(uint32_t now, uint32_t t, uint32_t* col, float* lv);
  void writePixel(uint8_t i, uint32_t rgb, float level);
  float periodFromSpeed(float slowMs, float fastMs) const;

  Adafruit_NeoPixel strip_{EYES_COUNT, PIN_EYES, EYES_PIXEL_TYPE};

  EyeMode mode_ = EyeMode::Flicker;
  uint32_t color_ = EYES_DEFAULT_COLOR;
  uint8_t brightness_ = EYES_DEFAULT_BRIGHT;
  uint8_t speed_ = EYES_DEFAULT_SPEED;
  uint8_t cap_ = 255;

  uint32_t lastFrame_ = 0;
  uint32_t modeStart_ = 0;
  uint32_t bootStart_ = 0;
  bool booting_ = false;
  uint32_t rageUntil_ = 0;

  // estado de efectos
  float flickCur_[EYES_COUNT] = {};
  float flickTarget_[EYES_COUNT] = {};
  uint32_t flickNext_[EYES_COUNT] = {};
  uint32_t blinkStart_ = 0;
  uint32_t nextBlink_ = 0;
  uint32_t glitchUntil_ = 0;
  uint32_t glitchNext_ = 0;
  uint8_t glitchKind_ = 0;
  uint8_t glitchEye_ = 0;
  uint32_t glitchColor_ = 0;
};
