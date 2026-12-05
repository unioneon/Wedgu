# Wedgu 1.1.3 — more devices, refreshed icons

This release refreshes the Windows device drivers while retaining Wedgu's taskbar and lock-screen widgets, settings, weather, air quality, date and 13 interface languages.

- Synchronizes the original project's Windows drivers at `73c0b83f64c38c95152cba1918a650795187b9e2`.
- Adds eight Windows driver families adapted from ferloom: ATK N9 V2, MCHOSE X9, Logitech G321 LIGHTSPEED, A4Tech Bloody wireless mice, Alienware AW610M, HyperX Cloud Flight 2, Beoplay Portal PC/PS and Baseus Eli 10i Fit.
- Preserves Wedgu-specific keyboard handling and WLMouse Beast X A882 support.
- Adds driver protocol, collection filtering and BLE buffer/callback regression tests.

See [supported devices](https://github.com/unioneon/Wedgu/blob/windows-style/docs/SUPPORTED-DEVICES.md) for model IDs and connection restrictions, and [the ferloom port notes](https://github.com/unioneon/Wedgu/blob/windows-style/docs/FERLOOM-DEVICE-COMPARISON.md) for source credits and BLE requirements.

The additional ferloom ports are build/protocol-tested; independent physical-device testing remains pending. Beoplay Portal PC/PS battery reporting needs Bluetooth LE even when its audio uses the USB dongle. Baseus must be connected to Windows through Bluetooth. Cloud Flight 2 waits for passive battery events.

AJAZZ AK820 Pro radio battery reporting, CIDOO QK75 and Sennheiser GSP 670 remain unresolved/unconfirmed on the receivers investigated in Wedgu. Receiver detection alone is not battery support.

For portable use, extract the ZIP, quit any running Wedgu instance through its menu, then launch `Wedgu.exe`. Personal API keys are not included. Source archives and GPL notices accompany the packages.

## Refreshed weather and IQAir artwork

![Weather and AQI icons rendered by Wedgu](https://raw.githubusercontent.com/unioneon/Wedgu/v1.1.3/docs/screenshots/icons-1.1.3.png)

Sixteen weather conditions and three AQI states now use the approved Z8 outline set, with rounded strokes and complete 26×26 geometry. Colors follow your widget settings. AQI uses 0–50 / 51–100 / 101+; missing data shows a dash. Open-Meteo night snow and snow showers use the moon-and-snow icon. The same renderer is used by the taskbar, lock screen and settings preview.

## Downloads and upgrading

- **Installer:** `Wedgu-Setup-1.1.3.exe`.
- **Portable:** `Wedgu-1.1.3-windows-x64-portable.zip`; extract the whole archive.
- **Source:** `Wedgu-1.1.3-source.zip`, with resources, build scripts, GPL notices and tests.
- **Checksums:** `SHA256SUMS.txt`. HeadsetControl source is provided alongside its bundled binary.

Quit the previous Wedgu before replacing a portable copy. Existing settings and Windows-encrypted API keys stay on your computer; personal keys are not embedded in public packages.

Validation: native Windows x64 build, 71 regression test groups, 13 translation catalogs, weather/AQI rendering at five DPI scales, and installer/portable packaging. Hardware support still depends on the exact model, receiver and firmware; see the linked device catalogue.

Wedgu remains an independent GPL-3.0-or-later fork of [Wireless Device Battery Monitor](https://github.com/krisgfx9/Wireless-Device-Battery-Monitor), with protocol contributions credited to the original project, ferloom and the linked driver authors.
