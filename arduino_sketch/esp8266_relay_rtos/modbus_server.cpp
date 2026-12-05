#include "modbus_server.h"
#include "config.h"
#include "state_manager.h"
#include "storage_db.h"
#include "cloud_client.h"
#include <ArduinoJson.h>

ModbusTCPServer modbusServer;

ModbusTCPServer::ModbusTCPServer() : _server(MODBUS_TCP_PORT), _running(false) {
  for (int i = 0; i < MAX_MB_CLIENTS; i++) {
    _clientLastMs[i] = 0;
  }
}

void ModbusTCPServer::begin() {
  #if MODBUS_TCP_ENABLED
  if (!_running) {
    _server.begin();
    _server.setNoDelay(true);
    _running = true;
    Serial.printf("[MODBUS] Modbus TCP Server active on Port %d (Slave ID %d, %d registers)\n",
      MODBUS_TCP_PORT, MODBUS_SLAVE_ID, MB_REG_COUNT);
    stateManager.addSystemLog("MODBUS", "Modbus TCP Port 81 server online");
  }
  #endif
}

bool ModbusTCPServer::readCoil(uint16_t addr) const {
  switch (addr) {
    case MB_COIL_RELAY_1:
    case MB_COIL_RELAY_2:
    case MB_COIL_RELAY_3:
    case MB_COIL_RELAY_4: {
      const RelayChannel* ch = stateManager.getRelay((int)addr);
      return (ch && ch->enabled) ? ch->relayActive : false;
    }
    case MB_COIL_OTA_PORT_500:
      return stateManager.isOtaPort500Enabled();
    case MB_COIL_SIREN_MUTE:
      return !stateManager.isSirenActive();
    default:
      return false;
  }
}

bool ModbusTCPServer::readDiscreteInput(uint16_t addr) const {
  switch (addr) {
    case MB_DI_RELAY_1_ACTIVE:     return stateManager.isRelayActive();
    case MB_DI_TOUCH_ALLOWED:      return stateManager.isTouchAllowed();
    case MB_DI_TIME_SYNCED:        return stateManager.isTimeSynced();
    case MB_DI_NTP_VERIFIED:       return stateManager.isNtpVerified();
    case MB_DI_WIFI_STA_CONNECTED: return (WiFi.status() == WL_CONNECTED);
    case MB_DI_MQTT_CONNECTED:     return cloudClient.isConnected();
    case MB_DI_SIREN_ACTIVE:       return stateManager.isSirenActive();
    default:                       return false;
  }
}

uint16_t ModbusTCPServer::readRegister(uint16_t addr) const {
  StateManager::LivePowerSnapshot snap = stateManager.getLivePowerSnapshot();
  uint32_t onRem = stateManager.getOnRemainingSec();
  uint32_t lockRem = stateManager.getLockoutRemainingSec();
  uint32_t up = stateManager.getUptime();
  uint32_t ep = stateManager.getCurrentEpoch();
  const MonthlyAnalytics& an = storageDB.getAnalytics();
  float espWh = an.espTotalWh + (an.espWattSecAcc / 3600.0f);

  switch (addr) {
    case MB_REG_SYSTEM_MODE:       return (uint16_t)stateManager.getMode();
    case MB_REG_RELAY1_STATE:      return stateManager.isRelayActive() ? 1 : 0;
    case MB_REG_ON_REM_HIGH:       return (uint16_t)((onRem >> 16) & 0xFFFF);
    case MB_REG_ON_REM_LOW:        return (uint16_t)(onRem & 0xFFFF);
    case MB_REG_LOCK_REM_HIGH:     return (uint16_t)((lockRem >> 16) & 0xFFFF);
    case MB_REG_LOCK_REM_LOW:      return (uint16_t)(lockRem & 0xFFFF);
    case MB_REG_VOLTAGE_DV:        return (uint16_t)(snap.voltageV * 10.0f + 0.5f);
    case MB_REG_CURRENT_MA:        return (uint16_t)(snap.currentA * 1000.0f + 0.5f);
    case MB_REG_WATTS_W:           return (uint16_t)(snap.wattsW + 0.5f);
    case MB_REG_SESSION_WH:        return (uint16_t)(snap.sessionWh + 0.5f);
    case MB_REG_ESP_TOTAL_MWH10: {
      uint32_t centiWh = (uint32_t)(espWh * 100.0f + 0.5f);
      return (centiWh > 65535UL) ? 65535 : (uint16_t)centiWh;
    }
    case MB_REG_ESP_CORE_MV:       return (uint16_t)(snap.espCoreVolts * 1000.0f + 0.5f);
    case MB_REG_WIFI_RSSI_ABS: {
      int r = WiFi.RSSI();
      return (uint16_t)((r < 0) ? -r : r);
    }
    case MB_REG_SOFTAP_STATIONS:   return (uint16_t)WiFi.softAPgetStationNum();
    case MB_REG_FREE_HEAP_DIV100:  return (uint16_t)(ESP.getFreeHeap() / 100UL);
    case MB_REG_UPTIME_HIGH:       return (uint16_t)((up >> 16) & 0xFFFF);
    case MB_REG_UPTIME_LOW:        return (uint16_t)(up & 0xFFFF);
    case MB_REG_EPOCH_HIGH:        return (uint16_t)((ep >> 16) & 0xFFFF);
    case MB_REG_EPOCH_LOW:         return (uint16_t)(ep & 0xFFFF);
    case MB_REG_TIME_SOURCE:
      if (!stateManager.isTimeSynced()) return 0;
      return stateManager.isNtpVerified() ? 2 : 1;
    case MB_REG_ON_HOURS_TENTHS:   return (uint16_t)(stateManager.getOnHours() * 10.0f + 0.5f);
    case MB_REG_LOCKOUT_DAYS_HUND: return (uint16_t)(stateManager.getLockoutDays() * 100.0f + 0.5f);
    case MB_REG_TOTAL_CYCLES:      return (uint16_t)(an.totalCyclesCount & 0xFFFF);
    case MB_REG_WDT_FEEDS_LOW:     return (uint16_t)(stateManager.getWdtFeedCount() & 0xFFFF);
    case MB_REG_EXTRA_REM_MIN:     return (uint16_t)(stateManager.getExtraTimeRemainingSec() / 60UL);
    default:                       return 0;
  }
}

void ModbusTCPServer::sendException(WiFiClient& client, uint16_t txId, uint8_t unitId, uint8_t fc, uint8_t exCode) {
  uint8_t resp[9];
  resp[0] = (uint8_t)(txId >> 8);
  resp[1] = (uint8_t)(txId & 0xFF);
  resp[2] = 0x00;
  resp[3] = 0x00;
  resp[4] = 0x00;
  resp[5] = 0x03;
  resp[6] = unitId;
  resp[7] = (uint8_t)(fc | 0x80);
  resp[8] = exCode;
  client.write(resp, 9);
}

void ModbusTCPServer::processFrame(WiFiClient& client, const uint8_t* frame, size_t len) {
  if (len < 12) return;
  uint16_t txId = ((uint16_t)frame[0] << 8) | frame[1];
  uint16_t proto = ((uint16_t)frame[2] << 8) | frame[3];
  uint8_t unitId = frame[6];
  uint8_t fc = frame[7];
  if (proto != 0) return;
  if (unitId != 0 && unitId != 0xFF && unitId != MODBUS_SLAVE_ID) return;

  uint16_t startAddr = ((uint16_t)frame[8] << 8) | frame[9];
  uint16_t qtyOrVal  = ((uint16_t)frame[10] << 8) | frame[11];

  uint8_t out[128];
  out[0] = (uint8_t)(txId >> 8);
  out[1] = (uint8_t)(txId & 0xFF);
  out[2] = 0x00;
  out[3] = 0x00;
  out[6] = unitId;
  out[7] = fc;

  if (fc == 0x01 || fc == 0x02) {
    uint16_t limit = (fc == 0x01) ? MB_COIL_COUNT : MB_DI_COUNT;
    if (qtyOrVal == 0 || (uint32_t)startAddr + qtyOrVal > limit) {
      sendException(client, txId, unitId, fc, 0x02);
      return;
    }
    uint8_t byteCount = (uint8_t)((qtyOrVal + 7) / 8);
    if (9 + byteCount > sizeof(out)) {
      sendException(client, txId, unitId, fc, 0x03);
      return;
    }
    memset(out + 9, 0, byteCount);
    for (uint16_t i = 0; i < qtyOrVal; i++) {
      bool bit = (fc == 0x01) ? readCoil(startAddr + i) : readDiscreteInput(startAddr + i);
      if (bit) out[9 + (i / 8)] |= (uint8_t)(1U << (i % 8));
    }
    uint16_t pduLen = 3 + byteCount;
    out[4] = (uint8_t)(pduLen >> 8);
    out[5] = (uint8_t)(pduLen & 0xFF);
    out[8] = byteCount;
    client.write(out, 9 + byteCount);
    return;
  }

  if (fc == 0x03 || fc == 0x04) {
    if (qtyOrVal == 0 || qtyOrVal > 56 || (uint32_t)startAddr + qtyOrVal > MB_REG_COUNT) {
      sendException(client, txId, unitId, fc, 0x02);
      return;
    }
    uint8_t byteCount = (uint8_t)(qtyOrVal * 2);
    for (uint16_t i = 0; i < qtyOrVal; i++) {
      uint16_t val = readRegister(startAddr + i);
      out[9 + (i * 2)]     = (uint8_t)(val >> 8);
      out[9 + (i * 2) + 1] = (uint8_t)(val & 0xFF);
    }
    uint16_t pduLen = 3 + byteCount;
    out[4] = (uint8_t)(pduLen >> 8);
    out[5] = (uint8_t)(pduLen & 0xFF);
    out[8] = byteCount;
    client.write(out, 9 + byteCount);
    return;
  }

  if (fc == 0x05) {
    if (startAddr >= MB_COIL_COUNT) {
      sendException(client, txId, unitId, fc, 0x02);
      return;
    }
    bool wantOn = (qtyOrVal == 0xFF00);
    if (startAddr <= MB_COIL_RELAY_4) {
      uint8_t relayId = (uint8_t)(startAddr + 1);
      if (wantOn) stateManager.triggerRelay(relayId, "MODBUS_81");
      else        stateManager.cancelRelay(relayId, "MODBUS_81");
    } else if (startAddr == MB_COIL_OTA_PORT_500) {
      stateManager.setOtaPort500Enabled(wantOn);
    } else if (startAddr == MB_COIL_SIREN_MUTE && wantOn) {
      stateManager.stopSiren();
    }
    // Echo 12-byte FC05 acknowledgement
    memcpy(out, frame, 12);
    client.write(out, 12);
    return;
  }

  if (fc == 0x06) {
    if (startAddr == MB_REG_ON_HOURS_TENTHS) {
      float newH = (float)qtyOrVal / 10.0f;
      if (newH >= MIN_ON_HOURS && newH <= MAX_ON_HOURS) {
        stateManager.updateTimers(newH, stateManager.getLockoutDays());
      } else {
        sendException(client, txId, unitId, fc, 0x03);
        return;
      }
    } else if (startAddr == MB_REG_LOCKOUT_DAYS_HUND) {
      float newD = (float)qtyOrVal / 100.0f;
      if (newD >= MIN_LOCKOUT_DAYS && newD <= MAX_LOCKOUT_DAYS) {
        stateManager.updateTimers(stateManager.getOnHours(), newD);
      } else {
        sendException(client, txId, unitId, fc, 0x03);
        return;
      }
    } else {
      sendException(client, txId, unitId, fc, 0x02);
      return;
    }
    memcpy(out, frame, 12);
    client.write(out, 12);
    return;
  }

  sendException(client, txId, unitId, fc, 0x01);
}

void ModbusTCPServer::handleClient() {
  #if !MODBUS_TCP_ENABLED
    return;
  #endif
  if (!_running || stateManager.isOtaInProgress()) return;

  if (_server.hasClient()) {
    WiFiClient incoming = _server.available();
    bool placed = false;
    for (int i = 0; i < MAX_MB_CLIENTS; i++) {
      if (!_clients[i] || !_clients[i].connected()) {
        _clients[i].stop();
        _clients[i] = incoming;
        _clients[i].setNoDelay(true);
        _clientLastMs[i] = millis();
        placed = true;
        break;
      }
    }
    if (!placed) {
      // Recycle slot 0 if busy
      _clients[0].stop();
      _clients[0] = incoming;
      _clients[0].setNoDelay(true);
      _clientLastMs[0] = millis();
    }
  }

  unsigned long now = millis();
  for (int i = 0; i < MAX_MB_CLIENTS; i++) {
    if (_clients[i] && _clients[i].connected()) {
      int avail = _clients[i].available();
      if (avail >= 12) {
        uint8_t buf[64];
        size_t toRead = (avail > (int)sizeof(buf)) ? sizeof(buf) : (size_t)avail;
        int n = _clients[i].read(buf, toRead);
        if (n >= 12) {
          _clientLastMs[i] = now;
          processFrame(_clients[i], buf, (size_t)n);
        }
      } else if (now - _clientLastMs[i] > 15000UL) {
        _clients[i].stop();
      }
    }
  }
}

String ModbusTCPServer::getMappingJson() const {
  DynamicJsonDocument doc(2048);
  doc["enabled"] = (bool)MODBUS_TCP_ENABLED;
  doc["port"] = MODBUS_TCP_PORT;
  doc["slaveId"] = MODBUS_SLAVE_ID;
  doc["protocol"] = "Modbus TCP (FC 01, 02, 03, 04, 05, 06)";

  JsonObject coils = doc.createNestedObject("coils");
  coils["0_relay1"] = readCoil(MB_COIL_RELAY_1);
  coils["1_relay2"] = readCoil(MB_COIL_RELAY_2);
  coils["4_otaPort500"] = readCoil(MB_COIL_OTA_PORT_500);
  coils["5_sirenMute"] = readCoil(MB_COIL_SIREN_MUTE);

  JsonObject discrete = doc.createNestedObject("discreteInputs");
  discrete["0_relay1Active"] = readDiscreteInput(MB_DI_RELAY_1_ACTIVE);
  discrete["1_touchAllowed"] = readDiscreteInput(MB_DI_TOUCH_ALLOWED);
  discrete["2_timeSynced"] = readDiscreteInput(MB_DI_TIME_SYNCED);
  discrete["3_ntpVerified"] = readDiscreteInput(MB_DI_NTP_VERIFIED);
  discrete["4_wifiStaConnected"] = readDiscreteInput(MB_DI_WIFI_STA_CONNECTED);
  discrete["5_mqttConnected"] = readDiscreteInput(MB_DI_MQTT_CONNECTED);
  discrete["6_sirenActive"] = readDiscreteInput(MB_DI_SIREN_ACTIVE);

  JsonArray regs = doc.createNestedArray("registers");
  struct RegMeta { uint16_t addr; const char* name; const char* unit; };
  static const RegMeta meta[] = {
    { MB_REG_SYSTEM_MODE,       "SYSTEM_MODE",       "0=IDLE,1=ON,2=LOCK" },
    { MB_REG_RELAY1_STATE,      "RELAY1_STATE",      "0=OFF,1=ON" },
    { MB_REG_ON_REM_HIGH,       "ON_REM_SEC_HI",     "s>>16" },
    { MB_REG_ON_REM_LOW,        "ON_REM_SEC_LO",     "s&0xFFFF" },
    { MB_REG_LOCK_REM_HIGH,     "LOCK_REM_SEC_HI",   "s>>16" },
    { MB_REG_LOCK_REM_LOW,      "LOCK_REM_SEC_LO",   "s&0xFFFF" },
    { MB_REG_VOLTAGE_DV,        "MAINS_VOLTAGE",     "0.1 V" },
    { MB_REG_CURRENT_MA,        "LOAD_CURRENT",      "mA" },
    { MB_REG_WATTS_W,           "LOAD_POWER",        "W" },
    { MB_REG_SESSION_WH,        "SESSION_ENERGY",    "Wh" },
    { MB_REG_ESP_TOTAL_MWH10,   "ESP_TOTAL_WH_X100", "0.01 Wh" },
    { MB_REG_ESP_CORE_MV,       "ESP_CORE_MV",       "mV" },
    { MB_REG_WIFI_RSSI_ABS,     "WIFI_RSSI_ABS",     "|dBm|" },
    { MB_REG_SOFTAP_STATIONS,   "SOFTAP_STATIONS",   "count" },
    { MB_REG_FREE_HEAP_DIV100,  "FREE_HEAP_100B",    "x100 B" },
    { MB_REG_UPTIME_HIGH,       "UPTIME_SEC_HI",     "s>>16" },
    { MB_REG_UPTIME_LOW,        "UPTIME_SEC_LO",     "s&0xFFFF" },
    { MB_REG_EPOCH_HIGH,        "EPOCH_SEC_HI",      "s>>16" },
    { MB_REG_EPOCH_LOW,         "EPOCH_SEC_LO",      "s&0xFFFF" },
    { MB_REG_TIME_SOURCE,       "TIME_SOURCE",       "0=Wait,1=Phone,2=NTP" },
    { MB_REG_ON_HOURS_TENTHS,   "ON_HOURS_X10_RW",   "0.1 h" },
    { MB_REG_LOCKOUT_DAYS_HUND, "LOCK_DAYS_X100_RW", "0.01 d" },
    { MB_REG_TOTAL_CYCLES,      "TOTAL_CYCLES",      "count" },
    { MB_REG_WDT_FEEDS_LOW,     "WDT_FEEDS_LO",      "count" },
    { MB_REG_EXTRA_REM_MIN,     "EXTRA_BANK_MIN",    "min" }
  };
  for (size_t i = 0; i < sizeof(meta) / sizeof(meta[0]); i++) {
    JsonObject r = regs.createNestedObject();
    r["addr"] = meta[i].addr;
    r["name"] = meta[i].name;
    r["val"] = readRegister(meta[i].addr);
    r["unit"] = meta[i].unit;
  }

  String out;
  out.reserve(1700);
  serializeJson(doc, out);
  return out;
}
