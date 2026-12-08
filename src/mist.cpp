#include "mist.h"

namespace {
const char* const kMistNames[] = {"off", "on", "pulse"};
static_assert(sizeof(kMistNames) / sizeof(kMistNames[0]) == (size_t)MistMode::Count,
              "kMistNames out of sync with MistMode");
inline bool due(uint32_t now, uint32_t at) { return (int32_t)(now - at) >= 0; }
}  // namespace

const char* mistModeName(MistMode m) {
  uint8_t i = (uint8_t)m;
  return i < (uint8_t)MistMode::Count ? kMistNames[i] : "off";
}

bool mistModeFromName(const char* name, MistMode& out) {
  if (!name) return false;
  for (uint8_t i = 0; i < (uint8_t)MistMode::Count; i++) {
    if (strcasecmp(name, kMistNames[i]) == 0) {
      out = (MistMode)i;
      return true;
    }
  }
  return false;
}

void Mist::begin() {
  writePin(false);
  pinMode(PIN_MIST, OUTPUT);
  writePin(false);
}

void Mist::writePin(bool active) {
  digitalWrite(PIN_MIST, (active == (bool)MIST_ACTIVE_HIGH) ? HIGH : LOW);
}

void Mist::setMode(MistMode m) {
  if (m >= MistMode::Count) m = MistMode::Off;
  mode_ = m;
  modeStart_ = millis();
  autoOff_ = false;
  if (m == MistMode::Off) burstUntil_ = 0;
}

void Mist::setPulse(uint32_t onMs, uint32_t offMs) {
  pulseOn_ = constrain(onMs, (uint32_t)MIST_PULSE_MIN_MS, (uint32_t)MIST_PULSE_MAX_MS);
  pulseOff_ = constrain(offMs, (uint32_t)MIST_PULSE_MIN_MS, (uint32_t)MIST_PULSE_MAX_MS);
  if (pulseOn_ > MIST_MAX_ON_MS) pulseOn_ = MIST_MAX_ON_MS;
}

void Mist::burst(uint32_t ms) {
  ms = constrain(ms, (uint32_t)MIST_PULSE_MIN_MS, (uint32_t)MIST_MAX_ON_MS);
  burstUntil_ = millis() + ms;
  if (burstUntil_ == 0) burstUntil_ = 1;
  autoOff_ = false;
}

void Mist::update(uint32_t now) {
  bool want = false;

  if (burstUntil_ && !due(now, burstUntil_)) {
    want = true;
  } else {
    burstUntil_ = 0;
    switch (mode_) {
      case MistMode::On:
        want = true;
        break;
      case MistMode::Pulse: {
        uint32_t cycle = pulseOn_ + pulseOff_;
        want = ((now - modeStart_) % cycle) < pulseOn_;
        break;
      }
      default:
        want = false;
        break;
    }
  }

  if (coolingDown(now)) want = false;
  else cooldownUntil_ = 0;

  // Corte de seguridad
  if (out_ && want && now - onSince_ >= MIST_MAX_ON_MS) {
    want = false;
    burstUntil_ = 0;
    cooldownUntil_ = now + MIST_COOLDOWN_MS;
    if (cooldownUntil_ == 0) cooldownUntil_ = 1;
    safetyTrips_++;
    if (mode_ == MistMode::On) {
      mode_ = MistMode::Off;
      autoOff_ = true;
    }
  }

  drive(want, now);
#if MIST_DRIVE_MODE == MIST_DRIVE_BUTTON
  serviceButton(now);
#endif
}

void Mist::drive(bool on, uint32_t now) {
  if (on == out_) return;
#if MIST_DRIVE_MODE == MIST_DRIVE_BUTTON
  // No encolamos un cambio nuevo hasta terminar de "apretar" el anterior.
  if (pressesPending_ || pressing_) return;
  pressesPending_ = on ? MIST_BUTTON_PRESSES_ON : MIST_BUTTON_PRESSES_OFF;
#else
  writePin(on);
#endif
  out_ = on;
  if (on) onSince_ = now;
}

void Mist::serviceButton(uint32_t now) {
  if (pressing_) {
    if (due(now, pressEdgeAt_)) {
      writePin(false);
      pressing_ = false;
      pressEdgeAt_ = now + MIST_BUTTON_GAP_MS;
      if (pressesPending_) pressesPending_--;
    }
  } else if (pressesPending_ && due(now, pressEdgeAt_)) {
    writePin(true);
    pressing_ = true;
    pressEdgeAt_ = now + MIST_BUTTON_PULSE_MS;
  }
}
