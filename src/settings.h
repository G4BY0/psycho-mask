#pragma once
#include <Arduino.h>

// Persistencia en LittleFS (/settings.json).
// Se guardan los ojos y el pulso del humidificador. El humidificador
// SIEMPRE arranca apagado: no queremos humo sorpresa al prender la máscara.
namespace settings {
bool load();
bool save();
}  // namespace settings
