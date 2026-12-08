#pragma once
#include <Arduino.h>
#include "config.h"

enum class MistMode : uint8_t { Off = 0, On, Pulse, Count };

const char* mistModeName(MistMode m);
bool mistModeFromName(const char* name, MistMode& out);

// Controlador del atomizador ultrasónico (el "humo" que sale por la boca).
// Incluye corte de seguridad: nunca queda encendido más de MIST_MAX_ON_MS seguidos,
// así un tanque vacío no quema la pastilla piezoeléctrica.
class Mist {
 public:
  void begin();
  void update(uint32_t now);

  void setMode(MistMode m);
  void setPulse(uint32_t onMs, uint32_t offMs);
  void burst(uint32_t ms);

  MistMode mode() const { return mode_; }
  bool output() const { return out_; }
  bool autoOff() const { return autoOff_; }
  bool coolingDown(uint32_t now) const { return cooldownUntil_ && (int32_t)(cooldownUntil_ - now) > 0; }
  uint32_t onFor(uint32_t now) const { return out_ ? now - onSince_ : 0; }
  uint32_t pulseOn() const { return pulseOn_; }
  uint32_t pulseOff() const { return pulseOff_; }
  uint32_t safetyTrips() const { return safetyTrips_; }

 private:
  void drive(bool on, uint32_t now);
  void writePin(bool active);
  void serviceButton(uint32_t now);

  MistMode mode_ = MistMode::Off;
  uint32_t modeStart_ = 0;
  uint32_t pulseOn_ = MIST_DEFAULT_PULSE_ON;
  uint32_t pulseOff_ = MIST_DEFAULT_PULSE_OFF;
  uint32_t burstUntil_ = 0;
  uint32_t cooldownUntil_ = 0;
  uint32_t onSince_ = 0;
  uint32_t safetyTrips_ = 0;
  bool out_ = false;
  bool autoOff_ = false;

  // modo BUTTON
  uint8_t pressesPending_ = 0;
  bool pressing_ = false;
  uint32_t pressEdgeAt_ = 0;
};
