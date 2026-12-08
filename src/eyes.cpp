#include "eyes.h"
#include <math.h>

namespace {

const char* const kModeNames[] = {
    "off", "solid", "breathe", "blink", "flicker",
    "heartbeat", "strobe", "rainbow", "siren", "glitch",
};
static_assert(sizeof(kModeNames) / sizeof(kModeNames[0]) == (size_t)EyeMode::Count,
              "kModeNames out of sync with EyeMode");

constexpr uint32_t kRageColor = 0xFF1400;
constexpr uint32_t kBootMs = 1600;

inline float frand(float lo, float hi) { return lo + (hi - lo) * (random(10001) / 10000.0f); }
inline bool due(uint32_t now, uint32_t at) { return (int32_t)(now - at) >= 0; }
inline uint32_t complement(uint32_t c) { return (~c) & 0xFFFFFF; }

}  // namespace

const char* eyeModeName(EyeMode m) {
  uint8_t i = (uint8_t)m;
  return i < (uint8_t)EyeMode::Count ? kModeNames[i] : "off";
}

bool eyeModeFromName(const char* name, EyeMode& out) {
  if (!name) return false;
  for (uint8_t i = 0; i < (uint8_t)EyeMode::Count; i++) {
    if (strcasecmp(name, kModeNames[i]) == 0) {
      out = (EyeMode)i;
      return true;
    }
  }
  return false;
}

void Eyes::begin() {
  strip_.begin();
  strip_.clear();
  strip_.show();
  randomSeed(ESP.getChipId() ^ micros());
}

void Eyes::setMode(EyeMode m) {
  if (m >= EyeMode::Count) m = EyeMode::Off;
  mode_ = m;
  modeStart_ = millis();
  nextBlink_ = modeStart_ + 800;
  glitchNext_ = modeStart_ + 300;
}

void Eyes::nextMode() {
  uint8_t i = (uint8_t)mode_ + 1;
  if (i >= (uint8_t)EyeMode::Count) i = 1;  // salteamos "off" al ciclar con el botón
  setMode((EyeMode)i);
}

void Eyes::playBoot() {
  booting_ = true;
  bootStart_ = millis();
}

void Eyes::rage(uint32_t durationMs) {
  rageUntil_ = millis() + durationMs;
  if (rageUntil_ == 0) rageUntil_ = 1;
}

void Eyes::update(uint32_t now) {
  if (now - lastFrame_ < 1000 / EYES_FPS) return;
  lastFrame_ = now;
  render(now);
}

float Eyes::periodFromSpeed(float slowMs, float fastMs) const {
  float s = (speed_ - 1) / 99.0f;  // 0..1
  return slowMs + (fastMs - slowMs) * s;
}

void Eyes::render(uint32_t now) {
  uint32_t col[EYES_COUNT];
  float lv[EYES_COUNT];
  for (uint8_t i = 0; i < EYES_COUNT; i++) {
    col[i] = color_;
    lv[i] = 1.0f;
  }

  if (booting_) {
    uint32_t t = now - bootStart_;
    if (t >= kBootMs) {
      booting_ = false;
    } else {
      renderBoot(t, lv);
    }
  }

  if (!booting_) {
    if (raging(now)) {
      renderRage(now, col, lv);
    } else {
      rageUntil_ = 0;
      renderMode(now, now - modeStart_, col, lv);
    }
  }

  for (uint8_t i = 0; i < EYES_COUNT; i++) writePixel(i, col[i], lv[i]);
  strip_.show();
}

// Arranque tipo tubo fluorescente: parpadeos irregulares que se estabilizan.
void Eyes::renderBoot(uint32_t t, float* lv) {
  float p = t / (float)kBootMs;  // 0..1
  for (uint8_t i = 0; i < EYES_COUNT; i++) {
    bool on = frand(0, 1) < (0.15f + p * p);
    lv[i] = on ? (0.3f + 0.7f * p) : 0.0f;
  }
}

// RAGE: rojo furioso, desincronizado, con fogonazos blancos.
void Eyes::renderRage(uint32_t now, uint32_t* col, float* lv) {
  for (uint8_t i = 0; i < EYES_COUNT; i++) {
    if (due(now, flickNext_[i])) {
      flickTarget_[i] = frand(0.45f, 1.0f);
      flickNext_[i] = now + random(15, 45);
    }
    flickCur_[i] += (flickTarget_[i] - flickCur_[i]) * 0.6f;
    col[i] = random(100) < 4 ? 0xFFFFFF : kRageColor;
    lv[i] = flickCur_[i];
  }
}

void Eyes::renderMode(uint32_t now, uint32_t t, uint32_t* col, float* lv) {
  switch (mode_) {
    case EyeMode::Off:
      for (uint8_t i = 0; i < EYES_COUNT; i++) lv[i] = 0;
      break;

    case EyeMode::Solid:
      break;

    case EyeMode::Breathe: {
      float period = periodFromSpeed(6000, 700);
      float v = 0.5f - 0.5f * cosf(2.0f * PI * fmodf(t, period) / period);
      for (uint8_t i = 0; i < EYES_COUNT; i++) lv[i] = 0.06f + 0.94f * v;
      break;
    }

    case EyeMode::Blink: {
      if (due(now, nextBlink_)) {
        blinkStart_ = now;
        float base = periodFromSpeed(7000, 1500);
        // 1 de cada 5 veces, doble parpadeo
        nextBlink_ = now + (random(5) == 0 ? 280 : (uint32_t)(base * frand(0.6f, 1.4f)));
      }
      float x = (now - blinkStart_) / 170.0f;
      float v = 1.0f;
      if (x < 0.4f) v = 1.0f - x / 0.4f;
      else if (x < 0.55f) v = 0.0f;
      else if (x < 1.0f) v = (x - 0.55f) / 0.45f;
      for (uint8_t i = 0; i < EYES_COUNT; i++) lv[i] = v;
      break;
    }

    case EyeMode::Flicker: {
      float maxGap = periodFromSpeed(220, 40);
      for (uint8_t i = 0; i < EYES_COUNT; i++) {
        if (due(now, flickNext_[i])) {
          flickTarget_[i] = random(100) < 6 ? frand(0.1f, 0.3f) : frand(0.55f, 1.0f);
          flickNext_[i] = now + random((long)(maxGap * 0.3f), (long)maxGap + 1);
        }
        flickCur_[i] += (flickTarget_[i] - flickCur_[i]) * 0.35f;
        lv[i] = flickCur_[i];
      }
      break;
    }

    case EyeMode::Heartbeat: {
      float period = periodFromSpeed(1700, 550);
      float ph = fmodf(t, period);
      auto beat = [](float x) { return x < 0 ? 0.0f : expf(-x / 90.0f); };
      float v = beat(ph) + 0.7f * beat(ph - 220.0f);
      v = constrain(v, 0.06f, 1.0f);
      for (uint8_t i = 0; i < EYES_COUNT; i++) lv[i] = v;
      break;
    }

    case EyeMode::Strobe: {
      float period = periodFromSpeed(500, 70);
      float v = fmodf(t, period) < period * 0.3f ? 1.0f : 0.0f;
      for (uint8_t i = 0; i < EYES_COUNT; i++) lv[i] = v;
      break;
    }

    case EyeMode::Rainbow: {
      float period = periodFromSpeed(12000, 1200);
      uint16_t hue = (uint16_t)(fmodf(t, period) / period * 65535.0f);
      for (uint8_t i = 0; i < EYES_COUNT; i++) {
        col[i] = Adafruit_NeoPixel::ColorHSV(hue + i * 21845, 255, 255);
      }
      break;
    }

    case EyeMode::Siren: {
      // Ojo izquierdo: doble flash del color elegido; derecho: doble flash del complementario.
      float period = periodFromSpeed(1400, 350);
      float ph = fmodf(t, period) / period;
      for (uint8_t i = 0; i < EYES_COUNT; i++) {
        float local = ph - (i % 2) * 0.5f;
        bool on = (local >= 0.0f && local < 0.1f) || (local >= 0.17f && local < 0.27f);
        lv[i] = on ? 1.0f : 0.0f;
        if (i % 2) col[i] = complement(color_);
      }
      break;
    }

    case EyeMode::Glitch: {
      if (due(now, glitchNext_)) {
        glitchUntil_ = now + random(25, 110);
        glitchKind_ = random(4);
        glitchEye_ = random(EYES_COUNT + 1);  // == EYES_COUNT → ambos
        glitchColor_ = Adafruit_NeoPixel::ColorHSV(random(65536), 255, 255);
        glitchNext_ = now + (uint32_t)(periodFromSpeed(2500, 250) * frand(0.3f, 1.7f));
      }
      if (!due(now, glitchUntil_)) {
        for (uint8_t i = 0; i < EYES_COUNT; i++) {
          if (glitchEye_ != EYES_COUNT && glitchEye_ != i) continue;
          switch (glitchKind_) {
            case 0: lv[i] = 0; break;
            case 1: col[i] = 0xFFFFFF; break;
            case 2: col[i] = glitchColor_; break;
            default: col[i] = complement(color_); break;
          }
        }
      }
      break;
    }

    default:
      break;
  }
}

void Eyes::writePixel(uint8_t i, uint32_t rgb, float level) {
  level = constrain(level, 0.0f, 1.0f);
  float scale = level * (brightness_ / 255.0f) * (cap_ / 255.0f);
  if (raging(millis())) scale = level * (cap_ / 255.0f);  // la furia ignora el dimmer
  uint8_t r = Adafruit_NeoPixel::gamma8((uint8_t)(((rgb >> 16) & 0xFF) * scale));
  uint8_t g = Adafruit_NeoPixel::gamma8((uint8_t)(((rgb >> 8) & 0xFF) * scale));
  uint8_t b = Adafruit_NeoPixel::gamma8((uint8_t)((rgb & 0xFF) * scale));
  strip_.setPixelColor(i, r, g, b);
}
