# miro-hackios-build

Personal progress notes for running HackiOS (iOS 26.6.2 dual-boot alongside Android) on **REDMI K80 Pro (`miro` / SM8750)**.

> **Notes only** — this repository documents high-level progress and general methodology only. It does **not** provide any Apple files, vendor firmware, boot images, binaries, or ready-to-use patches.

## Current Daily-Use Progress (2026-12-31)

| Area | Status | Summary |
|---|---|---|
| Dual-boot & Core System | ✅ Working | Boots reliably alongside Android; boot image slimmed down well below safe size limits via data-volume staging |
| Cellular 5G / Wi-Fi / BT / APNs | ✅ Working | 5G data, Wi-Fi, Bluetooth, and push notifications functional |
| Device Renaming | ✅ Working | Custom device name persists across reboots |
| Rear & Front Camera + Video | ✅ Working | Both rear and front cameras preview, save photos, and record hardware-accelerated video with native ISP tuning |
| App Store & Apple ID | ✅ Working | Free app acquisition, post-reboot installed-state recognition, rounded store icons, on-device 2FA code generation, and background Find My renewal-storm mitigation (eliminated repeated Apple ID sign-in prompts and massive background daemon CPU drain) |
| Native Apps (`Music` / `Podcasts` / `Stocks`) | ✅ Working | Online loading restored |
| Microphone & Voice Memos | 🟡 Partial | Hardware mic capture, updated audio HAL, and Voice Memos recording/saving work; Apple Translate speech input still stops immediately |
| Power & Thermals | 🟡 Improved | Active peak temperatures reduced significantly (~25–30 °C drop) and background renewal/camera storms eliminated; true standby deep sleep still awaits kernel sync |
| Graphics / UI & Video Apps | 🟡 Partial | Smooth 120 Hz UI with updated userland graphics/shader compiler stack; native video playback works, while some third-party apps with custom Metal YUV shaders (e.g., TikTok) still render black despite normal decoding |
| GPS & Compass | 🟡 Waiting on Kernel | Basic positioning responds intermittently; compass lacks kernel-side magnetometer calibration |
| Ultrasonic Fingerprint | ❌ Hardware Diff | Confirmed hardware sensor differs from sibling SM8750 models; requires independent bring-up rather than direct porting |
| SEP-Dependent Apps | ❌ Hardware Limit | Services requiring hardware attestation (e.g., ChatGPT iOS app, Find My, Apple Pay) are blocked by the absence of Apple SEP |

## General Approach (High-Level)

- **Cross-referencing sibling SM8750 devices**: Studying public bring-up progress from other Snapdragon 8 Elite devices (such as REDMI K90 and other Xiaomi-family models on the same platform) to separate platform-common userland improvements from board-specific hardware drivers.
- **Hardware-first verification**: Auditing actual onboard hardware (camera sensors, fingerprint vendor, audio/modem subsystems) before attempting any adaptation, avoiding blind cross-device driver transplants.
- **Diagnostics-driven troubleshooting**: Using on-device runtime logs, process/thermal telemetry, and standard reverse-engineering / packaging tools to locate root causes (such as image size limits, background daemon memory limits, app registration conflicts, and authentication handshakes) before making targeted adjustments.
- **Safe iteration**: Always verifying changes via temporary RAM boot before committing to the active HackiOS boot slot, leaving the Android slot and user data untouched.

See [docs/PROGRESS_2026-12-30.md](docs/PROGRESS_2026-12-30.md) for a concise milestone summary.
