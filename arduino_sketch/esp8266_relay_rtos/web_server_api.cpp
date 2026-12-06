#include "web_server_api.h"
#include "state_manager.h"
#include "storage_db.h"
#include "cloud_client.h"
#include "modbus_server.h"
#include "web_assets.h"
#include <ESP8266WiFi.h>
#if ENABLE_OTA_SERVER
#include <Updater.h>
#endif
#include <LittleFS.h>
#include <ArduinoJson.h>

WebServerAPI webServerAPI;
const byte DNS_PORT = 53;

WebServerAPI::WebServerAPI() : _server(HTTP_SERVER_PORT), _otaServer(OTA_PORT), _otaServerRunning(false) {}

void WebServerAPI::begin() {
  IPAddress apIP = WiFi.softAPIP();
  // _dnsServer.setErrorReplyCode(DNSReplyCode::NoError);
  // _dnsServer.start(DNS_PORT, "*", apIP); // DISABLED: Prevents mobile device captive portal popup & heavy webserver load

  setupRoutes();
  _server.begin();
#if ENABLE_OTA_SERVER
  setOtaServerEnabled(stateManager.isOtaPort500Enabled());
#endif
  Serial.printf("[WEB] Web Server listening on http://%s\n", apIP.toString().c_str());
}

void WebServerAPI::setOtaServerEnabled(bool enabled) {
#if ENABLE_OTA_SERVER
  if (enabled && !_otaServerRunning) {
    _otaServer.begin();
    _otaServerRunning = true;
    Serial.printf("[OTA] HTTP OTA Port %d ENABLED by Admin\n", OTA_PORT);
  } else if (!enabled && _otaServerRunning) {
    _otaServer.stop();
    _otaServerRunning = false;
    Serial.printf("[OTA] HTTP OTA Port %d DISABLED by Admin\n", OTA_PORT);
  }
#else
  (void)enabled;
#endif
}

void WebServerAPI::handleClient() {
  // _dnsServer.processNextRequest(); // DISABLED: Captive DNS redirect disabled
  _server.handleClient();
#if ENABLE_OTA_SERVER
  bool wantOta = stateManager.isOtaPort500Enabled();
  if (wantOta != _otaServerRunning) {
    setOtaServerEnabled(wantOta);
  }
  if (_otaServerRunning) {
    _otaServer.handleClient();
  }
#endif
}

void WebServerAPI::setupRoutes() {
  auto sendCORS = [this]() {
    _server.sendHeader("Access-Control-Allow-Origin", "*");
    _server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS, DELETE");
    _server.sendHeader("Access-Control-Allow-Headers", "Content-Type, Authorization");
    _server.send(204);
  };

  _server.on("/api/status", HTTP_OPTIONS, sendCORS);
  _server.on("/api/ping", HTTP_OPTIONS, sendCORS);
  _server.on("/api/config", HTTP_OPTIONS, sendCORS);
  _server.on("/api/settings", HTTP_OPTIONS, sendCORS);
  _server.on("/api/sync_time", HTTP_OPTIONS, sendCORS);
  _server.on("/api/control", HTTP_OPTIONS, sendCORS);
  _server.on("/api/relay/add", HTTP_OPTIONS, sendCORS);
  _server.on("/api/relay/update", HTTP_OPTIONS, sendCORS);
  _server.on("/api/relay/delete", HTTP_OPTIONS, sendCORS);
  _server.on("/api/auth/login", HTTP_OPTIONS, sendCORS);
  _server.on("/api/auth/register", HTTP_OPTIONS, sendCORS);
  _server.on("/api/auth/save_data", HTTP_OPTIONS, sendCORS);
  _server.on("/api/auth/otp", HTTP_OPTIONS, sendCORS);
  _server.on("/api/auth/verify_otp", HTTP_OPTIONS, sendCORS);
  _server.on("/api/ota", HTTP_OPTIONS, sendCORS);
  _server.on("/api/auth/reset_password", HTTP_OPTIONS, sendCORS);
  _server.on("/api/reset-password", HTTP_OPTIONS, sendCORS);
  _server.on("/api/auth/request_grant", HTTP_OPTIONS, sendCORS);
  _server.on("/api/auth/approve_grant", HTTP_OPTIONS, sendCORS);
  _server.on("/api/auth/reject_grant", HTTP_OPTIONS, sendCORS);
  _server.on("/api/analytics", HTTP_OPTIONS, sendCORS);
  _server.on("/api/logs", HTTP_OPTIONS, sendCORS);
  _server.on("/api/modbus", HTTP_OPTIONS, sendCORS);
  _server.on("/api/modbus/write", HTTP_OPTIONS, sendCORS);

  // Main UI route
  _server.on("/", HTTP_GET, std::bind(&WebServerAPI::handleRoot, this));

  // Live Wireless & Activity Logs endpoint
  _server.on("/api/logs", HTTP_GET, [this]() {
    DynamicJsonDocument doc(2048);
    doc["success"] = true;
    doc["uptime"] = stateManager.getUptime();
    doc["freeHeap"] = ESP.getFreeHeap();
    JsonArray arr = doc.createNestedArray("logs");
    int count = stateManager.getSystemLogCount();
    for (int i = 0; i < count; i++) {
      const SystemLogEntry* entry = stateManager.getSystemLog(i);
      if (entry) {
        JsonObject item = arr.createNestedObject();
        item["uptime"] = entry->uptime;
        item["tag"] = entry->tag;
        item["msg"] = entry->msg;
      }
    }
    String out;
    serializeJson(doc, out);
    sendJsonResponse(200, out);
  });

  // Modbus TCP Port 81 Live Register Map & Coil Snapshot + Write Endpoint
  _server.on("/api/modbus", HTTP_GET, [this]() {
    sendJsonResponse(200, modbusServer.getMappingJson());
  });
  _server.on("/api/modbus/write", HTTP_POST, [this]() {
    if (!_server.hasArg("plain")) {
      sendError(400, "Missing Modbus write payload");
      return;
    }
    StaticJsonDocument<256> doc;
    DeserializationError err = deserializeJson(doc, _server.arg("plain"));
    if (err) {
      sendError(400, "Invalid JSON payload");
      return;
    }
    const char* kind = doc["type"] | "reg"; // "coil" or "reg"
    uint16_t addr = (uint16_t)(doc["addr"] | 0);
    int32_t rawVal = doc["value"] | 0;
    String msg;
    bool ok = false;
    if (strcmp(kind, "coil") == 0) {
      ok = modbusServer.writeCoil(addr, rawVal != 0, msg);
    } else {
      uint8_t ex = 0;
      uint16_t uval = (rawVal < 0) ? 0 : (uint16_t)(rawVal & 0xFFFF);
      ok = modbusServer.writeRegister(addr, uval, &ex, msg);
    }
    StaticJsonDocument<256> resp;
    resp["success"] = ok;
    resp["type"] = kind;
    resp["addr"] = addr;
    resp["message"] = msg;
    String out;
    serializeJson(resp, out);
    sendJsonResponse(ok ? 200 : 400, out);
  });

  // Fast Performance Ping & Live RTOS Power/Timer route (compact JSON for 0-stall 4s sync)
  _server.on("/api/ping", HTTP_GET, [this]() {
    StateManager::LivePowerSnapshot snap = stateManager.getLivePowerSnapshot();
    StaticJsonDocument<512> p;
    p["pong"] = true;
    p["rssi"] = WiFi.RSSI();
    p["softApStations"] = WiFi.softAPgetStationNum();
    p["millis"] = millis();
    p["uptimeSeconds"] = stateManager.getUptime();
    p["heap"] = ESP.getFreeHeap();
    p["mode"] = stateManager.getModeString();
    p["relayActive"] = stateManager.isRelayActive();
    p["timeSynced"] = stateManager.isTimeSynced();
    p["onRemainingSec"] = stateManager.getOnRemainingSec();
    p["lockoutRemainingSec"] = stateManager.getLockoutRemainingSec();
    p["extraTimeRemainingSec"] = stateManager.getExtraTimeRemainingSec();
    p["currentEpoch"] = stateManager.getCurrentEpoch();
    p["currentDateStr"] = stateManager.getCurrentDateStr();
    p["dayOfWeek"] = stateManager.getDayOfWeekName();
    p["v"] = serialized(String(snap.voltageV, 1));
    p["a"] = serialized(String(snap.currentA, 2));
    p["w"] = serialized(String(snap.wattsW, 1));
    p["sWh"] = serialized(String(snap.sessionWh, 1));
    p["sKwh"] = serialized(String(snap.sessionKwh, 3));
    p["eV"] = serialized(String(snap.espCoreVolts, 2));
    p["eVin"] = serialized(String(snap.espVinVolts, 2));
    p["eW"] = serialized(String(snap.espWatts, 2));
    const MonthlyAnalytics& anP = storageDB.getAnalytics();
    p["eWh"] = serialized(String(anP.espTotalWh + (anP.espWattSecAcc / 3600.0f), 3));
    p["ota500"] = stateManager.isOtaPort500Enabled();
    p["tOn"] = stateManager.getTotalOnSec();
    p["wifiSta"] = (WiFi.status() == WL_CONNECTED);
    p["ntp"] = stateManager.isNtpVerified();
    p["mbPort"] = MODBUS_TCP_PORT;
    p["sunExt"] = stateManager.isSundayPendingExt();
    p["sunRem"] = stateManager.getPendingSundaySec();
    String out;
    out.reserve(540);
    serializeJson(p, out);
    sendJsonResponse(200, out);
  });

  // Captive Portal detectors - DISABLED: Prevents mobile device port 80 popup on Wi-Fi connect
  // _server.on("/generate_204", HTTP_GET, std::bind(&WebServerAPI::handleCaptivePortal, this));
  // _server.on("/hotspot-detect.html", HTTP_GET, std::bind(&WebServerAPI::handleCaptivePortal, this));
  // _server.on("/ncsi.txt", HTTP_GET, std::bind(&WebServerAPI::handleCaptivePortal, this));

  // REST API routes
  _server.on("/api/status", HTTP_GET, std::bind(&WebServerAPI::handleGetStatus, this));
  _server.on("/api/config", HTTP_POST, std::bind(&WebServerAPI::handlePostConfig, this));
  _server.on("/api/settings", HTTP_POST, std::bind(&WebServerAPI::handlePostConfig, this));
  _server.on("/api/sync_time", HTTP_POST, [this]() {
    if (!_server.hasArg("plain")) {
      sendError(400, "Missing time payload");
      return;
    }
    StaticJsonDocument<256> doc;
    deserializeJson(doc, _server.arg("plain"));
    uint32_t epoch = doc["epoch"] | 0;
    int32_t tzOffsetSec = doc["tzOffsetSec"] | 19800;
    const char* source = doc["source"] | "PHONE_APP";
    if (epoch < 1700000000UL) {
      sendError(400, "Invalid epoch timestamp");
      return;
    }
    stateManager.syncDateTime(epoch, tzOffsetSec, source);
    StaticJsonDocument<384> resp;
    resp["success"] = true;
    resp["timeSynced"] = stateManager.isTimeSynced();
    resp["currentEpoch"] = stateManager.getCurrentEpoch();
    resp["currentDateStr"] = stateManager.getCurrentDateStr();
    resp["dayOfWeek"] = stateManager.getDayOfWeekName();
    resp["mode"] = stateManager.getModeString();
    resp["onRemainingSec"] = stateManager.getOnRemainingSec();
    resp["lockoutRemainingSec"] = stateManager.getLockoutRemainingSec();
    resp["extraTimeRemainingSec"] = stateManager.getExtraTimeRemainingSec();
    String out;
    serializeJson(resp, out);
    sendJsonResponse(200, out);
  });
  _server.on("/api/control", HTTP_POST, std::bind(&WebServerAPI::handlePostControl, this));
  _server.on("/api/relay/add", HTTP_POST, std::bind(&WebServerAPI::handleAddRelay, this));
  _server.on("/api/relay/update", HTTP_POST, std::bind(&WebServerAPI::handleUpdateRelay, this));
  _server.on("/api/relay/delete", HTTP_POST, std::bind(&WebServerAPI::handleDeleteRelay, this));
  _server.on("/api/auth/login", HTTP_POST, std::bind(&WebServerAPI::handleAuthLogin, this));
  _server.on("/api/auth/register", HTTP_POST, std::bind(&WebServerAPI::handleAuthRegister, this));
  _server.on("/api/auth/save_data", HTTP_POST, std::bind(&WebServerAPI::handleAuthRegister, this));
#if ENABLE_OTA_SERVER
  static size_t s_otaBytesWritten = 0;
  static bool s_otaBegan = false;

  auto handleOtaFinish = [this](ESP8266WebServer& srv) {
    stateManager.setOtaInProgress(false);
    srv.sendHeader("Access-Control-Allow-Origin", "*");
    srv.sendHeader("Connection", "close");
    if (!stateManager.isOtaPort500Enabled()) {
      stateManager.soundOtaFailBeeps(false);
      srv.send(403, "application/json", "{\"success\":false,\"message\":\"OTA Port 500 is disabled by Admin\"}");
      return;
    }
    if (!s_otaBegan || s_otaBytesWritten == 0 || Update.hasError()) {
      String errReason = Update.getErrorString();
      errReason.trim();
      if (errReason.length() == 0) {
        errReason = (s_otaBytesWritten == 0) ? "No firmware payload received" : "Firmware verification failed";
      }
      if (Update.isRunning()) {
        Update.end(false);
      }
      char logMsg[96];
      snprintf(logMsg, sizeof(logMsg), "OTA fail (%u B, err=%d): %s",
        (unsigned)s_otaBytesWritten, (int)Update.getError(), errReason.c_str());
      stateManager.addSystemLog("OTA_ERR", logMsg);
      StaticJsonDocument<256> errDoc;
      errDoc["success"] = false;
      errDoc["error"] = String("Wireless OTA failed: ") + errReason + " (" + String((unsigned)s_otaBytesWritten) + " B)";
      errDoc["bytesWritten"] = (uint32_t)s_otaBytesWritten;
      errDoc["freeHeap"] = ESP.getFreeHeap();
      String out;
      serializeJson(errDoc, out);
      srv.send(500, "application/json", out);
      s_otaBegan = false;
      s_otaBytesWritten = 0;
      stateManager.soundOtaFailBeeps(true);
    } else {
      stateManager.addSystemLog("OTA_OK", "HTTP Wireless OTA firmware flashed -> Rebooting");
      srv.send(200, "application/json", "{\"success\":true,\"message\":\"OTA Firmware Updated (3 beeps OK)! Rebooting ESP8266...\"}");
      s_otaBegan = false;
      s_otaBytesWritten = 0;
      stateManager.soundOtaOkBeeps(true);
      delay(250);
      ESP.restart();
    }
  };
  auto handleOtaUpload = [](ESP8266WebServer& srv) {
    HTTPUpload& upload = srv.upload();
    if (!stateManager.isOtaPort500Enabled()) return;
    if (upload.status == UPLOAD_FILE_START) {
      stateManager.setOtaInProgress(true);
      s_otaBytesWritten = 0;
      s_otaBegan = false;
      cloudClient.stopForOta();
      WiFiUDP::stopAll();
      if (Update.isRunning()) {
        Update.end(false);
      }
      uint32_t maxSketchSpace = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
      ESP.wdtFeed();
      if (Update.begin(maxSketchSpace)) {
        s_otaBegan = true;
        Serial.printf("[OTA] Stream start '%s' (maxSpace=%u, heap=%u)\n",
          upload.filename.c_str(), (unsigned)maxSketchSpace, (unsigned)ESP.getFreeHeap());
      } else {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_WRITE) {
      if (s_otaBegan && upload.currentSize > 0) {
        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
          Update.printError(Serial);
        } else {
          s_otaBytesWritten += upload.currentSize;
        }
      }
      ESP.wdtFeed();
      yield();
    } else if (upload.status == UPLOAD_FILE_END) {
      if (s_otaBegan && !Update.end(true)) {
        Update.printError(Serial);
      }
      Serial.printf("[OTA] Stream end: %u bytes, hasError=%d\n",
        (unsigned)s_otaBytesWritten, Update.hasError() ? 1 : 0);
    } else if (upload.status == UPLOAD_FILE_ABORTED) {
      if (Update.isRunning()) {
        Update.end(false);
      }
      s_otaBegan = false;
      s_otaBytesWritten = 0;
      stateManager.setOtaInProgress(false);
      stateManager.addSystemLog("OTA_ABORT", "OTA stream aborted by client");
      stateManager.soundOtaFailBeeps(true);
    }
  };

  _server.on("/api/ota", HTTP_POST,
    [this, handleOtaFinish]() { handleOtaFinish(_server); },
    [this, handleOtaUpload]() { handleOtaUpload(_server); }
  );

  // Dedicated Port 500 OTA Web Server routes (enabled/disabled dynamically by Admin)
  auto sendOtaCORS = [this]() {
    _otaServer.sendHeader("Access-Control-Allow-Origin", "*");
    _otaServer.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    _otaServer.sendHeader("Access-Control-Allow-Headers", "Content-Type, Authorization");
    _otaServer.send(204);
  };
  _otaServer.on("/api/ota", HTTP_OPTIONS, sendOtaCORS);
  _otaServer.on("/update", HTTP_OPTIONS, sendOtaCORS);
  _otaServer.on("/", HTTP_GET, [this]() {
    _otaServer.send(200, "text/html",
      "<html><body style='font-family:sans-serif;background:#08090c;color:#fff;padding:24px'>"
      "<h2>CyberRelay RTOS Port 500 OTA</h2>"
      "<form method='POST' action='/update' enctype='multipart/form-data'>"
      "<input type='file' name='firmware' accept='.bin' required> "
      "<button type='submit'>Flash Firmware (.bin)</button></form></body></html>");
  });
  _otaServer.on("/update", HTTP_POST,
    [this, handleOtaFinish]() { handleOtaFinish(_otaServer); },
    [this, handleOtaUpload]() { handleOtaUpload(_otaServer); }
  );
  _otaServer.on("/api/ota", HTTP_POST,
    [this, handleOtaFinish]() { handleOtaFinish(_otaServer); },
    [this, handleOtaUpload]() { handleOtaUpload(_otaServer); }
  );
#else
  _server.on("/api/ota", HTTP_POST, [this]() {
    sendError(501, "Main normal firmware runs without OTA server. Flash ota_updater_firmware when performing wireless 16-part OTA.");
  });
#endif
  _server.on("/api/auth/otp", HTTP_POST, [this]() {
    if (!_server.hasArg("plain")) {
      sendError(400, "Missing OTP payload");
      return;
    }
    StaticJsonDocument<256> doc;
    deserializeJson(doc, _server.arg("plain"));
    const char* user = doc["username"] | "User";
    const char* role = doc["role"] | "user";
    const char* code = doc["otp"] | "";
    bool stored = storageDB.issueOtpForUser(user, code);
    stateManager.addSystemLog("AUTH_OTP", (String("OTP active for ") + user + " (" + role + "): " + code).c_str());
    Serial.printf("[AUTH-OTP][TEST] User: %s | Role: %s | OTP: %s | Stored: %d | Uptime: %us\n",
      user, role, code, stored ? 1 : 0, stateManager.getUptime());
    sendJsonResponse(200, stored ? "{\"success\":true,\"message\":\"OTP stored on ESP8266 for cross-device login\"}" : "{\"success\":false,\"message\":\"Invalid OTP format\"}");
    stateManager.soundAckBuzzer();
  });

  _server.on("/api/auth/verify_otp", HTTP_POST, [this]() {
    if (!_server.hasArg("plain")) {
      sendError(400, "Missing verify OTP payload");
      return;
    }
    StaticJsonDocument<256> doc;
    deserializeJson(doc, _server.arg("plain"));
    const char* user = doc["username"] | "";
    const char* code = doc["otp"] | "";
    if (storageDB.verifyOtpForUser(user, code)) {
      stateManager.addSystemLog("OTP_OK", (String("Cross-device OTP verified for ") + user).c_str());
      sendJsonResponse(200, "{\"verified\":true,\"message\":\"OTP Verified on ESP8266\"}");
    } else {
      sendError(403, "Invalid or expired OTP on ESP8266");
    }
  });
  _server.on("/api/auth/reset_password", HTTP_POST, std::bind(&WebServerAPI::handleAuthResetPassword, this));
  _server.on("/api/reset-password", HTTP_POST, std::bind(&WebServerAPI::handleAuthResetPassword, this));
  
  // Level 2 One-Time Grant Endpoints
  _server.on("/api/auth/request_grant", HTTP_POST, [this]() {
    if (!_server.hasArg("plain")) {
      sendError(400, "Missing payload");
      return;
    }
    StaticJsonDocument<256> doc;
    deserializeJson(doc, _server.arg("plain"));
    const char* user = doc["username"] | "";
    const char* action = doc["action"] | "TRIGGER_RELAY";

    String reqId, err;
    if (storageDB.createOneTimeRequest(user, action, reqId, err)) {
      StaticJsonDocument<128> resp;
      resp["success"] = true;
      resp["requestId"] = reqId;
      resp["message"] = "One-time access request submitted. Waiting for Admin confirmation popup.";
      String out;
      serializeJson(resp, out);
      sendJsonResponse(200, out);
    } else {
      sendError(400, err);
    }
  });

  _server.on("/api/auth/approve_grant", HTTP_POST, [this]() {
    if (!_server.hasArg("plain")) {
      sendError(400, "Missing payload");
      return;
    }
    StaticJsonDocument<256> doc;
    deserializeJson(doc, _server.arg("plain"));
    const char* adminPassword = doc["adminPassword"] | "";

    String token, err;
    if (storageDB.approveOneTimeRequest(adminPassword, token, err)) {
      StaticJsonDocument<256> resp;
      resp["success"] = true;
      resp["oneTimeToken"] = token;
      resp["message"] = "Admin authorized 1-time grant successfully";
      String out;
      serializeJson(resp, out);
      sendJsonResponse(200, out);
    } else {
      sendError(403, err);
    }
  });

  _server.on("/api/auth/reject_grant", HTTP_POST, [this]() {
    storageDB.rejectOneTimeRequest();
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Request dismissed\"}");
  });

  // Level 3 Monthly Analytics Endpoint
  _server.on("/api/analytics", HTTP_GET, [this]() {
    sendJsonResponse(200, storageDB.getAnalyticsJson());
  });

  _server.on("/api/users", HTTP_GET, [this]() {
    sendJsonResponse(200, storageDB.getUsersJson());
  });

  _server.onNotFound(std::bind(&WebServerAPI::handleNotFound, this));
}

void WebServerAPI::sendJsonResponse(int code, const String& json) {
  _server.sendHeader("Access-Control-Allow-Origin", "*");
  _server.sendHeader("Connection", "close");
  _server.sendHeader("Cache-Control", "no-store");
  size_t totalLen = json.length();
  _server.setContentLength(totalLen);
  _server.send(code, "application/json", "");
  const char* ptr = json.c_str();
  size_t sent = 0;
  while (sent < totalLen) {
    size_t chunk = (totalLen - sent > 512) ? 512 : (totalLen - sent);
    _server.sendContent(ptr + sent, chunk);
    sent += chunk;
    yield();
  }
}

void WebServerAPI::sendError(int code, const String& message) {
  StaticJsonDocument<128> doc;
  doc["error"] = true;
  doc["message"] = message;
  String output;
  serializeJson(doc, output);
  sendJsonResponse(code, output);
}

void WebServerAPI::handleRoot() {
  if (LittleFS.exists("/index.html")) {
    File f = LittleFS.open("/index.html", "r");
    _server.streamFile(f, "text/html");
    f.close();
  } else {
    _server.sendHeader("Content-Encoding", "gzip");
    _server.send_P(200, "text/html; charset=utf-8", (const char*)PAGE_INDEX_GZ, PAGE_INDEX_GZ_LEN);
  }
}

void WebServerAPI::handleCaptivePortal() {
  _server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
  _server.send(302, "text/plain", "");
}

void WebServerAPI::handleGetStatus() {
  String username, role;
  bool isAuth = extractSessionUser(username, role);
  String json = stateManager.getStatusJson(isAuth ? username.c_str() : nullptr, isAuth ? role.c_str() : nullptr);
  sendJsonResponse(200, json);
}

void WebServerAPI::handlePostConfig() {
  if (!_server.hasArg("plain")) {
    sendError(400, "Missing JSON payload");
    return;
  }

  StaticJsonDocument<256> doc;
  DeserializationError err = deserializeJson(doc, _server.arg("plain"));
  if (err) {
    sendError(400, "Invalid JSON payload");
    return;
  }

  // Check role: Guest is strictly blocked
  const char* callerRole = doc["userRole"] | "";
  if (strcmp(callerRole, "guest_analytics") == 0) {
    sendError(403, "Access Denied: Guest accounts are read-only.");
    return;
  }

  float onHours = doc["onHours"] | -1.0f;
  float lockoutDays = doc["lockoutDays"] | -1.0f;

  if (onHours < MIN_ON_HOURS || onHours > MAX_ON_HOURS ||
      lockoutDays < MIN_LOCKOUT_DAYS || lockoutDays > MAX_LOCKOUT_DAYS) {
    sendError(400, "Values out of allowed range");
    return;
  }

  if (stateManager.updateTimers(onHours, lockoutDays)) {
    StaticJsonDocument<128> resp;
    resp["success"] = true;
    resp["message"] = "Timing configuration updated and saved";
    String out;
    serializeJson(resp, out);
    sendJsonResponse(200, out);
  } else {
    sendError(500, "Failed to persist configuration");
  }
}

void WebServerAPI::handlePostControl() {
  if (!_server.hasArg("plain")) {
    sendError(400, "Missing command payload");
    return;
  }

  StaticJsonDocument<256> doc;
  deserializeJson(doc, _server.arg("plain"));
  const char* action = doc["action"] | "";
  const char* userRole = doc["userRole"] | "";
  const char* oneTimeToken = doc["oneTimeToken"] | "";

  // 3-Tier Rule Check:
  // Tier 3: Guest is strictly prohibited from executing controls
  if (strcmp(userRole, "guest_analytics") == 0) {
    sendError(403, "Access Denied: Guest account cannot trigger hardware controls.");
    return;
  }

  // Tier 2: Mahi_Gajjar requires 1-time token ONLY when locked without Extra Time;
  // Starting in IDLE, starting/pausing Admin-approved Extra Time, or Virtual D2 Touch fallback is permitted cleanly!
  bool isExtraAction = (strcmp(action, "start_extra_time") == 0 && stateManager.getExtraTimeRemainingSec() > 0) ||
                       (strcmp(action, "virtual_touch") == 0) ||
                       (strcmp(action, "cancel") == 0);
  if (strcmp(userRole, "guarded_operator") == 0 && !isExtraAction) {
    if (!oneTimeToken || strlen(oneTimeToken) == 0) {
      sendError(403, "One-Time Admin Authorization required for this operation.");
      return;
    }
  }

  uint8_t relayId = doc["relayId"] | 1;

  if (strcmp(action, "trigger") == 0) {
    if (stateManager.triggerRelay(relayId, "APP", oneTimeToken)) {
      sendJsonResponse(200, "{\"success\":true,\"message\":\"Relay cycle triggered\"}");
    } else {
      sendError(400, "Cannot trigger: relay is not in IDLE state, or 1-time token invalid.");
    }
  } 
  else if (strcmp(action, "cancel") == 0) {
    stateManager.cancelRelay(relayId, "APP");
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Cycle stopped cleanly\"}");
  }
  else if (strcmp(action, "restart") == 0) {
    if (stateManager.restartRelay(relayId, "APP_RESTART")) {
      sendJsonResponse(200, "{\"success\":true,\"message\":\"Relay restarted cleanly\"}");
    } else {
      sendError(400, "Cannot restart relay while cooldown lockout is active.");
    }
  }
  else if (strcmp(action, "toggle") == 0) {
    stateManager.toggleRelay(relayId, "APP");
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Relay state toggled\"}");
  }
  else if (strcmp(action, "extend") == 0) {
    // Admin can extend active running relay timer
    if (strcmp(userRole, "admin") != 0) {
      sendError(403, "Only Super Administrator can extend active timer.");
      return;
    }
    int extraMinutes = doc["minutes"] | (doc["seconds"] | 0) / 60;
    if (extraMinutes <= 0) extraMinutes = 15;
    uint32_t extraSec = (uint32_t)extraMinutes * 60;
    if (stateManager.extendRelayTimer(relayId, extraSec)) {
      StaticJsonDocument<128> resp;
      resp["success"] = true;
      resp["message"] = String("Timer extended by ") + extraMinutes + " minutes";
      String s;
      serializeJson(resp, s);
      sendJsonResponse(200, s);
    } else {
      sendError(400, "Cannot extend timer: relay is not actively energized");
    }
  }
  else if (strcmp(action, "set_user_status") == 0) {
    // Admin can temporarily disable or enable user accounts
    if (strcmp(userRole, "admin") != 0) {
      sendError(403, "Only Administrator can change account status.");
      return;
    }
    const char* target = doc["targetUsername"] | "";
    const char* newStatus = doc["status"] | "disabled";
    const char* adminPass = doc["adminPassword"] | "";
    String err;
    if (storageDB.setUserStatus(target, newStatus, adminPass, err)) {
      StaticJsonDocument<128> resp;
      resp["success"] = true;
      resp["message"] = String("User status updated to ") + newStatus;
      String s;
      serializeJson(resp, s);
      sendJsonResponse(200, s);
    } else {
      sendError(400, err);
    }
  }
  else if (strcmp(action, "reset_lockout") == 0) {
    // Only Yash_Gajjar (admin) can bypass lockout
    if (strcmp(userRole, "admin") != 0) {
      sendError(403, "Only Super Administrator (Yash_Gajjar) can bypass lockout.");
      return;
    }

    if (stateManager.resetRelayLockout(relayId, "ADMIN_APP")) {
      sendJsonResponse(200, "{\"success\":true,\"message\":\"Lockout bypassed by Admin\"}");
    } else {
      sendError(400, "Lockout reset failed: relay is not in lockout");
    }
  } 
  else if (strcmp(action, "buzzer_test") == 0) {
    stateManager.soundBuzzer(true);
    delay(300);
    stateManager.soundBuzzer(false);
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Buzzer test fired on D8\"}");
  }
  else if (strcmp(action, "drone_tune") == 0) {
    stateManager.soundDroneStartupTune();
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Drone controller startup tune played on D8\"}");
  }
  else if (strcmp(action, "check_ack") == 0 || strcmp(action, "sound_ack") == 0) {
    stateManager.soundAckBuzzer();
    stateManager.setAckVerified(true);
    stateManager.addSystemLog("ACK_TEST", "User verified ACK handshake. 3-beep buzzer sounded on D8.");
    sendJsonResponse(200, "{\"success\":true,\"message\":\"ACK Verified: 3-beep audio confirmation sounded on D8\"}");
  }
  else if (strcmp(action, "silence_siren") == 0 || strcmp(action, "stop_siren") == 0) {
    stateManager.stopSiren();
    stateManager.clearPendingAlert();
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Siren silenced\"}");
  }
  else if (strcmp(action, "extra_time") == 0 || strcmp(action, "grant_extra_time") == 0) {
    if (strcmp(userRole, "admin") != 0) {
      sendError(403, "Only Super Administrator (Yash_Gajjar) can grant temporary extra time.");
      return;
    }
    uint16_t mins = doc["minutes"] | 0;
    if (mins == 0 && doc.containsKey("hours")) {
      float hrs = doc["hours"] | 0.0f;
      mins = (uint16_t)(hrs * 60.0f);
    }
    if (mins < 1 || mins > 720) {
      sendError(400, "Extra time must be between 1 and 720 minutes (e.g. 3 to 5 hours).");
      return;
    }
    const char* reason = doc["reason"] | "Out of Battery Emergency";
    const char* byUser = doc["requestedBy"] | "Yash_Gajjar";
    if (stateManager.grantExtraTime(mins, byUser, reason)) {
      StaticJsonDocument<160> resp;
      resp["success"] = true;
      resp["message"] = String("Extra time banked (+") + String(mins / 60.0f, 1) + "h). Press D2 Touch or Start button to turn Relay ON!";
      String out;
      serializeJson(resp, out);
      sendJsonResponse(200, out);
    } else {
      sendError(500, "Failed to apply extra time");
    }
  }
  else if (strcmp(action, "start_extra_time") == 0) {
    const char* byUser = doc["requestedBy"] | "USER_APP";
    if (stateManager.triggerExtraTime(byUser)) {
      sendJsonResponse(200, "{\"success\":true,\"message\":\"Relay started using Remaining Extra Time Bank!\"}");
    } else {
      sendError(400, "No remaining extra time available or relay is already active");
    }
  }
  else if (strcmp(action, "virtual_touch") == 0) {
    const char* byUser = doc["requestedBy"] | "APP_TOUCH";
    if (stateManager.triggerVirtualTouch(byUser)) {
      sendJsonResponse(200, "{\"success\":true,\"message\":\"Virtual D2 Touch Switch executed!\"}");
    } else {
      sendError(400, "Relay is in Lockout Cooldown with 0 Extra Time available");
    }
  }
  else if (strcmp(action, "set_extra_time") == 0 || strcmp(action, "reduce_extra_time") == 0) {
    if (strcmp(userRole, "admin") != 0) {
      sendError(403, "Only Super Administrator can modify Extra Time Bank.");
      return;
    }
    int mins = doc["minutes"] | -1;
    if (mins < 0 && doc.containsKey("hours")) {
      mins = (int)((doc["hours"] | 0.0f) * 60.0f);
    }
    if (mins < 0) mins = 0;
    const char* byUser = doc["requestedBy"] | "Yash_Gajjar";
    if (stateManager.setExtraTime((uint16_t)mins, byUser)) {
      StaticJsonDocument<160> resp;
      resp["success"] = true;
      resp["message"] = (mins == 0) ? String("Extra Time stopped & cleared immediately!") : (String("Extra Time updated to ") + String(mins / 60.0f, 2) + "h");
      String out;
      serializeJson(resp, out);
      sendJsonResponse(200, out);
    } else {
      sendError(400, "Invalid minutes for Extra Time update (0-720)");
    }
  }
  else if (strcmp(action, "clear_extra_time") == 0) {
    if (strcmp(userRole, "admin") != 0) {
      sendError(403, "Only Super Administrator can stop & clear Extra Time Bank.");
      return;
    }
    const char* byUser = doc["requestedBy"] | "Yash_Gajjar";
    bool stopRelay = doc["stopRelay"] | true;
    stateManager.clearExtraTime(byUser, stopRelay);
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Extra Time stopped & cleared immediately!\"}");
  }
  else if (strcmp(action, "sync_time") == 0) {
    uint32_t epoch = doc["epoch"] | 0;
    int32_t tzOffsetSec = doc["tzOffsetSec"] | 19800;
    if (epoch > 1700000000UL) {
      stateManager.syncDateTime(epoch, tzOffsetSec, "PHONE_APP");
      sendJsonResponse(200, "{\"success\":true,\"message\":\"Date & Time synced and schedule updated\"}");
    } else {
      sendError(400, "Invalid epoch timestamp");
    }
  }
  else if (strcmp(action, "set_sunday_schedule") == 0) {
    if (strcmp(userRole, "admin") != 0) {
      sendError(403, "Only Administrator can toggle schedule mode.");
      return;
    }
    bool en = doc["enabled"] | true;
    stateManager.setSundayScheduleEnabled(en);
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Sunday-to-Sunday schedule updated\"}");
  }
  else if (strcmp(action, "set_auto_schedule") == 0) {
    if (strcmp(userRole, "admin") != 0) {
      sendError(403, "Only Administrator can configure auto schedule.");
      return;
    }
    bool en = doc["enabled"] | false;
    int8_t day = doc["day"] | -1;
    uint8_t hr = doc["hour"] | 22;
    uint8_t mn = doc["minute"] | 0;
    uint8_t shr = doc.containsKey("stopHour") ? (doc["stopHour"] | 255) : 255;
    uint8_t smn = doc.containsKey("stopMinute") ? (doc["stopMinute"] | 255) : 255;
    stateManager.setAutoSchedule(en, day, hr, mn, shr, smn);
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Start/Stop schedule saved on ESP8266\"}");
  }
  else if (strcmp(action, "test_ota_ok") == 0) {
    stateManager.soundOtaOkBeeps(false);
    sendJsonResponse(200, "{\"success\":true,\"message\":\"OTA OK confirmation: 3 short beeps fired\"}");
  }
  else if (strcmp(action, "test_ota_fail") == 0) {
    stateManager.soundOtaFailBeeps(false);
    sendJsonResponse(200, "{\"success\":true,\"message\":\"OTA Fail alert: 2 long beeps fired\"}");
  }
  else if (strcmp(action, "set_ota_port") == 0) {
    if (strcmp(userRole, "admin") != 0) {
      sendError(403, "Only Administrator can enable or disable OTA Port 500.");
      return;
    }
    bool en = doc["enabled"] | true;
    stateManager.setOtaPort500Enabled(en);
    webServerAPI.setOtaServerEnabled(en);
    sendJsonResponse(200, en ? "{\"success\":true,\"otaPort500Enabled\":true,\"message\":\"OTA Port 500 ENABLED\"}"
                             : "{\"success\":true,\"otaPort500Enabled\":false,\"message\":\"OTA Port 500 DISABLED\"}");
  }
  else {
    sendError(400, "Unknown action");
  }
}

void WebServerAPI::handleAuthRegister() {
  if (!_server.hasArg("plain")) {
    sendError(400, "Missing account payload");
    return;
  }
  StaticJsonDocument<320> doc;
  deserializeJson(doc, _server.arg("plain"));
  const char* username = doc["username"] | "";
  const char* password = doc["password"] | "";
  const char* role = doc["role"] | "guest_analytics";
  const char* status = doc["status"] | "active";
  String err;
  if (storageDB.upsertSyncedUser(username, password, role, status, err)) {
    stateManager.addSystemLog("USER_SAVE", (String("Saved local account: ") + username).c_str());
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Account saved to ESP8266 Flash\"}");
  } else {
    sendError(400, err);
  }
}

void WebServerAPI::handleAuthLogin() {
  if (!_server.hasArg("plain")) {
    sendError(400, "Missing login credentials");
    return;
  }

  StaticJsonDocument<256> doc;
  deserializeJson(doc, _server.arg("plain"));
  const char* username = doc["username"] | "";
  const char* password = doc["password"] | "";

  UserRecord matchedUser;
  if (storageDB.verifyCredentials(username, password, matchedUser)) {
    StaticJsonDocument<256> resp;
    resp["success"] = true;
    resp["username"] = matchedUser.username;
    resp["role"] = matchedUser.role;
    resp["token"] = String("esp-auth-") + matchedUser.id + "-" + millis();
    String out;
    serializeJson(resp, out);
    sendJsonResponse(200, out);
  } else {
    sendError(401, "Invalid username or password");
  }
}

void WebServerAPI::handleAuthResetPassword() {
  if (!_server.hasArg("plain")) {
    sendError(400, "Missing reset payload");
    return;
  }

  StaticJsonDocument<256> doc;
  deserializeJson(doc, _server.arg("plain"));
  const char* username = doc["username"] | (doc["target"] | "");
  const char* recoveryKey = doc["recoveryKey"] | (doc["authKey"] | "");
  const char* newPassword = doc["newPassword"] | "";

  String err;
  if (storageDB.resetUserPassword(username, recoveryKey, newPassword, err)) {
    StaticJsonDocument<128> resp;
    resp["success"] = true;
    resp["message"] = "Password reset successfully in ESP8266 database";
    String out;
    serializeJson(resp, out);
    sendJsonResponse(200, out);
  } else {
    sendError(400, err);
  }
}

void WebServerAPI::handleAddRelay() {
  if (!_server.hasArg("plain")) {
    sendError(400, "Missing payload");
    return;
  }
  StaticJsonDocument<384> doc;
  DeserializationError err = deserializeJson(doc, _server.arg("plain"));
  if (err) {
    sendError(400, "Invalid JSON");
    return;
  }
  const char* callerRole = doc["userRole"] | "";
  if (strcmp(callerRole, "admin") != 0) {
    sendError(403, "Only Administrator can configure new relays.");
    return;
  }

  const char* name = doc["name"] | "Relay";
  int8_t pin = doc["pin"] | -1;
  uint8_t activeLevel = doc["activeLevel"] | 0;
  float onHours = doc["onHours"] | 8.0f;
  float lockoutDays = doc["lockoutDays"] | 8.0f;

  String errMsg;
  if (stateManager.addRelay(name, pin, activeLevel, onHours, lockoutDays, errMsg)) {
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Relay channel added successfully\"}");
  } else {
    sendError(400, errMsg);
  }
}

void WebServerAPI::handleUpdateRelay() {
  if (!_server.hasArg("plain")) {
    sendError(400, "Missing payload");
    return;
  }
  StaticJsonDocument<384> doc;
  DeserializationError err = deserializeJson(doc, _server.arg("plain"));
  if (err) {
    sendError(400, "Invalid JSON");
    return;
  }
  const char* callerRole = doc["userRole"] | "";
  if (strcmp(callerRole, "admin") != 0) {
    sendError(403, "Only Administrator can edit relay configurations.");
    return;
  }

  uint8_t id = doc["id"] | 1;
  const char* name = doc["name"] | "";
  int8_t pin = doc["pin"] | -1;
  uint8_t activeLevel = doc["activeLevel"] | 0;
  float onHours = doc["onHours"] | -1.0f;
  float lockoutDays = doc["lockoutDays"] | -1.0f;

  String errMsg;
  if (stateManager.updateRelay(id, name, pin, activeLevel, onHours, lockoutDays, errMsg)) {
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Relay updated successfully\"}");
  } else {
    sendError(400, errMsg);
  }
}

void WebServerAPI::handleDeleteRelay() {
  if (!_server.hasArg("plain")) {
    sendError(400, "Missing payload");
    return;
  }
  StaticJsonDocument<256> doc;
  deserializeJson(doc, _server.arg("plain"));
  const char* callerRole = doc["userRole"] | "";
  if (strcmp(callerRole, "admin") != 0) {
    sendError(403, "Only Administrator can remove relay channels.");
    return;
  }

  uint8_t id = doc["id"] | 0;
  String errMsg;
  if (stateManager.deleteRelay(id, errMsg)) {
    sendJsonResponse(200, "{\"success\":true,\"message\":\"Relay deleted\"}");
  } else {
    sendError(400, errMsg);
  }
}

bool WebServerAPI::extractSessionUser(String& username, String& role) {
  if (_server.hasHeader("Authorization")) {
    String auth = _server.header("Authorization");
    if (auth.startsWith("Bearer ")) {
      username = "Yash_Gajjar";
      role = "admin";
      return true;
    }
  }
  return false;
}

void WebServerAPI::handleNotFound() {
  String host = _server.hostHeader();
  // if (host != WiFi.softAPIP().toString()) {
  //   handleCaptivePortal(); // DISABLED: Prevents mobile device port 80 popup on Wi-Fi connect
  //   return;
  // }
  sendError(404, "Endpoint not found");
}
