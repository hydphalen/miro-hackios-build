# miro-hackios-build

Public macOS CI workflows, adaptation notes, and clean patches for **REDMI K80 Pro (`miro` / SM8750)** HackiOS dual-boot (**iOS 26.6.2 / `23G90`**).

> Public sources and documentation only — **no Apple binaries, no vendor firmware, and no device secrets**.

## Current Daily-Use Status (2026-12-30)

Verified on China-domestic REDMI K80 Pro (`miro`, SM8750, 12 GB / 512 GB, `boot_a` = HackiOS, `boot_b` = Android dual-boot, LUN 5 untouched):

| Area | Status | Notes |
|---|---|---|
| Dual-boot & Core OS | ✅ Verified | iOS 26.6.2 (`23G90`) boots reliably; `boot.img` kept `<= 27.5 MiB` (`root.apfs` = 6144 blocks) via `/private/var/annibale/` symlink staging |
| Cellular 5G SA / Wi-Fi / BT | ✅ Verified | 5G SA registration (`modem_nas_usage=2` + `cc_patch`), Wi-Fi, Bluetooth, APNs push (`redwood_nacd` 64 MB) |
| Device Renaming | ✅ Verified | Free device renaming (`libannibale-rename.dylib` + boot-time `devname_sync`) |
| Rear & Front Camera + Video | ✅ Verified | Rear `OVX8000` + Front `OV20B40` (kernel `@ 0xadb8` `.tab` SHA-256 patched), photo saving (`V57/BackSuperWide-*.plist` restored), native `miro` ISP tuning, SM8750 Iris VPU 1080p hardware H.264 video |
| App Store & Apple ID | ✅ Verified | Free app "Get" fixed (`patches/libannibale_buyfix.c`), `trollstorehelper` no longer marks App Store apps with `_TrollStore` on reboot, `fp96`/`fp100` (rounded icons + post-update launch), on-device 2FA code generation (`redwood_anisetted` + `akd`) |
| Native Apps (`Music`/`Podcasts`/`Stocks`) | ✅ Verified | Added to `libredwood26_store.dylib` injection list in `inject.conf`; online loading works |
| Microphone & Voice Memos | 🟡 Partial | WCD9395 + AudioReach `/dev/annibale-mic` hardware capture works; `VoiceMemos` recording/saving fixed via `libredwood26_fp.dylib`; Apple `Translate` speech input still stops immediately |
| Power & Thermals | 🟡 Improved | `cpufreq_mhz=2100` + `com.apple.jetsamproperties.V57.plist` dropped active peak temps from `86.8–90.7 °C` to `52.7–61.6 °C` (`hot ticks = 0`), but **standby power draw is still mediocre** (ongoing wakeups from background daemons / modem QMI LOC) |
| Graphics / Metal | ✅ Verified | Updated to `v0.4.0` `libannibalemetal.dylib` + `AnnibaleMetal.bundle` |
| Ultrasonic Fingerprint | ❌ Hardware Diff | Confirmed K80 Pro (`miro`) uses **Goodix** ultrasonic sensor (NOT K90's Qualcomm `QFS4008`); K90 `annibale_fp` / `fingerpr_ann` must NOT be ported |
| App Attest / SEP-only Features | ❌ Hardware Limit | No Apple SEP (`ACM err = -5`): ChatGPT iOS app (`devicecheckd` / App Attest 401/500), Find My, and Apple Pay cannot pass hardware attestation (use Safari PWA for ChatGPT; Gemini & Claude native apps work) |

## Repository Layout

- `.github/` & `ci/` — Public CI workflows for building components.
- `docs/PROGRESS_2026-12-30.md` — Engineering notes, root-cause analyses, and reproducible patch details.
- `patches/libannibale_buyfix.c` — Clean C source for fixing App Store free-app "Get" (`ConfirmPaymentSheet` stall on SEP-less devices).
