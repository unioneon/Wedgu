# Changelog

## 1.1.3 — device drivers and refreshed icons · 2026-12-06

- Synchronize the complete Windows driver dispatch and 124 upstream driver compilation units from krisgfx9/BatteryHub commit 73c0b83f64c38c95152cba1918a650795187b9e2 (2026-12-05).
- Add dedicated ATK/VXE NearLink, Zero and 8K Nano paths, ATK keyboards/headsets, and the upstream mouse, keyboard, controller and Bluetooth audio integrations.
- Update the shared HID backend, device metadata and Bluetooth deduplication. Preserve Wedgu's Lofree Flow Lite84, modern/wired AK980 and Beast X A882 paths, plus existing UI, weather/AQI/date and lock-screen behavior.
- Publish the complete upstream compatibility catalogue with its firmware/connection restrictions; preserve the distinction between upstream reports, local tests and unconfirmed hardware.
- Add 58 upstream driver/protocol regression targets and run them in CI.
- Port eight additional ferloom families: ATK N9 V2, MCHOSE X9, Logitech G321, Bloody wireless mice, AW610M, Cloud Flight 2, Beoplay Portal PC/PS and Baseus Eli 10i Fit. Add protocol/descriptor regression fixtures and Baseus WinRT buffer/callback tests. Physical-device verification remains pending.
- Replace all 16 weather and three AQI icons with the approved Z8 artwork, preserving the full 26×26 viewBox, 1.5px rounded strokes and theme/custom colors across taskbar and lock-screen widgets.
- Update AQI icon boundaries to 0–50 / 51–100 / 101+; show a dash for unavailable data instead of a positive AQI icon.
- Map Open-Meteo nighttime snow and snow showers to the dedicated night-snow icon; retain separate provider-code translation.
- Validate the 44 internal weather codes and all AQI/missing-data states at five DPI scales, provider boundaries and display behavior. The complete suite contains 71 test groups.
- Ship Windows x64 installer, portable ZIP, matching source and SHA-256 checksums. Existing local settings and encrypted provider keys are retained on upgrade.
- CIDOO QK75 and GSP 670 remain unconfirmed experiments; this update does not claim those radio battery problems are fixed.


## 1.1.2 — WLMouse Beast X · 2026-11-26

- Integrated PR #1 by arsants: WLMouse feature-report battery queries, including the contributor-tested A882 1K receiver.
- Keep one Beast X identity across A882/A883 receivers and A884 cable; update percentage and charging without stale duplicate entries.
- Validate replies, retry echoed requests and preserve explicit sleep responses.
- Resolve conflicts with current Wedgu while retaining AK980 V2 support, settings and all 13 languages.
- Added driver and display regression tests. Native build, all nine test groups and locale validation pass. Hardware feedback is welcome; the original Beast X 4K protocol remains unsupported.

## 1.1.1 — AK980 support · 2026-11-26

- Added AJAZZ AK980 V2 battery queries over the 2.4 GHz SONiX receiver; operation confirmed by a user on the test build.
- Added a separate validated GET_DEVICE_INFO parser for newer 65-byte AK980 Pro revisions (experimental, fixture-tested).
- Recognize AK980 Bluetooth devices as keyboards and merge transport duplicates when Windows supplies battery data.
- Resolve shared USB product IDs using the product descriptor so AK980 is not labeled AK820. Older wired firmware is shown as USB without inventing a percentage.
- Added regression coverage for invalid packets, model IDs, battery bounds, receiver interfaces and cross-transport duplicates.
- Retained the corrected rounded artwork without dark canvas-edge lines.

## 1.1.0 — Wedgu · 2026-11-23

Wireless device batteries, weather and air quality beside your Windows clock.

This is an independent fork of krisgfx9/Wireless-Device-Battery-Monitor v1.0.4,
now branded Wedgu. The original GPL-3.0-or-later attribution is retained.

## Added

- Open-Meteo weather without an API key, refreshed hourly, plus optional AccuWeather with a personal key.
- IQAir air-quality widgets with a personal API key; no empty widget when no key is configured.
- Lock-screen wallpaper widgets with size control, live preview and restoration of the original background.
- Optional system date, disabled by default, after the air-quality indicator.
- Battery polling settings from 1 minute to 1 hour.
- City search and on-demand Windows location detection instead of manual coordinates.
- Redesigned settings, shared color presets, HEX picker and screen eyedropper.
- Unified taskbar/tray menu, outline weather icons and new Wedgu branding.
- 13 UI languages, automatic system-language selection, instant language changes and Arabic right-to-left layout.
- About page linking to https://github.com/unioneon/ and crediting the upstream project.
- Regression tests for localization, edit preservation, slider painting, date and color updates, provider parsing and icon rendering.

## Preserved and fixed

- Windows-style device icons, custom controller icon, Lofree Flow Lite84 protocol support and AJAZZ Bluetooth identity fixes from the previous fork release.
- Missed battery polls do not falsely mark an active mouse asleep.
- Custom colors update taskbar, tray and lock-screen widgets consistently. Auto uses system foreground and a white lock-screen widget.
- Date toggles take effect immediately and update from the local system clock.
- Password fields, menus, toggles and sliders use consistent rendering.

## Packages

Use Setup for a normal Windows installation or extract the complete portable ZIP.
Portable stores settings in the Windows user profile. Source archives and SHA-256
checksums accompany this release. Personal keys and profiles are not included.
SF Pro Display is used only if already installed; no proprietary font is bundled.

## Known limitations

- The tested AJAZZ AK820 Pro receiver supplies no usable percentage; use Bluetooth. Its USB marker is not a measured 100%.
- Some sleeping devices need to be woken before reading their battery.
- Windows permissions/policies can restrict location and lock-screen wallpaper changes.
- Open-Meteo's free public endpoint is for non-commercial use. Provider terms and limits apply; IQAir and optional AccuWeather require user-supplied credentials.
- AQI icon thresholds are custom visual cues, not official health categories.

## 1.0.4.4 — Windows Style · 2026-11-20

First public release of this independent fork, based on [upstream v1.0.4](https://github.com/krisgfx9/Wireless-Device-Battery-Monitor/releases/tag/v1.0.4).

### Added

- Lofree Flow Lite84 2.4 GHz identification, online and battery protocol, including charging and voltage.
- AJAZZ AK820 Pro receiver handshake/battery queries, USB battery-marker handling and Bluetooth identity normalization.
- A stable keyboard identity across transports, preferring a live Bluetooth battery reading over an unknown receiver entry.
- A custom vector gamepad icon with a four-bar D-pad and one large ring.
- Keyboard and display-state regression tests, hardware diagnostics and a production widget preview renderer.
- Russian/English fork documentation, hardware verification table, upstream attribution and release packaging.

### Changed

- Softer foreground colors in both taskbar themes.
- Supersampled grayscale font masks for smoother small icons and text.
- A missed battery response no longer forces an `asleep` state or dims an otherwise known value.

### Known limitations

- The tested AJAZZ AK820 Pro receiver does not supply a usable numeric battery reading. Use Bluetooth for a percentage on that unit.
- The special AJAZZ USB `FF` marker is shown as `USB`; it is not treated as a measured 100%.
- Sleeping Lofree devices may require a keypress and refresh; cached readings are explicitly marked `last known`.
- Other device protocols and the limitations documented in the archived upstream README remain applicable.
