#pragma once
#include <Arduino.h>
#include "config.h"
#include "storage_db.h"

#ifndef MAX_RELAYS
#define MAX_RELAYS 4
#endif

/**
 * Multi-Relay Channel Configuration & Runtime State
 * Allows dynamic addition of separate relays with dedicated
 * ESP8266 GPIO pin bindings, independent countdown timers, and states.
 */
struct RelayChannel {
  uint8_t id;             // 1, 2, 3, 4
  char name[24];          // e.g. "Relay 1 (Main)", "Water Pump"
  int8_t pin;             // ESP8266 GPIO pin (e.g. 5, 14, 12, 13, 16)
  uint8_t activeLevel;    // LOW (0) or HIGH (1)
  float onHours;          // Separate ON duration (e.g. 8.0h)
  float lockoutDays;      // Separate Lockout/OFF duration (e.g. 8.0d)
  bool enabled;           // Active channel flag

  // Independent Runtime State
  SystemMode mode;        // MODE_IDLE, MODE_RELAY_ON, MODE_LOCKOUT
  uint32_t onRemainingSec;
  uint32_t lockoutRemainingSec;
  uint32_t totalOnSec;
  uint32_t totalLockoutSec;
  bool relayActive;
};

struct SystemLogEntry {
  uint32_t uptime;
  char tag[12];
  char msg[64];
};

#define MAX_SYSTEM_LOGS 20

class StateManager {
public:
  StateManager();

  void begin();
  void tickOneSecond();
  void handleTouchSensor();

  // Backward Compatible Primary Relay (Channel 1) Controls
  bool triggerCycle(const char* source = "MANUAL", const char* oneTimeToken = nullptr);
  bool cancelCycle(const char* source = "MANUAL");
  bool resetLockout(const char* source = "ADMIN");
  bool extendActiveTimer(uint32_t additionalSeconds);
  bool updateTimers(float onHours, float lockoutDays);

  // Dynamic Multi-Relay Controls
  int getRelayCount() const { return _relayCount; }
  const RelayChannel* getRelay(int index) const;
  RelayChannel* getRelayById(uint8_t id);
  bool triggerRelay(uint8_t relayId, const char* source = "MANUAL", const char* oneTimeToken = nullptr);
  bool cancelRelay(uint8_t relayId, const char* source = "MANUAL");
  bool restartRelay(uint8_t relayId, const char* source = "MANUAL");
  bool toggleRelay(uint8_t relayId, const char* source = "MANUAL");
  bool resetRelayLockout(uint8_t relayId, const char* source = "ADMIN");
  bool extendRelayTimer(uint8_t relayId, uint32_t additionalSeconds);
  bool shouldReturnIdleOnManualStop(int index) const;

  // Dynamic Relay Addition & Configuration in Settings
  bool addRelay(const char* name, int8_t pin, uint8_t activeLevel, float onHours, float lockoutDays, String& errorMsg);
  bool updateRelay(uint8_t relayId, const char* name, int8_t pin, uint8_t activeLevel, float onHours, float lockoutDays, String& errorMsg);
  bool deleteRelay(uint8_t relayId, String& errorMsg);

  // Hardware Buzzer Feedback on NodeMCU D8 (GPIO15) - High & Low Pitch Siren
  void soundBuzzer(bool turningOn);
  void soundHazardAlarm(bool starting); // Big 3-dual-tone high/low fire/hazard alarm on relay start or stop
  void soundAckBuzzer();                // 3-tone audio acknowledge confirmation
  void soundOtaOkBeeps(bool blocking = false);   // 3 crisp beeps for Wireless OTA Success
  void soundOtaFailBeeps(bool blocking = false); // 2 long beeps for Wireless OTA Fail
  void soundDroneStartupTune();         // FPV/Drone ESC + Flight Controller boot chime (Req 2)
  void triggerSuspiciousAlarm();        // 10-second high/low pitch siren for disabled touch press in lockdown
  void triggerOneMinuteSiren() { triggerSuspiciousAlarm(); }
  void stopSiren();                     // Silence siren immediately
  void updateSiren();                   // Non-blocking pitch alternator and 30s timeout
  void updateWatchdog();                // Hardware WDT feed & Software Task/Heap Watchdog
  uint32_t getWdtFeedCount() const { return _wdtFeedCount; }
  uint32_t getWdtRecoveries() const { return _wdtRecoveries; }
  uint32_t getMinFreeHeap() const { return _minFreeHeap; }
  bool isNtpVerified() const { return _ntpVerified; }
  bool isSirenActive() const { return _sirenActive; }
  uint32_t getSirenRemainingSec() const;

  // Date/Time Sync, Power-Recovery & Fixed Sunday-to-Sunday Schedule (Req 1, 2, 3)
  void syncDateTime(uint32_t epochSec, int32_t tzOffsetSec, const char* source = "PHONE_APP");
  void tryNtpTimeSync();
  bool isTimeSynced() const { return _timeSynced; }
  uint32_t getCurrentEpoch() const { return _currentEpoch; }
  int32_t getTzOffsetSec() const { return _tzOffsetSec; }
  String getCurrentDateStr() const;
  String getDayOfWeekName() const;
  bool isSundayScheduleEnabled() const { return _sundayScheduleEnabled; }
  void setSundayScheduleEnabled(bool enabled);
  void setAutoSchedule(bool enabled, int8_t day, uint8_t hour, uint8_t minute, uint8_t stopHour = 255, uint8_t stopMin = 255);
  bool isAutoScheduleEnabled() const { return _autoSchedEnabled; }
  int8_t getAutoSchedDay() const { return _autoSchedDay; }
  uint8_t getAutoSchedHour() const { return _autoSchedHour; }
  uint8_t getAutoSchedMin() const { return _autoSchedMin; }
  uint8_t getAutoSchedStopHour() const { return _autoSchedStopHour; }
  uint8_t getAutoSchedStopMin() const { return _autoSchedStopMin; }
  bool isSundayPendingExt() const { return _sundayPendingExt; }
  uint32_t getPendingSundaySec() const;
  void persistNow() { persistAllRelays(); }
  void safeRestart(const char* source = "MODBUS_81");
  void safeShutdown(const char* source = "MODBUS_81");

  // Admin Emergency Extra Time Bank (3-5 hours Out-of-Battery Override, Req 2, 3, 4, 5)
  bool grantExtraTime(uint16_t minutes, const char* grantedBy = "Yash_Gajjar", const char* reason = "Out of Battery Emergency");
  bool setExtraTime(uint16_t minutes, const char* adminBy = "Yash_Gajjar");
  bool clearExtraTime(const char* adminBy = "Yash_Gajjar", bool stopActiveRelay = true);
  bool triggerExtraTime(const char* source = "USER_EXTRA");
  bool triggerVirtualTouch(const char* source = "APP_TOUCH");
  uint32_t getExtraTimeRemainingSec() const { return _extraTimeRemainingSec; }
  uint32_t getExtraTimeTotalSec() const { return _extraTimeTotalSec; }

  // Security Alert for Cloud, Firebase & All Phones
  bool hasPendingAlert() const { return _hasPendingAlert; }
  void clearPendingAlert() { _hasPendingAlert = false; }
  const char* getPendingAlertMsg() const { return _alertMsg; }
  bool hasTelemetryDirty() const { return _telemetryDirty; }
  void clearTelemetryDirty() { _telemetryDirty = false; }

  // System & Wireless Log
  void addSystemLog(const char* tag, const char* msg);
  int getSystemLogCount() const { return _logCount; }
  const SystemLogEntry* getSystemLog(int idx) const {
    if (idx >= 0 && idx < _logCount) return &_systemLogs[idx];
    return nullptr;
  }
  bool isAckVerified() const { return _ackVerified; }
  void setAckVerified(bool v) { _ackVerified = v; }
  bool isOtaPort500Enabled() const { return _otaPort500Enabled; }
  void setOtaPort500Enabled(bool enabled);
  bool isOtaInProgress() const { return _otaInProgress; }
  void setOtaInProgress(bool active) { _otaInProgress = active; }

  // Status Getters (Primary Channel 1)
  SystemMode getMode() const { return _relays[0].mode; }
  const char* getModeString() const;
  const char* getRelayModeString(uint8_t relayId) const;
  bool isRelayActive() const { return _relays[0].relayActive; }
  bool isTouchAllowed() const { return _relays[0].mode == MODE_IDLE; }
  bool isChargingAllowed() const { return _relays[0].mode == MODE_IDLE; }
  bool isLockoutActive() const { return _relays[0].mode == MODE_LOCKOUT; }
  
  uint32_t getOnRemainingSec() const { return _relays[0].onRemainingSec; }
  uint32_t getTotalOnSec() const { return _relays[0].totalOnSec; }
  uint32_t getLockoutRemainingSec() const { return _relays[0].lockoutRemainingSec; }
  uint32_t getTotalLockoutSec() const { return _relays[0].totalLockoutSec; }
  
  float getOnHours() const { return _relays[0].onHours; }
  float getLockoutDays() const { return _relays[0].lockoutDays; }
  uint32_t getUptime() const { return _uptimeSeconds; }

  // Live RTOS Power & Energy Snapshot (shared by /api/status, /api/ping, and MQTT telemetry)
  struct LivePowerSnapshot {
    float voltageV;
    float currentA;
    float wattsW;
    float powerFactor;
    float sessionWh;
    float sessionKwh;
    float chargerKw;
    float activeElapsedHrs;
    float espVinVolts;
    float espCoreVolts;
    float espMilliAmps;
    float espAmps;
    float espWatts;
    float espVinWatts;
  };
  LivePowerSnapshot getLivePowerSnapshot() const;

  // JSON summary for API and Firebase (includeLogs=false keeps Serial/Syslogs Local AP only)
  String getStatusJson(const char* currentUsername = nullptr, const char* userRole = nullptr, bool includeLogs = true);

private:
  RelayChannel _relays[MAX_RELAYS];
  int _relayCount;

  // Touch debouncing
  bool _lastTouchReading;
  unsigned long _lastDebounceTime;
  bool _touchTriggered;

  // Siren & Non-Blocking Buzzer Chime State Machine
  bool _sirenActive;
  unsigned long _sirenStartMillis;
  unsigned long _sirenLastToggleMillis;
  bool _sirenPitchHigh;
  uint8_t _chimeMode; // 0=none, 1=hazardStart, 2=hazardStop, 3=ack, 4=otp
  uint8_t _chimeStep;
  unsigned long _chimeNextMs;
  bool _hasPendingAlert;
  char _alertMsg[80];

  // Persistence timing & Real-time Clock / Sunday Schedule
  unsigned long _lastPersistMillis;
  bool _persistPending;
  unsigned long _persistDueMs;
  uint32_t _uptimeSeconds;
  bool _timeSynced;
  uint32_t _currentEpoch;
  int32_t _tzOffsetSec;
  uint32_t _targetEndEpoch;
  uint32_t _savedLockoutEndEpoch;
  bool _sundayScheduleEnabled;
  bool _isExtraTimeSession;
  uint32_t _extraTimeRemainingSec;
  uint32_t _extraTimeTotalSec;
  uint32_t _weeklyExtraMinutes;
  char _extraGrantedBy[20];
  char _extraReason[32];
  bool _telemetryDirty;
  char _scheduleNote[72];
  bool _autoSchedEnabled;
  int8_t _autoSchedDay;
  uint8_t _autoSchedHour;
  uint8_t _autoSchedMin;
  uint8_t _autoSchedStopHour;
  uint8_t _autoSchedStopMin;
  uint32_t _lastAutoTrigMinute;
  uint32_t _lastAutoStopMinute;
  uint32_t _sundayChargedSec;
  uint32_t _sundayWindowEpoch;
  bool _sundayPendingExt;
  bool _phoneSyncedOnce;

  // System & Wireless Event Logs
  SystemLogEntry _systemLogs[MAX_SYSTEM_LOGS];
  int _logCount;
  bool _ackVerified;
  bool _otaPort500Enabled;
  bool _otaInProgress;
  bool _ntpVerified;
  char _timeSource[20];
  uint32_t _wdtFeedCount;
  uint32_t _wdtRecoveries;
  uint32_t _minFreeHeap;
  unsigned long _wifiDownSinceMs;
  unsigned long _lowHeapSinceMs;

  void applyRelayHardware(int index, bool active);
  void transitionRelayTo(int index, SystemMode newMode);
  void persistAllRelays();
  void markPersistPending();
  bool loadAllRelays();
  void recalculateScheduleOnTimeSync(bool hadStoredSchedule, uint32_t storedTargetEnd, uint32_t storedSavedLockout);
  uint32_t computeNextSundayEpoch(uint32_t nowEpoch, int32_t tzOffsetSec, bool forceNextWeek) const;
};

extern StateManager stateManager;
