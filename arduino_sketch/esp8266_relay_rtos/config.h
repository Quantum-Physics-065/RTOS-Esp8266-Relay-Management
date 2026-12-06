#pragma once
#include <Arduino.h>

/**
 * =========================================================================
 *                   CYBER-RELAY RTOS FIRMWARE CONFIGURATION
 * =========================================================================
 */

// -------------------------------------------------------------------------
// 1. HARDWARE PIN DEFINITIONS
// -------------------------------------------------------------------------
#define USE_PHYSICAL_GPIO1_FOR_RELAY false // Set to true if physically wired to ESP-01 / TX (GPIO1)

#if USE_PHYSICAL_GPIO1_FOR_RELAY
  #define PIN_RELAY          1    // GPIO1 (TXD0)
#else
  #define PIN_RELAY          5    // GPIO5 (NodeMCU D1) - standard safe pin
#endif

// Touch Sensor Pin (TTP223 Capacitive Touch Module)
#define PIN_TOUCH            4    // GPIO4 (NodeMCU D2)

// Buzzer Output Pin (NodeMCU D8 = GPIO15)
#define PIN_BUZZER           15   // GPIO15 (NodeMCU D8) - Beep on Relay ON/OFF switch
#define MAX_RELAYS           4    // Dynamic multi-relay capacity (Relay 1 to 4)

// Relay Logic (Active LOW or Active HIGH)
#define RELAY_ACTIVE_LEVEL   LOW
#define RELAY_INACTIVE_LEVEL HIGH

// Touch Module Trigger Logic (TTP223 default output is HIGH when touched)
#define TOUCH_ACTIVE_LEVEL   HIGH
#define TOUCH_DEBOUNCE_MS    80

// -------------------------------------------------------------------------
// 2. TIMING CALIBRATION DEFAULTS & OLA EV BATTERY CONSTANTS
// -------------------------------------------------------------------------
#define DEFAULT_ON_HOURS          7.0f     // 7.0 hours standard Ola 4kWh charge cycle (Req 9)
#define MIN_ON_HOURS              0.1f     // Minimum 6 mins (for testing/customizing)
#define MAX_ON_HOURS              48.0f    // Maximum 48 hours

#define OLA_BATTERY_KWH           4.0f     // Ola S1 Pro 4.0 kWh battery pack
#define OLA_BASE_CHARGE_HOURS     7.0f     // 4.0 kWh / 7.0h = ~0.571 kW charger power

// Live Voltage / Current (Amps) / Watt Calculation (W = V * A)
#define MAINS_VOLTAGE_NOMINAL     230.0f   // Standard 230V AC supply
#define OLA_CHARGER_NOMINAL_AMPS  2.484f   // 4000Wh / 7h / 230V = ~2.484 A nominal load
#define ACS712_ADC_ENABLED        false    // Set true if ACS712-20A current sensor connected to A0
#define ACS712_MV_PER_AMP         100.0f   // Sensitivity (100 mV/A for 20A module)

#define DEFAULT_LOCKOUT_DAYS      7.0f     // 7.0 days Sunday-to-Sunday schedule (when ENABLE_LOCKDOWN_COOLDOWN true)
#define MIN_LOCKOUT_DAYS          0.01f    // Minimum (~15 mins for fast testing)
#define MAX_LOCKOUT_DAYS          30.0f    // Maximum 30 days
#define ENABLE_LOCKDOWN_COOLDOWN  true     // Sunday-to-Sunday cooldown active (Mon-Sat blue countdown until Sunday 00:00)
#define ENABLE_FIREBASE_BEARSSL   false    // Keep false so binary stays <460KB for wireless OTA; MQTT+ntfy run BearSSL-free

#define OTA_HOSTNAME              "AetherVolt-8266-OTA"
#define OTA_PASSWORD              ""       // Optional password for ArduinoOTA wireless flashing
#define ENABLE_OTA_SERVER         false    // Main firmware runs lean without OTA; use ota_updater_firmware when flashing OTA
#define OTA_PORT                  500      // Dedicated OTA Updater HTTP Port (:500)
#define ARDUINO_OTA_PORT          8266     // Dedicated ArduinoIDE OTA Port (avoids TCP 500 port collision)
#define OTA_PORT_500_DEFAULT      true     // Default state persisted in Flash (/settings.json)
#define EEPROM_BACKUP_MAGIC       0xA7E95302UL // Dedicated EEPROM (0x3FB000) NV partition signature
#define DEVICE_NAME               "AetherVolt-Core-8266"
#define WATCHDOG_TIMEOUT_SEC      8        // ESP8266 Hardware Watchdog (8 seconds)
#define MIN_SAFE_HEAP_BYTES       5200     // Software Watchdog heap floor protection
#define TIME_WIFI_PRIORITY_SEC    10       // Priority 1: allow Wi-Fi NTP 10s before falling back to Phone AP time

#define SIREN_DURATION_MS         10000    // 10 seconds alarm if disabled D2 touch pressed in lockdown
#define PERSIST_INTERVAL_MS       30000    // Commit state to Flash every 30s

// -------------------------------------------------------------------------
// 3. WI-FI ACCESS POINT & INTERNET STATION CONFIGURATION
// -------------------------------------------------------------------------
#define WIFI_AP_SSID              "AetherVolt_RTOS_AP"
#define WIFI_AP_PASSWORD          "XenOS@123"      // SoftAP password
#define WIFI_AP_CHANNEL           1
#define WIFI_AP_MAX_CONN          8
#define HTTP_SERVER_PORT          80

// -------------------------------------------------------------------------
// 3B. MODBUS TCP SERVER & REGISTER MAPPING (PORT 81)
// -------------------------------------------------------------------------
#define MODBUS_TCP_ENABLED        true
#define MODBUS_TCP_PORT           81       // Dedicated Modbus TCP listener on Port 81
#define MODBUS_SLAVE_ID           1        // Modbus Unit / Slave ID

// Modbus Coils (FC 0x01 Read / FC 0x05 Write Single Coil)
#define MB_COIL_RELAY_1           0        // Relay 1 ON(1) / OFF(0)
#define MB_COIL_RELAY_2           1        // Relay 2 ON(1) / OFF(0)
#define MB_COIL_RELAY_3           2        // Relay 3 ON(1) / OFF(0)
#define MB_COIL_RELAY_4           3        // Relay 4 ON(1) / OFF(0)
#define MB_COIL_OTA_PORT_500      4        // Admin OTA Port 500 Enable(1) / Disable(0)
#define MB_COIL_SIREN_MUTE        5        // Write 1 to silence active tamper siren
#define MB_COIL_SUNDAY_SCHED      6        // Sunday Schedule Lock Enable(1) / Disable(0)
#define MB_COIL_AUTO_SCHED        7        // Auto Daily/Weekly Schedule Enable(1) / Pause(0)
#define MB_COIL_RESET_COOLDOWN    8        // Write 1 to Skip/Reset Cooldown Lockout
#define MB_COIL_MQTT_RECONNECT    9        // Write 1 to Force Cloud MQTT Reconnect
#define MB_COIL_RESTART_ESP       10       // Write 1 (0xFF00) to Restart ESP8266 safely
#define MB_COIL_SHUTDOWN_ESP      11       // Write 1 (0xFF00) to Shutdown ESP (Relays OFF + Persist + DeepSleep)
#define MB_COIL_COUNT             12

// Modbus Discrete Inputs (FC 0x02 Read-Only Bit Status)
#define MB_DI_RELAY_1_ACTIVE      0        // Physical Relay 1 Active
#define MB_DI_TOUCH_ALLOWED       1        // D2 Touch Switch Allowed
#define MB_DI_TIME_SYNCED         2        // Clock Synced (Wi-Fi NTP or Phone AP)
#define MB_DI_NTP_VERIFIED        3        // Priority 1 Wi-Fi NTP Verified
#define MB_DI_WIFI_STA_CONNECTED  4        // Router Wi-Fi Connected
#define MB_DI_MQTT_CONNECTED      5        // Cloud MQTT Connected
#define MB_DI_SIREN_ACTIVE        6        // Tamper Siren Active
#define MB_DI_COUNT               7

// Modbus Input / Holding Registers (FC 0x04 Read Input, FC 0x03 Read Holding, FC 0x06 Write Holding)
#define MB_REG_SYSTEM_MODE        0        // 0=IDLE(Ready), 1=RELAY_ON, 2=LOCKOUT
#define MB_REG_RELAY1_STATE       1        // 0=OFF, 1=ON
#define MB_REG_ON_REM_HIGH        2        // ON Remaining Seconds (High 16-bit word)
#define MB_REG_ON_REM_LOW         3        // ON Remaining Seconds (Low 16-bit word)
#define MB_REG_LOCK_REM_HIGH      4        // Cooldown Remaining Seconds (High 16-bit word)
#define MB_REG_LOCK_REM_LOW       5        // Cooldown Remaining Seconds (Low 16-bit word)
#define MB_REG_VOLTAGE_DV         6        // Mains Voltage in tenths of Volt (2300 = 230.0 V)
#define MB_REG_CURRENT_MA         7        // Load Current in mA (2484 = 2.484 A)
#define MB_REG_WATTS_W            8        // Load Power in Watts (W)
#define MB_REG_SESSION_WH         9        // Active Session Energy (Wh)
#define MB_REG_ESP_TOTAL_MWH10    10       // Stored ESP Total Energy (x0.01 Wh, e.g. 1250 = 12.50 Wh)
#define MB_REG_ESP_CORE_MV        11       // ESP Core Voltage in mV (3300 = 3.30 V)
#define MB_REG_WIFI_RSSI_ABS      12       // |Wi-Fi RSSI| in dBm
#define MB_REG_SOFTAP_STATIONS    13       // Connected SoftAP phone count
#define MB_REG_FREE_HEAP_DIV100   14       // Free Heap RAM (bytes / 100)
#define MB_REG_UPTIME_HIGH        15       // System Uptime Seconds (High 16-bit word)
#define MB_REG_UPTIME_LOW         16       // System Uptime Seconds (Low 16-bit word)
#define MB_REG_EPOCH_HIGH         17       // Current Unix Epoch Seconds (High 16-bit word)
#define MB_REG_EPOCH_LOW          18       // Current Unix Epoch Seconds (Low 16-bit word)
#define MB_REG_TIME_SOURCE        19       // 0=Unsynced, 1=Phone AP Fallback, 2=Wi-Fi NTP Priority 1
#define MB_REG_ON_HOURS_TENTHS    20       // Holding RW: Configured ON Hours x10 (e.g. 70 = 7.0 h)
#define MB_REG_LOCKOUT_DAYS_HUND  21       // Holding RW: Configured Cooldown Days x100 (e.g. 700 = 7.00 d)
#define MB_REG_TOTAL_CYCLES       22       // Total Relay Cycles Counter
#define MB_REG_WDT_FEEDS_LOW      23       // Hardware Watchdog Feeds (Low 16-bit word)
#define MB_REG_EXTRA_REM_MIN      24       // Extra Time Bank Remaining (Minutes)
#define MB_REG_RESTART_CMD        25       // Holding RW: Write 1 (or 0x55AA) to Restart ESP8266
#define MB_REG_SHUTDOWN_CMD       26       // Holding RW: Write 1 (or 0xDEAD) to Shutdown ESP8266
#define MB_REG_EXTRA_TIME_MIN     27       // Holding RW: Write 1..720 mins to Grant Extra Time
#define MB_REG_RELAY_MASK         28       // Holding RW: Relays 1-4 Bitmask (bit0=R1..bit3=R4)
#define MB_REG_AUTO_SCHED_HM      29       // Holding RW: Auto-Schedule HHMM (e.g. 2230 = 22:30)
#define MB_REG_BUZZER_TEST        30       // Holding RW: 1=ACK, 2=OTA_OK, 3=OTA_FAIL, 4=Mute Siren
#define MB_REG_SYS_CTRL           31       // Holding RW: 1=WiFiReconn, 2=MqttReconn, 3=SaveFlash, 4=AllOff, 5=ResetLock, 6=Restart, 7=Shutdown
#define MB_REG_COUNT              32

// Station mode to connect ESP8266 to Home/Internet Wi-Fi for Firebase Cloud Control
#define ENABLE_INTERNET_WIFI      true
#define WIFI_STA_SSID             "Asha"  // Set your local router SSID
#define WIFI_STA_PASSWORD         "1111122418"  // Set your local router Password

// -------------------------------------------------------------------------
// 4. WORLDWIDE CLOUD CONFIGURATION (ALTERNATE MQTT + FIREBASE + NTFY)
// -------------------------------------------------------------------------
// Zero-Config Worldwide MQTT Broker (Works instantly without console DB setup)
#define MQTT_ENABLED              true
#define MQTT_BROKER_PRIMARY       "broker.hivemq.com"
#define MQTT_BROKER_FALLBACK      "broker.emqx.io"
#define MQTT_BROKER_PORT          1883
#define MQTT_TOPIC_PREFIX         "cyberrelay/yash_gajjar_8266"
#define MQTT_SYNC_INTERVAL_MS     4000

// Multi-Phone Push Alert Channel (ntfy.sh) for suspicious activity alerts
#define NTFY_ALERT_HOST           "ntfy.sh"
#define NTFY_ALERT_TOPIC          "cyberrelay_yash_8266_alerts"

// Primary and fallback Firebase endpoints for cyber-relay-rtos-default-rtdb
#define FIREBASE_HOST             "cyber-relay-rtos-default-rtdb-default-rtdb.firebaseio.com"
#define FIREBASE_HOST_FALLBACK    "cyber-relay-rtos-default-rtdb.firebaseio.com"
#define FIREBASE_AUTH             "YOUR_FIREBASE_DATABASE_SECRET" // Or Firebase Auth Token
#define FIREBASE_SYNC_INTERVAL_MS 5000 // Cloud sync frequency

// -------------------------------------------------------------------------
// 5. PREDEFINED USER CREDENTIALS & 3-TIER ARCHITECTURE
// -------------------------------------------------------------------------
// Tier 1: Master Admin (Full Read/Write, System configs, Permission grants)
#define USER1_NAME                "Yash_Gajjar"
#define USER1_PASS                "Iamyashacker@17"
#define USER1_ROLE                "admin"

// Tier 2: Guarded Operator (System access requiring Admin confirmation popup; 1-time session)
#define USER2_NAME                "Mahi_Gajjar"
#define USER2_PASS                "MahiSecure#2026"
#define USER2_ROLE                "guarded_operator"

// Tier 3: Guest Analytics (Read-only, can only view Monthly On/Off Switch Analytics)
#define USER3_NAME                "Guest"
#define USER3_PASS                "Guest@123"
#define USER3_ROLE                "guest_analytics"

#define MAX_USERS                 8
#define INCODE_MASTER_OTP         "170826" // Built-in in-code Admin / Offline verification OTP
#define INCODE_OPERATOR_OTP       "202607" // Built-in in-code Operator fallback OTP
#define FIRMWARE_VERSION          "3.2.5-WDT-LWT"
