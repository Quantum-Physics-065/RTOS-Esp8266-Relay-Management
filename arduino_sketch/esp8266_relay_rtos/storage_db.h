#pragma once
#include <Arduino.h>
#include "config.h"

enum SystemMode : uint8_t {
  MODE_IDLE = 0,
  MODE_RELAY_ON = 1,
  MODE_LOCKOUT = 2
};

struct UserRecord {
  uint8_t id;
  char username[24];
  char password[34];
  char role[20];     // "admin", "guarded_operator", "guest_analytics"
  char status[12];   // "active" or "pending"
  char created[16];
};

struct OneTimeAccessRequest {
  char requestId[20];
  char username[24];
  char requestedAction[32]; // e.g. "TRIGGER_RELAY", "SAVE_CONFIG"
  unsigned long requestTime;
  bool active;
  bool approved;
  char oneTimeToken[32];
};

struct MonthlyAnalytics {
  char currentMonthYear[20];  // e.g. "December 2026"
  uint32_t totalOnSeconds;    // Total seconds relay was active this month
  uint32_t totalOffSeconds;   // Total seconds relay was inactive/locked this month
  uint32_t totalCyclesCount;  // Total times relay was turned on this month
  uint16_t extraTimeGrantsCount;   // Number of emergency extra time overrides this month
  uint32_t extraTimeTotalMinutes;  // Total extra minutes granted this month
  uint16_t suspiciousTouchCount;   // Number of unauthorized cooldown touch alarms
  uint32_t lastMonthOnSeconds;
  uint32_t lastMonthOffSeconds;
  char lastMonthYear[20];
  uint16_t lastMonthExtraCount;
  uint32_t lastMonthExtraMinutes;
  uint32_t lastMonthCycles;
  float espTotalWh;           // Cumulative ESP8266 board consumption stored in Watt-hours (Wh)
  float espWattSecAcc;        // Sub-hour Watt-seconds accumulator
};

#define MAX_EXTRA_TIME_LOGS 12

struct ExtraTimeLogEntry {
  uint32_t epoch;
  char dateStr[22];
  uint16_t durationMinutes;
  char grantedBy[20];
  char reason[32];
  char monthYear[20];
};

struct ScheduleTimeStore {
  uint32_t lastKnownEpoch;
  int32_t tzOffsetSec;
  uint32_t targetEndEpoch;      // Target unlock / ON-end timestamp saved across power loss
  uint32_t savedLockoutEndEpoch;// Preserved Sunday-to-Sunday lockout deadline during temp extra time
  bool sundayScheduleEnabled;   // Fixed Sunday-to-Sunday weekly rule
  uint32_t extraTimeRemainingSec;// Saved unused Extra Time Bank (Req 2, 3, 4)
  uint32_t extraTimeTotalSec;    // Total granted Extra Time Bank for progress display
  uint32_t weeklyExtraMinutes;   // Accumulated extra time minutes this week (7h + 3h = 10h)
  char extraGrantedBy[20];
  char extraReason[32];
  bool autoSchedEnabled;         // Daily/weekly timer start -> stop schedule
  int8_t autoSchedDay;           // -1=Daily, 0..6=Sun..Sat
  uint8_t autoSchedHour;         // Start hour 0..23
  uint8_t autoSchedMin;          // Start minute 0..59
  uint8_t autoSchedStopHour;     // Stop hour 0..23
  uint8_t autoSchedStopMin;      // Stop minute 0..59
  uint32_t sundayChargedSec;     // Accumulated Sunday charging seconds (7h allowance tracking)
  uint32_t sundayWindowEpoch;    // Sunday 00:00 week identifier epoch
  bool valid;
};

// Protected Non-Volatile Backup Struct stored in dedicated EEPROM sector (0x3FB000),
// physically isolated from both Sketch flash and LittleFS so updates/OTA never wipe saved data.
struct ProtectedNvBackup {
  uint32_t magic;
  float onHours;
  float lockoutDays;
  bool otaPort500Enabled;
  bool sundayScheduleEnabled;
  bool autoSchedEnabled;
  int8_t autoSchedDay;
  uint8_t autoSchedHour;
  uint8_t autoSchedMin;
  uint8_t autoSchedStopHour;
  uint8_t autoSchedStopMin;
  uint32_t totalOnSeconds;
  uint32_t totalOffSeconds;
  uint32_t totalCyclesCount;
  float espTotalWh;
  uint32_t sundayChargedSec;
  uint32_t sundayWindowEpoch;
  uint32_t targetEndEpoch;
  uint32_t checksum;
};

struct SystemSettings {
  float onHours;
  float lockoutDays;
  bool otaPort500Enabled;
};

struct PersistentState {
  SystemMode mode;
  uint32_t onRemainingSec;
  uint32_t lockoutRemainingSec;
  uint32_t totalOnSec;
  uint32_t totalLockoutSec;
};

struct OtpEntry {
  char username[24];
  char code[8];
  char hash[12];
  unsigned long expiresAtMs;
  bool valid;
};

class StorageDB {
public:
  StorageDB();
  bool begin();

  // Settings Management
  bool loadSettings(SystemSettings& settings);
  bool saveSettings(const SystemSettings& settings);

  // Operational State Persistence
  bool loadState(PersistentState& state);
  bool saveState(const PersistentState& state);

  // Monthly Analytics & Extra Time Audit Logs
  bool loadAnalytics(MonthlyAnalytics& analytics);
  bool saveAnalytics(const MonthlyAnalytics& analytics);
  void recordStateSecond(bool relayOn);
  void recordEspWattSecond(float espWatts);
  void recordCycleTriggered();
  void recordSuspiciousTouch();
  bool checkMonthRollover(const char* currentMonthYear);
  const MonthlyAnalytics& getAnalytics() const { return _analytics; }

  // Extra Time Grant Logs (3-5h Out-of-Battery Admin Overrides)
  bool loadExtraTimeLogs();
  bool saveExtraTimeLogs();
  bool recordExtraTimeGrant(uint32_t epoch, const char* dateStr, uint16_t durationMinutes, const char* grantedBy, const char* reason, const char* monthYear);
  int getExtraTimeLogCount() const { return _extraLogCount; }
  const ExtraTimeLogEntry* getExtraTimeLog(int idx) const {
    if (idx >= 0 && idx < _extraLogCount) return &_extraLogs[idx];
    return nullptr;
  }

  // Real Date/Time & Sunday-to-Sunday Schedule Storage
  bool loadScheduleTime(ScheduleTimeStore& store);
  bool saveScheduleTime(const ScheduleTimeStore& store);

  // Dedicated EEPROM Sector Backup (isolated from Sketch & LittleFS during firmware/OTA updates)
  bool saveNvBackup(const ProtectedNvBackup& backup);
  bool loadNvBackup(ProtectedNvBackup& backup);

  // User Database Operations (3 Predefined Users + Slots)
  int getUserCount();
  bool getUser(int index, UserRecord& user);
  bool findUser(const char* username, UserRecord& user);
  bool verifyCredentials(const char* username, const char* password, UserRecord& matchedUser);
  bool verifyAdminPassword(const char* adminPassword);
  
  // Registration & User Management (Local + Cloud sync)
  bool registerUserWithAdminApproval(const char* username, const char* password, const char* role, const char* adminPassword, String& errorMsg);
  bool upsertSyncedUser(const char* username, const char* password, const char* role, const char* status, String& errorMsg);
  bool setUserStatus(const char* targetUsername, const char* newStatus, const char* adminPassword, String& errorMsg);
  bool resetUserPassword(const char* targetUsername, const char* recoveryKey, const char* newPassword, String& errorMsg);
  inline bool resetUserPassword(const char* targetUsername, const char* recoveryKey, const char* newPassword) {
    String dummyErr;
    return resetUserPassword(targetUsername, recoveryKey, newPassword, dummyErr);
  }
  bool deleteUser(uint8_t id, String& errorMsg);

  // Level 2: One-Time Access Grant for Mahi_Gajjar
  bool createOneTimeRequest(const char* username, const char* action, String& requestId, String& errorMsg);
  bool hasActiveOneTimeRequest() const { return _oneTimeReq.active && !_oneTimeReq.approved; }
  const OneTimeAccessRequest& getOneTimeRequest() const { return _oneTimeReq; }
  bool approveOneTimeRequest(const char* adminPassword, String& oneTimeToken, String& errorMsg);
  bool consumeOneTimeToken(const char* token);
  void rejectOneTimeRequest();

  // Cross-device OTP Store (Admin Phone A -> ESP8266 -> User Phone B)
  bool issueOtpForUser(const char* username, const char* code);
  bool verifyOtpForUser(const char* username, const char* code);
  int getOtpSlotCount() const { return MAX_USERS; }
  const OtpEntry* getOtpEntry(int idx) const;

  // JSON Export helpers
  String getUsersJson();
  String getAnalyticsJson();
  String getPendingRequestJson();

private:
  UserRecord _users[MAX_USERS];
  int _userCount;
  bool _fsMounted;
  MonthlyAnalytics _analytics;
  OneTimeAccessRequest _oneTimeReq;
  ExtraTimeLogEntry _extraLogs[MAX_EXTRA_TIME_LOGS];
  int _extraLogCount;
  OtpEntry _otps[MAX_USERS];

  void seedPredefinedUsers();
  bool loadUsersFromFile();
  bool saveUsersToFile();
};

extern StorageDB storageDB;
