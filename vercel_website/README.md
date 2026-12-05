# AetherVolt (`CyberRelay RTOS v3.2.5`) — Standalone Vercel Website

This folder is a self-contained static + Vercel Serverless website designed with **Liquid CSS** and **Glassy Prism** surfaces to present the AetherVolt ESP8266 relay system and serve direct mobile downloads (`Android .apk` & `iPhone .ipa` + Safari Home Screen Web App).

## Deploy on Vercel (Recommended)

1. Push this repository to GitHub.
2. In the [Vercel Dashboard](https://vercel.com/new), click **Add New → Project** and import `YashGajjar7017/RTOS-Esp8266-Relay-Management`.
3. Under **Root Directory**, select **`vercel_website`**.
4. Leave Framework Preset as **Other** and Build Command empty (static HTML/CSS + Node serverless `/api/*`).
5. Click **Deploy**.

## Endpoints & Files

- `/` (`index.html`, `styles.css`) — Liquid CSS & Glassy Prism showcase, interactive Local AP / Cloud MQTT LWT pipeline switcher, hardware pinout & 8s watchdog guide, and dual Android `.apk` / iPhone `.ipa` download cards.
- `/api/health` (`api/health.js`) — JSON health check (`version`, `device`, `timestamp`).
- `/api/ios-manifest` (`api/ios-manifest.js`) — Dynamic Apple `itms-services://` OTA `manifest.plist` XML generator for signed `.ipa` distribution.
- `/manifest.webmanifest` & `/sw.js` — Progressive Web App manifest and service worker for zero-tool Safari `Share -> Add to Home Screen` installation on iPhone.

## Local Check

```bash
npm --prefix vercel_website run check
```
