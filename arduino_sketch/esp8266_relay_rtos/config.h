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
#define ENABLE_LOCKDOWN_COOLDOWN  false    // Commented/disabled by default: returns to READY instead of multi-day lockdown

#define OTA_HOSTNAME              "AetherVolt-8266-OTA"
#define OTA_PASSWORD              ""       // Optional password for ArduinoOTA wireless flashing
#define OTA_PORT                  500      // Dedicated Admin-Controlled OTA Port (ArduinoOTA + HTTP :500)
#define OTA_PORT_500_DEFAULT      true     // Default state persisted in Flash (/settings.json)
#define DEVICE_NAME               "AetherVolt-Core-8266"
#define WATCHDOG_TIMEOUT_SEC      8        // ESP8266 Hardware Watchdog (8 seconds)
#define MIN_SAFE_HEAP_BYTES       5200     // Software Watchdog heap floor protection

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
