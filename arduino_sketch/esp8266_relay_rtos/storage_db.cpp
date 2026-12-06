#include "storage_db.h"
#include <LittleFS.h>
#include <EEPROM.h>
#include <ArduinoJson.h>

static uint32_t computeNvChecksum(const ProtectedNvBackup& b) {
  const uint8_t* p = (const uint8_t*)&b;
  size_t len = sizeof(ProtectedNvBackup) - sizeof(uint32_t);
  uint32_t h = 2166136261UL;
  for (size_t i = 0; i < len; i++) {
    h ^= p[i];
    h *= 16777619UL;
  }
  return h;
}

StorageDB storageDB;

StorageDB::StorageDB() : _userCount(0), _fsMounted(false), _extraLogCount(0) {
  memset(_users, 0, sizeof(_users));
  memset(&_analytics, 0, sizeof(_analytics));
  memset(&_oneTimeReq, 0, sizeof(_oneTimeReq));
  memset(_extraLogs, 0, sizeof(_extraLogs));
  memset(_otps, 0, sizeof(_otps));
  strncpy(_analytics.currentMonthYear, "December 2026", sizeof(_analytics.currentMonthYear) - 1);
  _analytics.totalOnSeconds = 0;
  _analytics.totalOffSeconds = 0;
  _analytics.totalCyclesCount = 0;
  _analytics.extraTimeGrantsCount = 0;
  _analytics.extraTimeTotalMinutes = 0;
  _analytics.suspiciousTouchCount = 0;
  strncpy(_analytics.lastMonthYear, "November 2026", sizeof(_analytics.lastMonthYear) - 1);
  _analytics.lastMonthOnSeconds = 0;
  _analytics.lastMonthOffSeconds = 0;
  _analytics.lastMonthExtraCount = 0;
  _analytics.lastMonthExtraMinutes = 0;
  _analytics.lastMonthCycles = 0;
  _oneTimeReq.active = false;
}

bool StorageDB::begin() {
  EEPROM.begin(512);
  bool mounted = false;
  for (int retry = 0; retry < 3; retry++) {
    if (LittleFS.begin()) {
      mounted = true;
      break;
    }
    delay(40);
  }
  if (mounted) {
    _fsMounted = true;
    Serial.println(F("[DB] LittleFS + EEPROM NV partition mounted successfully."));
  } else {
    Serial.println(F("[DB] LittleFS mount failed, formatting & restoring from EEPROM backup..."));
    if (LittleFS.format() && LittleFS.begin()) {
      _fsMounted = true;
      Serial.println(F("[DB] LittleFS formatted cleanly."));
    } else {
      Serial.println(F("[DB] CRITICAL: LittleFS failed to initialize!"));
      _fsMounted = false;
    }
  }

  // Load or seed users
  if (!loadUsersFromFile() || _userCount < 3) {
    seedPredefinedUsers();
    saveUsersToFile();
  }

  // Load monthly analytics & extra time audit logs
  bool hasAnalytics = loadAnalytics(_analytics);
  loadExtraTimeLogs();

  // If LittleFS was freshly formatted/missing after firmware update, auto-restore from dedicated EEPROM (0x3FB000) partition!
  ProtectedNvBackup bk;
  if (_fsMounted && loadNvBackup(bk)) {
    if (!LittleFS.exists("/settings.json")) {
      SystemSettings restored;
      restored.onHours = bk.onHours;
      restored.lockoutDays = bk.lockoutDays;
      restored.otaPort500Enabled = bk.otaPort500Enabled;
      saveSettings(restored);
      Serial.println(F("[DB] Restored settings from protected EEPROM partition!"));
    }
    if (!hasAnalytics || (_analytics.espTotalWh < bk.espTotalWh)) {
      _analytics.totalOnSeconds = bk.totalOnSeconds;
      _analytics.totalOffSeconds = bk.totalOffSeconds;
      _analytics.totalCyclesCount = bk.totalCyclesCount;
      _analytics.espTotalWh = bk.espTotalWh;
      saveAnalytics(_analytics);
      Serial.println(F("[DB] Restored analytics/Wh from protected EEPROM partition!"));
    }
    if (!LittleFS.exists("/schedule_time.json")) {
      ScheduleTimeStore st;
      loadScheduleTime(st);
      st.sundayScheduleEnabled = bk.sundayScheduleEnabled;
      st.autoSchedEnabled = bk.autoSchedEnabled;
      st.autoSchedDay = bk.autoSchedDay;
      st.autoSchedHour = bk.autoSchedHour;
      st.autoSchedMin = bk.autoSchedMin;
      st.autoSchedStopHour = bk.autoSchedStopHour;
      st.autoSchedStopMin = bk.autoSchedStopMin;
      st.sundayChargedSec = bk.sundayChargedSec;
      st.sundayWindowEpoch = bk.sundayWindowEpoch;
      st.targetEndEpoch = bk.targetEndEpoch;
      saveScheduleTime(st);
      Serial.println(F("[DB] Restored schedule & Sunday quota from protected EEPROM partition!"));
    }
  }

  return true;
}

void StorageDB::seedPredefinedUsers() {
  _userCount = 3;

  // 1. Yash_Gajjar: Super Admin (System writes, timers, lockout bypass, permission grants)
  _users[0].id = 1;
  strncpy(_users[0].username, USER1_NAME, sizeof(_users[0].username) - 1);
  strncpy(_users[0].password, USER1_PASS, sizeof(_users[0].password) - 1);
  strncpy(_users[0].role, USER1_ROLE, sizeof(_users[0].role) - 1);
  strncpy(_users[0].status, "active", sizeof(_users[0].status) - 1);
  strncpy(_users[0].created, "2026-11-11", sizeof(_users[0].created) - 1);

  // 2. Mahi_Gajjar: Guarded Operator (Requires Admin confirmation popup for 1-time grant, session then destroyed)
  _users[1].id = 2;
  strncpy(_users[1].username, USER2_NAME, sizeof(_users[1].username) - 1);
  strncpy(_users[1].password, USER2_PASS, sizeof(_users[1].password) - 1);
  strncpy(_users[1].role, USER2_ROLE, sizeof(_users[1].role) - 1);
  strncpy(_users[1].status, "active", sizeof(_users[1].status) - 1);
  strncpy(_users[1].created, "2026-11-11", sizeof(_users[1].created) - 1);

  // 3. Guest: Read-Only Analytics Viewer (Can only view Monthly On/Off Switch Analytics)
  _users[2].id = 3;
  strncpy(_users[2].username, USER3_NAME, sizeof(_users[2].username) - 1);
  strncpy(_users[2].password, USER3_PASS, sizeof(_users[2].password) - 1);
  strncpy(_users[2].role, USER3_ROLE, sizeof(_users[2].role) - 1);
  strncpy(_users[2].status, "active", sizeof(_users[2].status) - 1);
  strncpy(_users[2].created, "2026-11-11", sizeof(_users[2].created) - 1);

  Serial.println(F("[DB] Initialized 3-tier user accounts in Flash:"));
  Serial.printf("[DB] 1. %s (%s) - Master Admin\n", USER1_NAME, USER1_ROLE);
  Serial.printf("[DB] 2. %s (%s) - Guarded Operator (1-time grant)\n", USER2_NAME, USER2_ROLE);
  Serial.printf("[DB] 3. %s (%s) - Guest Analytics\n", USER3_NAME, USER3_ROLE);
}

bool StorageDB::loadUsersFromFile() {
  if (!_fsMounted || !LittleFS.exists("/users.json")) {
    return false;
  }

  File f = LittleFS.open("/users.json", "r");
  if (!f) return false;

  DynamicJsonDocument doc(1536);
  DeserializationError error = deserializeJson(doc, f);
  f.close();

  if (error) {
    Serial.println(F("[DB] Error parsing users.json"));
    return false;
  }

  JsonArray arr = doc["users"].as<JsonArray>();
  _userCount = 0;
  for (JsonObject u : arr) {
    if (_userCount >= MAX_USERS) break;
    _users[_userCount].id = u["id"] | (_userCount + 1);
    strncpy(_users[_userCount].username, u["username"] | "", sizeof(_users[_userCount].username) - 1);
    strncpy(_users[_userCount].password, u["password"] | "", sizeof(_users[_userCount].password) - 1);
    strncpy(_users[_userCount].role, u["role"] | "operator", sizeof(_users[_userCount].role) - 1);
    strncpy(_users[_userCount].status, u["status"] | "active", sizeof(_users[_userCount].status) - 1);
    strncpy(_users[_userCount].created, u["created"] | "2026-11-11", sizeof(_users[_userCount].created) - 1);
    _userCount++;
  }

  // Ensure Yash_Gajjar is always present
  UserRecord adminCheck;
  if (!findUser(USER1_NAME, adminCheck)) {
    return false; // Force re-seed
  }

  Serial.printf("[DB] Loaded %d user(s) from Flash DB.\n", _userCount);
  return true;
}

bool StorageDB::saveUsersToFile() {
  if (!_fsMounted) return false;

  DynamicJsonDocument doc(1536);
  JsonArray arr = doc.createNestedArray("users");

  for (int i = 0; i < _userCount; i++) {
    JsonObject u = arr.createNestedObject();
    u["id"] = _users[i].id;
    u["username"] = _users[i].username;
    u["password"] = _users[i].password;
    u["role"] = _users[i].role;
    u["status"] = _users[i].status;
    u["created"] = _users[i].created;
  }

  File f = LittleFS.open("/users.json", "w");
  if (!f) return false;
  serializeJson(doc, f);
  f.close();
  return true;
}

int StorageDB::getUserCount() {
  return _userCount;
}

bool StorageDB::getUser(int index, UserRecord& user) {
  if (index < 0 || index >= _userCount) return false;
  user = _users[index];
  return true;
}

bool StorageDB::findUser(const char* username, UserRecord& user) {
  for (int i = 0; i < _userCount; i++) {
    if (strcasecmp(_users[i].username, username) == 0) {
      user = _users[i];
      return true;
    }
  }
  return false;
}

bool StorageDB::verifyCredentials(const char* username, const char* password, UserRecord& matchedUser) {
  for (int i = 0; i < _userCount; i++) {
    if (strcasecmp(_users[i].username, username) == 0 && strcmp(_users[i].password, password) == 0) {
      if (strcasecmp(_users[i].status, "disabled") == 0) {
        Serial.printf("[AUTH] Login rejected: user '%s' is temporarily suspended/disabled.\n", username);
        return false;
      }
      matchedUser = _users[i];
      return true;
    }
  }
  return false;
}

bool StorageDB::setUserStatus(const char* targetUsername, const char* newStatus, const char* adminPassword, String& errorMsg) {
  if (!verifyAdminPassword(adminPassword)) {
    errorMsg = "Invalid Admin Master Password. Status change unauthorized.";
    return false;
  }

  int targetIndex = -1;
  for (int i = 0; i < _userCount; i++) {
    if (strcasecmp(_users[i].username, targetUsername) == 0) {
      targetIndex = i;
      break;
    }
  }

  if (targetIndex == -1) {
    errorMsg = "User not found";
    return false;
  }

  strncpy(_users[targetIndex].status, newStatus, sizeof(_users[targetIndex].status) - 1);
  saveUsersToFile();
  Serial.printf("[DB] User %s status updated to: %s\n", targetUsername, newStatus);
  return true;
}

bool StorageDB::resetUserPassword(const char* targetUsername, const char* recoveryKey, const char* newPassword, String& errorMsg) {
  if (!targetUsername || strlen(targetUsername) == 0) {
    errorMsg = "Target username is required";
    return false;
  }
  if (!newPassword || strlen(newPassword) < 4) {
    errorMsg = "New password must be at least 4 characters";
    return false;
  }

  // Find target user
  int targetIndex = -1;
  for (int i = 0; i < _userCount; i++) {
    if (strcasecmp(_users[i].username, targetUsername) == 0) {
      targetIndex = i;
      break;
    }
  }

  if (targetIndex == -1) {
    errorMsg = "User account not found";
    return false;
  }

  // Recovery Verification:
  // 1. Hardware Master Recovery PIN: "CYBER-8266-ROOT" or default AP pass "cyber8266"
  bool hwKeyValid = (recoveryKey && (strcmp(recoveryKey, "CYBER-8266-ROOT") == 0 || strcmp(recoveryKey, "cyber8266") == 0));
  
  // 2. Or Super Admin Password (for non-admin users)
  bool adminKeyValid = (recoveryKey && verifyAdminPassword(recoveryKey));

  if (strcmp(_users[targetIndex].role, "admin") == 0) {
    // Admin password can only be reset with Hardware Master Recovery PIN
    if (!hwKeyValid) {
      errorMsg = "Resetting Super Administrator requires Hardware Master Recovery Key ('CYBER-8266-ROOT')";
      return false;
    }
  } else {
    // Other accounts can be reset with either Admin Password or Hardware Master Recovery Key
    if (!adminKeyValid && !hwKeyValid) {
      errorMsg = "Invalid Recovery Authorization. Enter Admin Password or Hardware Master PIN.";
      return false;
    }
  }

  strncpy(_users[targetIndex].password, newPassword, sizeof(_users[targetIndex].password) - 1);
  saveUsersToFile();
  Serial.printf("[DB] Password for '%s' reset successfully in Flash LittleFS.\n", targetUsername);
  return true;
}

bool StorageDB::verifyAdminPassword(const char* adminPassword) {
  for (int i = 0; i < _userCount; i++) {
    if (strcmp(_users[i].role, "admin") == 0 && strcmp(_users[i].password, adminPassword) == 0) {
      return true;
    }
  }
  return false;
}

// Level 2: One-Time Session Access Flow for Mahi_Gajjar
bool StorageDB::createOneTimeRequest(const char* username, const char* action, String& requestId, String& errorMsg) {
  UserRecord u;
  if (!findUser(username, u)) {
    errorMsg = "User not found";
    return false;
  }

  if (strcmp(u.role, "guarded_operator") != 0 && strcmp(u.role, "admin") != 0) {
    errorMsg = "User does not have system operation privileges";
    return false;
  }

  // Create pending one-time action request
  snprintf(_oneTimeReq.requestId, sizeof(_oneTimeReq.requestId), "req-%lu", millis());
  strncpy(_oneTimeReq.username, username, sizeof(_oneTimeReq.username) - 1);
  strncpy(_oneTimeReq.requestedAction, action, sizeof(_oneTimeReq.requestedAction) - 1);
  _oneTimeReq.requestTime = millis();
  _oneTimeReq.active = true;
  _oneTimeReq.approved = false;
  _oneTimeReq.oneTimeToken[0] = '\0';

  requestId = String(_oneTimeReq.requestId);
  Serial.printf("[AUTH-L2] One-Time Access requested by %s for action '%s' (ReqID: %s)\n", username, action, _oneTimeReq.requestId);
  return true;
}

bool StorageDB::approveOneTimeRequest(const char* adminPassword, String& oneTimeToken, String& errorMsg) {
  if (!verifyAdminPassword(adminPassword)) {
    errorMsg = "Invalid Admin Master Password. Access grant denied.";
    return false;
  }

  if (!_oneTimeReq.active) {
    errorMsg = "No active request waiting for approval.";
    return false;
  }

  _oneTimeReq.approved = true;
  snprintf(_oneTimeReq.oneTimeToken, sizeof(_oneTimeReq.oneTimeToken), "1time-%lu-%04x", millis(), (uint16_t)random(0xFFFF));
  oneTimeToken = String(_oneTimeReq.oneTimeToken);

  Serial.printf("[AUTH-L2] Admin approved 1-time grant for %s. Issued Token: %s\n", _oneTimeReq.username, _oneTimeReq.oneTimeToken);
  return true;
}

bool StorageDB::consumeOneTimeToken(const char* token) {
  if (_oneTimeReq.active && _oneTimeReq.approved) {
    if (strcmp(_oneTimeReq.oneTimeToken, token) == 0) {
      // Token is valid! Destroy session immediately
      Serial.printf("[AUTH-L2] Consumed 1-time token '%s'. Session destroyed immediately.\n", token);
      memset(&_oneTimeReq, 0, sizeof(_oneTimeReq));
      _oneTimeReq.active = false;
      return true;
    }
  }
  return false;
}

void StorageDB::rejectOneTimeRequest() {
  Serial.printf("[AUTH-L2] One-time request %s was rejected/dismissed by Admin.\n", _oneTimeReq.requestId);
  memset(&_oneTimeReq, 0, sizeof(_oneTimeReq));
  _oneTimeReq.active = false;
}

// Monthly Analytics Tracking
void StorageDB::recordStateSecond(bool relayOn) {
  if (relayOn) {
    _analytics.totalOnSeconds++;
  } else {
    _analytics.totalOffSeconds++;
  }
}

void StorageDB::recordEspWattSecond(float espWatts) {
  if (espWatts <= 0.0f) return;
  _analytics.espWattSecAcc += espWatts;
  if (_analytics.espWattSecAcc >= 36.0f) { // Every 0.01 Wh (36 W*s) flush into espTotalWh cleanly
    _analytics.espTotalWh += (_analytics.espWattSecAcc / 3600.0f);
    _analytics.espWattSecAcc = 0.0f;
  }
}

void StorageDB::recordCycleTriggered() {
  _analytics.totalCyclesCount++;
  saveAnalytics(_analytics);
}

void StorageDB::recordSuspiciousTouch() {
  _analytics.suspiciousTouchCount++;
  saveAnalytics(_analytics);
}

bool StorageDB::checkMonthRollover(const char* currentMonthYear) {
  if (!currentMonthYear || strlen(currentMonthYear) < 4) return false;
  if (strcmp(_analytics.currentMonthYear, currentMonthYear) == 0) return false;

  // Month changed! Archive completed month into lastMonth* for Brief Month-End Report
  strncpy(_analytics.lastMonthYear, _analytics.currentMonthYear, sizeof(_analytics.lastMonthYear) - 1);
  _analytics.lastMonthYear[sizeof(_analytics.lastMonthYear) - 1] = '\0';
  _analytics.lastMonthOnSeconds = _analytics.totalOnSeconds;
  _analytics.lastMonthOffSeconds = _analytics.totalOffSeconds;
  _analytics.lastMonthCycles = _analytics.totalCyclesCount;
  _analytics.lastMonthExtraCount = _analytics.extraTimeGrantsCount;
  _analytics.lastMonthExtraMinutes = _analytics.extraTimeTotalMinutes;

  // Reset active month counters
  strncpy(_analytics.currentMonthYear, currentMonthYear, sizeof(_analytics.currentMonthYear) - 1);
  _analytics.currentMonthYear[sizeof(_analytics.currentMonthYear) - 1] = '\0';
  _analytics.totalOnSeconds = 0;
  _analytics.totalOffSeconds = 0;
  _analytics.totalCyclesCount = 0;
  _analytics.extraTimeGrantsCount = 0;
  _analytics.extraTimeTotalMinutes = 0;
  _analytics.suspiciousTouchCount = 0;
  saveAnalytics(_analytics);
  Serial.printf("[DB] Month rollover archived -> %s (extraGrants=%u)\n", _analytics.lastMonthYear, _analytics.lastMonthExtraCount);
  return true;
}

bool StorageDB::loadAnalytics(MonthlyAnalytics& analytics) {
  if (!_fsMounted || !LittleFS.exists("/analytics.json")) {
    return false;
  }

  File f = LittleFS.open("/analytics.json", "r");
  if (!f) return false;

  StaticJsonDocument<512> doc;
  DeserializationError err = deserializeJson(doc, f);
  f.close();
  if (err) return false;

  strncpy(analytics.currentMonthYear, doc["month"] | "December 2026", sizeof(analytics.currentMonthYear) - 1);
  analytics.totalOnSeconds = doc["onSeconds"] | 0;
  analytics.totalOffSeconds = doc["offSeconds"] | 0;
  analytics.totalCyclesCount = doc["cycles"] | 0;
  analytics.extraTimeGrantsCount = doc["extraGrants"] | 0;
  analytics.extraTimeTotalMinutes = doc["extraMins"] | 0;
  analytics.suspiciousTouchCount = doc["suspTouch"] | 0;
  analytics.lastMonthOnSeconds = doc["lastMonthOn"] | 0;
  analytics.lastMonthOffSeconds = doc["lastMonthOff"] | 0;
  strncpy(analytics.lastMonthYear, doc["lastMonthYear"] | "November 2026", sizeof(analytics.lastMonthYear) - 1);
  analytics.lastMonthExtraCount = doc["lastExtraGrants"] | 0;
  analytics.lastMonthExtraMinutes = doc["lastExtraMins"] | 0;
  analytics.lastMonthCycles = doc["lastCycles"] | 0;
  analytics.espTotalWh = doc["espTotalWh"] | 0.0f;
  analytics.espWattSecAcc = 0.0f;
  return true;
}

bool StorageDB::saveAnalytics(const MonthlyAnalytics& analytics) {
  if (!_fsMounted) return false;

  StaticJsonDocument<640> doc;
  doc["month"] = analytics.currentMonthYear;
  doc["onSeconds"] = analytics.totalOnSeconds;
  doc["offSeconds"] = analytics.totalOffSeconds;
  doc["cycles"] = analytics.totalCyclesCount;
  doc["extraGrants"] = analytics.extraTimeGrantsCount;
  doc["extraMins"] = analytics.extraTimeTotalMinutes;
  doc["suspTouch"] = analytics.suspiciousTouchCount;
  doc["lastMonthOn"] = analytics.lastMonthOnSeconds;
  doc["lastMonthOff"] = analytics.lastMonthOffSeconds;
  doc["lastMonthYear"] = analytics.lastMonthYear;
  doc["lastExtraGrants"] = analytics.lastMonthExtraCount;
  doc["lastExtraMins"] = analytics.lastMonthExtraMinutes;
  doc["lastCycles"] = analytics.lastMonthCycles;
  doc["espTotalWh"] = serialized(String(analytics.espTotalWh + (analytics.espWattSecAcc / 3600.0f), 3));

  File f = LittleFS.open("/analytics.json", "w");
  if (!f) return false;
  serializeJson(doc, f);
  f.close();
  return true;
}

String StorageDB::getAnalyticsJson() {
  StaticJsonDocument<768> doc;
  doc["currentMonth"] = _analytics.currentMonthYear;
  doc["totalOnSeconds"] = _analytics.totalOnSeconds;
  doc["totalOffSeconds"] = _analytics.totalOffSeconds;
  doc["totalCyclesCount"] = _analytics.totalCyclesCount;
  doc["extraTimeGrantsCount"] = _analytics.extraTimeGrantsCount;
  doc["extraTimeTotalMinutes"] = _analytics.extraTimeTotalMinutes;
  doc["suspiciousTouchCount"] = _analytics.suspiciousTouchCount;
  doc["scheduleFollowed"] = (_analytics.extraTimeGrantsCount == 0);
  doc["lastMonthYear"] = _analytics.lastMonthYear;
  doc["lastMonthExtraCount"] = _analytics.lastMonthExtraCount;
  doc["lastMonthExtraMinutes"] = _analytics.lastMonthExtraMinutes;
  doc["lastMonthCycles"] = _analytics.lastMonthCycles;
  doc["lastMonthFollowed"] = (_analytics.lastMonthExtraCount == 0);
  
  float onHours = (float)_analytics.totalOnSeconds / 3600.0f;
  float offHours = (float)_analytics.totalOffSeconds / 3600.0f;
  float totalHours = onHours + offHours;
  float dutyPercentage = (totalHours > 0) ? (onHours / totalHours * 100.0f) : 0.0f;

  doc["totalOnHours"] = serialized(String(onHours, 1));
  doc["totalOffHours"] = serialized(String(offHours, 1));
  doc["dutyCyclePercent"] = serialized(String(dutyPercentage, 1));
  doc["espTotalWh"] = serialized(String(_analytics.espTotalWh + (_analytics.espWattSecAcc / 3600.0f), 3));

  String out;
  serializeJson(doc, out);
  return out;
}

bool StorageDB::loadExtraTimeLogs() {
  _extraLogCount = 0;
  if (!_fsMounted || !LittleFS.exists("/extra_logs.json")) {
    return false;
  }
  File f = LittleFS.open("/extra_logs.json", "r");
  if (!f) return false;

  DynamicJsonDocument doc(2048);
  DeserializationError err = deserializeJson(doc, f);
  f.close();
  if (err) return false;

  JsonArray arr = doc["logs"].as<JsonArray>();
  for (JsonObject obj : arr) {
    if (_extraLogCount >= MAX_EXTRA_TIME_LOGS) break;
    ExtraTimeLogEntry& e = _extraLogs[_extraLogCount];
    e.epoch = obj["epoch"] | 0;
    strncpy(e.dateStr, obj["date"] | "Unknown", sizeof(e.dateStr) - 1);
    e.dateStr[sizeof(e.dateStr) - 1] = '\0';
    e.durationMinutes = obj["mins"] | 0;
    strncpy(e.grantedBy, obj["by"] | "Admin", sizeof(e.grantedBy) - 1);
    e.grantedBy[sizeof(e.grantedBy) - 1] = '\0';
    strncpy(e.reason, obj["reason"] | "Extra Time", sizeof(e.reason) - 1);
    e.reason[sizeof(e.reason) - 1] = '\0';
    strncpy(e.monthYear, obj["month"] | _analytics.currentMonthYear, sizeof(e.monthYear) - 1);
    e.monthYear[sizeof(e.monthYear) - 1] = '\0';
    _extraLogCount++;
  }
  return true;
}

bool StorageDB::saveExtraTimeLogs() {
  if (!_fsMounted) return false;
  DynamicJsonDocument doc(2048);
  JsonArray arr = doc.createNestedArray("logs");
  for (int i = 0; i < _extraLogCount; i++) {
    JsonObject obj = arr.createNestedObject();
    obj["epoch"] = _extraLogs[i].epoch;
    obj["date"] = _extraLogs[i].dateStr;
    obj["mins"] = _extraLogs[i].durationMinutes;
    obj["by"] = _extraLogs[i].grantedBy;
    obj["reason"] = _extraLogs[i].reason;
    obj["month"] = _extraLogs[i].monthYear;
  }
  File f = LittleFS.open("/extra_logs.json", "w");
  if (!f) return false;
  serializeJson(doc, f);
  f.close();
  return true;
}

bool StorageDB::recordExtraTimeGrant(uint32_t epoch, const char* dateStr, uint16_t durationMinutes, const char* grantedBy, const char* reason, const char* monthYear) {
  if (monthYear && strlen(monthYear) > 0) {
    checkMonthRollover(monthYear);
  }
  _analytics.extraTimeGrantsCount++;
  _analytics.extraTimeTotalMinutes += durationMinutes;
  saveAnalytics(_analytics);

  if (_extraLogCount >= MAX_EXTRA_TIME_LOGS) {
    for (int i = 0; i < MAX_EXTRA_TIME_LOGS - 1; i++) {
      _extraLogs[i] = _extraLogs[i + 1];
    }
    _extraLogCount = MAX_EXTRA_TIME_LOGS - 1;
  }
  ExtraTimeLogEntry& e = _extraLogs[_extraLogCount++];
  e.epoch = epoch;
  strncpy(e.dateStr, dateStr ? dateStr : "Synced Clock", sizeof(e.dateStr) - 1);
  e.dateStr[sizeof(e.dateStr) - 1] = '\0';
  e.durationMinutes = durationMinutes;
  strncpy(e.grantedBy, grantedBy ? grantedBy : "Yash_Gajjar", sizeof(e.grantedBy) - 1);
  e.grantedBy[sizeof(e.grantedBy) - 1] = '\0';
  strncpy(e.reason, reason ? reason : "Out of Battery Emergency", sizeof(e.reason) - 1);
  e.reason[sizeof(e.reason) - 1] = '\0';
  strncpy(e.monthYear, _analytics.currentMonthYear, sizeof(e.monthYear) - 1);
  e.monthYear[sizeof(e.monthYear) - 1] = '\0';
  return saveExtraTimeLogs();
}

bool StorageDB::loadScheduleTime(ScheduleTimeStore& store) {
  store.lastKnownEpoch = 0;
  store.tzOffsetSec = 19800; // Default IST +5:30
  store.targetEndEpoch = 0;
  store.savedLockoutEndEpoch = 0;
  store.sundayScheduleEnabled = true;
  store.extraTimeRemainingSec = 0;
  store.extraTimeTotalSec = 0;
  store.weeklyExtraMinutes = 0;
  strncpy(store.extraGrantedBy, "Yash_Gajjar", sizeof(store.extraGrantedBy) - 1);
  store.extraGrantedBy[sizeof(store.extraGrantedBy) - 1] = '\0';
  strncpy(store.extraReason, "Out of Battery Emergency", sizeof(store.extraReason) - 1);
  store.extraReason[sizeof(store.extraReason) - 1] = '\0';
  store.autoSchedEnabled = false;
  store.autoSchedDay = -1;
  store.autoSchedHour = 22;
  store.autoSchedMin = 0;
  store.autoSchedStopHour = 5;
  store.autoSchedStopMin = 0;
  store.sundayChargedSec = 0;
  store.sundayWindowEpoch = 0;
  store.valid = false;

  if (!_fsMounted || !LittleFS.exists("/schedule_time.json")) {
    return false;
  }
  File f = LittleFS.open("/schedule_time.json", "r");
  if (!f) return false;
  StaticJsonDocument<640> doc;
  DeserializationError err = deserializeJson(doc, f);
  f.close();
  if (err) return false;

  store.lastKnownEpoch = doc["lastEpoch"] | 0;
  store.tzOffsetSec = doc["tzOffset"] | 19800;
  store.targetEndEpoch = doc["targetEnd"] | 0;
  store.savedLockoutEndEpoch = doc["savedLockoutEnd"] | 0;
  store.sundayScheduleEnabled = doc["sundayRule"] | true;
  store.extraTimeRemainingSec = doc["extraRemSec"] | 0;
  store.extraTimeTotalSec = doc["extraTotSec"] | 0;
  store.weeklyExtraMinutes = doc["weeklyExtraMins"] | 0;
  strncpy(store.extraGrantedBy, doc["extraBy"] | "Yash_Gajjar", sizeof(store.extraGrantedBy) - 1);
  store.extraGrantedBy[sizeof(store.extraGrantedBy) - 1] = '\0';
  strncpy(store.extraReason, doc["extraReason"] | "Out of Battery Emergency", sizeof(store.extraReason) - 1);
  store.extraReason[sizeof(store.extraReason) - 1] = '\0';
  store.autoSchedEnabled = doc["autoSchedEn"] | false;
  store.autoSchedDay = doc["autoSchedDay"] | -1;
  store.autoSchedHour = doc["autoSchedHour"] | 22;
  store.autoSchedMin = doc["autoSchedMin"] | 0;
  store.autoSchedStopHour = doc["autoSchedStopH"] | 5;
  store.autoSchedStopMin = doc["autoSchedStopM"] | 0;
  store.sundayChargedSec = doc["sunChgSec"] | 0;
  store.sundayWindowEpoch = doc["sunWinEp"] | 0;
  store.valid = doc["valid"] | (store.lastKnownEpoch > 1700000000UL);
  return true;
}

bool StorageDB::saveScheduleTime(const ScheduleTimeStore& store) {
  if (!_fsMounted) return false;
  StaticJsonDocument<640> doc;
  doc["lastEpoch"] = store.lastKnownEpoch;
  doc["tzOffset"] = store.tzOffsetSec;
  doc["targetEnd"] = store.targetEndEpoch;
  doc["savedLockoutEnd"] = store.savedLockoutEndEpoch;
  doc["sundayRule"] = store.sundayScheduleEnabled;
  doc["extraRemSec"] = store.extraTimeRemainingSec;
  doc["extraTotSec"] = store.extraTimeTotalSec;
  doc["weeklyExtraMins"] = store.weeklyExtraMinutes;
  doc["extraBy"] = store.extraGrantedBy;
  doc["extraReason"] = store.extraReason;
  doc["autoSchedEn"] = store.autoSchedEnabled;
  doc["autoSchedDay"] = store.autoSchedDay;
  doc["autoSchedHour"] = store.autoSchedHour;
  doc["autoSchedMin"] = store.autoSchedMin;
  doc["autoSchedStopH"] = store.autoSchedStopHour;
  doc["autoSchedStopM"] = store.autoSchedStopMin;
  doc["sunChgSec"] = store.sundayChargedSec;
  doc["sunWinEp"] = store.sundayWindowEpoch;
  doc["valid"] = store.valid;

  File f = LittleFS.open("/schedule_time.json", "w");
  if (!f) return false;
  serializeJson(doc, f);
  f.close();

  // Mirror critical settings + schedule + analytics to dedicated EEPROM sector
  SystemSettings curS;
  loadSettings(curS);
  ProtectedNvBackup bk;
  memset(&bk, 0, sizeof(bk));
  bk.magic = EEPROM_BACKUP_MAGIC;
  bk.onHours = curS.onHours;
  bk.lockoutDays = curS.lockoutDays;
  bk.otaPort500Enabled = curS.otaPort500Enabled;
  bk.sundayScheduleEnabled = store.sundayScheduleEnabled;
  bk.autoSchedEnabled = store.autoSchedEnabled;
  bk.autoSchedDay = store.autoSchedDay;
  bk.autoSchedHour = store.autoSchedHour;
  bk.autoSchedMin = store.autoSchedMin;
  bk.autoSchedStopHour = store.autoSchedStopHour;
  bk.autoSchedStopMin = store.autoSchedStopMin;
  bk.totalOnSeconds = _analytics.totalOnSeconds;
  bk.totalOffSeconds = _analytics.totalOffSeconds;
  bk.totalCyclesCount = _analytics.totalCyclesCount;
  bk.espTotalWh = _analytics.espTotalWh;
  bk.sundayChargedSec = store.sundayChargedSec;
  bk.sundayWindowEpoch = store.sundayWindowEpoch;
  bk.targetEndEpoch = store.targetEndEpoch;
  saveNvBackup(bk);
  return true;
}

bool StorageDB::saveNvBackup(const ProtectedNvBackup& backup) {
  ProtectedNvBackup copy = backup;
  copy.magic = EEPROM_BACKUP_MAGIC;
  copy.checksum = computeNvChecksum(copy);
  static uint32_t s_lastEepromWriteMs = 0;
  static uint32_t s_lastChecksum = 0;
  unsigned long now = millis();
  if (copy.checksum == s_lastChecksum) return true;
  if (s_lastEepromWriteMs != 0 && (now - s_lastEepromWriteMs) < 15000UL) return true;
  EEPROM.put(0, copy);
  bool ok = EEPROM.commit();
  if (ok) {
    s_lastEepromWriteMs = now;
    s_lastChecksum = copy.checksum;
  }
  return ok;
}

bool StorageDB::loadNvBackup(ProtectedNvBackup& backup) {
  EEPROM.get(0, backup);
  if (backup.magic != EEPROM_BACKUP_MAGIC) return false;
  return (computeNvChecksum(backup) == backup.checksum);
}

String StorageDB::getPendingRequestJson() {
  StaticJsonDocument<384> doc;
  doc["active"] = _oneTimeReq.active;
  doc["requestId"] = _oneTimeReq.requestId;
  doc["username"] = _oneTimeReq.username;
  doc["requestedAction"] = _oneTimeReq.requestedAction;
  doc["approved"] = _oneTimeReq.approved;
  doc["oneTimeToken"] = _oneTimeReq.approved ? _oneTimeReq.oneTimeToken : "";
  
  String out;
  serializeJson(doc, out);
  return out;
}

bool StorageDB::registerUserWithAdminApproval(const char* username, const char* password, const char* role, const char* adminPassword, String& errorMsg) {
  if (_userCount >= MAX_USERS) {
    errorMsg = "Database capacity full (Max 5 users)";
    return false;
  }

  if (!verifyAdminPassword(adminPassword)) {
    errorMsg = "Invalid Admin Master Password. Authorization rejected.";
    return false;
  }

  UserRecord dummy;
  if (findUser(username, dummy)) {
    errorMsg = "Username already exists";
    return false;
  }

  uint8_t nextId = 1;
  for (int i = 0; i < _userCount; i++) {
    if (_users[i].id >= nextId) nextId = _users[i].id + 1;
  }

  _users[_userCount].id = nextId;
  strncpy(_users[_userCount].username, username, sizeof(_users[_userCount].username) - 1);
  strncpy(_users[_userCount].password, password, sizeof(_users[_userCount].password) - 1);
  strncpy(_users[_userCount].role, role ? role : "guest_analytics", sizeof(_users[_userCount].role) - 1);
  strncpy(_users[_userCount].status, "active", sizeof(_users[_userCount].status) - 1);
  strncpy(_users[_userCount].created, "2026-11-11", sizeof(_users[_userCount].created) - 1);
  _userCount++;

  saveUsersToFile();
  Serial.printf("[DB] Authorized and enrolled user: %s (Role: %s)\n", username, role);
  return true;
}

bool StorageDB::upsertSyncedUser(const char* username, const char* password, const char* role, const char* status, String& errorMsg) {
  if (!username || strlen(username) < 2) {
    errorMsg = "Username required";
    return false;
  }
  for (int i = 0; i < _userCount; i++) {
    if (strcasecmp(_users[i].username, username) == 0) {
      if (password && strlen(password) >= 3) {
        strncpy(_users[i].password, password, sizeof(_users[i].password) - 1);
      }
      if (role && strlen(role) > 0 && strcmp(_users[i].username, USER1_NAME) != 0) {
        strncpy(_users[i].role, role, sizeof(_users[i].role) - 1);
      }
      if (status && strlen(status) > 0 && strcmp(_users[i].username, USER1_NAME) != 0) {
        strncpy(_users[i].status, status, sizeof(_users[i].status) - 1);
      }
      saveUsersToFile();
      return true;
    }
  }
  if (_userCount >= MAX_USERS) {
    errorMsg = "User database full";
    return false;
  }
  uint8_t nextId = 1;
  for (int i = 0; i < _userCount; i++) {
    if (_users[i].id >= nextId) nextId = _users[i].id + 1;
  }
  _users[_userCount].id = nextId;
  strncpy(_users[_userCount].username, username, sizeof(_users[_userCount].username) - 1);
  strncpy(_users[_userCount].password, (password && strlen(password) > 0) ? password : "CyberUser@2026", sizeof(_users[_userCount].password) - 1);
  strncpy(_users[_userCount].role, (role && strlen(role) > 0) ? role : "guest_analytics", sizeof(_users[_userCount].role) - 1);
  strncpy(_users[_userCount].status, (status && strlen(status) > 0) ? status : "active", sizeof(_users[_userCount].status) - 1);
  strncpy(_users[_userCount].created, "2026-12-03", sizeof(_users[_userCount].created) - 1);
  _userCount++;
  saveUsersToFile();
  return true;
}

bool StorageDB::deleteUser(uint8_t id, String& errorMsg) {
  int targetIndex = -1;
  for (int i = 0; i < _userCount; i++) {
    if (_users[i].id == id) {
      targetIndex = i;
      break;
    }
  }

  if (targetIndex == -1) {
    errorMsg = "User not found";
    return false;
  }

  if (strcmp(_users[targetIndex].username, USER1_NAME) == 0) {
    errorMsg = "Cannot delete Super Administrator (Yash_Gajjar)";
    return false;
  }

  for (int i = targetIndex; i < _userCount - 1; i++) {
    _users[i] = _users[i + 1];
  }
  _userCount--;

  saveUsersToFile();
  Serial.printf("[DB] Deleted user ID: %d\n", id);
  return true;
}

String StorageDB::getUsersJson() {
  DynamicJsonDocument doc(1536);
  JsonArray arr = doc.to<JsonArray>();

  for (int i = 0; i < _userCount; i++) {
    JsonObject u = arr.createNestedObject();
    u["id"] = _users[i].id;
    u["username"] = _users[i].username;
    u["role"] = _users[i].role;
    u["status"] = _users[i].status;
    u["created"] = _users[i].created;
  }

  String output;
  serializeJson(doc, output);
  return output;
}

bool StorageDB::loadSettings(SystemSettings& settings) {
  settings.onHours = DEFAULT_ON_HOURS;
  settings.lockoutDays = DEFAULT_LOCKOUT_DAYS;
  settings.otaPort500Enabled = OTA_PORT_500_DEFAULT;

  if (!_fsMounted || !LittleFS.exists("/settings.json")) {
    return false;
  }

  File f = LittleFS.open("/settings.json", "r");
  if (!f) return false;

  StaticJsonDocument<256> doc;
  DeserializationError err = deserializeJson(doc, f);
  f.close();
  if (err) return false;

  settings.onHours = doc["onHours"] | DEFAULT_ON_HOURS;
  settings.lockoutDays = doc["lockoutDays"] | DEFAULT_LOCKOUT_DAYS;
  settings.otaPort500Enabled = doc.containsKey("otaPort500Enabled") ? (doc["otaPort500Enabled"] | OTA_PORT_500_DEFAULT) : OTA_PORT_500_DEFAULT;

  if (settings.onHours < MIN_ON_HOURS) settings.onHours = MIN_ON_HOURS;
  if (settings.onHours > MAX_ON_HOURS) settings.onHours = MAX_ON_HOURS;
  if (settings.lockoutDays < MIN_LOCKOUT_DAYS) settings.lockoutDays = MIN_LOCKOUT_DAYS;
  if (settings.lockoutDays > MAX_LOCKOUT_DAYS) settings.lockoutDays = MAX_LOCKOUT_DAYS;

  return true;
}

bool StorageDB::saveSettings(const SystemSettings& settings) {
  if (!_fsMounted) return false;

  StaticJsonDocument<256> doc;
  doc["onHours"] = settings.onHours;
  doc["lockoutDays"] = settings.lockoutDays;
  doc["otaPort500Enabled"] = settings.otaPort500Enabled;

  File f = LittleFS.open("/settings.json", "w");
  if (!f) return false;
  serializeJson(doc, f);
  f.close();
  return true;
}

bool StorageDB::loadState(PersistentState& state) {
  state.mode = MODE_IDLE;
  state.onRemainingSec = 0;
  state.lockoutRemainingSec = 0;
  state.totalOnSec = 0;
  state.totalLockoutSec = 0;

  if (!_fsMounted || !LittleFS.exists("/state.json")) {
    return false;
  }

  File f = LittleFS.open("/state.json", "r");
  if (!f) return false;

  StaticJsonDocument<256> doc;
  DeserializationError err = deserializeJson(doc, f);
  f.close();
  if (err) return false;

  uint8_t m = doc["mode"] | 0;
  state.mode = (m <= 2) ? (SystemMode)m : MODE_IDLE;
  state.onRemainingSec = doc["onRemainingSec"] | 0;
  state.lockoutRemainingSec = doc["lockoutRemainingSec"] | 0;
  state.totalOnSec = doc["totalOnSec"] | 0;
  state.totalLockoutSec = doc["totalLockoutSec"] | 0;

  return true;
}

bool StorageDB::saveState(const PersistentState& state) {
  if (!_fsMounted) return false;

  StaticJsonDocument<256> doc;
  doc["mode"] = (uint8_t)state.mode;
  doc["onRemainingSec"] = state.onRemainingSec;
  doc["lockoutRemainingSec"] = state.lockoutRemainingSec;
  doc["totalOnSec"] = state.totalOnSec;
  doc["totalLockoutSec"] = state.totalLockoutSec;

  File f = LittleFS.open("/state.json", "w");
  if (!f) return false;
  serializeJson(doc, f);
  f.close();
  return true;
}

static void computeSaltedOtpHash(const char* username, const char* code, char* outHex, size_t outLen) {
  String combined = String(username ? username : "");
  combined.toLowerCase();
  combined += ":CYBER_OTP_SALT:";
  combined += (code ? code : "");
  uint32_t h = 2166136261UL;
  for (size_t i = 0; i < combined.length(); i++) {
    h ^= (uint8_t)combined[i];
    h *= 16777619UL;
  }
  snprintf(outHex, outLen, "%08lx", (unsigned long)h);
}

bool StorageDB::issueOtpForUser(const char* username, const char* code) {
  if (!username || !code || strlen(username) == 0 || strlen(code) < 4) return false;
  int slot = -1;
  unsigned long nowMs = millis();
  for (int i = 0; i < MAX_USERS; i++) {
    if (_otps[i].valid && strcasecmp(_otps[i].username, username) == 0) {
      slot = i;
      break;
    }
    if (slot == -1 && (!_otps[i].valid || (long)(nowMs - _otps[i].expiresAtMs) > 0)) {
      slot = i;
    }
  }
  if (slot == -1) slot = 0;
  strncpy(_otps[slot].username, username, sizeof(_otps[slot].username) - 1);
  _otps[slot].username[sizeof(_otps[slot].username) - 1] = '\0';
  strncpy(_otps[slot].code, code, sizeof(_otps[slot].code) - 1);
  _otps[slot].code[sizeof(_otps[slot].code) - 1] = '\0';
  computeSaltedOtpHash(username, code, _otps[slot].hash, sizeof(_otps[slot].hash));
  _otps[slot].expiresAtMs = nowMs + 300000UL;
  _otps[slot].valid = true;
  return true;
}

bool StorageDB::verifyOtpForUser(const char* username, const char* code) {
  if (!username || !code || strlen(code) == 0) return false;
  if (strcmp(code, INCODE_MASTER_OTP) == 0 || strcmp(code, INCODE_OPERATOR_OTP) == 0) {
    return true;
  }
  unsigned long nowMs = millis();
  for (int i = 0; i < MAX_USERS; i++) {
    if (_otps[i].valid && strcasecmp(_otps[i].username, username) == 0) {
      if ((long)(nowMs - _otps[i].expiresAtMs) > 0) {
        _otps[i].valid = false;
        return false;
      }
      if (strcmp(_otps[i].code, code) == 0) {
        _otps[i].valid = false;
        return true;
      }
    }
  }
  return false;
}

const OtpEntry* StorageDB::getOtpEntry(int idx) const {
  if (idx < 0 || idx >= MAX_USERS) return nullptr;
  if (!_otps[idx].valid) return nullptr;
  if ((long)(millis() - _otps[idx].expiresAtMs) > 0) return nullptr;
  return &_otps[idx];
}
