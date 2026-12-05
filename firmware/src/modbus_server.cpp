#include "modbus_server.h"
#include "config.h"
#include "state_manager.h"
#include "storage_db.h"
#include "cloud_client.h"
#include <ArduinoJson.h>

ModbusTCPServer modbusServer;

ModbusTCPServer::ModbusTCPServer()
  : _server(MODBUS_TCP_PORT), _running(false), _pendingPowerCmd(0), _pendingPowerAtMs(0) {
  for (int i = 0; i < MAX_MB_CLIENTS; i++) {
    _clientLastMs[i] = 0;
  }
  strncpy(_pendingPowerSrc, "MODBUS_81", sizeof(_pendingPowerSrc) - 1);
  _pendingPowerSrc[sizeof(_pendingPowerSrc) - 1] = '\0';
}

void ModbusTCPServer::begin() {
  #if MODBUS_TCP_ENABLED
  if (!_running) {
    _server.begin();
    _server.setNoDelay(true);
    _running = true;
    Serial.printf("[MODBUS] Modbus TCP Server active on Port %d (Slave ID %d, %d coils, %d registers)\n",
      MODBUS_TCP_PORT, MODBUS_SLAVE_ID, MB_COIL_COUNT, MB_REG_COUNT);
    stateManager.addSystemLog("MODBUS", "Modbus TCP Port 81 server online (Full ESP control)");
  }
  #endif
}

void ModbusTCPServer::schedulePowerCmd(uint8_t cmd, const char* src) {
  _pendingPowerCmd = cmd;
  _pendingPowerAtMs = millis() + 260UL;
  strncpy(_pendingPowerSrc, src ? src : "MODBUS_81", sizeof(_pendingPowerSrc) - 1);
  _pendingPowerSrc[sizeof(_pendingPowerSrc) - 1] = '\0';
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
    case MB_COIL_OTA_PORT_500:    return stateManager.isOtaPort500Enabled();
    case MB_COIL_SIREN_MUTE:      return !stateManager.isSirenActive();
    case MB_COIL_SUNDAY_SCHED:    return stateManager.isSundayScheduleEnabled();
    case MB_COIL_AUTO_SCHED:      return stateManager.isAutoScheduleEnabled();
    case MB_COIL_RESET_COOLDOWN:  return !stateManager.isLockoutActive();
    case MB_COIL_MQTT_RECONNECT:  return cloudClient.isConnected();
    case MB_COIL_RESTART_ESP:     return (_pendingPowerCmd == 1);
    case MB_COIL_SHUTDOWN_ESP:    return (_pendingPowerCmd == 2);
    default:                      return false;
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
    case MB_REG_RESTART_CMD:       return (_pendingPowerCmd == 1) ? 1 : 0;
    case MB_REG_SHUTDOWN_CMD:      return (_pendingPowerCmd == 2) ? 1 : 0;
    case MB_REG_EXTRA_TIME_MIN:    return (uint16_t)(stateManager.getExtraTimeTotalSec() / 60UL);
    case MB_REG_RELAY_MASK: {
      uint16_t mask = 0;
      for (int i = 0; i < 4; i++) {
        const RelayChannel* ch = stateManager.getRelay(i);
        if (ch && ch->enabled && ch->relayActive) mask |= (1U << i);
      }
      return mask;
    }
    case MB_REG_AUTO_SCHED_HM:
      return (uint16_t)(stateManager.getAutoSchedHour() * 100U + stateManager.getAutoSchedMin());
    case MB_REG_BUZZER_TEST:       return stateManager.isSirenActive() ? 9 : 0;
    case MB_REG_SYS_CTRL:          return (uint16_t)_pendingPowerCmd;
    default:                       return 0;
  }
}

bool ModbusTCPServer::writeCoil(uint16_t addr, bool wantOn, String& msgOut) {
  if (addr >= MB_COIL_COUNT) {
    msgOut = "Invalid coil address";
    return false;
  }
  if (addr <= MB_COIL_RELAY_4) {
    uint8_t relayId = (uint8_t)(addr + 1);
    bool ok = wantOn ? stateManager.triggerRelay(relayId, "MODBUS_81")
                     : stateManager.cancelRelay(relayId, "MODBUS_81");
    msgOut = String("Relay ") + relayId + (wantOn ? " ON" : " OFF") + (ok ? " OK" : " rejected");
    return true;
  }
  switch (addr) {
    case MB_COIL_OTA_PORT_500:
      stateManager.setOtaPort500Enabled(wantOn);
      msgOut = wantOn ? "OTA Port 500 ENABLED" : "OTA Port 500 DISABLED";
      return true;
    case MB_COIL_SIREN_MUTE:
      if (wantOn) stateManager.stopSiren();
      msgOut = wantOn ? "Siren muted" : "Siren mute cleared";
      return true;
    case MB_COIL_SUNDAY_SCHED:
      stateManager.setSundayScheduleEnabled(wantOn);
      msgOut = wantOn ? "Sunday schedule lock ENABLED" : "Sunday schedule lock DISABLED";
      return true;
    case MB_COIL_AUTO_SCHED:
      stateManager.setAutoSchedule(wantOn, stateManager.getAutoSchedDay(),
        stateManager.getAutoSchedHour(), stateManager.getAutoSchedMin());
      msgOut = wantOn ? "Auto-schedule ARMED" : "Auto-schedule PAUSED";
      return true;
    case MB_COIL_RESET_COOLDOWN:
      if (wantOn) stateManager.resetRelayLockout(1, "MODBUS_81");
      msgOut = "Cooldown lockout reset";
      return true;
    case MB_COIL_MQTT_RECONNECT:
      if (wantOn && WiFi.status() == WL_CONNECTED) {
        cloudClient.publishTelemetryNow();
        stateManager.addSystemLog("MODBUS_MQTT", "Modbus requested Cloud MQTT sync");
      }
      msgOut = "Cloud MQTT sync triggered";
      return true;
    case MB_COIL_RESTART_ESP:
      if (wantOn) {
        schedulePowerCmd(1, "MODBUS_COIL10");
        msgOut = "Restarting ESP8266 cleanly in 260ms...";
      } else {
        msgOut = "Write 1 to Restart coil (10) to reboot";
      }
      return true;
    case MB_COIL_SHUTDOWN_ESP:
      if (wantOn) {
        schedulePowerCmd(2, "MODBUS_COIL11");
        msgOut = "Shutting down ESP8266 (All Relays OFF + Persist + DeepSleep)...";
      } else {
        msgOut = "Write 1 to Shutdown coil (11) to shut down";
      }
      return true;
    default:
      msgOut = "Unsupported coil";
      return false;
  }
}

bool ModbusTCPServer::writeRegister(uint16_t addr, uint16_t val, uint8_t* exCodeOut, String& msgOut) {
  auto setEx = [exCodeOut](uint8_t c) { if (exCodeOut) *exCodeOut = c; };
  switch (addr) {
    case MB_REG_RELAY1_STATE: {
      bool on = (val != 0);
      if (on) stateManager.triggerRelay(1, "MODBUS_81");
      else    stateManager.cancelRelay(1, "MODBUS_81");
      msgOut = on ? "Relay 1 turned ON" : "Relay 1 turned OFF";
      return true;
    }
    case MB_REG_ON_HOURS_TENTHS: {
      float newH = (float)val / 10.0f;
      if (newH < MIN_ON_HOURS || newH > MAX_ON_HOURS) {
        setEx(0x03);
        msgOut = "ON hours out of range (1..480 = 0.1..48.0h)";
        return false;
      }
      stateManager.updateTimers(newH, stateManager.getLockoutDays());
      msgOut = String("Configured ON Hours -> ") + String(newH, 1) + "h";
      return true;
    }
    case MB_REG_LOCKOUT_DAYS_HUND: {
      float newD = (float)val / 100.0f;
      if (newD < MIN_LOCKOUT_DAYS || newD > MAX_LOCKOUT_DAYS) {
        setEx(0x03);
        msgOut = "Cooldown days out of range (1..3000 = 0.01..30.0d)";
        return false;
      }
      stateManager.updateTimers(stateManager.getOnHours(), newD);
      msgOut = String("Configured Cooldown Days -> ") + String(newD, 2) + "d";
      return true;
    }
    case MB_REG_RESTART_CMD: {
      if (val == 1 || val == 0x55AA) {
        schedulePowerCmd(1, "MODBUS_REG25");
        msgOut = "Restart command accepted (Reg 25) -> ESP8266 rebooting in 260ms";
        return true;
      }
      setEx(0x03);
      msgOut = "Write 1 (or 0x55AA) to Reg 25 to Restart ESP8266";
      return false;
    }
    case MB_REG_SHUTDOWN_CMD: {
      if (val == 1 || val == 0xDEAD) {
        schedulePowerCmd(2, "MODBUS_REG26");
        msgOut = "Shutdown command accepted (Reg 26) -> Relays OFF, Flash saved, entering DeepSleep";
        return true;
      }
      setEx(0x03);
      msgOut = "Write 1 (or 0xDEAD) to Reg 26 to Shutdown ESP8266";
      return false;
    }
    case MB_REG_EXTRA_TIME_MIN: {
      if (val < 1 || val > 720) {
        setEx(0x03);
        msgOut = "Extra Time minutes must be 1..720";
        return false;
      }
      stateManager.grantExtraTime(val, "MODBUS_81", "Modbus Emergency Extra Grant");
      msgOut = String("Granted ") + val + " min Extra Time via Modbus Reg 27";
      return true;
    }
    case MB_REG_RELAY_MASK: {
      if (val > 15) {
        setEx(0x03);
        msgOut = "Relay bitmask must be 0..15 (bits 0..3)";
        return false;
      }
      for (int i = 0; i < 4; i++) {
        const RelayChannel* ch = stateManager.getRelay(i);
        if (!ch || !ch->enabled) continue;
        bool want = (val & (1U << i)) != 0;
        if (want && !ch->relayActive) stateManager.triggerRelay(ch->id, "MODBUS_MASK");
        else if (!want && ch->relayActive) stateManager.cancelRelay(ch->id, "MODBUS_MASK");
      }
      msgOut = String("Applied Relays 1-4 Bitmask = 0x") + String(val, HEX);
      return true;
    }
    case MB_REG_AUTO_SCHED_HM: {
      uint16_t hh = val / 100U;
      uint16_t mm = val % 100U;
      if (hh > 23 || mm > 59) {
        setEx(0x03);
        msgOut = "Auto-schedule HHMM must be valid 0000..2359";
        return false;
      }
      stateManager.setAutoSchedule(true, stateManager.getAutoSchedDay(), (uint8_t)hh, (uint8_t)mm);
      msgOut = String("Auto-schedule armed at ") + (hh < 10 ? "0" : "") + hh + ":" + (mm < 10 ? "0" : "") + mm;
      return true;
    }
    case MB_REG_BUZZER_TEST: {
      if (val == 1)      { stateManager.soundAckBuzzer(); msgOut = "Played 3-tone ACK chime"; }
      else if (val == 2) { stateManager.soundOtaOkBeeps(false); msgOut = "Played 3 OTA OK beeps"; }
      else if (val == 3) { stateManager.soundOtaFailBeeps(false); msgOut = "Played 2 long OTA Fail beeps"; }
      else if (val == 4) { stateManager.stopSiren(); msgOut = "Silenced active siren"; }
      else {
        setEx(0x03);
        msgOut = "Buzzer register accepts 1=ACK, 2=OTA_OK, 3=OTA_FAIL, 4=Mute";
        return false;
      }
      return true;
    }
    case MB_REG_SYS_CTRL: {
      if (val == 1) {
        WiFi.reconnect();
        stateManager.addSystemLog("MODBUS_WIFI", "Wi-Fi STA reconnect requested via Modbus Reg 31");
        msgOut = "Wi-Fi STA reconnect triggered";
      } else if (val == 2) {
        cloudClient.publishTelemetryNow();
        msgOut = "Cloud MQTT publish triggered";
      } else if (val == 3) {
        stateManager.persistNow();
        msgOut = "Persisted all state & analytics to Flash";
      } else if (val == 4) {
        for (int i = 0; i < stateManager.getRelayCount(); i++) {
          const RelayChannel* ch = stateManager.getRelay(i);
          if (ch && ch->enabled) stateManager.cancelRelay(ch->id, "MODBUS_ALL_OFF");
        }
        msgOut = "Emergency ALL Relays OFF executed";
      } else if (val == 5) {
        stateManager.resetRelayLockout(1, "MODBUS_81");
        msgOut = "Cooldown reset";
      } else if (val == 6) {
        schedulePowerCmd(1, "MODBUS_REG31");
        msgOut = "Restarting ESP8266 via Reg 31...";
      } else if (val == 7) {
        schedulePowerCmd(2, "MODBUS_REG31");
        msgOut = "Shutting down ESP8266 via Reg 31...";
      } else {
        setEx(0x03);
        msgOut = "SysCtrl accepts 1=WiFiReconn, 2=MqttSync, 3=SaveFlash, 4=AllOff, 5=ResetLock, 6=Restart, 7=Shutdown";
        return false;
      }
      return true;
    }
    default:
      setEx(0x02);
      msgOut = String("Register ") + addr + " is read-only or invalid";
      return false;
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
    String msg;
    if (!writeCoil(startAddr, qtyOrVal == 0xFF00, msg)) {
      sendException(client, txId, unitId, fc, 0x02);
      return;
    }
    memcpy(out, frame, 12);
    client.write(out, 12);
    return;
  }

  if (fc == 0x06) {
    uint8_t ex = 0x02;
    String msg;
    if (!writeRegister(startAddr, qtyOrVal, &ex, msg)) {
      sendException(client, txId, unitId, fc, ex);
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
  if (_pendingPowerCmd != 0 && (long)(millis() - _pendingPowerAtMs) >= 0) {
    uint8_t cmd = _pendingPowerCmd;
    _pendingPowerCmd = 0;
    if (cmd == 1)      stateManager.safeRestart(_pendingPowerSrc);
    else if (cmd == 2) stateManager.safeShutdown(_pendingPowerSrc);
    return;
  }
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
  DynamicJsonDocument doc(3072);
  doc["enabled"] = (bool)MODBUS_TCP_ENABLED;
  doc["port"] = MODBUS_TCP_PORT;
  doc["slaveId"] = MODBUS_SLAVE_ID;
  doc["protocol"] = "Modbus TCP (FC 01, 02, 03, 04, 05, 06)";

  JsonObject coils = doc.createNestedObject("coils");
  coils["0_relay1"] = readCoil(MB_COIL_RELAY_1);
  coils["1_relay2"] = readCoil(MB_COIL_RELAY_2);
  coils["2_relay3"] = readCoil(MB_COIL_RELAY_3);
  coils["3_relay4"] = readCoil(MB_COIL_RELAY_4);
  coils["4_otaPort500"] = readCoil(MB_COIL_OTA_PORT_500);
  coils["5_sirenMute"] = readCoil(MB_COIL_SIREN_MUTE);
  coils["6_sundaySched"] = readCoil(MB_COIL_SUNDAY_SCHED);
  coils["7_autoSched"] = readCoil(MB_COIL_AUTO_SCHED);
  coils["8_resetCooldown"] = readCoil(MB_COIL_RESET_COOLDOWN);
  coils["9_mqttReconnect"] = readCoil(MB_COIL_MQTT_RECONNECT);
  coils["10_restartEsp"] = readCoil(MB_COIL_RESTART_ESP);
  coils["11_shutdownEsp"] = readCoil(MB_COIL_SHUTDOWN_ESP);

  JsonObject discrete = doc.createNestedObject("discreteInputs");
  discrete["0_relay1Active"] = readDiscreteInput(MB_DI_RELAY_1_ACTIVE);
  discrete["1_touchAllowed"] = readDiscreteInput(MB_DI_TOUCH_ALLOWED);
  discrete["2_timeSynced"] = readDiscreteInput(MB_DI_TIME_SYNCED);
  discrete["3_ntpVerified"] = readDiscreteInput(MB_DI_NTP_VERIFIED);
  discrete["4_wifiStaConnected"] = readDiscreteInput(MB_DI_WIFI_STA_CONNECTED);
  discrete["5_mqttConnected"] = readDiscreteInput(MB_DI_MQTT_CONNECTED);
  discrete["6_sirenActive"] = readDiscreteInput(MB_DI_SIREN_ACTIVE);

  JsonArray regs = doc.createNestedArray("registers");
  struct RegMeta { uint16_t addr; const char* name; const char* unit; bool rw; };
  static const RegMeta meta[] = {
    { MB_REG_SYSTEM_MODE,       "SYSTEM_MODE",       "0=IDLE,1=ON,2=LOCK",   false },
    { MB_REG_RELAY1_STATE,      "RELAY1_STATE",      "0=OFF,1=ON",           true  },
    { MB_REG_ON_REM_HIGH,       "ON_REM_SEC_HI",     "s>>16",                false },
    { MB_REG_ON_REM_LOW,        "ON_REM_SEC_LO",     "s&0xFFFF",             false },
    { MB_REG_LOCK_REM_HIGH,     "LOCK_REM_SEC_HI",   "s>>16",                false },
    { MB_REG_LOCK_REM_LOW,      "LOCK_REM_SEC_LO",   "s&0xFFFF",             false },
    { MB_REG_VOLTAGE_DV,        "MAINS_VOLTAGE",     "0.1 V",                false },
    { MB_REG_CURRENT_MA,        "LOAD_CURRENT",      "mA",                   false },
    { MB_REG_WATTS_W,           "LOAD_POWER",        "W",                    false },
    { MB_REG_SESSION_WH,        "SESSION_ENERGY",    "Wh",                   false },
    { MB_REG_ESP_TOTAL_MWH10,   "ESP_TOTAL_WH_X100", "0.01 Wh",              false },
    { MB_REG_ESP_CORE_MV,       "ESP_CORE_MV",       "mV",                   false },
    { MB_REG_WIFI_RSSI_ABS,     "WIFI_RSSI_ABS",     "|dBm|",                false },
    { MB_REG_SOFTAP_STATIONS,   "SOFTAP_STATIONS",   "count",                false },
    { MB_REG_FREE_HEAP_DIV100,  "FREE_HEAP_100B",    "x100 B",               false },
    { MB_REG_UPTIME_HIGH,       "UPTIME_SEC_HI",     "s>>16",                false },
    { MB_REG_UPTIME_LOW,        "UPTIME_SEC_LO",     "s&0xFFFF",             false },
    { MB_REG_EPOCH_HIGH,        "EPOCH_SEC_HI",      "s>>16",                false },
    { MB_REG_EPOCH_LOW,         "EPOCH_SEC_LO",      "s&0xFFFF",             false },
    { MB_REG_TIME_SOURCE,       "TIME_SOURCE",       "0=Wait,1=Phone,2=NTP", false },
    { MB_REG_ON_HOURS_TENTHS,   "ON_HOURS_X10",      "0.1 h (1..480)",       true  },
    { MB_REG_LOCKOUT_DAYS_HUND, "LOCK_DAYS_X100",    "0.01 d (1..3000)",     true  },
    { MB_REG_TOTAL_CYCLES,      "TOTAL_CYCLES",      "count",                false },
    { MB_REG_WDT_FEEDS_LOW,     "WDT_FEEDS_LO",      "count",                false },
    { MB_REG_EXTRA_REM_MIN,     "EXTRA_BANK_MIN",    "min",                  false },
    { MB_REG_RESTART_CMD,       "ESP_RESTART_CMD",   "1 / 0x55AA = Reboot",  true  },
    { MB_REG_SHUTDOWN_CMD,      "ESP_SHUTDOWN_CMD",  "1 / 0xDEAD = Sleep",   true  },
    { MB_REG_EXTRA_TIME_MIN,    "GRANT_EXTRA_MIN",   "1..720 min",           true  },
    { MB_REG_RELAY_MASK,        "RELAYS_1_4_MASK",   "bit0..3 (0..15)",      true  },
    { MB_REG_AUTO_SCHED_HM,     "AUTO_SCHED_HHMM",   "HHMM (e.g. 2230)",     true  },
    { MB_REG_BUZZER_TEST,       "BUZZER_TEST",       "1=ACK,2=OK,3=Fail,4=Mute", true },
    { MB_REG_SYS_CTRL,          "WHOLE_ESP_CTRL",    "1=WiFi,2=MQTT,3=Save,4=AllOff,6=Rst,7=Off", true }
  };
  for (size_t i = 0; i < sizeof(meta) / sizeof(meta[0]); i++) {
    JsonObject r = regs.createNestedObject();
    r["addr"] = meta[i].addr;
    r["name"] = meta[i].name;
    r["val"] = readRegister(meta[i].addr);
    r["unit"] = meta[i].unit;
    r["rw"] = meta[i].rw;
  }

  String out;
  out.reserve(2400);
  serializeJson(doc, out);
  return out;
}
