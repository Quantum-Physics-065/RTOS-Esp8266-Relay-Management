#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
IOS_DIR="$ROOT_DIR/ios_app"

if [[ "$(uname -s)" != "Darwin" ]]; then
  echo "[ERROR] Native .ipa binaries require macOS + Xcode (cannot cross-compile iPhoneOS Mach-O binaries on Linux)."
  echo "Use GitHub Actions workflow '.github/workflows/build_ios_ipa.yml' or run this script on a Mac."
  exit 1
fi

command -v xcodegen >/dev/null 2>&1 || brew install xcodegen

mkdir -p "$IOS_DIR/CyberRelayApp/web"
cp "$ROOT_DIR/web_app/index.html" "$ROOT_DIR/web_app/app.js" "$ROOT_DIR/web_app/style.css" "$IOS_DIR/CyberRelayApp/web/"

cd "$IOS_DIR"
xcodegen generate
rm -rf build Payload "$ROOT_DIR/CyberRelay-RTOS.ipa"
xcodebuild -project CyberRelay.xcodeproj \
  -scheme CyberRelay \
  -configuration Release \
  -sdk iphoneos \
  -archivePath build/CyberRelay.xcarchive \
  archive CODE_SIGNING_ALLOWED=NO

mkdir -p Payload
cp -R build/CyberRelay.xcarchive/Products/Applications/CyberRelay.app Payload/
test -f Payload/CyberRelay.app/web/index.html
zip -r "$ROOT_DIR/CyberRelay-RTOS.ipa" Payload
rm -rf Payload
echo "[OK] Built sideloadable CyberRelay-RTOS.ipa at: $ROOT_DIR/CyberRelay-RTOS.ipa"
