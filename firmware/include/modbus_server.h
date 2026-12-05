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
  String getMappingJson() const;

private:
  static const int MAX_MB_CLIENTS = 2;
  WiFiServer _server;
  WiFiClient _clients[MAX_MB_CLIENTS];
  unsigned long _clientLastMs[MAX_MB_CLIENTS];
  bool _running;

  void processFrame(WiFiClient& client, const uint8_t* frame, size_t len);
  void sendException(WiFiClient& client, uint16_t txId, uint8_t unitId, uint8_t fc, uint8_t exCode);
};

extern ModbusTCPServer modbusServer;
