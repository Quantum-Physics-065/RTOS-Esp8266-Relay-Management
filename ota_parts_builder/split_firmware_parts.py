#!/usr/bin/env python3
"""
AetherVolt Chunked OTA Parts Builder (12 to 24 Sequential Parts)
----------------------------------------------------------------
Automatically splits the compiled ESP8266 firmware .bin (or pulls the latest
release binary from GitHub) into 12..24 sequential verified parts (`part_01.bin`
.. `part_XX.bin`) with SHA-256 digests and `manifest.json`, publishing cleanly
to both `ota_parts/` (GitHub Raw) and `vercel_website/ota_parts/` (Vercel CDN).
"""

import argparse
import hashlib
import json
import math
import pathlib
import shutil
import urllib.request

DEFAULT_GITHUB_BIN_URL = (
    "https://github.com/YashGajjar7017/RTOS-Esp8266-Relay-Management/"
    "releases/download/v3.2.0/CyberRelay-OTA-v3.2.0.bin"
)


def split_firmware(bin_bytes: bytes, num_parts: int, version: str, out_dirs: list[pathlib.Path]) -> dict:
    if num_parts < 12 or num_parts > 24:
        raise ValueError("num_parts must be between 12 and 24")
    if len(bin_bytes) < 4096 or bin_bytes[0] != 0xE9:
        raise ValueError("Invalid ESP8266 firmware binary (missing 0xE9 magic byte)")

    total_bytes = len(bin_bytes)
    part_size = math.ceil(total_bytes / num_parts)
    # Align chunk size to 4 bytes
    part_size = (part_size + 3) & ~3
    full_sha256 = hashlib.sha256(bin_bytes).hexdigest()

    parts_meta = []
    part_blobs = []
    offset = 0
    idx = 1
    while offset < total_bytes:
        chunk = bin_bytes[offset : offset + part_size]
        fname = f"part_{idx:02d}.bin"
        parts_meta.append({
            "index": idx,
            "file": fname,
            "bytes": len(chunk),
            "sha256": hashlib.sha256(chunk).hexdigest(),
        })
        part_blobs.append((fname, chunk))
        offset += len(chunk)
        idx += 1

    manifest = {
        "service": "AetherVolt Chunked OTA Bundle",
        "version": version,
        "magicHex": "0xE9",
        "totalBytes": total_bytes,
        "totalParts": len(part_blobs),
        "sha256": full_sha256,
        "parts": parts_meta,
    }

    for out_dir in out_dirs:
        if out_dir.exists():
            shutil.rmtree(out_dir)
        out_dir.mkdir(parents=True, exist_ok=True)
        for fname, chunk in part_blobs:
            (out_dir / fname).write_bytes(chunk)
        (out_dir / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")

    return manifest


def main() -> None:
    parser = argparse.ArgumentParser(description="Split ESP8266 firmware .bin into 12-24 verified OTA parts.")
    parser.add_argument("--input", default="CyberRelay-OTA-v3.2.0.bin", help="Local compiled .bin path")
    parser.add_argument("--github", action="store_true", help="Download firmware .bin directly from GitHub Release")
    parser.add_argument("--url", default=DEFAULT_GITHUB_BIN_URL, help="Remote .bin URL when --github is set")
    parser.add_argument("--parts", type=int, default=16, help="Number of parts (12 to 24, default: 16)")
    parser.add_argument("--version", default="3.2.5", help="Firmware version label in manifest.json")
    args = parser.parse_args()

    repo_root = pathlib.Path(__file__).resolve().parent.parent
    if args.github:
        print(f"Downloading firmware from {args.url} ...")
        with urllib.request.urlopen(args.url, timeout=30) as resp:
            raw = resp.read()
    else:
        raw = (repo_root / args.input).read_bytes()

    targets = [
        repo_root / "ota_parts",
        repo_root / "vercel_website" / "ota_parts",
    ]
    manifest = split_firmware(raw, args.parts, args.version, targets)
    print(
        f"Generated {manifest['totalParts']} OTA parts "
        f"({manifest['totalBytes']} bytes total, SHA256={manifest['sha256'][:12]}...) "
        f"into ota_parts/ and vercel_website/ota_parts/"
    )


if __name__ == "__main__":
    main()
