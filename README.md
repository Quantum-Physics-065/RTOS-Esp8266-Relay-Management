# CYBER-RELAY RTOS // ESP8266 EV Relay Management & Dual Cloud Hub

[![Platform: ESP8266](https://img.shields.io/badge/Platform-ESP8266-red.svg)](https://espressif.com/)
[![Android App](https://img.shields.io/badge/Android-Native%20APK%20(Signed%20%26%20Aligned)-green.svg)](#-android-application--crash-fixes)
[![Cloud: MQTT + Firebase](https://img.shields.io/badge/Cloud-MQTT%20%2B%20Firebase%20RTDB%20%2B%20ntfy-orange.svg)](#-firebase-realtime-database-setup--cloud-architecture)
[![Architecture: 3-Tier Security](https://img.shields.io/badge/Security-3--Tier%20RBAC%20%2B%20OTP%20%26%20QR%20Access-purple.svg)](#-3-tier-user-security-matrix)
[![UI: Multi-Theme Glassy HUD](https://img.shields.io/badge/UI-5%20Themes%20(Obsidian%20%7C%20Glass%20%7C%20Hacker)-gold.svg)](#-mobile-responsive-ui--multi-theme-glassy-architecture)

An industrial-grade **RTOS-based EV & relay controller** for ESP8266 (tuned for **4.0 kWh Ola EV / 7.0 h base weekly schedule**) featuring TTP223 capacitive touch activation (`D2`), piezo buzzer alarms (`D8` drone startup chime + 30 s suspicious-touch siren), unskippable Sunday-to-Sunday lockout cooldowns, **Admin Extra Time Bank** with pause/resume persistence, dual **ESP8266 Board (`3.30 V / mA / W`) + 230 V AC Charger Load** telemetry, **30 s adaptive sync + `/api/ping` live recovery**, **Sidebar OTP & QR Access Desk**, **MQTT + Firebase + ntfy.sh worldwide cloud control**, and a dedicated **Android APK + 4x4/4x6 Home Widget** (`CyberRelay-RTOS.apk`).

---

## ⚡ 3-Tier User Security Matrix & Master Recovery

| User Profile | Default Credentials | Privilege Level | Access Policy |
|---|---|---|---|
| 🛡️ **Tier 1: Super Admin** | `Yash_Gajjar`<br>`Iamyashacker@17` | **Master Control** | Full system read/write, Sunday-to-Sunday schedule calibrations (default 7.0h Ola EV base), manual/touch triggers, emergency cutoff, lockout bypass, **Admin Extra Time Reserve** (`+15m`, `+30m`, `+1h`, `+3h`, `+4h`, `+5h`, or custom hrs/min) with edit/reduce/clear controls, **Sidebar OTP & QR Access Desk**, **temporarily suspend/enable user accounts**, and approve/deny operator requests. |
| ⚡ **Tier 2: Guarded Operator** | `Mahi_Gajjar`<br>`MahiSecure#2026` | **Guarded 1-Time Session** | Can view states and request triggers, but **every action requires instant Admin approval**. An interactive popup appears on `Yash_Gajjar`'s phone. Once authorized with the admin password, the action executes **one time only** and the session token is burned immediately. |
| 👁️ **Tier 3: Guest Analytics** | `Guest`<br>`Guest@123` | **Strict Read-Only** | Hardware controls and calibration sliders are completely locked. Accesses the **Monthly Switch Runtime & Analysis Dashboard** showing total switch ON hours, OFF hours, duty cycle percentage, and completed cycle counts. |

### 🔑 In-App Forgot Password & Flash Recovery:
- If a user forgets their password, they can reset it directly from the app login screen by tapping **"Forgot Password?"**.
- The app verifies authorization against the ESP8266 chip database (`/users.json` on LittleFS flash):
  - **Operator & Guest Accounts:** Can be reset using the **Super Admin Password** (`Iamyashacker@17`) or the Hardware Master Recovery PIN.
  - **Super Admin Account (`Yash_Gajjar`):** Can be reset using the **Hardware Master Recovery PIN**: `CYBER-8266-ROOT` or `cyber8266`.
- Password updates can be performed locally via HTTP (`/api/auth/reset_password`) or remotely via Firebase Cloud (`RESET_PASSWORD` action).

---

## ☁️ Firebase Realtime Database Setup & Cloud Architecture

To monitor, trigger, calibrate, and manage your relay from anywhere in the world over cellular data (4G/5G) or remote Wi-Fi, set up a free Google Firebase Realtime Database (RTDB):

### Step 1: Create a Free Firebase Project
1. Open the [Firebase Console](https://console.firebase.google.com/) and sign in with your Google account.
2. Click **Add project** (or **Create a project**).
3. Name your project (e.g. `cyber-relay-rtos`), disable Google Analytics (optional), and click **Create Project**.

### Step 2: Create the Realtime Database Instance
1. In the left sidebar of the Firebase Console, navigate to **Build > Realtime Database**.
2. Click **Create Database**.
3. Choose a server location closest to your region (e.g., `United States (us-central1)` or `Singapore (asia-southeast1)`) and click **Next**.
4. Select **Start in test mode** and click **Enable**.
5. Copy your **Database URL** displayed at the top of the database viewer:
   ```text
   https://your-project-id-default-rtdb.firebaseio.com/
   ```

### Step 3: Configure Database Security Rules
In the **Rules** tab of your Realtime Database, paste the following rules and click **Publish**:

```json
{
  "rules": {
    "esp8266_relay": {
      ".read": true,
      ".write": true
    }
  }
}
```

> [!TIP]
> If you wish to use Database Secrets / Auth Tokens for authenticated access:
> 1. Go to **Project Settings (gear icon) > Service accounts > Database secrets**.
> 2. Click **Add secret** or copy the existing secret token.
> 3. Paste the secret token into `config.h` (`FIREBASE_AUTH`) and into the Android App's Cloud Config modal.

### Step 4: Configure the ESP8266 Firmware
Open [`firmware/include/config.h`](firmware/include/config.h) or [`arduino_sketch/esp8266_relay_rtos/config.h`](arduino_sketch/esp8266_relay_rtos/config.h):
1. Enable internet uplink and set your home/office Wi-Fi router credentials:
   ```cpp
   #define ENABLE_INTERNET_WIFI      true
   #define WIFI_STA_SSID             "Your_WiFi_Router_Name"
   #define WIFI_STA_PASSWORD         "Your_WiFi_Password"
   ```
2. Set your Firebase host without `https://` and without trailing slashes:
   ```cpp
   #define FIREBASE_HOST             "your-project-id-default-rtdb.firebaseio.com"
   #define FIREBASE_AUTH             "" // Leave empty for test mode or enter secret
   ```

### Step 5: Configure the Android App (No Recompilation Needed!)
You do **not** need to recompile the APK to change Firebase credentials:
1. Open the **CyberRelay RTOS** app on your phone.
2. Go to the **Firebase Cloud & Logs** tab (or tap the **Cloud Log** button in the header).
3. Tap **Network Settings** to open the Cloud Config modal.
4. Paste your **Firebase Realtime Database Host URL** and optional Auth Secret.
5. Tap **Test Ping** to verify connectivity (`Firebase Ping OK (xx ms)`).
6. Tap **Save Settings** — settings persist forever in Android `SharedPreferences`.

### Step 6: Real-Time Cloud Data Structure
```text
/esp8266_relay
  ├── telemetry/
  │     ├── mode: "IDLE" | "RELAY_ON" | "LOCKOUT"
  │     ├── relayState: true | false
  │     ├── onRemainingSec: 28800
  │     ├── lockoutRemainingSec: 0
  │     ├── activeSessionDuration: 28800
  │     ├── wifiRssi: -58
  │     ├── freeHeap: 27940
  │     ├── monthlyAnalytics: { totalOnHours: 124.5, dutyCyclePercent: 16.8, ... }
  │     └── pendingRequest: { active: true, username: "Mahi_Gajjar", action: "TRIGGER" }
  ├── commands/
  │     ├── action: "TRIGGER" | "CANCEL" | "RESET_LOCKOUT" | "EXTEND" | "RESET_PASSWORD" | "SET_USER_STATUS"
  │     ├── requestedBy: "Yash_Gajjar"
  │     └── timestamp: 1731580000
  └── accounts_status/
        ├── Mahi_Gajjar: "active" | "disabled"
        └── Guest: "active" | "disabled"
```

---

## 🔌 Hardware Wiring & Pinout Connection

```
          ┌──────────────────────────────────────────────────────┐
          │                ESP8266 NodeMCU V2/V3                 │
          │                                                      │
          │ [3V3] [GND] [D1/GPIO5] [D2/GPIO4] [D8/GPIO15] [5V]  │
          └──┬─────┬────────┬──────────┬──────────┬────────┬─────┘
             │     │        │          │          │        │
             │     │        │          │          │        └──── +5V VCC to Relay Module
             │     │        │          │          └───────────── +SIG to Piezo Buzzer (D8)
             │     │        │          └──────────────────────── SIG (I/O) to TTP223 Touch (D2)
             │     │        └─────────────────────────────────── IN to 5V Relay Module (D1)
             │     └──────────────────────────────────────────── GND (Common Ground)
             └────────────────────────────────────────────────── +3.3V VCC to TTP223 Touch
```

### Pin Mapping Table:

| Component | Component Pin | ESP8266 NodeMCU Pin | ESP-01 / ESP-12E Pin | Description |
|---|---|---|---|---|
| **5V Relay Module** | `VCC` | `VIN` or `5V` | `5V` External Power | Powered by 5V supply |
| **5V Relay Module** | `GND` | `GND` | `GND` | Common ground |
| **5V Relay Module** | `IN` | `D1` | `GPIO5` | Active-Low Relay Control Signal |
| **TTP223 Capacitive Touch** | `VCC` | `3V3` | `3.3V` | 3.3V regulated power |
| **TTP223 Capacitive Touch** | `GND` | `GND` | `GND` | Common ground |
| **TTP223 Capacitive Touch** | `SIG` / `OUT` | `D2` | `GPIO4` | Active-High Touch Trigger Interrupt |
| **Piezo Buzzer / Siren** | `+` (Signal) | `D8` | `GPIO15` | Drone startup chime & 30s lockout tamper siren |
| **Piezo Buzzer / Siren** | `-` (GND) | `GND` | `GND` | Common ground |

> [!CAUTION]
> **Mains Voltage Safety:** When wiring the relay terminals (COM, NO, NC) to high-voltage AC loads (110V–240V AC), ensure the device is completely disconnected from mains power before touching wires. Use a properly rated enclosure.

---

## 📶 Dual Connection Modes: Local AP vs MQTT + Firebase Cloud

Switch effortlessly between offline direct hardware communication and worldwide cloud control:

```
  ┌──────────────────────────────────────────────────────────────┐
  │                 CYBER-RELAY CONNECTION MODES                 │
  ├───────────────────────────────┬──────────────────────────────┤
  │       LOCAL AP MODE           │   MQTT + FIREBASE CLOUD      │
  │     (Offline / Near ESP)      │     (Worldwide / 4G/5G)      │
  ├───────────────────────────────┼──────────────────────────────┤
  │ SSID: Xenithra_Tech_Wifi      │ MQTT: broker.hivemq.com:8884 │
  │ Pass: XenOS@123               │ Fallback: broker.emqx.io     │
  │ Gateway: http://192.168.4.1   │ Push Alerts: ntfy.sh topic   │
  │ Sync: 30s + /api/ping Recover │ Backup: Firebase RTDB REST   │
  └───────────────────────────────┴──────────────────────────────┘
```

- **Local AP Mode:** Connect your phone's Wi-Fi directly to the ESP8266 hotspot `Xenithra_Tech_Wifi` (Password: `XenOS@123`, IP: `http://192.168.4.1/`). Operates cleanly with zero internet coverage (captive auto-popup handlers disabled to avoid OS captive-portal disconnects).
- **Adaptive 30 s Timer Sync & `/api/ping` Live Recovery:** When the AP/Cloud link is healthy, the dashboard runs a smooth 1 s local countdown tick and performs full ESP `/api/status` resyncs every 30 s; if latency spikes or a timeout occurs, it switches automatically to rapid `2.5 s` `/api/ping` performance probes until telemetry locks back on.
- **MQTT + Firebase + ntfy Cloud Mode:** Tap **"Cloud"** in the top bar for worldwide WebSocket MQTT (`wss://broker.hivemq.com:8884/mqtt`), Firebase RTDB fallback, and push notifications via `ntfy.sh/cyberrelay_yash_8266_alerts`.
- **Dual Power Telemetry:** Displays both **ESP8266 Board Power** (`3.30 V` core / `5.0 V` VIN / `mA` / `W`) and **230 V AC Charger Load** alongside **4.0 kWh Ola EV / 7.0 h + Extra Bank weekly energy math**.

---

## 📱 Mobile-Responsive UI & Multi-Theme Glassy Architecture

The UI includes **5 selectable visual themes** (`Obsidian`, `Apple Glassy`, `Transparent`, `Midnight Prism`, `Hacker Matrix`) tailored cleanly for mobile viewports:

1. **Compact Header & Launcher Identity:**
   - Unique obsidian metallic hex-infinity EV energy icon (`CyberRelay-RTOS.apk`).
   - Top header pills stay strictly inside the screen bounds with green/yellow/red `AP` & `Cloud` live connection pills, sidebar hamburger toggle, and ping status.
2. **Admin Extra Time Reserve & User Extra Time Bank:**
   - Single streamlined Admin container (`+15m`, `+30m`, `+1h`, `+3h`, `+4h`, `+5h`, or compact custom hrs/min) that stages reserve time without starting the relay prematurely.
   - Pressing either the **D2 Touch Switch** or the **App Start Relay** button consumes the reserve; stopping early preserves remaining hours in the **User Extra Time Bank** (stored in both ESP LittleFS and phone cache).
   - Logged-in Admins can also edit, reduce, or stop/clear granted reserve time directly.
3. **Sidebar Multi-View Navigation & Access Security:**
   - **⚡ Relay Control:** Smooth 1 s radial progress ring, Sunday-to-Sunday lockout timer, EV kWh stats, and Board/Load meters.
   - **🔐 OTP & QR Access Desk:** Dedicated sidebar view where the Admin issues 1-time OTP codes or generates ISO-18004 QR login codes for direct operator access.
   - **📱 Android Home Screen Widget (4x4 / 4x6):** `CyberRelayWidgetProvider` with selectable display mode dropdown and deep-link dock.
   - **⏱️ Timer Calibrations, 📊 Monthly Analytics, 👥 User Accounts, ☁️ Cloud & Logs, ⚙️ Device Diagnostics & Theme Switcher.**

---

## 🔄 Core Cycle & Lockout State Machine

```
  [ IDLE / READY ]
         │
         │  (Touch Sensor Pressed or Authorized App Trigger)
         ▼
  [ RELAY ACTIVE ] ───────────► Relay turns ON for 7.0–8.0 hours (Configurable)
         │                     Active countdown displays in App & Web
         │                     Admin can extend running timer (+15m, +30m, etc.)
         │
         │  (Active timer reaches 00:00:00)
         ▼
  [ LOCKOUT COOLDOWN ] ───────► Relay turns OFF
         │                     LOCKOUT ACTIVE for 5.0–7.0 days (Configurable)
         │                     **ANY TOUCH SENSOR PRESS IS STRICTLY IGNORED**
         │
         │  (Lockout countdown reaches 00:00:00)
         ▼
  [ IDLE / READY ] ───────────► Touch sensor re-enabled for next cycle
```

- **Power-Loss Memory Protection:** The countdown remaining seconds and operating mode commit to Flash memory every 30 seconds. A power cut or device restart will **never** reset or cheat the cooldown lockout!

---

## 📁 Repository Structure

```
RTOS-Esp8266-Relay-Management/
├── CyberRelay-RTOS.apk               <-- Main Prebuilt, Signed & 4-Byte Aligned Android APK
├── app-debug.apk                     <-- Debug Root APK
├── android_app/                      <-- Native Android Studio Project
│   ├── app/src/main/
│   │   ├── java/com/cyberrelay/app/  <-- MainActivity.java, WebAppInterface.java & CyberRelayWidgetProvider.java
│   │   ├── assets/                   <-- Embedded offline UI assets (index.html, style.css, app.js)
│   │   ├── res/                      <-- Themes, widget XML, network security config, mipmap icons
│   │   └── AndroidManifest.xml       <-- Permissions, notifications & widget receiver
│   └── build.gradle.kts
├── arduino_sketch/
│   └── esp8266_relay_rtos/           <-- Open in Arduino IDE (Single Folder Sketch)
│       ├── esp8266_relay_rtos.ino    <-- Main firmware, drone boot tune & D8 buzzer PWM
│       ├── config.h                  <-- Pins (D1/D2/D8), timers, Wi-Fi, MQTT, ntfy & Firebase settings
│       ├── state_manager.h/.cpp      <-- Sunday-Sunday lockout, Extra Time Bank & ESP/Load metrics
│       ├── storage_db.h/.cpp         <-- 3-Tier User DB, LittleFS persistence & Monthly Reports
│       ├── cloud_client.h/.cpp       <-- HiveMQ/EMQX MQTT Cloud & ntfy.sh Push Dispatcher
│       ├── firebase_client.h/.cpp    <-- Firebase Cloud Worldwide Sync (with 404 MQTT fallback)
│       ├── web_server_api.h/.cpp     <-- REST API (/api/status, /api/ping, /api/action, /api/extra)
│       ├── rtos_tasks.h/.cpp         <-- Cooperative RTOS task scheduler
│       └── web_assets.h              <-- Embedded PROGMEM Web GUI
├── firmware/                         <-- PlatformIO Project (mirrored C++ source & LittleFS data)
│   ├── platformio.ini                <-- Configured for NodeMCU / ESP-12E
│   ├── include/ & src/               <-- Modular C++ firmware source
│   └── data/index.html               <-- Inlined web app for LittleFS
├── web_app/
│   ├── index.html                    <-- Source Single Page App (Login, Dashboard, OTP/QR Sidebar)
│   ├── style.css                     <-- Multi-theme Apple Glassy / Hacker Matrix responsive CSS
│   └── app.js                        <-- Reactive controller, MQTT over WS, 30s Sync + Ping recovery
├── scripts/
│   ├── update_apk.py                 <-- Repacks assets & PNG icons, signs (v1+v2+v3) & aligns APKs
│   ├── pack_web.js                   <-- Inlines HTML/CSS/JS into PROGMEM web_assets.h & data/index.html
│   ├── ola_ev_icon_1024.png          <-- High-res metallic EV launcher icon source
│   ├── build_apk.py                  <-- Legacy full-compile helper (requires local Android SDK)
│   └── generate_app_icons.ps1        <-- Legacy Windows mipmap generator
├── docs/
│   ├── CONNECTION_AND_SERVER_GUIDE.md <-- Complete Wi-Fi, REST API & cloud manual
│   ├── ANDROID_APP_GUIDE.md          <-- APK installation, permanent session & build guide
│   ├── FIREBASE_SETUP_GUIDE.md       <-- Firebase Realtime Database setup & rules
│   ├── CIRCUIT_DIAGRAM.md            <-- Schematics, pinouts & wiring guide
│   └── USER_GUIDE.md                 <-- Full operating and admin manual
└── README.md                         <-- Project documentation
```

---

## 🚀 Quick Start Guide

### 1. Flash the ESP8266 Firmware:
- **Using Arduino IDE / `arduino-cli`:**
  1. Open [`arduino_sketch/esp8266_relay_rtos/esp8266_relay_rtos.ino`](arduino_sketch/esp8266_relay_rtos/esp8266_relay_rtos.ino).
  2. In `config.h`, verify Wi-Fi (`WIFI_STA_SSID` / `WIFI_STA_PASSWORD`), SoftAP (`Xenithra_Tech_Wifi` / `XenOS@123`), MQTT prefix, and ntfy topic.
  3. Select your board (`Generic ESP8266 Module` / `NodeMCU 1.0 (ESP-12E Module)`) and click **Upload**.
- **Using PlatformIO:**
  Run `pio run -t upload` inside the `firmware/` folder.

### 2. Install the Android App:
1. Transfer **`CyberRelay-RTOS.apk`** to your Android phone.
2. Open the file, allow installation from unknown sources, and tap **Install**.
3. Launch **CyberRelay RTOS** (connect phone Wi-Fi to **`Xenithra_Tech_Wifi`** for Local AP or keep mobile data on for Cloud mode).
4. Log in with your account (or Admin **OTP / QR Code** via the Sidebar **OTP & QR Access Desk**) and keep **"Remember session forever"** checked.
5. Add the **4x4 / 4x6 CyberRelay Widget** from your Android Home Screen widget picker and select your preferred metric mode.