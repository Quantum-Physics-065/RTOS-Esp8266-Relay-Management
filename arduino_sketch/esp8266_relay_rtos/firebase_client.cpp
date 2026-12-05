#include "firebase_client.h"
#include "cloud_client.h"
#include "state_manager.h"
#include "storage_db.h"
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#if ENABLE_FIREBASE_BEARSSL
#include <WiFiClientSecure.h>
#endif
#include <ArduinoJson.h>

FirebaseClient firebaseClient;

FirebaseClient::FirebaseClient() :
  _wifiConnected(false),
  _cloudSynced(false),
  _lastSyncMillis(0),
  _lastWifiCheckMillis(0)
{}

void FirebaseClient::begin() {
  #if ENABLE_INTERNET_WIFI
    Serial.println(F("[FIREBASE] Initializing Firebase Realtime Cloud integration..."));
    WiFi.setAutoReconnect(true);
    checkWiFiConnection();
  #else
    Serial.println(F("[FIREBASE] Internet Wi-Fi station disabled. Running local SoftAP only."));
  #endif
}

void FirebaseClient::checkWiFiConnection() {
  if (WiFi.status() == WL_CONNECTED) {
    if (!_wifiConnected) {
      _wifiConnected = true;
      Serial.printf("[FIREBASE] Connected to Internet Wi-Fi! Local IP: %s\n", WiFi.localIP().toString().c_str());
      stateManager.addSystemLog("WIFI", (String("STA Connected! IP: ") + WiFi.localIP().toString()).c_str());
    }
    WiFi.setAutoReconnect(true);
  } else {
    if (_wifiConnected) {
      stateManager.addSystemLog("WIFI_DISC", "STA Wi-Fi disconnected");
    }
    _wifiConnected = false;
    // Prevent STA channel-hopping scans from dropping SoftAP phone clients while STA router is offline
    WiFi.setAutoReconnect(WiFi.softAPgetStationNum() == 0);
  }
}

static bool useFallbackHost = false;
static unsigned long firebaseFailCount = 0;
static bool firebaseDisabled404 = false;

void FirebaseClient::update() {
  #if !ENABLE_INTERNET_WIFI
    return;
  #endif

  unsigned long currentMillis = millis();

  if (currentMillis - _lastWifiCheckMillis >= 5000) {
    _lastWifiCheckMillis = currentMillis;
    checkWiFiConnection();
  }

  if (!_wifiConnected || firebaseDisabled404) return;

#if ENABLE_FIREBASE_BEARSSL
  // Never stall SoftAP clients or active MQTT loop with blocking BearSSL TLS handshakes
  if (WiFi.softAPgetStationNum() > 0 || cloudClient.isConnected()) {
    return;
  }

  // Safety guard: never allocate 20KB+ BearSSL context if free heap is low (prevents OOM panic!)
  if (ESP.getFreeHeap() < 28000) {
    return;
  }

  // Back off Firebase retries if failing so alternate MQTT Cloud & Local AP stay instant
  unsigned long interval = (firebaseFailCount >= 2) ? 180000UL : FIREBASE_SYNC_INTERVAL_MS;
  if (currentMillis - _lastSyncMillis >= interval) {
    _lastSyncMillis = currentMillis;
    syncToFirebase();
    if (_cloudSynced) {
      pollFirebaseCommands();
    }
  }
#endif
}

void FirebaseClient::syncToFirebase() {
#if ENABLE_FIREBASE_BEARSSL
  WiFiClientSecure client;
  client.setInsecure(); // Allows fast HTTPS without maintaining dynamic root certificates
  client.setBufferSizes(2048, 512); // Lower RAM footprint; safe alongside heap guard
  
  HTTPClient http;
  http.setTimeout(2500);

  const char* hostToUse = useFallbackHost ? FIREBASE_HOST_FALLBACK : FIREBASE_HOST;
  String url = String("https://") + hostToUse + "/esp8266_relay/telemetry.json";
  if (strlen(FIREBASE_AUTH) > 0 && strcmp(FIREBASE_AUTH, "YOUR_FIREBASE_DATABASE_SECRET") != 0) {
    url += "?auth=" + String(FIREBASE_AUTH);
  }

  if (http.begin(client, url)) {
    http.addHeader("Content-Type", "application/json");

    String payload = stateManager.getStatusJson(nullptr, nullptr, false);
    int httpCode = http.PUT(payload);
    if (httpCode == 200) {
      firebaseFailCount = 0;
      if (!_cloudSynced && !stateManager.isAckVerified()) {
        stateManager.setAckVerified(true);
        stateManager.addSystemLog("ACK", "Cloud pipeline verified: AP + WiFi + Firebase OK -> 3-Beep Buzzer Sounded.");
        stateManager.soundAckBuzzer();
      }
      if (!_cloudSynced) {
        stateManager.addSystemLog("FIREBASE_OK", "Firebase Cloud Synced OK (HTTP 200)");
      }
      _cloudSynced = true;
    } else {
      _cloudSynced = false;
      firebaseFailCount++;
      if (httpCode == 404 && firebaseFailCount >= 2) {
        // Both primary & fallback Firebase RTDB endpoints returned 404 (not provisioned).
        // Disable background Firebase TLS polling to save 22KB heap & prevent OOM crashes!
        firebaseDisabled404 = true;
        stateManager.addSystemLog("FIREBASE_OFF", "Firebase RTDB 404 on both hosts -> Parked TLS to protect RAM; MQTT Cloud active.");
      } else if (httpCode < 0 || httpCode == 404) {
        useFallbackHost = !useFallbackHost;
      }
      static int lastLoggedCode = 0;
      if (httpCode != lastLoggedCode) {
        lastLoggedCode = httpCode;
        if (httpCode == 404) {
          stateManager.addSystemLog("FIREBASE_404", "Firebase RTDB 404 (Not Created) -> Using Alternate MQTT Cloud!");
        } else if (httpCode == 401 || httpCode == 403) {
          stateManager.addSystemLog("FIREBASE_ERR", "401/403 Denied: Check RTDB Security Rules / Secret");
        } else if (httpCode < 0) {
          stateManager.addSystemLog("FIREBASE_ERR", (String("TLS/Net err: ") + http.errorToString(httpCode)).c_str());
        } else {
          stateManager.addSystemLog("FIREBASE_ERR", (String("HTTP error ") + httpCode).c_str());
        }
      }
    }
    http.end();
  }
#endif
}

void FirebaseClient::pollFirebaseCommands() {
#if ENABLE_FIREBASE_BEARSSL
  WiFiClientSecure client;
  client.setInsecure();
  client.setBufferSizes(4096, 512); // CRITICAL ESP8266 RAM optimization
  
  HTTPClient http;
  http.setTimeout(4500);

  const char* hostToUse = useFallbackHost ? FIREBASE_HOST_FALLBACK : FIREBASE_HOST;
  String url = String("https://") + hostToUse + "/esp8266_relay/commands.json";
  if (strlen(FIREBASE_AUTH) > 0 && strcmp(FIREBASE_AUTH, "YOUR_FIREBASE_DATABASE_SECRET") != 0) {
    url += "?auth=" + String(FIREBASE_AUTH);
  }

  if (http.begin(client, url)) {
    int httpCode = http.GET();
    if (httpCode == 200) {
      String resp = http.getString();
      if (resp != "null" && resp.length() > 5) {
        DynamicJsonDocument doc(512);
        DeserializationError err = deserializeJson(doc, resp);
        if (!err && doc.containsKey("action")) {
          const char* action = doc["action"] | "";
          const char* oneTimeToken = doc["oneTimeToken"] | "";
          const char* requestedBy = doc["requestedBy"] | "FIREBASE_CLOUD";
          uint32_t cmdTs = doc["timestamp"] | 0;

          // Deduplicate & reject stale /commands.json payloads that were not yet overwritten by PUT null
          static uint32_t lastFbCmdTs = 0;
          static char lastFbCmdAction[28] = "";
          if (cmdTs > 1700000000UL && cmdTs == lastFbCmdTs && strcmp(action, lastFbCmdAction) == 0) {
            http.end();
            if (http.begin(client, url)) http.PUT("null");
            http.end();
            return;
          }
          if (cmdTs > 1700000000UL) {
            lastFbCmdTs = cmdTs;
            strncpy(lastFbCmdAction, action, sizeof(lastFbCmdAction) - 1);
            lastFbCmdAction[sizeof(lastFbCmdAction) - 1] = '\0';
          }

          Serial.printf("[FIREBASE] Received Cloud Command: %s (from %s)\n", action, requestedBy);

          uint8_t relayId = doc["relayId"] | 1;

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
          } else if (strcmp(action, "TOGGLE") == 0) {
            stateManager.toggleRelay(relayId, requestedBy);
          } else if (strcmp(action, "RESET_LOCKOUT") == 0) {
            stateManager.resetRelayLockout(relayId, requestedBy);
          } else if (strcmp(action, "SILENCE_SIREN") == 0 || strcmp(action, "STOP_SIREN") == 0) {
            stateManager.stopSiren();
            stateManager.clearPendingAlert();
            stateManager.addSystemLog("SIREN_REMOTE", "Siren silenced via Firebase Cloud.");
          } else if (strcmp(action, "EXTRA_TIME") == 0 || strcmp(action, "GRANT_EXTRA_TIME") == 0) {
            uint16_t mins = doc["minutes"] | 0;
            if (mins == 0 && doc.containsKey("hours")) {
              mins = (uint16_t)((doc["hours"] | 0.0f) * 60.0f);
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
            String err;
            storageDB.setUserStatus(target, status, adminPass, err);
          } else if (strcmp(action, "RESET_PASSWORD") == 0) {
            const char* target = doc["targetUsername"] | (doc["targetUser"] | "");
            const char* authKey = doc["authKey"] | "";
            const char* newPassword = doc["newPassword"] | "";
            String err;
            storageDB.resetUserPassword(target, authKey, newPassword, err);
          } else if (strcmp(action, "CHECK_ACK") == 0 || strcmp(action, "SOUND_ACK") == 0) {
            stateManager.soundAckBuzzer();
            stateManager.setAckVerified(true);
            stateManager.addSystemLog("ACK_CLOUD", "Remote cloud verified ACK handshake. 3-beep buzzer fired.");
          } else if (strcmp(action, "UPDATE_CONFIG") == 0) {
            float onHours = doc["onHours"] | -1.0f;
            float lockoutDays = doc["lockoutDays"] | -1.0f;
            if (onHours > 0 && lockoutDays > 0) {
              stateManager.updateTimers(onHours, lockoutDays);
            }
          }

          // Clear executed command in Firebase
          http.end();
          if (http.begin(client, url)) {
            http.PUT("null");
          }
        }
      }
    }
    http.end();
  }
#endif
}
