#include "settings.h"
#include <ArduinoJson.h>
#include <LittleFS.h>
#include "app.h"
#include "util.h"

namespace settings {

bool load() {
  File f = LittleFS.open(SETTINGS_PATH, "r");
  if (!f) {
    Serial.println(F("[cfg] sin settings.json, uso valores por defecto"));
    return false;
  }
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, f);
  f.close();
  if (err) {
    Serial.printf("[cfg] settings.json corrupto (%s)\n", err.c_str());
    return false;
  }

  EyeMode m;
  if (eyeModeFromName(doc["eyes"]["mode"] | "", m)) eyes.setMode(m);
  uint32_t c;
  if (parseHexColor(doc["eyes"]["color"] | "", c)) eyes.setColor(c);
  eyes.setBrightness(doc["eyes"]["brightness"] | EYES_DEFAULT_BRIGHT);
  eyes.setSpeed(doc["eyes"]["speed"] | EYES_DEFAULT_SPEED);
  mist.setPulse(doc["mist"]["pulseOn"] | MIST_DEFAULT_PULSE_ON,
                doc["mist"]["pulseOff"] | MIST_DEFAULT_PULSE_OFF);

  Serial.println(F("[cfg] configuración cargada"));
  return true;
}

bool save() {
  JsonDocument doc;
  doc["eyes"]["mode"] = eyeModeName(eyes.mode());
  doc["eyes"]["color"] = hexColor(eyes.color());
  doc["eyes"]["brightness"] = eyes.brightness();
  doc["eyes"]["speed"] = eyes.speed();
  doc["mist"]["pulseOn"] = mist.pulseOn();
  doc["mist"]["pulseOff"] = mist.pulseOff();

  File f = LittleFS.open(SETTINGS_PATH, "w");
  if (!f) {
    Serial.println(F("[cfg] no pude escribir settings.json"));
    return false;
  }
  serializeJson(doc, f);
  f.close();
  Serial.println(F("[cfg] guardado"));
  return true;
}

}  // namespace settings
