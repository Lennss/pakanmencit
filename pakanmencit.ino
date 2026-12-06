/*
  Pakan Mencit Otomatis - Auger Feeder
  ESP8266 (NodeMCU / Wemos D1 mini) + servo continuous 360 derajat

  Wiring:
    Servo sinyal  -> D5 (GPIO14)
    Servo VCC     -> 5V eksternal (>= 1A), JANGAN dari pin 3V3
    Servo GND     -> GND eksternal + GND ESP8266 (wajib disatukan)
    Tombol FLASH  -> GPIO0 (bawaan board): tekan = 1 porsi, tekan saat jalan = stop
    LED bawaan    -> GPIO2, menyala saat auger berputar

  Web: sambung ke WiFi "Pakan-Mencit-XXXX" (sandi: pakan1234) lalu buka 192.168.4.1
       atau setelah WiFi lab diatur: http://pakan.local / IP yang tampil di Serial.
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <DNSServer.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <Servo.h>
#include <time.h>
#include <sys/time.h>
#include "index_html.h"

#define SERVO_PIN 13
#define BTN_PIN 0
#define LED_PIN 2
#define MAX_SCHED 8
#define LOG_SIZE 40
#define AP_PASS "pakan1234"
#define MDNS_NAME "pakan"
#define FW_VERSION "1.1.0"

enum Source : uint8_t { SRC_WEB = 0, SRC_SCHED = 1, SRC_BUTTON = 2, SRC_CALIB = 3 };
enum Result : uint8_t { RES_OK = 0, RES_STOPPED = 1, RES_LIMIT = 2, RES_BUSY = 3 };

struct Schedule {
  bool en;
  uint8_t h, m, portions, days;  // days: bit0 = Minggu ... bit6 = Sabtu
};

struct Config {
  char devName[32];
  char ssid[33];
  char pass[65];
  int tzMin;
  uint16_t portionMs;
  uint8_t speed;      // 10..100 %
  int8_t dir;         // 1 atau -1
  uint16_t stopUs;    // titik diam servo
  bool antiJam;
  uint16_t jamFwdMs;
  uint16_t jamRevMs;
  float gpp;          // gram per porsi
  float hopperCap;
  float lowStock;
  uint8_t maxPortions;
  uint16_t dailyMax;  // 0 = tanpa batas
  bool paused;
  uint8_t nSch;
  Schedule sch[MAX_SCHED];
} cfg;

struct State {
  float stock;
  float today;
  float total;
  int yday;
  int year;
  time_t lastFeed;
  long lastSchedMin;
} st;

struct LogEntry {
  time_t t;
  uint32_t up;
  uint8_t src;
  uint8_t req;
  uint8_t res;
  float done;
};

LogEntry logBuf[LOG_SIZE];
uint8_t logHead = 0, logCount = 0;

struct Feed {
  bool active;
  bool jog;
  bool reversing;
  int8_t jogDir;
  uint8_t src;
  uint8_t req;
  uint32_t targetMs;
  uint32_t fwdDone;
  uint32_t phaseStart;
} fd;

uint8_t queuedPortions = 0;
uint32_t detachAt = 0;

ESP8266WebServer server(80);
DNSServer dns;
Servo servo;
char apName[32];

// ---------------- Waktu ----------------

bool timeValid() { return time(nullptr) > 1700000000; }

void applyTimezone() {
  int m = cfg.tzMin;
  char sign = m >= 0 ? '-' : '+';  // POSIX: tanda dibalik
  int a = abs(m);
  char tz[40];
  snprintf(tz, sizeof(tz), "<UTC%c%02d%02d>%c%02d:%02d", m >= 0 ? '+' : '-', a / 60, a % 60, sign, a / 60, a % 60);
  configTime(tz, "pool.ntp.org", "time.google.com", "id.pool.ntp.org");
}

// ---------------- Penyimpanan ----------------

void defaultConfig() {
  memset(&cfg, 0, sizeof(cfg));
  strcpy(cfg.devName, "Rak Mencit A");
  cfg.tzMin = 420;
  cfg.portionMs = 1500;
  cfg.speed = 100;
  cfg.dir = 1;
  cfg.stopUs = 1500;
  cfg.antiJam = true;
  cfg.jamFwdMs = 1200;
  cfg.jamRevMs = 250;
  cfg.gpp = 2.0f;
  cfg.hopperCap = 250;
  cfg.lowStock = 40;
  cfg.maxPortions = 10;
  cfg.dailyMax = 30;
  cfg.nSch = 2;
  cfg.sch[0] = {true, 7, 0, 3, 0x7F};
  cfg.sch[1] = {true, 17, 0, 3, 0x7F};
}

void saveConfig() {
  JsonDocument d;
  d["devName"] = cfg.devName;
  d["ssid"] = cfg.ssid;
  d["pass"] = cfg.pass;
  d["tzMin"] = cfg.tzMin;
  d["portionMs"] = cfg.portionMs;
  d["speed"] = cfg.speed;
  d["dir"] = cfg.dir;
  d["stopUs"] = cfg.stopUs;
  d["antiJam"] = cfg.antiJam;
  d["jamFwdMs"] = cfg.jamFwdMs;
  d["jamRevMs"] = cfg.jamRevMs;
  d["gpp"] = cfg.gpp;
  d["hopperCap"] = cfg.hopperCap;
  d["lowStock"] = cfg.lowStock;
  d["maxPortions"] = cfg.maxPortions;
  d["dailyMax"] = cfg.dailyMax;
  d["paused"] = cfg.paused;
  JsonArray a = d["sch"].to<JsonArray>();
  for (uint8_t i = 0; i < cfg.nSch; i++) {
    JsonObject o = a.add<JsonObject>();
    o["en"] = cfg.sch[i].en;
    o["h"] = cfg.sch[i].h;
    o["m"] = cfg.sch[i].m;
    o["p"] = cfg.sch[i].portions;
    o["d"] = cfg.sch[i].days;
  }
  File f = LittleFS.open("/config.json", "w");
  if (f) {
    serializeJson(d, f);
    f.close();
  }
}

void parseSchedules(JsonArrayConst a) {
  cfg.nSch = 0;
  for (JsonObjectConst o : a) {
    if (cfg.nSch >= MAX_SCHED) break;
    Schedule &s = cfg.sch[cfg.nSch++];
    s.en = o["en"] | true;
    s.h = constrain((int)(o["h"] | 0), 0, 23);
    s.m = constrain((int)(o["m"] | 0), 0, 59);
    s.portions = constrain((int)(o["p"] | 1), 1, (int)cfg.maxPortions);
    s.days = (int)(o["d"] | 0x7F) & 0x7F;
  }
}

// Terapkan field yang ada di dokumen JSON (dipakai saat load & update dari web)
void applyConfigJson(JsonDocument &d) {
  if (d["devName"].is<const char *>()) strlcpy(cfg.devName, d["devName"], sizeof(cfg.devName));
  if (d["tzMin"].is<int>()) cfg.tzMin = constrain(d["tzMin"].as<int>(), -720, 840);
  if (d["portionMs"].is<int>()) cfg.portionMs = constrain(d["portionMs"].as<int>(), 200, 20000);
  if (d["speed"].is<int>()) cfg.speed = constrain(d["speed"].as<int>(), 10, 100);
  if (d["dir"].is<int>()) cfg.dir = d["dir"].as<int>() < 0 ? -1 : 1;
  if (d["stopUs"].is<int>()) cfg.stopUs = constrain(d["stopUs"].as<int>(), 1300, 1700);
  if (d["antiJam"].is<bool>()) cfg.antiJam = d["antiJam"];
  if (d["jamFwdMs"].is<int>()) cfg.jamFwdMs = constrain(d["jamFwdMs"].as<int>(), 300, 10000);
  if (d["jamRevMs"].is<int>()) cfg.jamRevMs = constrain(d["jamRevMs"].as<int>(), 50, 2000);
  if (d["gpp"].is<float>()) cfg.gpp = constrain(d["gpp"].as<float>(), 0.05f, 100.0f);
  if (d["hopperCap"].is<float>()) cfg.hopperCap = constrain(d["hopperCap"].as<float>(), 10.0f, 10000.0f);
  if (d["lowStock"].is<float>()) cfg.lowStock = constrain(d["lowStock"].as<float>(), 0.0f, 10000.0f);
  if (d["maxPortions"].is<int>()) cfg.maxPortions = constrain(d["maxPortions"].as<int>(), 1, 50);
  if (d["dailyMax"].is<int>()) cfg.dailyMax = constrain(d["dailyMax"].as<int>(), 0, 1000);
  if (d["paused"].is<bool>()) cfg.paused = d["paused"];
  if (d["sch"].is<JsonArrayConst>()) parseSchedules(d["sch"].as<JsonArrayConst>());
}

void loadConfig() {
  defaultConfig();
  File f = LittleFS.open("/config.json", "r");
  if (!f) return;
  JsonDocument d;
  if (deserializeJson(d, f) == DeserializationError::Ok) {
    if (d["ssid"].is<const char *>()) strlcpy(cfg.ssid, d["ssid"], sizeof(cfg.ssid));
    if (d["pass"].is<const char *>()) strlcpy(cfg.pass, d["pass"], sizeof(cfg.pass));
    applyConfigJson(d);
  }
  f.close();
}

void saveState() {
  File f = LittleFS.open("/state.bin", "w");
  if (f) {
    f.write((const uint8_t *)&st, sizeof(st));
    f.close();
  }
}

void loadState() {
  memset(&st, 0, sizeof(st));
  st.stock = cfg.hopperCap;
  st.yday = -1;
  File f = LittleFS.open("/state.bin", "r");
  if (f && f.size() == sizeof(st)) f.read((uint8_t *)&st, sizeof(st));
  if (f) f.close();
}

void saveLog() {
  File f = LittleFS.open("/log.bin", "w");
  if (!f) return;
  f.write(&logHead, 1);
  f.write(&logCount, 1);
  f.write((const uint8_t *)logBuf, sizeof(logBuf));
  f.close();
}

void loadLog() {
  File f = LittleFS.open("/log.bin", "r");
  if (!f) return;
  if (f.size() == 2 + sizeof(logBuf)) {
    f.read(&logHead, 1);
    f.read(&logCount, 1);
    f.read((uint8_t *)logBuf, sizeof(logBuf));
    if (logHead >= LOG_SIZE || logCount > LOG_SIZE) logHead = logCount = 0;
  }
  f.close();
}

void addLog(uint8_t src, uint8_t req, float done, uint8_t res) {
  LogEntry &e = logBuf[logHead];
  e.t = timeValid() ? time(nullptr) : 0;
  e.up = millis() / 1000;
  e.src = src;
  e.req = req;
  e.done = done;
  e.res = res;
  logHead = (logHead + 1) % LOG_SIZE;
  if (logCount < LOG_SIZE) logCount++;
  saveLog();
}

// ---------------- Motor / auger ----------------

void motorRun(int d) {
  if (!servo.attached()) servo.attach(SERVO_PIN, 500, 2500);
  int us = cfg.stopUs + d * cfg.dir * (int)cfg.speed * 5;
  servo.writeMicroseconds(us);
  digitalWrite(LED_PIN, LOW);
  detachAt = 0;
}

void motorStop() {
  if (servo.attached()) servo.writeMicroseconds(cfg.stopUs);
  detachAt = millis() + 300;  // lepas sinyal agar servo tidak "merayap"
  if (!detachAt) detachAt = 1;
  digitalWrite(LED_PIN, HIGH);
}

void checkDayRollover() {
  if (!timeValid()) return;
  time_t now = time(nullptr);
  struct tm *t = localtime(&now);
  if (t->tm_yday != st.yday || t->tm_year != st.year) {
    st.yday = t->tm_yday;
    st.year = t->tm_year;
    st.today = 0;
    saveState();
  }
}

// 0 = ok, 1 = sibuk, 2 = batas harian, 3 = tidak valid
int startFeed(int portions, uint8_t src) {
  if (portions < 1 || portions > cfg.maxPortions) return 3;
  if (fd.active) {
    if (src == SRC_SCHED) {
      queuedPortions = min(255, queuedPortions + portions);
      return 0;
    }
    return 1;
  }
  checkDayRollover();
  if (src != SRC_CALIB && cfg.dailyMax > 0 && st.today + portions > cfg.dailyMax + 0.01f) {
    addLog(src, portions, 0, RES_LIMIT);
    return 2;
  }
  memset(&fd, 0, sizeof(fd));
  fd.active = true;
  fd.src = src;
  fd.req = portions;
  fd.jogDir = 1;
  fd.targetMs = (uint32_t)portions * cfg.portionMs;
  fd.phaseStart = millis();
  motorRun(1);
  return 0;
}

void startJog(int dir, uint32_t ms) {
  memset(&fd, 0, sizeof(fd));
  fd.active = true;
  fd.jog = true;
  fd.jogDir = dir < 0 ? -1 : 1;
  fd.targetMs = ms;
  fd.phaseStart = millis();
  motorRun(fd.jogDir);
}

uint32_t feedProgressMs() {
  if (!fd.active) return 0;
  return fd.fwdDone + (fd.reversing ? 0 : millis() - fd.phaseStart);
}

void finishFeed(uint8_t res) {
  if (!fd.active) return;
  uint32_t doneMs = min(feedProgressMs(), fd.targetMs);
  motorStop();
  if (!fd.jog) {
    float done = (float)doneMs / cfg.portionMs;
    if (fd.src != SRC_CALIB) {
      st.today += done;
      st.total += done;
    }
    st.stock = max(0.0f, st.stock - done * cfg.gpp);
    st.lastFeed = timeValid() ? time(nullptr) : 0;
    saveState();
    addLog(fd.src, fd.req, done, res);
  }
  fd.active = false;
}

void feedTick() {
  uint32_t now = millis();
  if (!fd.active) {
    if (detachAt && (int32_t)(now - detachAt) >= 0) {
      servo.detach();
      detachAt = 0;
    }
    if (queuedPortions && !detachAt) {
      int p = min((int)queuedPortions, (int)cfg.maxPortions);
      queuedPortions = 0;
      startFeed(p, SRC_SCHED);
    }
    return;
  }
  uint32_t el = now - fd.phaseStart;
  if (fd.reversing) {
    if (el >= cfg.jamRevMs) {
      fd.reversing = false;
      fd.phaseStart = now;
      motorRun(fd.jogDir);
    }
    return;
  }
  if (fd.fwdDone + el >= fd.targetMs) {
    fd.fwdDone = fd.targetMs;
    fd.phaseStart = now;
    finishFeed(RES_OK);
    return;
  }
  if (cfg.antiJam && !fd.jog && el >= cfg.jamFwdMs) {
    fd.fwdDone += el;
    fd.reversing = true;
    fd.phaseStart = now;
    motorRun(-1);
  }
}

// ---------------- Jadwal ----------------

void scheduleTick() {
  static uint32_t lastCheck = 0;
  if (millis() - lastCheck < 1000) return;
  lastCheck = millis();
  if (!timeValid()) return;
  checkDayRollover();
  time_t now = time(nullptr);
  long minuteKey = now / 60;
  if (minuteKey <= st.lastSchedMin) return;
  struct tm *t = localtime(&now);
  bool fired = false;
  if (!cfg.paused) {
    for (uint8_t i = 0; i < cfg.nSch; i++) {
      Schedule &s = cfg.sch[i];
      if (s.en && s.h == t->tm_hour && s.m == t->tm_min && (s.days & (1 << t->tm_wday))) {
        startFeed(s.portions, SRC_SCHED);
        fired = true;
      }
    }
  }
  st.lastSchedMin = minuteKey;
  if (fired) saveState();  // cegah pakan ganda kalau restart di menit yang sama
}

// detik sampai jadwal berikutnya, -1 bila tidak ada
long nextFeed(int &idx) {
  idx = -1;
  if (!timeValid() || cfg.paused) return -1;
  time_t now = time(nullptr);
  struct tm t = *localtime(&now);
  long nowSec = t.tm_hour * 3600L + t.tm_min * 60 + t.tm_sec;
  long best = -1;
  for (int day = 0; day < 8; day++) {
    int wd = (t.tm_wday + day) % 7;
    for (uint8_t i = 0; i < cfg.nSch; i++) {
      Schedule &s = cfg.sch[i];
      if (!s.en || !(s.days & (1 << wd))) continue;
      long diff = day * 86400L + s.h * 3600L + s.m * 60 - nowSec;
      if (diff <= 0) continue;
      if (best < 0 || diff < best) {
        best = diff;
        idx = i;
      }
    }
    if (best >= 0) break;
  }
  return best;
}

// ---------------- Tombol fisik ----------------

void buttonTick() {
  static bool last = HIGH;
  static uint32_t changedAt = 0;
  static bool handled = false;
  bool v = digitalRead(BTN_PIN);
  if (v != last) {
    last = v;
    changedAt = millis();
    handled = false;
  }
  if (v == LOW && !handled && millis() - changedAt > 50) {
    handled = true;
    if (fd.active) finishFeed(RES_STOPPED);
    else startFeed(1, SRC_BUTTON);
  }
}

// ---------------- WiFi ----------------

void wifiTick() {
  static bool trying = false, wasConnected = false;
  static uint32_t tryStart = 0, nextTry = 0;
  if (!cfg.ssid[0]) return;
  uint32_t now = millis();
  if (WiFi.status() == WL_CONNECTED) {
    trying = false;
    if (!wasConnected) {
      wasConnected = true;
      Serial.printf("WiFi tersambung: %s  IP: %s\n", cfg.ssid, WiFi.localIP().toString().c_str());
      MDNS.notifyAPChange();
    }
    return;
  }
  wasConnected = false;
  if (trying) {
    // Percobaan sambung STA mengganggu klien AP, jadi dibatasi 20 dtk lalu jeda 3 menit
    if (now - tryStart > 20000) {
      WiFi.disconnect(false);
      trying = false;
      nextTry = now + 180000;
    }
  } else if ((int32_t)(now - nextTry) >= 0) {
    WiFi.begin(cfg.ssid, cfg.pass);
    trying = true;
    tryStart = now;
  }
}

// ---------------- Web API ----------------

void sendJson(JsonDocument &d, int code = 200) {
  String s;
  serializeJson(d, s);
  server.send(code, "application/json", s);
}

void sendError(int code, const char *msg) {
  JsonDocument d;
  d["error"] = msg;
  sendJson(d, code);
}

void sendOk() { server.send(200, "application/json", "{\"ok\":true}"); }

bool readBody(JsonDocument &d) {
  if (deserializeJson(d, server.arg("plain")) != DeserializationError::Ok) {
    sendError(400, "Data JSON tidak valid");
    return false;
  }
  return true;
}

void handleStatus() {
  JsonDocument d;
  d["name"] = cfg.devName;
  d["fw"] = FW_VERSION;
  d["time"] = (uint32_t)time(nullptr);
  d["timeValid"] = timeValid();
  d["tzMin"] = cfg.tzMin;
  d["uptime"] = millis() / 1000;
  d["heap"] = ESP.getFreeHeap();
  JsonObject f = d["feed"].to<JsonObject>();
  f["active"] = fd.active;
  if (fd.active) {
    f["jog"] = fd.jog;
    f["src"] = fd.src;
    f["req"] = fd.req;
    f["progress"] = fd.targetMs ? (float)feedProgressMs() / fd.targetMs : 0;
    f["reversing"] = fd.reversing;
    f["dir"] = fd.jogDir;  // 1 maju, -1 mundur (dipakai animasi 3D)
  }
  d["queued"] = queuedPortions;
  d["today"] = st.today;
  d["total"] = st.total;
  d["last"] = (uint32_t)st.lastFeed;
  d["stock"] = st.stock;
  d["cap"] = cfg.hopperCap;
  d["low"] = cfg.lowStock;
  d["gpp"] = cfg.gpp;
  d["dailyMax"] = cfg.dailyMax;
  d["maxPortions"] = cfg.maxPortions;
  d["paused"] = cfg.paused;
  int idx;
  long nx = nextFeed(idx);
  if (nx >= 0) {
    JsonObject n = d["next"].to<JsonObject>();
    n["in"] = nx;
    n["h"] = cfg.sch[idx].h;
    n["m"] = cfg.sch[idx].m;
    n["p"] = cfg.sch[idx].portions;
  }
  JsonObject w = d["wifi"].to<JsonObject>();
  bool sta = WiFi.status() == WL_CONNECTED;
  w["sta"] = sta;
  w["ssid"] = cfg.ssid;
  if (sta) {
    w["ip"] = WiFi.localIP().toString();
    w["rssi"] = WiFi.RSSI();
  }
  w["ap"] = apName;
  w["apIp"] = WiFi.softAPIP().toString();
  sendJson(d);
}

void handleGetConfig() {
  JsonDocument d;
  d["devName"] = cfg.devName;
  d["ssid"] = cfg.ssid;
  d["tzMin"] = cfg.tzMin;
  d["portionMs"] = cfg.portionMs;
  d["speed"] = cfg.speed;
  d["dir"] = cfg.dir;
  d["stopUs"] = cfg.stopUs;
  d["antiJam"] = cfg.antiJam;
  d["jamFwdMs"] = cfg.jamFwdMs;
  d["jamRevMs"] = cfg.jamRevMs;
  d["gpp"] = cfg.gpp;
  d["hopperCap"] = cfg.hopperCap;
  d["lowStock"] = cfg.lowStock;
  d["maxPortions"] = cfg.maxPortions;
  d["dailyMax"] = cfg.dailyMax;
  d["paused"] = cfg.paused;
  JsonArray a = d["sch"].to<JsonArray>();
  for (uint8_t i = 0; i < cfg.nSch; i++) {
    JsonObject o = a.add<JsonObject>();
    o["en"] = cfg.sch[i].en;
    o["h"] = cfg.sch[i].h;
    o["m"] = cfg.sch[i].m;
    o["p"] = cfg.sch[i].portions;
    o["d"] = cfg.sch[i].days;
  }
  sendJson(d);
}

void handlePostConfig() {
  JsonDocument d;
  if (!readBody(d)) return;
  int oldTz = cfg.tzMin;
  applyConfigJson(d);
  saveConfig();
  if (cfg.tzMin != oldTz) applyTimezone();
  handleGetConfig();
}

void handleFeed() {
  JsonDocument d;
  if (!readBody(d)) return;
  int p = d["portions"] | 1;
  bool calib = d["calib"] | false;
  int r = startFeed(p, calib ? SRC_CALIB : SRC_WEB);
  if (r == 0) return sendOk();
  if (r == 1) return sendError(409, "Auger sedang berputar. Tunggu selesai atau tekan Hentikan.");
  if (r == 2) return sendError(403, "Batas porsi harian tercapai. Naikkan batas di Pengaturan bila memang perlu.");
  sendError(400, "Jumlah porsi di luar batas yang diizinkan.");
}

void handleJog() {
  JsonDocument d;
  if (!readBody(d)) return;
  if (fd.active) return sendError(409, "Auger sedang berputar.");
  int ms = constrain((int)(d["ms"] | 1000), 100, 10000);
  startJog(d["dir"] | 1, ms);
  sendOk();
}

void handleStop() {
  queuedPortions = 0;
  finishFeed(RES_STOPPED);
  sendOk();
}

void handleRefill() {
  JsonDocument d;
  deserializeJson(d, server.arg("plain"));
  float g = d["grams"].is<float>() ? d["grams"].as<float>() : cfg.hopperCap;
  st.stock = constrain(g, 0.0f, 100000.0f);
  saveState();
  sendOk();
}

void handleTime() {
  JsonDocument d;
  if (!readBody(d)) return;
  uint32_t e = d["epoch"] | 0;
  if (e < 1700000000UL) return sendError(400, "Waktu tidak valid");
  struct timeval tv = {(time_t)e, 0};
  settimeofday(&tv, nullptr);
  st.lastSchedMin = max(st.lastSchedMin, (long)(e / 60) - 1);
  checkDayRollover();
  sendOk();
}

const char *srcName(uint8_t s) {
  switch (s) {
    case SRC_WEB: return "web";
    case SRC_SCHED: return "jadwal";
    case SRC_BUTTON: return "tombol";
    default: return "kalibrasi";
  }
}

const char *resName(uint8_t r) {
  switch (r) {
    case RES_OK: return "selesai";
    case RES_STOPPED: return "dihentikan";
    case RES_LIMIT: return "ditolak (batas harian)";
    default: return "ditolak";
  }
}

void handleLog() {
  JsonDocument d;
  JsonArray a = d.to<JsonArray>();
  for (uint8_t i = 0; i < logCount; i++) {
    LogEntry &e = logBuf[(logHead + LOG_SIZE - 1 - i) % LOG_SIZE];
    JsonObject o = a.add<JsonObject>();
    o["t"] = (uint32_t)e.t;
    o["up"] = e.up;
    o["src"] = e.src;
    o["req"] = e.req;
    o["done"] = e.done;
    o["res"] = e.res;
  }
  sendJson(d);
}

void handleLogCsv() {
  String s = "waktu,sumber,porsi_diminta,porsi_keluar,gram_perkiraan,hasil\n";
  for (uint8_t i = 0; i < logCount; i++) {
    LogEntry &e = logBuf[(logHead + LOG_SIZE - 1 - i) % LOG_SIZE];
    char tb[24] = "tidak diketahui";
    if (e.t) {
      struct tm *t = localtime(&e.t);
      strftime(tb, sizeof(tb), "%Y-%m-%d %H:%M:%S", t);
    }
    char line[128];
    snprintf(line, sizeof(line), "%s,%s,%u,%.2f,%.1f,%s\n", tb, srcName(e.src), e.req, e.done, e.done * cfg.gpp, resName(e.res));
    s += line;
  }
  server.sendHeader("Content-Disposition", "attachment; filename=\"riwayat-pakan.csv\"");
  server.send(200, "text/csv", s);
}

void handleLogClear() {
  logHead = logCount = 0;
  saveLog();
  sendOk();
}

void handleResetCounters() {
  st.today = 0;
  st.total = 0;
  saveState();
  sendOk();
}

void handleScan() {
  int n = WiFi.scanComplete();
  JsonDocument d;
  if (n == WIFI_SCAN_FAILED) {
    WiFi.scanNetworks(true);
    d["scanning"] = true;
  } else if (n == WIFI_SCAN_RUNNING) {
    d["scanning"] = true;
  } else {
    JsonArray a = d["nets"].to<JsonArray>();
    for (int i = 0; i < n && i < 20; i++) {
      JsonObject o = a.add<JsonObject>();
      o["ssid"] = WiFi.SSID(i);
      o["rssi"] = WiFi.RSSI(i);
      o["open"] = WiFi.encryptionType(i) == ENC_TYPE_NONE;
    }
    WiFi.scanDelete();
  }
  sendJson(d);
}

void handleWifi() {
  JsonDocument d;
  if (!readBody(d)) return;
  strlcpy(cfg.ssid, d["ssid"] | "", sizeof(cfg.ssid));
  strlcpy(cfg.pass, d["pass"] | "", sizeof(cfg.pass));
  saveConfig();
  sendOk();
  delay(300);
  ESP.restart();
}

void handleRestart() {
  sendOk();
  finishFeed(RES_STOPPED);
  delay(300);
  ESP.restart();
}

void handleNotFound() {
  // Captive portal: arahkan semua alamat lain ke dashboard
  if (server.uri().startsWith("/api/")) return sendError(404, "Endpoint tidak ada");
  server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
  server.send(302, "text/plain", "");
}

void setupWeb() {
  server.on("/", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-cache");
    server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
  });
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/config", HTTP_GET, handleGetConfig);
  server.on("/api/config", HTTP_POST, handlePostConfig);
  server.on("/api/feed", HTTP_POST, handleFeed);
  server.on("/api/jog", HTTP_POST, handleJog);
  server.on("/api/stop", HTTP_POST, handleStop);
  server.on("/api/refill", HTTP_POST, handleRefill);
  server.on("/api/time", HTTP_POST, handleTime);
  server.on("/api/log", HTTP_GET, handleLog);
  server.on("/api/log.csv", HTTP_GET, handleLogCsv);
  server.on("/api/log/clear", HTTP_POST, handleLogClear);
  server.on("/api/counters/reset", HTTP_POST, handleResetCounters);
  server.on("/api/scan", HTTP_GET, handleScan);
  server.on("/api/wifi", HTTP_POST, handleWifi);
  server.on("/api/restart", HTTP_POST, handleRestart);
  server.onNotFound(handleNotFound);
  server.begin();
}

// ---------------- Setup / loop ----------------

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  pinMode(BTN_PIN, INPUT_PULLUP);
  Serial.begin(115200);
  delay(100);
  Serial.println("\n\nPakan Mencit " FW_VERSION);

  if (!LittleFS.begin()) {
    Serial.println("Format LittleFS...");
    LittleFS.format();
    LittleFS.begin();
  }
  loadConfig();
  loadState();
  loadLog();
  applyTimezone();

  snprintf(apName, sizeof(apName), "Pakan-Mencit-%04X", (unsigned)(ESP.getChipId() & 0xFFFF));
  WiFi.persistent(false);
  WiFi.setAutoReconnect(false);
  WiFi.mode(WIFI_AP_STA);
  WiFi.hostname(MDNS_NAME);
  WiFi.softAP(apName, AP_PASS);
  dns.setErrorReplyCode(DNSReplyCode::NoError);
  dns.start(53, "*", WiFi.softAPIP());
  Serial.printf("AP: %s (sandi %s)  IP: %s\n", apName, AP_PASS, WiFi.softAPIP().toString().c_str());

  MDNS.begin(MDNS_NAME);
  MDNS.addService("http", "tcp", 80);
  setupWeb();
}

void loop() {
  dns.processNextRequest();
  server.handleClient();
  MDNS.update();
  wifiTick();
  feedTick();
  buttonTick();
  scheduleTick();
}
