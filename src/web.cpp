#include "web.h"

#include <ArduinoJson.h>
#include <DNSServer.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <LittleFS.h>

#include "app.h"
#include "util.h"

namespace web {
namespace {

ESP8266WebServer server(80);
DNSServer dns;
const IPAddress kApIp(192, 168, 4, 1);
const IPAddress kApMask(255, 255, 255, 0);

// ── helpers ─────────────────────────────────────────────────────

void sendJson(JsonDocument& doc, int code = 200) {
  String out;
  serializeJson(doc, out);
  server.sendHeader(F("Cache-Control"), F("no-store"));
  server.send(code, F("application/json"), out);
}

void sendError(int code, const __FlashStringHelper* msg) {
  JsonDocument doc;
  doc["error"] = msg;
  sendJson(doc, code);
}

bool readBody(JsonDocument& doc) {
  if (!server.hasArg(F("plain"))) {
    sendError(400, F("body JSON requerido"));
    return false;
  }
  if (deserializeJson(doc, server.arg(F("plain")))) {
    sendError(400, F("JSON inválido"));
    return false;
  }
  return true;
}

void fillState(JsonDocument& d) {
  uint32_t now = millis();
  d["fw"] = FW_VERSION;

  JsonObject e = d["eyes"].to<JsonObject>();
  e["mode"] = eyeModeName(eyes.mode());
  e["color"] = hexColor(eyes.color());
  e["brightness"] = eyes.brightness();
  e["speed"] = eyes.speed();
  e["raging"] = eyes.raging(now);

  JsonObject m = d["mist"].to<JsonObject>();
  m["mode"] = mistModeName(mist.mode());
  m["on"] = mist.output();
  m["onFor"] = mist.onFor(now);
  m["pulseOn"] = mist.pulseOn();
  m["pulseOff"] = mist.pulseOff();
  m["maxOn"] = MIST_MAX_ON_MS;
  m["autoOff"] = mist.autoOff();
  m["cooldown"] = mist.coolingDown(now);
  m["safetyTrips"] = mist.safetyTrips();

  JsonObject b = d["battery"].to<JsonObject>();
  b["enabled"] = battery.enabled();
  if (battery.enabled()) {
    b["voltage"] = serialized(String(battery.voltage(), 2));
    b["percent"] = battery.percent();
    b["low"] = battery.low();
  }

  JsonObject s = d["sys"].to<JsonObject>();
  s["uptime"] = now / 1000;
  s["heap"] = ESP.getFreeHeap();
  s["clients"] = WiFi.softAPgetStationNum();
  s["rage"] = rageCount;
  s["chip"] = String(ESP.getChipId(), HEX);
  if (WiFi.status() == WL_CONNECTED) {
    s["ip"] = WiFi.localIP().toString();
    s["rssi"] = WiFi.RSSI();
  } else {
    s["ip"] = WiFi.softAPIP().toString();
  }

  JsonArray modes = d["modes"].to<JsonArray>();
  for (uint8_t i = 0; i < (uint8_t)EyeMode::Count; i++) modes.add(eyeModeName((EyeMode)i));
}

void replyState() {
  JsonDocument d;
  fillState(d);
  sendJson(d);
}

// ── API ─────────────────────────────────────────────────────────

void handleEyes() {
  JsonDocument in;
  if (!readBody(in)) return;

  if (in["mode"].is<const char*>()) {
    EyeMode m;
    if (!eyeModeFromName(in["mode"], m)) return sendError(400, F("modo de ojos desconocido"));
    eyes.setMode(m);
  }
  if (in["color"].is<const char*>()) {
    uint32_t c;
    if (!parseHexColor(in["color"], c)) return sendError(400, F("color inválido, usá #rrggbb"));
    eyes.setColor(c);
  }
  if (in["brightness"].is<int>()) eyes.setBrightness(constrain(in["brightness"].as<int>(), 0, 255));
  if (in["speed"].is<int>()) eyes.setSpeed(constrain(in["speed"].as<int>(), 1, 100));

  markDirty();
  replyState();
}

void handleMist() {
  JsonDocument in;
  if (!readBody(in)) return;

  if (in["pulseOn"].is<int>() || in["pulseOff"].is<int>()) {
    mist.setPulse(in["pulseOn"] | (int)mist.pulseOn(), in["pulseOff"] | (int)mist.pulseOff());
    markDirty();
  }
  if (in["mode"].is<const char*>()) {
    MistMode m;
    if (!mistModeFromName(in["mode"], m)) return sendError(400, F("modo de humo desconocido"));
    mist.setMode(m);
  }
  if (in["burst"].is<int>()) mist.burst(in["burst"].as<int>());

  replyState();
}

void handleRage() {
  uint32_t ms = RAGE_DEFAULT_MS;
  if (server.hasArg(F("plain"))) {
    JsonDocument in;
    if (!deserializeJson(in, server.arg(F("plain")))) ms = in["ms"] | RAGE_DEFAULT_MS;
  }
  triggerRage(constrain(ms, (uint32_t)500, (uint32_t)RAGE_MAX_MS));
  replyState();
}

void handleReboot() {
  JsonDocument d;
  d["ok"] = true;
  sendJson(d);
  requestReboot();
}

// ── archivos estáticos + portal cautivo ─────────────────────────

const char* contentType(const String& path) {
  if (path.endsWith(".html")) return "text/html; charset=utf-8";
  if (path.endsWith(".css")) return "text/css";
  if (path.endsWith(".js")) return "application/javascript";
  if (path.endsWith(".svg")) return "image/svg+xml";
  if (path.endsWith(".png")) return "image/png";
  if (path.endsWith(".webp")) return "image/webp";
  if (path.endsWith(".ico")) return "image/x-icon";
  if (path.endsWith(".json")) return "application/json";
  return "application/octet-stream";
}

bool serveFile(String path) {
  if (path.endsWith("/")) path += "index.html";
  if (path == SETTINGS_PATH) return false;
  String type = contentType(path);
  String gz = path + ".gz";
  if (LittleFS.exists(gz)) path = gz;
  else if (!LittleFS.exists(path)) return false;

  File f = LittleFS.open(path, "r");
  if (!f) return false;
  bool isHtml = type.startsWith("text/html");
  server.sendHeader(F("Cache-Control"), isHtml ? F("no-cache") : F("max-age=86400"));
  server.streamFile(f, type);
  f.close();
  return true;
}

bool isOurHost(const String& host) {
  if (host.length() == 0) return true;
  if (host == F(HOSTNAME ".local")) return true;
  IPAddress ip;
  return ip.fromString(host);
}

void handleNotFound() {
  // Portal cautivo: cualquier dominio que no sea el nuestro → redirigir a la UI.
  if (!isOurHost(server.hostHeader())) {
    server.sendHeader(F("Location"), String(F("http://")) + kApIp.toString() + "/", true);
    server.send(302, F("text/plain"), "");
    return;
  }
  if (serveFile(server.uri())) return;
  server.send(404, F("text/plain"), F("404 - aca no hay nada, bandido"));
}

void setupWifi() {
  WiFi.persistent(false);
  WiFi.hostname(HOSTNAME);
  bool sta = strlen(WIFI_STA_SSID) > 0;
  WiFi.mode(sta ? WIFI_AP_STA : WIFI_AP);
  WiFi.softAPConfig(kApIp, kApIp, kApMask);
  WiFi.softAP(AP_SSID, AP_PASSWORD, AP_CHANNEL);
  Serial.printf("[wifi] AP \"%s\" en %s\n", AP_SSID, WiFi.softAPIP().toString().c_str());
  if (sta) {
    WiFi.begin(WIFI_STA_SSID, WIFI_STA_PASSWORD);
    Serial.printf("[wifi] conectando a \"%s\"…\n", WIFI_STA_SSID);
  }
}

}  // namespace

void begin() {
  setupWifi();

  dns.setErrorReplyCode(DNSReplyCode::NoError);
  dns.start(53, "*", kApIp);

  if (MDNS.begin(HOSTNAME)) MDNS.addService("http", "tcp", 80);

  server.on(F("/api/state"), HTTP_GET, replyState);
  server.on(F("/api/eyes"), HTTP_POST, handleEyes);
  server.on(F("/api/mist"), HTTP_POST, handleMist);
  server.on(F("/api/rage"), HTTP_POST, handleRage);
  server.on(F("/api/reboot"), HTTP_POST, handleReboot);
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println(F("[web] servidor listo → http://" HOSTNAME ".local"));
}

void loop() {
  dns.processNextRequest();
  server.handleClient();
  MDNS.update();
}

}  // namespace web
