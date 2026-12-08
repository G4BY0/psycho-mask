// ════════════════════════════════════════════════════════════════
//   ██████╗ ███████╗██╗   ██╗ ██████╗██╗  ██╗ ██████╗
//   ██╔══██╗██╔════╝╚██╗ ██╔╝██╔════╝██║  ██║██╔═══██╗
//   ██████╔╝███████╗ ╚████╔╝ ██║     ███████║██║   ██║
//   ██╔═══╝ ╚════██║  ╚██╔╝  ██║     ██╔══██║██║   ██║
//   ██║     ███████║   ██║   ╚██████╗██║  ██║╚██████╔╝
//   ╚═╝     ╚══════╝   ╚═╝    ╚═════╝╚═╝  ╚═╝ ╚═════╝  MASK
//
//   ESP8266 · 2× WS2812B (ojos) · atomizador ultrasónico (humo)
//   LiPo 1S + cargador TP4056 · control por WiFi
// ════════════════════════════════════════════════════════════════

#include <Arduino.h>
#include <ArduinoOTA.h>
#include <LittleFS.h>

#include "app.h"
#include "button.h"
#include "config.h"
#include "settings.h"
#include "web.h"

Eyes eyes;
Mist mist;
Battery battery;
uint32_t rageCount = 0;

namespace {
Button button;
uint32_t dirtyAt = 0;
uint32_t rebootAt = 0;
bool fsOk = false;
}  // namespace

void markDirty() {
  dirtyAt = millis();
  if (dirtyAt == 0) dirtyAt = 1;
}

void requestReboot() {
  rebootAt = millis() + 400;
  if (rebootAt == 0) rebootAt = 1;
}

void triggerRage(uint32_t ms) {
  rageCount++;
  eyes.rage(ms);
  mist.burst(ms);
  Serial.printf("[rage] ¡RAGE #%u! (%u ms)\n", (unsigned)rageCount, (unsigned)ms);
}

static void setupOta() {
  ArduinoOTA.setHostname(HOSTNAME);
  ArduinoOTA.setPassword(OTA_PASSWORD);
  ArduinoOTA.onStart([] {
    mist.setMode(MistMode::Off);
    mist.update(millis());
    LittleFS.end();
    Serial.println(F("[ota] recibiendo firmware…"));
  });
  ArduinoOTA.onEnd([] { Serial.println(F("[ota] listo, reiniciando")); });
  ArduinoOTA.onError([](ota_error_t e) { Serial.printf("[ota] error %u\n", e); });
  ArduinoOTA.begin();
}

void setup() {
  // Primero el atomizador: el pin tiene que quedar en "apagado" cuanto antes.
  mist.begin();

  Serial.begin(115200);
  Serial.println();
  Serial.println(F("=============================================="));
  Serial.println(F("  PSYCHO MASK  ·  fw " FW_VERSION));
  Serial.println(F("=============================================="));

  eyes.begin();
  battery.begin();
  button.begin();

  fsOk = LittleFS.begin();
  if (fsOk) settings::load();
  else Serial.println(F("[fs] no pude montar LittleFS (¿corriste 'pio run -t uploadfs'?)"));

  eyes.playBoot();
  web::begin();
  setupOta();
}

void loop() {
  const uint32_t now = millis();

  web::loop();
  ArduinoOTA.handle();

  battery.update(now);
  eyes.setPowerCap(battery.low() ? EYES_LOWBAT_CAP : 255);
  if (battery.critical() && mist.mode() != MistMode::Off) mist.setMode(MistMode::Off);

  switch (button.poll(now)) {
    case ButtonEvent::Short:
      eyes.nextMode();
      markDirty();
      Serial.printf("[btn] ojos → %s\n", eyeModeName(eyes.mode()));
      break;
    case ButtonEvent::Long:
      triggerRage(RAGE_DEFAULT_MS);
      break;
    default:
      break;
  }

  eyes.update(now);
  mist.update(now);

  if (dirtyAt && now - dirtyAt >= SETTINGS_SAVE_DELAY_MS) {
    dirtyAt = 0;
    if (fsOk) settings::save();
  }

  if (rebootAt && (int32_t)(now - rebootAt) >= 0) {
    if (dirtyAt && fsOk) settings::save();
    mist.setMode(MistMode::Off);
    mist.update(now);
    ESP.restart();
  }
}
