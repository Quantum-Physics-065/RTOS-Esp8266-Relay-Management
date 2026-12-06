/**
 * AetherVolt Dedicated Chunked OTA Updater Firmware (12 to 24 Parts)
 * ------------------------------------------------------------------
 * Standalone ultra-lightweight ESP8266 updater (~280 KB Flash footprint)
 * leaving >740 KB free sketch staging space so any main firmware flashes
 * reliably over Wi-Fi in 12..24 sequential verified parts or single POST.
 */
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <ESP8266WebServer.h>
#include <ESP8266HTTPClient.h>
#include <Updater.h>
#include <ArduinoJson.h>

// Must match main firmware SoftAP / Wi-Fi / Pinout
#define OTA_AP_SSID       "AetherVolt_RTOS_AP"
#define OTA_AP_PASS       "XenOS@123"
#define OTA_STA_SSID      "Asha"
#define OTA_STA_PASS      "1111122418"
#define PIN_BUZZER        15 // D8 GPIO15

ESP8266WebServer http80(80);
ESP8266WebServer http500(500);

static bool g_otaActive = false;
static uint16_t g_expectedParts = 0;
static uint16_t g_receivedParts = 0;
static size_t g_expectedBytes = 0;
static size_t g_writtenBytes = 0;
static bool g_pendingRestart = false;
static unsigned long g_restartAtMs = 0;

static void playBeeps(int count, int onMs, int offMs) {
  pinMode(PIN_BUZZER, OUTPUT);
  for (int i = 0; i < count; i++) {
    digitalWrite(PIN_BUZZER, HIGH);
    delay(onMs);
    digitalWrite(PIN_BUZZER, LOW);
    if (i + 1 < count) delay(offMs);
    ESP.wdtFeed();
  }
}

static void addCors(ESP8266WebServer& srv) {
  srv.sendHeader("Access-Control-Allow-Origin", "*");
  srv.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  srv.sendHeader("Access-Control-Allow-Headers", "Content-Type, X-Part-Index, X-Total-Parts");
  srv.sendHeader("Connection", "close");
}

static void handleStatus(ESP8266WebServer& srv) {
  addCors(srv);
  StaticJsonDocument<320> doc;
  doc["mode"] = "OTA_UPDATER";
  doc["otaReady"] = true;
  doc["otaActive"] = g_otaActive;
  doc["freeSketchSpace"] = ESP.getFreeSketchSpace();
  doc["partsReceived"] = g_receivedParts;
  doc["expectedParts"] = g_expectedParts;
  doc["writtenBytes"] = (uint32_t)g_writtenBytes;
  doc["expectedBytes"] = (uint32_t)g_expectedBytes;
  doc["freeHeap"] = ESP.getFreeHeap();
  doc["wifiConnected"] = (WiFi.status() == WL_CONNECTED);
  String out;
  serializeJson(doc, out);
  srv.send(200, "application/json", out);
}

static void handleChunkStart(ESP8266WebServer& srv) {
  addCors(srv);
  StaticJsonDocument<256> req;
  if (srv.hasArg("plain")) {
    deserializeJson(req, srv.arg("plain"));
  }
  uint16_t totalParts = req["totalParts"] | 16;
  size_t totalBytes = req["totalBytes"] | 0;
  uint32_t maxSpace = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
  if (totalBytes == 0 || totalBytes > maxSpace) {
    totalBytes = maxSpace;
  }
  if (Update.isRunning()) {
    Update.end(false);
  }
  WiFiUDP::stopAll();
  ESP.wdtFeed();
  if (!Update.begin(totalBytes)) {
    playBeeps(2, 450, 200);
    String err = Update.getErrorString();
    srv.send(500, "application/json", String("{\"ok\":false,\"error\":\"") + err + "\"}");
    return;
  }
  g_otaActive = true;
  g_expectedParts = totalParts;
  g_receivedParts = 0;
  g_expectedBytes = totalBytes;
  g_writtenBytes = 0;
  srv.send(200, "application/json", String("{\"ok\":true,\"maxSpace\":") + maxSpace + "}");
}

static void handleChunkPartFinish(ESP8266WebServer& srv) {
  addCors(srv);
  if (!g_otaActive) {
    srv.send(400, "application/json", "{\"ok\":false,\"error\":\"Call /api/ota/start first\"}");
    return;
  }
  if (Update.hasError()) {
    g_otaActive = false;
    Update.end(false);
    playBeeps(2, 450, 200);
    srv.send(500, "application/json", String("{\"ok\":false,\"error\":\"") + Update.getErrorString() + "\"}");
    return;
  }
  g_receivedParts++;
  StaticJsonDocument<192> resp;
  resp["ok"] = true;
  resp["partsReceived"] = g_receivedParts;
  resp["expectedParts"] = g_expectedParts;
  resp["writtenBytes"] = (uint32_t)g_writtenBytes;
  String out;
  serializeJson(resp, out);
  srv.send(200, "application/json", out);
}

static void handleChunkPartUpload(ESP8266WebServer& srv) {
  HTTPUpload& up = srv.upload();
  if (!g_otaActive) return;
  if (up.status == UPLOAD_FILE_WRITE && up.currentSize > 0) {
    if (Update.write(up.buf, up.currentSize) != up.currentSize) {
      Update.printError(Serial);
    } else {
      g_writtenBytes += up.currentSize;
    }
    ESP.wdtFeed();
    yield();
  }
}

static void handleChunkFinish(ESP8266WebServer& srv) {
  addCors(srv);
  if (!g_otaActive || g_writtenBytes == 0) {
    playBeeps(2, 450, 200);
    srv.send(400, "application/json", "{\"ok\":false,\"error\":\"No firmware bytes staged\"}");
    return;
  }
  bool ok = Update.end(true);
  g_otaActive = false;
  if (!ok || Update.hasError()) {
    playBeeps(2, 450, 200);
    srv.send(500, "application/json", String("{\"ok\":false,\"error\":\"") + Update.getErrorString() + "\"}");
    return;
  }
  srv.send(200, "application/json", "{\"ok\":true,\"message\":\"Chunked OTA Verified (3 Beeps OK)! Booting new firmware...\"}");
  playBeeps(3, 110, 90);
  g_pendingRestart = true;
  g_restartAtMs = millis() + 300;
}

static void handleSingleUploadFinish(ESP8266WebServer& srv) {
  addCors(srv);
  if (Update.hasError() || g_writtenBytes == 0) {
    if (Update.isRunning()) Update.end(false);
    g_otaActive = false;
    playBeeps(2, 450, 200);
    srv.send(500, "application/json", String("{\"ok\":false,\"error\":\"") + Update.getErrorString() + "\"}");
    return;
  }
  g_otaActive = false;
  srv.send(200, "application/json", "{\"success\":true,\"message\":\"OTA Firmware Updated (3 beeps OK)! Rebooting...\"}");
  playBeeps(3, 110, 90);
  g_pendingRestart = true;
  g_restartAtMs = millis() + 300;
}

static void handleSingleUploadStream(ESP8266WebServer& srv) {
  HTTPUpload& up = srv.upload();
  if (up.status == UPLOAD_FILE_START) {
    g_writtenBytes = 0;
    if (Update.isRunning()) Update.end(false);
    WiFiUDP::stopAll();
    uint32_t maxSpace = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
    g_otaActive = Update.begin(maxSpace);
  } else if (up.status == UPLOAD_FILE_WRITE && g_otaActive) {
    if (Update.write(up.buf, up.currentSize) == up.currentSize) {
      g_writtenBytes += up.currentSize;
    }
    ESP.wdtFeed();
    yield();
  } else if (up.status == UPLOAD_FILE_END && g_otaActive) {
    Update.end(true);
  } else if (up.status == UPLOAD_FILE_ABORTED) {
    if (Update.isRunning()) Update.end(false);
    g_otaActive = false;
    g_writtenBytes = 0;
  }
}

static void registerRoutes(ESP8266WebServer& srv) {
  srv.on("/api/ota/status", HTTP_OPTIONS, [&srv]() { addCors(srv); srv.send(204); });
  srv.on("/api/ota/start",  HTTP_OPTIONS, [&srv]() { addCors(srv); srv.send(204); });
  srv.on("/api/ota/part",   HTTP_OPTIONS, [&srv]() { addCors(srv); srv.send(204); });
  srv.on("/api/ota/finish", HTTP_OPTIONS, [&srv]() { addCors(srv); srv.send(204); });
  srv.on("/api/ota",        HTTP_OPTIONS, [&srv]() { addCors(srv); srv.send(204); });
  srv.on("/api/status",     HTTP_GET, [&srv]() { handleStatus(srv); });
  srv.on("/api/ping",       HTTP_GET, [&srv]() { handleStatus(srv); });
  srv.on("/api/ota/status", HTTP_GET, [&srv]() { handleStatus(srv); });
  srv.on("/api/ota/start",  HTTP_POST, [&srv]() { handleChunkStart(srv); });
  srv.on("/api/ota/part",   HTTP_POST,
    [&srv]() { handleChunkPartFinish(srv); },
    [&srv]() { handleChunkPartUpload(srv); });
  srv.on("/api/ota/finish", HTTP_POST, [&srv]() { handleChunkFinish(srv); });
  srv.on("/api/ota",        HTTP_POST,
    [&srv]() { handleSingleUploadFinish(srv); },
    [&srv]() { handleSingleUploadStream(srv); });
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);

  WiFi.mode(WIFI_AP_STA);
  WiFi.setSleepMode(WIFI_NONE_SLEEP);
  WiFi.softAPConfig(IPAddress(192,168,4,1), IPAddress(192,168,4,1), IPAddress(255,255,255,0));
  WiFi.softAP(OTA_AP_SSID, OTA_AP_PASS);
  if (strlen(OTA_STA_SSID) > 0) {
    WiFi.begin(OTA_STA_SSID, OTA_STA_PASS);
  }

  registerRoutes(http80);
  registerRoutes(http500);
  http80.begin();
  http500.begin();
  Serial.printf("[OTA-UPDATER] Dedicated 12-24 Part OTA Firmware ready (FreeSketchSpace=%u B)\n",
    (unsigned)ESP.getFreeSketchSpace());
  playBeeps(2, 90, 90);
}

void loop() {
  http80.handleClient();
  http500.handleClient();
  if (g_pendingRestart && (long)(millis() - g_restartAtMs) >= 0) {
    delay(50);
    ESP.restart();
  }
  ESP.wdtFeed();
  yield();
}
