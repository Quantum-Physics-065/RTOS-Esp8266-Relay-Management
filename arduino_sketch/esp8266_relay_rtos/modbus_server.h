#pragma once
#include <Arduino.h>
#include <ESP8266WiFi.h>

class ModbusTCPServer {
public:
  ModbusTCPServer();
  void begin();
  void handleClient();
  uint16_t readRegister(uint16_t addr) const;
  bool readCoil(uint16_t addr) const;
  bool readDiscreteInput(uint16_t addr) const;
  bool writeCoil(uint16_t addr, bool wantOn, String& msgOut);
  bool writeRegister(uint16_t addr, uint16_t val, uint8_t* exCodeOut, String& msgOut);
  String getMappingJson() const;

private:
  static const int MAX_MB_CLIENTS = 2;
  WiFiServer _server;
  WiFiClient _clients[MAX_MB_CLIENTS];
  unsigned long _clientLastMs[MAX_MB_CLIENTS];
  bool _running;
  uint8_t _pendingPowerCmd; // 0=none, 1=restart, 2=shutdown
  unsigned long _pendingPowerAtMs;
  char _pendingPowerSrc[16];

  void schedulePowerCmd(uint8_t cmd, const char* src);
  void processFrame(WiFiClient& client, const uint8_t* frame, size_t len);
  void sendException(WiFiClient& client, uint16_t txId, uint8_t unitId, uint8_t fc, uint8_t exCode);
};

extern ModbusTCPServer modbusServer;
