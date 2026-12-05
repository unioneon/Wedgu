# Wedgu 1.1.3 — device support preview

This preview refreshes the Windows device drivers while retaining Wedgu's taskbar and lock-screen widgets, settings, weather, air quality, date and 13 interface languages.

- Synchronizes the original project's Windows drivers at `73c0b83f64c38c95152cba1918a650795187b9e2`.
- Adds eight Windows driver families adapted from ferloom: ATK N9 V2, MCHOSE X9, Logitech G321 LIGHTSPEED, A4Tech Bloody wireless mice, Alienware AW610M, HyperX Cloud Flight 2, Beoplay Portal PC/PS and Baseus Eli 10i Fit.
- Preserves Wedgu-specific keyboard handling and WLMouse Beast X A882 support.
- Adds driver protocol, collection filtering and BLE buffer/callback regression tests.

See [supported devices](https://github.com/unioneon/Wedgu/blob/windows-style/docs/SUPPORTED-DEVICES.md) for model IDs and connection restrictions, and [the ferloom port notes](https://github.com/unioneon/Wedgu/blob/windows-style/docs/FERLOOM-DEVICE-COMPARISON.md) for source credits and BLE requirements.

The additional ferloom ports are build/protocol-tested; independent physical-device testing remains pending. Beoplay Portal PC/PS battery reporting needs Bluetooth LE even when its audio uses the USB dongle. Baseus must be connected to Windows through Bluetooth. Cloud Flight 2 waits for passive battery events.

AJAZZ AK820 Pro radio battery reporting, CIDOO QK75 and Sennheiser GSP 670 remain unresolved/unconfirmed on the receivers investigated in Wedgu. Receiver detection alone is not battery support. The older stable v1.1.2 download does not include this driver refresh.

For portable use, extract the ZIP, quit any running Wedgu instance through its menu, then launch `Wedgu.exe`. Personal API keys are not included. Source archives and GPL notices accompany the packages.
