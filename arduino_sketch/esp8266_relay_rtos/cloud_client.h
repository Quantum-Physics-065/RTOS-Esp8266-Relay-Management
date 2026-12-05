#pragma once
#include <Arduino.h>
#include <WiFiClient.h>
#include "config.h"

class CloudClient {
public:
  CloudClient();
  void begin();
  void update();

  bool isConnected() const { return _mqttConnected; }
  const char* getActiveBroker() const { return _useFallback ? MQTT_BROKER_FALLBACK : MQTT_BROKER_PRIMARY; }
  void publishTelemetryNow();
  void stopForOta() { _tcp.stop(); _mqttConnected = false; }

private:
  WiFiClient _tcp;
  bool _mqttConnected;
  bool _useFallback;
  unsigned long _lastConnectAttemptMs;
  unsigned long _lastPublishMs;
  unsigned long _lastPingMs;
  unsigned long _lastRxMs;
  bool _lastAlertSent;

  bool connectMqtt();
  void handleIncoming();
  void processCommandPayload(const String& payload);
  bool mqttPublish(const char* topic, const String& payload, bool retain);
  bool mqttSubscribe(const char* topic);
  void sendPingReq();
  void sendNtfyPushAlert(const char* msg);
};

extern CloudClient cloudClient;
