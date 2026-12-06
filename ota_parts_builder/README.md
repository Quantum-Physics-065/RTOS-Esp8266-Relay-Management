# AetherVolt Chunked OTA Parts Builder (`12 to 24` Parts)

This folder automates splitting the ESP8266 firmware binary into **16 verified sequential chunks** (configurable between `12` and `24` parts) and generates `manifest.json` inside both:
- `ota_parts/` (for GitHub Raw downloads)
- `vercel_website/ota_parts/` (for Vercel CDN auto-updates)

## Usage

From repository root using local compiled binary:

```bash
python3 ota_parts_builder/split_firmware_parts.py --parts 16
```

Pulling automatically from GitHub Release:

```bash
python3 ota_parts_builder/split_firmware_parts.py --github --parts 16
```
