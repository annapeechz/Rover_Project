#pragma once
// XB4Status.h - TeamXB4 dashboard data that v25's /mis/status does not carry (2026-12-08).
//   /x4/status -> {"up":ms,"cmdL":..,"cmdR":..,"outL":..,"outR":..,"heap":kB,"log":[[seq,ms,"text"],...]}
//   cmd = what the mission asked for, out = what went to the rover after the GentleDrive ramps.
// Log lines say "Zone N" (TeamXB4 zones 1-4: leg 1 = 1, legs 2-3 = 2, leg 4 before the I pole = 3, from the pole = 4).
// System Log: written on the BOX (the phone can be off): state / leg changes, message changes (at most one
// message-only entry per 3 s, so live numbers in a message cannot flood it), rover link, log file start/stop.
// update() runs in loop(); the JSON is built there and handed to the web task under a mutex.
#include <Arduino.h>
#include <ESPAsyncWebServer.h>

class XB4Status {
public:
  static constexpr uint8_t kN = 40, kLen = 96;

  void begin(AsyncWebServer* server) {
    _mtx = xSemaphoreCreateMutex();
    add("Box started (TeamXB4, mission v25)");
    if (!server) return;
    server->on("/x4/status", HTTP_GET, [this](AsyncWebServerRequest* q) {
      String j;
      if (xSemaphoreTake(_mtx, pdMS_TO_TICKS(50)) == pdTRUE) { j = _json; xSemaphoreGive(_mtx); }
      AsyncWebServerResponse* r = q->beginResponse(200, "application/json", j.length() ? j : String("{}"));
      r->addHeader("Cache-Control", "no-store");
      q->send(r);
    });
  }

  // loop(): st/leg/msg from the mission, the two wheel pairs, rover link, log recording + file name
  void update(uint8_t st, const char* stName, uint8_t leg, uint8_t zone, const char* msg, float cmdL, float cmdR, float outL, float outR,
              bool roverOk, float volt, bool logOn, const char* logFile) {
    const uint32_t now = millis();
    if (st != _st || leg != _leg || zone != _zone) {
      _zone = zone;
      snprintf(_t, sizeof _t, "Zone %u | %s%s%s", (unsigned)zone, stName, msg && *msg ? " - " : "", msg ? msg : "");
      add(_t); _st = st; _leg = leg; strlcpy(_msg, msg ? msg : "", sizeof _msg); _msgMs = now;
    } else if (msg && *msg && strncmp(msg, _msg, sizeof _msg - 1) != 0 && now - _msgMs >= 3000) {
      add(msg); strlcpy(_msg, msg, sizeof _msg); _msgMs = now;
    }
    if (roverOk != _rover) { _rover = roverOk; snprintf(_t, sizeof _t, roverOk ? "Rover link OK (%.2f V)" : "Rover link LOST", volt); add(_t); }
    if (logOn != _logOn) { _logOn = logOn; snprintf(_t, sizeof _t, logOn ? "Log recording %s" : "Log saved", logFile ? logFile : ""); add(_t); }
    if (now - _pubMs < 250) return;
    _pubMs = now;
    String j; j.reserve(400 + _count * 60);
    j += "{\"up\":"; j += now;
    j += ",\"cmdL\":"; j += String(cmdL, 2); j += ",\"cmdR\":"; j += String(cmdR, 2);
    j += ",\"outL\":"; j += String(outL, 2); j += ",\"outR\":"; j += String(outR, 2);
    j += ",\"heap\":"; j += (unsigned)(ESP.getFreeHeap() / 1024);
    j += ",\"log\":[";
    const uint8_t start = (_head + kN - _count) % kN;
    for (uint8_t i = 0; i < _count; i++) {
      const E& e = _e[(start + i) % kN];
      if (i) j += ',';
      j += '['; j += e.seq; j += ','; j += e.ms; j += ",\"";
      for (const char* c = e.text; *c; ++c) { if (*c == '"' || *c == '\\') j += '\\'; if ((uint8_t)*c >= 0x20) j += *c; }
      j += "\"]";
    }
    j += "]}";
    if (xSemaphoreTake(_mtx, pdMS_TO_TICKS(20)) == pdTRUE) { _json = j; xSemaphoreGive(_mtx); }
  }

  void add(const char* text) {                    // loop() only
    E& e = _e[_head]; e.seq = ++_seq; e.ms = millis(); strlcpy(e.text, text, sizeof e.text);
    _head = (_head + 1) % kN; if (_count < kN) _count++;
    Serial.printf("[XB4] %s\n", text);
  }

private:
  struct E { uint32_t seq, ms; char text[kLen]; };
  E _e[kN] = {};
  uint8_t _head = 0, _count = 0; uint32_t _seq = 0;
  uint8_t _st = 255, _leg = 255, _zone = 255; char _msg[kLen] = ""; uint32_t _msgMs = 0, _pubMs = 0;
  bool _rover = false, _logOn = false; char _t[kLen + 64];
  SemaphoreHandle_t _mtx = nullptr; String _json;
};
