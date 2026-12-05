#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ArduinoOTA.h>
#include "config.h"
#include "storage_db.h"
#include "state_manager.h"
#include "web_server_api.h"
#include "firebase_client.h"
#include "cloud_client.h"
#include "modbus_server.h"
#include "rtos_tasks.h"

// Task 1: High frequency capacitive touch sensor polling & debouncing (15 ms)
void taskTouchSensor() {
  stateManager.handleTouchSensor();
}

// Task 2: 1 Hz Clock Tick & Countdown decrements (1000 ms)
void taskCountdownTick() {
  stateManager.tickOneSecond();
}

static bool g_arduinoOtaActive = false;

// Task 3: Network Web Server, Modbus TCP (Port 81) & Admin-Gated Wireless OTA (4 ms high priority)
void taskNetworkServer() {
  webServerAPI.handleClient();
  if (stateManager.isOtaInProgress()) {
    return; // Reserve CPU/heap strictly for OTA upload stream until finish/abort
  }
  modbusServer.handleClient();
  bool wantOta = stateManager.isOtaPort500Enabled();
  if (wantOta && !g_arduinoOtaActive) {
    ArduinoOTA.setPort(ARDUINO_OTA_PORT);
    ArduinoOTA.begin();
    g_arduinoOtaActive = true;
  } else if (!wantOta && g_arduinoOtaActive) {
    ArduinoOTA.end();
    g_arduinoOtaActive = false;
  }
  if (g_arduinoOtaActive) {
    ArduinoOTA.handle();
  }
}

// Task 4: Firebase Realtime Cloud Synchronization (100 ms loop check)
void taskFirebaseCloud() {
  if (stateManager.isOtaInProgress()) return;
  firebaseClient.update();
}

// Task 4B: Alternate Zero-Config Worldwide MQTT Cloud Synchronization (50 ms)
void taskMqttCloud() {
  if (stateManager.isOtaInProgress()) return;
  cloudClient.update();
}

// Task 5: Background diagnostic logger (60000 ms)
void taskDiagnosticLog() {
  Serial.printf("[DIAG] Heap: %u bytes | Mode: %s | Relay: %d | Cloud: %d (MQTT:%d) | Up: %u s\n",
    ESP.getFreeHeap(),
    stateManager.getModeString(),
    stateManager.isRelayActive(),
    (cloudClient.isConnected() || firebaseClient.isConnected()),
    cloudClient.isConnected(),
    stateManager.getUptime()
  );
}

void setup() {
  #if !USE_PHYSICAL_GPIO1_FOR_RELAY
    Serial.begin(115200);
    delay(200);
    Serial.println();
    Serial.println(F("=================================================="));
    Serial.println(F("   CYBER-RELAY RTOS // ESP8266 MANAGEMENT HUB    "));
    Serial.println(F("=================================================="));
  #endif

  // 1. Initialize Storage & 3-Tier Predefined Users
  storageDB.begin();

  // 2. Initialize Hardware Relay & Touch State Manager
  stateManager.begin();

  // 3. Configure Wi-Fi Dual AP + Station Mode (disable WiFi modem sleep so phone AP stays fast!)
  WiFi.mode(WIFI_AP_STA);
  WiFi.setSleepMode(WIFI_NONE_SLEEP);
  WiFi.softAPConfig(
    IPAddress(192, 168, 4, 1),
    IPAddress(192, 168, 4, 1),
    IPAddress(255, 255, 255, 0)
  );

  bool apStarted = WiFi.softAP(WIFI_AP_SSID, strlen(WIFI_AP_PASSWORD) ? WIFI_AP_PASSWORD : NULL, WIFI_AP_CHANNEL, false, WIFI_AP_MAX_CONN);
  if (apStarted) {
    Serial.printf("[WIFI] Access Point '%s' initialized.\n", WIFI_AP_SSID);
    Serial.printf("[WIFI] Connect to Wi-Fi and browse to: http://%s\n", WiFi.softAPIP().toString().c_str());
    stateManager.addSystemLog("AP_START", (String("SoftAP '") + WIFI_AP_SSID + "' up on " + WiFi.softAPIP().toString()).c_str());
  }

  #if ENABLE_INTERNET_WIFI
    if (strlen(WIFI_STA_SSID) > 0 && strcmp(WIFI_STA_SSID, "Home_WiFi_Name") != 0) {
      WiFi.begin(WIFI_STA_SSID, WIFI_STA_PASSWORD);
      Serial.printf("[WIFI] Connecting to Internet Router: %s\n", WIFI_STA_SSID);
      stateManager.addSystemLog("WIFI_STA", (String("Connecting to ") + WIFI_STA_SSID).c_str());
    }
  #endif

  // 4. Start Web Server (Port 80), HTTP OTA Server (Port 500), Modbus TCP (Port 81) & ArduinoOTA (Port 8266)
  webServerAPI.begin();
  modbusServer.begin();
  ArduinoOTA.setPort(ARDUINO_OTA_PORT);
  ArduinoOTA.setHostname(OTA_HOSTNAME);
  if (strlen(OTA_PASSWORD) > 0) ArduinoOTA.setPassword(OTA_PASSWORD);
  ArduinoOTA.onStart([]() {
    stateManager.setOtaInProgress(true);
    stateManager.addSystemLog("OTA", "ArduinoOTA update started");
  });
  ArduinoOTA.onEnd([]() {
    stateManager.setOtaInProgress(false);
    Serial.println(F("\n[OTA] Update OK -> 3 Beeps!"));
    stateManager.soundOtaOkBeeps(true);
  });
  ArduinoOTA.onError([](ota_error_t err) {
    stateManager.setOtaInProgress(false);
    Serial.printf("\n[OTA] Error[%u] -> 2 Long Beeps!\n", (unsigned)err);
    stateManager.addSystemLog("OTA_ERR", "Wireless OTA update failed");
    stateManager.soundOtaFailBeeps(true);
  });
  if (stateManager.isOtaPort500Enabled()) {
    ArduinoOTA.begin();
    g_arduinoOtaActive = true;
  }

  // 5. Initialize Cloud Clients (Firebase + Alternate Worldwide MQTT)
  firebaseClient.begin();
  cloudClient.begin();

  // 6. Register RTOS Priority Tasks
  rtosScheduler.registerTask("NetworkServer", 4, taskNetworkServer);
  rtosScheduler.registerTask("TouchSensor", 15, taskTouchSensor);
  rtosScheduler.registerTask("CountdownTick", 1000, taskCountdownTick);
  rtosScheduler.registerTask("FirebaseCloud", 120, taskFirebaseCloud);
  rtosScheduler.registerTask("MqttCloud", 45, taskMqttCloud);
  rtosScheduler.registerTask("Diagnostics", 60000, taskDiagnosticLog);
  rtosScheduler.begin();

  // Enable 8-second ESP8266 Hardware Watchdog Timer (auto-reset on infinite loops/hangs)
  ESP.wdtDisable();
  ESP.wdtEnable(WDTO_8S);

  // Play Drone Controller Startup Tune on D8 Buzzer!
  stateManager.soundDroneStartupTune();

  Serial.printf("[SYSTEM] %s setup completed. Hardware WDT (8s) + RTOS ready.\n", DEVICE_NAME);
}

void loop() {
  rtosScheduler.run();
  stateManager.updateSiren();
  stateManager.updateWatchdog();
}
