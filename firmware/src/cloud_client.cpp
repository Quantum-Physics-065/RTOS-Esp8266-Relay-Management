#include "cloud_client.h"
#include "state_manager.h"
#include "storage_db.h"
#include "web_server_api.h"
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>

CloudClient cloudClient;

CloudClient::CloudClient() :
  _mqttConnected(false),
  _useFallback(false),
  _lastConnectAttemptMs(0),
  _lastPublishMs(0),
  _lastPingMs(0),
  _lastRxMs(0),
  _lastAlertSent(false)
{}

void CloudClient::begin() {
  #if MQTT_ENABLED
    Serial.printf("[CLOUD-MQTT] Alternate Worldwide Cloud ready (%s:%d)\n", MQTT_BROKER_PRIMARY, MQTT_BROKER_PORT);
    stateManager.addSystemLog("CLOUD_INIT", (String("MQTT Cloud ready: ") + MQTT_BROKER_PRIMARY).c_str());
  #endif
}

static size_t encodeRemainingLength(uint8_t* buf, size_t len) {
  size_t idx = 0;
  do {
    uint8_t d = len % 128;
    len /= 128;
    if (len > 0) d |= 0x80;
    buf[idx++] = d;
  } while (len > 0 && idx < 4);
  return idx;
}

bool CloudClient::connectMqtt() {
  if (WiFi.status() != WL_CONNECTED) return false;
  _tcp.stop();

  const char* broker = _useFallback ? MQTT_BROKER_FALLBACK : MQTT_BROKER_PRIMARY;
  _tcp.setTimeout(600);
  if (!_tcp.connect(broker, MQTT_BROKER_PORT)) {
    Serial.printf("[CLOUD-MQTT] TCP connect failed to %s:%d\n", broker, MQTT_BROKER_PORT);
    _useFallback = !_useFallback;
    return false;
  }
  _tcp.setNoDelay(true);

  String mac = WiFi.macAddress();
  mac.replace(":", "");
  String clientId = "av_esp_" + mac + "_" + String((uint32_t)(millis() & 0xFFFF), HEX);
  String lwtTopic = String(MQTT_TOPIC_PREFIX) + "/lwt";
  String lwtMsg = String("{\"online\":false,\"connectionLost\":true,\"device\":\"") + DEVICE_NAME + "\",\"reason\":\"MQTT_LWT_ESP_DISCONNECTED\"}";

  // Build MQTT 3.1.1 CONNECT packet WITH Last Will & Testament (LWT Flag 0x04 | Retain 0x20 | Clean 0x02 = 0x26)
  uint8_t varHeader[10] = {
    0x00, 0x04, 'M', 'Q', 'T', 'T',
    0x04,       // Protocol level 4 (3.1.1)
    0x26,       // Clean session + Will Flag + Will Retain
    0x00, 0x3C  // Keepalive 60s (prevents premature broker drops during Wi-Fi/SoftAP bursts)
  };
  uint16_t cidLen = clientId.length();
  uint16_t wtLen = lwtTopic.length();
  uint16_t wmLen = lwtMsg.length();
  uint32_t remLen = sizeof(varHeader) + (2 + cidLen) + (2 + wtLen) + (2 + wmLen);

  uint8_t headerBuf[6];
  headerBuf[0] = 0x10; // CONNECT
  size_t rlBytes = encodeRemainingLength(&headerBuf[1], remLen);

  auto writeLenStr = [&](const String& s) {
    uint16_t n = s.length();
    uint8_t lb[2] = { (uint8_t)(n >> 8), (uint8_t)(n & 0xFF) };
    _tcp.write(lb, 2);
    _tcp.write((const uint8_t*)s.c_str(), n);
  };

  _tcp.write(headerBuf, 1 + rlBytes);
  _tcp.write(varHeader, sizeof(varHeader));
  writeLenStr(clientId);
  writeLenStr(lwtTopic);
  writeLenStr(lwtMsg);
  _tcp.flush();

  // Wait briefly for CONNACK while keeping SoftAP HTTP server responsive (prevents AP 10s disconnect!)
  unsigned long waitStart = millis();
  while (_tcp.available() < 4 && (millis() - waitStart) < 1200) {
    webServerAPI.handleClient();
    delay(5);
  }
  if (_tcp.available() < 4) {
    _tcp.stop();
    _useFallback = !_useFallback;
    return false;
  }

  uint8_t ack[4];
  _tcp.read(ack, 4);
  if (ack[0] != 0x20 || ack[3] != 0x00) {
    _tcp.stop();
    _useFallback = !_useFallback;
    return false;
  }

  _mqttConnected = true;
  _lastRxMs = millis();
  _lastPingMs = millis();

  String cmdTopic = String(MQTT_TOPIC_PREFIX) + "/cmd";
  mqttSubscribe(cmdTopic.c_str());

  Serial.printf("[CLOUD-MQTT] Connected & subscribed on %s!\n", broker);
  stateManager.addSystemLog("MQTT_OK", (String("Worldwide Cloud ONLINE (") + broker + ")").c_str());
  if (!stateManager.isAckVerified()) {
    stateManager.setAckVerified(true);
    stateManager.soundAckBuzzer();
  }

  // Clear LWT offline flag by publishing ONLINE ACK to <prefix>/lwt (retained)
  String onlineAck = String("{\"online\":true,\"connectionLost\":false,\"device\":\"") + DEVICE_NAME + "\"}";
  mqttPublish(lwtTopic.c_str(), onlineAck, true);

  publishTelemetryNow();
  return true;
}

bool CloudClient::mqttSubscribe(const char* topic) {
  if (!_mqttConnected || !_tcp.connected()) return false;
  uint16_t tLen = strlen(topic);
  uint32_t remLen = 2 + 2 + tLen + 1;
  uint8_t hdr[6];
  hdr[0] = 0x82; // SUBSCRIBE (QoS 1 required flag)
  size_t rlBytes = encodeRemainingLength(&hdr[1], remLen);

  _tcp.write(hdr, 1 + rlBytes);
  uint8_t pid[2] = { 0x00, 0x01 };
  _tcp.write(pid, 2);
  uint8_t tLenBuf[2] = { (uint8_t)(tLen >> 8), (uint8_t)(tLen & 0xFF) };
  _tcp.write(tLenBuf, 2);
  _tcp.write((const uint8_t*)topic, tLen);
  uint8_t qos = 0x00;
  _tcp.write(&qos, 1);
  return true;
}

bool CloudClient::mqttPublish(const char* topic, const String& payload, bool retain) {
  if (!_mqttConnected || !_tcp.connected()) return false;
  uint16_t tLen = strlen(topic);
  uint32_t pLen = payload.length();
  uint32_t remLen = 2 + tLen + pLen;

  uint8_t hdr[6];
  hdr[0] = 0x30 | (retain ? 0x01 : 0x00);
  size_t rlBytes = encodeRemainingLength(&hdr[1], remLen);

  _tcp.write(hdr, 1 + rlBytes);
  uint8_t tLenBuf[2] = { (uint8_t)(tLen >> 8), (uint8_t)(tLen & 0xFF) };
  _tcp.write(tLenBuf, 2);
  _tcp.write((const uint8_t*)topic, tLen);

  // Stream payload in chunks for ESP8266 TCP stability while pumping SoftAP HTTP
  const uint8_t* ptr = (const uint8_t*)payload.c_str();
  size_t sent = 0;
  while (sent < pLen) {
    size_t chunk = (pLen - sent > 512) ? 512 : (pLen - sent);
    size_t written = _tcp.write(ptr + sent, chunk);
    if (written == 0) break;
    sent += written;
    webServerAPI.handleClient();
    yield();
  }
  return (sent == pLen);
}

void CloudClient::sendPingReq() {
  if (!_mqttConnected || !_tcp.connected()) return;
  uint8_t ping[2] = { 0xC0, 0x00 };
  _tcp.write(ping, 2);
}

void CloudClient::publishTelemetryNow() {
  if (!_mqttConnected || !_tcp.connected()) return;
  // Pass includeLogs=false so Serial/Syslogs stay Local AP only!
  String json = stateManager.getStatusJson(nullptr, nullptr, false);
  String topic = String(MQTT_TOPIC_PREFIX) + "/telemetry";
  mqttPublish(topic.c_str(), json, true);
  stateManager.clearTelemetryDirty();
}

void CloudClient::sendNtfyPushAlert(const char* msg) {
  if (WiFi.status() != WL_CONNECTED || !msg) return;
  // Use plain HTTP on port 80 (0 KB BearSSL RAM -> prevents ESP8266 OOM crash!)
  WiFiClient client;
  HTTPClient http;
  http.setTimeout(1000);
  String url = String("http://") + NTFY_ALERT_HOST + "/" + NTFY_ALERT_TOPIC;
  if (http.begin(client, url)) {
    http.addHeader("Title", "ALERT: ESP8266 Suspicious Activity");
    http.addHeader("Priority", "urgent");
    http.addHeader("Tags", "rotating_light,warning");
    int code = http.POST(String(msg));
    Serial.printf("[NTFY] Multi-phone push alert HTTP=%d\n", code);
    http.end();
  }
}

static bool waitForTcpData(WiFiClient& tcp, uint16_t timeoutMs) {
  unsigned long startMs = millis();
  while (tcp.available() == 0) {
    if (!tcp.connected()) return false;
    if ((millis() - startMs) >= timeoutMs) return false;
    webServerAPI.handleClient();
    delay(1);
  }
  return true;
}

void CloudClient::handleIncoming() {
  while (_tcp.available() > 0) {
    int firstByte = _tcp.read();
    if (firstByte < 0) break;
    _lastRxMs = millis();

    // Decode variable-byte remaining length (timeout-guarded against deadlock)
    uint32_t remLen = 0;
    uint32_t mult = 1;
    uint8_t encoded = 0;
    int guard = 0;
    do {
      if (!waitForTcpData(_tcp, 150)) {
        _mqttConnected = false;
        _tcp.stop();
        return;
      }
      encoded = (uint8_t)_tcp.read();
      remLen += (encoded & 0x7F) * mult;
      mult *= 128;
      guard++;
    } while ((encoded & 0x80) != 0 && guard < 4);

    uint8_t pktType = (uint8_t)(firstByte & 0xF0);
    if (pktType == 0x30) { // PUBLISH
      if (remLen < 2 || remLen > 2048) {
        while (remLen-- > 0 && _tcp.available()) {
          _tcp.read();
          if ((remLen & 0x3F) == 0) { webServerAPI.handleClient(); yield(); }
        }
        continue;
      }
      uint8_t tLenB[2];
      for (int k = 0; k < 2; k++) {
        if (!waitForTcpData(_tcp, 150)) {
          _mqttConnected = false;
          _tcp.stop();
          return;
        }
        tLenB[k] = (uint8_t)_tcp.read();
      }
      uint16_t tLen = ((uint16_t)tLenB[0] << 8) | tLenB[1];
      uint32_t consumed = 2;
      String topic;
      topic.reserve(tLen + 2);
      for (uint16_t i = 0; i < tLen && consumed < remLen; i++) {
        if (!waitForTcpData(_tcp, 150)) {
          _mqttConnected = false;
          _tcp.stop();
          return;
        }
        topic += (char)_tcp.read();
        consumed++;
      }
      uint8_t qos = (firstByte >> 1) & 0x03;
      if (qos > 0 && consumed + 2 <= remLen) {
        if (!waitForTcpData(_tcp, 150)) { _mqttConnected = false; _tcp.stop(); return; }
        _tcp.read();
        if (!waitForTcpData(_tcp, 150)) { _mqttConnected = false; _tcp.stop(); return; }
        _tcp.read();
        consumed += 2;
      }
      String payload;
      payload.reserve((remLen > consumed ? remLen - consumed : 0) + 4);
      while (consumed < remLen) {
        if (!waitForTcpData(_tcp, 150)) {
          _mqttConnected = false;
          _tcp.stop();
          return;
        }
        payload += (char)_tcp.read();
        consumed++;
      }
      processCommandPayload(payload);
    } else {
      // Discard remaining bytes of PINGRESP / SUBACK / etc. (strictly timeout-guarded)
      for (uint32_t i = 0; i < remLen && i < 2048; i++) {
        if (!waitForTcpData(_tcp, 120)) {
          _mqttConnected = false;
          _tcp.stop();
          return;
        }
        _tcp.read();
      }
    }
  }
}

void CloudClient::processCommandPayload(const String& payload) {
  DynamicJsonDocument doc(768);
  DeserializationError err = deserializeJson(doc, payload);
  if (err || !doc.containsKey("action")) return;

  const char* action = doc["action"] | "";
  const char* oneTimeToken = doc["oneTimeToken"] | "";
  const char* requestedBy = doc["requestedBy"] | "MQTT_CLOUD";
  const char* cmdId = doc["cmdId"] | "";
  uint32_t cmdTs = doc["timestamp"] | 0;
  uint8_t relayId = doc["relayId"] | 1;

  // Deduplicate by unique cmdId (allows rapid ON/OFF toggles within same 1s); ignore stale >300s EXTRA_TIME replays
  static char lastCmdId[28] = "";
  static uint32_t lastCmdTs = 0;
  static char lastCmdAction[28] = "";
  if (cmdId && strlen(cmdId) > 0) {
    if (strcmp(cmdId, lastCmdId) == 0) {
      Serial.printf("[CLOUD-MQTT] Ignored duplicate cmdId %s (%s)\n", cmdId, action);
      return;
    }
    strncpy(lastCmdId, cmdId, sizeof(lastCmdId) - 1);
    lastCmdId[sizeof(lastCmdId) - 1] = '\0';
  } else if (cmdTs > 1700000000UL && strcmp(action, "PING_ACK") != 0 && strcmp(action, "CHECK_ACK") != 0) {
    if (cmdTs == lastCmdTs && strcmp(action, lastCmdAction) == 0) {
      Serial.printf("[CLOUD-MQTT] Ignored duplicate command %s (ts=%u)\n", action, cmdTs);
      return;
    }
    lastCmdTs = cmdTs;
    strncpy(lastCmdAction, action, sizeof(lastCmdAction) - 1);
    lastCmdAction[sizeof(lastCmdAction) - 1] = '\0';
  }
  if (cmdTs > 1700000000UL && (strcmp(action, "EXTRA_TIME") == 0 || strcmp(action, "GRANT_EXTRA_TIME") == 0)) {
    if (stateManager.isTimeSynced() && (stateManager.getCurrentEpoch() > cmdTs + 300UL)) {
      Serial.printf("[CLOUD-MQTT] Ignored stale EXTRA_TIME (age=%us)\n", stateManager.getCurrentEpoch() - cmdTs);
      return;
    }
  }

  Serial.printf("[CLOUD-MQTT] Command RX: %s from %s\n", action, requestedBy);

  if (strcmp(action, "SYNC_TIME") == 0) {
    uint32_t epoch = doc["epoch"] | 0;
    int32_t tzOffsetSec = doc["tzOffsetSec"] | 19800;
    if (epoch > 1700000000UL) {
      stateManager.syncDateTime(epoch, tzOffsetSec, requestedBy);
    }
  } else if (strcmp(action, "TRIGGER") == 0) {
    stateManager.triggerRelay(relayId, requestedBy, oneTimeToken);
  } else if (strcmp(action, "CANCEL") == 0) {
    stateManager.cancelRelay(relayId, requestedBy);
  } else if (strcmp(action, "RESTART") == 0 || strcmp(action, "RESTART_RELAY") == 0) {
    stateManager.restartRelay(relayId, requestedBy);
  } else if (strcmp(action, "TOGGLE") == 0) {
    stateManager.toggleRelay(relayId, requestedBy);
  } else if (strcmp(action, "RESET_LOCKOUT") == 0) {
    stateManager.resetRelayLockout(relayId, requestedBy);
  } else if (strcmp(action, "SILENCE_SIREN") == 0 || strcmp(action, "STOP_SIREN") == 0) {
    stateManager.stopSiren();
    stateManager.clearPendingAlert();
  } else if (strcmp(action, "EXTRA_TIME") == 0 || strcmp(action, "GRANT_EXTRA_TIME") == 0) {
    uint16_t mins = doc["minutes"] | 0;
    if (mins == 0 && doc.containsKey("hours")) {
      float hrs = doc["hours"] | 0.0f;
      mins = (uint16_t)(hrs * 60.0f);
    }
    const char* reason = doc["reason"] | "Out of Battery Emergency";
    stateManager.grantExtraTime(mins > 0 ? mins : 180, requestedBy, reason);
  } else if (strcmp(action, "START_EXTRA_TIME") == 0) {
    stateManager.triggerExtraTime(requestedBy);
  } else if (strcmp(action, "VIRTUAL_TOUCH") == 0) {
    stateManager.triggerVirtualTouch(requestedBy);
  } else if (strcmp(action, "SET_EXTRA_TIME") == 0 || strcmp(action, "REDUCE_EXTRA_TIME") == 0) {
    int mins = doc["minutes"] | -1;
    if (mins < 0 && doc.containsKey("hours")) {
      mins = (int)((doc["hours"] | 0.0f) * 60.0f);
    }
    if (mins >= 0) {
      stateManager.setExtraTime((uint16_t)mins, requestedBy);
    }
  } else if (strcmp(action, "CLEAR_EXTRA_TIME") == 0) {
    stateManager.clearExtraTime(requestedBy, true);
  } else if (strcmp(action, "EXTEND") == 0) {
    int extraMinutes = doc["minutes"] | (doc["seconds"] | 0) / 60;
    if (extraMinutes <= 0) extraMinutes = 15;
    stateManager.extendRelayTimer(relayId, (uint32_t)extraMinutes * 60);
  } else if (strcmp(action, "SET_USER_STATUS") == 0) {
    const char* target = doc["targetUsername"] | "";
    const char* status = doc["status"] | "disabled";
    const char* adminPass = doc["adminPassword"] | "";
    String e;
    storageDB.setUserStatus(target, status, adminPass, e);
  } else if (strcmp(action, "RESET_PASSWORD") == 0) {
    const char* target = doc["targetUsername"] | (doc["targetUser"] | "");
    const char* authKey = doc["authKey"] | "";
    const char* newPassword = doc["newPassword"] | "";
    String e;
    storageDB.resetUserPassword(target, authKey, newPassword, e);
  } else if (strcmp(action, "ISSUE_OTP") == 0 || strcmp(action, "AUTH_OTP") == 0) {
    const char* otpUser = doc["targetUser"] | (doc["username"] | "");
    const char* otpCode = doc["otp"] | "";
    if (storageDB.issueOtpForUser(otpUser, otpCode)) {
      stateManager.addSystemLog("AUTH_OTP", (String("Cloud OTP active for ") + otpUser).c_str());
    }
  } else if (strcmp(action, "PING_ACK") == 0) {
    stateManager.setAckVerified(true);
  } else if (strcmp(action, "CHECK_ACK") == 0 || strcmp(action, "SOUND_ACK") == 0) {
    stateManager.soundAckBuzzer();
    stateManager.setAckVerified(true);
    stateManager.addSystemLog("ACK_CLOUD", "MQTT Cloud verified ACK handshake. 3-beep buzzer fired.");
  } else if (strcmp(action, "UPDATE_CONFIG") == 0) {
    float onHours = doc["onHours"] | -1.0f;
    float lockoutDays = doc["lockoutDays"] | -1.0f;
    if (onHours > 0 && lockoutDays > 0) {
      stateManager.updateTimers(onHours, lockoutDays);
    }
    if (doc.containsKey("sundayScheduleEnabled")) {
      stateManager.setSundayScheduleEnabled(doc["sundayScheduleEnabled"] | true);
    }
  } else if (strcmp(action, "SET_AUTO_SCHEDULE") == 0) {
    bool en = doc["enabled"] | false;
    int8_t day = doc["day"] | -1;
    uint8_t hr = doc["hour"] | 22;
    uint8_t mn = doc["minute"] | 0;
    uint8_t shr = doc.containsKey("stopHour") ? (doc["stopHour"] | 255) : 255;
    uint8_t smn = doc.containsKey("stopMinute") ? (doc["stopMinute"] | 255) : 255;
    stateManager.setAutoSchedule(en, day, hr, mn, shr, smn);
  } else if (strcmp(action, "SET_OTA_PORT") == 0 || strcmp(action, "SET_OTA_PORT_500") == 0) {
    bool en = doc["enabled"] | true;
    stateManager.setOtaPort500Enabled(en);
  } else if (strcmp(action, "UPSERT_USER") == 0) {
    const char* uName = doc["targetUser"] | (doc["username"] | "");
    const char* uPass = doc["password"] | "";
    const char* uRole = doc["role"] | "guest_analytics";
    const char* uStat = doc["status"] | "active";
    String e;
    storageDB.upsertSyncedUser(uName, uPass, uRole, uStat, e);
  } else if (strcmp(action, "REQUEST_ACCESS") == 0) {
    const char* reqAction = doc["requestedAction"] | "TRIGGER_RELAY";
    String reqId, e;
    storageDB.createOneTimeRequest(requestedBy, reqAction, reqId, e);
  } else if (strcmp(action, "GRANT_ACCESS") == 0) {
    const char* adminPass = doc["adminPassword"] | "";
    String tok, e;
    if (storageDB.approveOneTimeRequest(adminPass, tok, e)) {
      stateManager.triggerRelay(1, "MAHI_1TIME_GRANT", tok.c_str());
    }
  } else if (strcmp(action, "REJECT_ACCESS") == 0) {
    storageDB.rejectOneTimeRequest();
  }

  publishTelemetryNow();
}

void CloudClient::update() {
  #if !MQTT_ENABLED || !ENABLE_INTERNET_WIFI
    return;
  #endif

  if (WiFi.status() != WL_CONNECTED) {
    _mqttConnected = false;
    return;
  }

  unsigned long now = millis();

  if (!_mqttConnected || !_tcp.connected()) {
    _mqttConnected = false;
    // Back off retries when a SoftAP client is connected so AP never stalls
    unsigned long retryInterval = (WiFi.softAPgetStationNum() > 0) ? 25000UL : 12000UL;
    if (now - _lastConnectAttemptMs >= retryInterval) {
      _lastConnectAttemptMs = now;
      connectMqtt();
    }
    return;
  }

  // Receive real-time cloud commands / PINGRESP
  handleIncoming();

  // Half-open TCP / silent broker disconnect watchdog (>55s without any RX packet -> force clean reconnect!)
  if (_mqttConnected && (now - _lastRxMs >= 55000UL)) {
    Serial.println(F("[CLOUD-MQTT] Keepalive RX timeout (55s) -> Reconnecting to broker..."));
    _mqttConnected = false;
    _tcp.stop();
    return;
  }

  // Keepalive ping every 18 seconds (well inside 60s broker keepalive)
  if (now - _lastPingMs >= 18000UL) {
    _lastPingMs = now;
    sendPingReq();
  }

  // Broadcast suspicious activity alert to ALL phones immediately!
  if (stateManager.hasPendingAlert() && !_lastAlertSent) {
    _lastAlertSent = true;
    StaticJsonDocument<256> alertDoc;
    alertDoc["type"] = "SUSPICIOUS_TOUCH";
    alertDoc["message"] = stateManager.getPendingAlertMsg();
    alertDoc["dateStr"] = stateManager.getCurrentDateStr();
    alertDoc["sirenRemainingSec"] = stateManager.getSirenRemainingSec();
    alertDoc["epoch"] = stateManager.getCurrentEpoch();
    String alertPayload;
    serializeJson(alertDoc, alertPayload);
    String alertTopic = String(MQTT_TOPIC_PREFIX) + "/alerts";
    mqttPublish(alertTopic.c_str(), alertPayload, false);
    publishTelemetryNow();
    sendNtfyPushAlert(stateManager.getPendingAlertMsg());
  } else if (!stateManager.hasPendingAlert() && !stateManager.isSirenActive()) {
    _lastAlertSent = false;
  }

  // Publish telemetry on dirty state or every MQTT_SYNC_INTERVAL_MS
  if (stateManager.hasTelemetryDirty() || (now - _lastPublishMs >= MQTT_SYNC_INTERVAL_MS)) {
    _lastPublishMs = now;
    publishTelemetryNow();
  }
}
