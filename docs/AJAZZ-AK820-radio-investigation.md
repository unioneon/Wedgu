# AJAZZ AK820 Pro — radio investigation, 2026-11-28

CIDOO work is preserved in the working tree; resume from docs/CIDOO-QK75.md when the friend's diagnostic arrives.

Current hardware: receiver 0C45:FDFD. MI_03 FF60:0061 exposes 33-byte input/output; MI_04 FF60:0061 exposes 65-byte input/output; neither has feature reports. No wired AJAZZ command collection is present.

Live evidence: build/ajazz-current-hid.txt, build/ajazz-current-probe.txt, build/ajazz-current-passive.txt (ignored local diagnostics).

Three documented SONiX identification/battery cycles returned identical results:
- identification: 02 00 00 40 30 00 00 45 0C 09 80 14 01 FF FF ... 5F
- battery: 20 01 00 00 ... 21 (32 bytes, checksum 21; battery field zero / unknown).
- Additional 65-byte vendor interface: no unsolicited frames in a 3-second passive observation. No commands were sent on that undocumented channel.

The existing Wedgu driver already detects this receiver and uses initialization 02 followed by battery query 20 01 00. Zero remains unknown, not measured 0% or invented 100%. No new successful percentage support can be claimed from this evidence. No firmware, lighting, mapping or receiver settings were changed.

Primary sources checked:
- https://github.com/gha-projects/ak820-mac/blob/main/docs/PROTOCOL.md (receiver battery section: zero means unknown; author's unit also always returned zero).
- https://github.com/fpb/ajazz-ak820-pro/issues/7 (stock firmware battery limitations; not proof about every revision).
- https://github.com/ZGMFX01A/Wireless-Device-Battery-Monitor/issues/11 (SONiX compatibility fix remains unconfirmed; its initialization/query is already implemented here).

Remaining useful evidence: a real nonzero battery reading in the official AJAZZ application on this exact keyboard and receiver, plus the corresponding USB request/reply. If the official application cannot obtain it either, there is no demonstrated stock-firmware percentage source over radio. Bluetooth battery reporting is already supported by Wedgu. Do not send guessed configuration commands or flash firmware as part of this investigation.
## Deeper investigation after official software test — 2026-11-28

The owner installed AJAZZ AK820Pro 1.0.0.5 and confirmed it also shows no battery reading in radio mode. Bluetooth still supplies a percentage to Wedgu.

Independent static analysis of the installed DeviceDriver.exe:
- SHA-256: 14b6919b59b86f6bd1465e544032b41ca4f12ca35e36bd81d3ab33aca14a605a.
- config.xml selects FDFD MI_03 for radio. It does not select MI_04 for battery.
- The sole imported MUI::BatteryCtrl::SetBatteryInfo call is at 0x435961, inside function 0x435890.
- At 0x435922 the function prepares command 20 01; at 0x435944 it reads reply byte 3; 0x435947..0x435949 explicitly skips zero. Nonzero values are capped at 100, charging is passed as zero. Polling interval is 15000 ms (0x3A98).
- Its transport at 0x44F5F0 builds checksum at report byte 32 and writes 33 bytes (0x21). This independently matches Wedgu's existing framing. Published addresses from a different vendor EXE build did not match this one; the correct function was found through the MUI import reference rather than assumed.
- Local disassembly files are in ignored research/ajazz-current/vendor-*.txt. No vendor binaries or private profiles were copied into tracked project files.

Alternative documented SONiX read tested on the exact MI_03 / FF60:0061 / 33-byte collection:
- Source facts: https://github.com/qu1ncky/BatteryTray/blob/main/src/providers/sonix_keyboard.rs . Some newer SONiX boards use AA 10 18 and answer 55 10 with device info/battery.
- Sent report-ID 0 followed by AA 10 18 and zeros. In three cycles this unit replied AA 10 18 with zeros and checksum D2: a request echo, not a 55 10 device-info response. It cannot be accepted as battery data.
- Interleaved initialization 02 and legacy battery 20 01 still returned the same identification and zero battery value. Raw transcript: build/ajazz-alternative-probe.txt.

Internal module evidence:
https://github.com/fpb/ajazz-ak820-pro/blob/main/docs/CH582F_PROTOCOL.md describes a verified internal UART battery poll A6 53 and reply 5C <percentage> <checksum>. These are MCU-to-radio-module UART frames, NOT USB HID commands. They were not blindly sent to USB. This proves internal battery data exists, but does not establish that the stock receiver exposes it to the PC. Older static RE documents contain corrected interpretations (5C was initially mislabeled brightness); prefer the later hardware-capture document.

Outcome: no valid radio battery percentage obtained. The documented legacy query, an independently verified vendor-app implementation, the alternate SONiX info query, and passive extra-interface observation do not provide a working path for this exact unit. No supported firmware bridge from the host to the module's UART battery poll has been established. This is not proof that every undocumented route is impossible; further progress needs receiver-firmware analysis/captures showing such a bridge, or a separately developed firmware solution. No firmware, key mapping, lighting, pairing or configuration was changed. Do not claim radio percentage support fixed or publish a release on this basis.
## Receiver-updater extraction — 2026-11-28

Downloaded the AK820 Pro 2.4G updater linked by https://ajazzstore.com/blogs/firmware/ajazz-ak820-pro-2-4g-upgrade-tool :
https://cdn.shopify.com/s/files/1/0554/6678/6869/files/AJAZZ_ak820_pro_2.4G_upgrade.zip
ZIP SHA-256: dffb09a692dcf43431df4ced5813f26006252424d06dc300ee5ef266d2a46351.

No updater code was executed or loaded into a process. PE resources were parsed from bytes offline. Resource BIN/151/2052 is 819200 bytes; 152 and 153 are blank templates. The loader at EXE 0x402860 decodes resource 151 with two 8-byte XOR passes and byte inversion. Its expected decoded header AB56CE58 was independently validated. Following the header is Intel HEX. All 2938 records including EOF passed their length and checksum checks. The extracted image occupies flash 0x1000..0xC763 (46948 actual payload bytes).

Reproducible extraction: node research/ajazz-current/extract_receiver.js. Output and SHA-256 values are in receiver-image-metadata.json. Vendor binaries remain ignored research artifacts and are not included in Wedgu source/release packages.

The image contains CH58x_BLE_LIB_V1.9, a Sep 21 2023 build string, USB and RF code, plus IAP handlers. It is RISC-V RV32 with compressed instructions. Static analysis tooling was prepared under ../tools/python-embed-analysis from Python.org Python 3.12.8 and PyPI Capstone 5.0.6 (wheel SHA-256 checked against PyPI metadata). No device firmware was touched.

Runtime mapping recovered from startup at flash 0x4474: flash 0x1008..0x4473 is copied to RAM 0x20000000..0x2000346B; gp=0x20003D20. The annotated disassembly accounts for this; do not treat raw disassembly AUIPC targets as flash addresses in that RAM-resident section. Scripts: disassemble_receiver.py, map_receiver_runtime.py, annotate_receiver.py.

Important compatibility limitation:
- The one device descriptor in the extracted image, at flash 0xC698, is 05AC:024F / bcdDevice 0121.
- The updater's device-search implementation also defaults to VID 05AC / PID 024F (EXE addresses 0x40406A and 0x404076).
- Live read-only HidD_GetAttributes on the user's receiver reports 0C45:FDFD / bcdDevice 0136. This is a USB release descriptor, not a reliably decoded keyboard firmware version.
- Configuration stored elsewhere could affect descriptors; this mismatch is not proof of universal incompatibility. It does mean the publicly downloaded package is NOT an authenticated dump of this exact receiver, and its commands cannot be assumed applicable. The image includes updater/IAP commands that erase/write/pair/configure; none was sent to the device.

The published fpb stock images are keyboard MCU firmware, not receiver dumps, so they do not fill this gap. The installed vendor application has no separate matching receiver .bin/.hex. The manufacturer's current client-download page returned an empty response; the other checked public sources did not provide a receiver image authenticated for 0C45:FDFD / 0136.

Current outcome remains incomplete: no new valid battery source and no justified Wedgu radio-percent fix. The next missing input is a matching factory receiver image or a non-destructive, verified readout method for this receiver. Continue static comparison only; do not turn updater/IAP write commands into exploratory probes, and do not flash the mismatching public package.

## Further static analysis and Bluetooth-to-radio check

Correction to the descriptor limitation above: the extracted receiver image has configurable USB identifiers. Code around 0x6000 loads a validated 78-byte persisted configuration into RAM 0x20004F64; defaults at 0x6050..0x60C0 include packed VID/PID 0x024F05AC. Code at 0x6990 reads configuration offsets 0x28..0x2B and calls 0x697E to patch the mutable USB descriptor. Different default identifiers alone therefore do not prove incompatibility. Exact compatibility is still unverified; this is not permission to flash or send its IAP/configuration commands.

The official manufacturer search page was successfully inspected in the in-app browser at https://www.a-jazz.com/search.jsp?id=867&q=AK820&fromTopShoppingCart=false . Both AK820 Pro driver packages (new and older SKU groups) were downloaded and extracted without executing their installers. Both contain DeviceDriver.exe with the same SHA-256 14b6919b59b86f6bd1465e544032b41ca4f12ca35e36bd81d3ab33aca14a605a as the installed application, and neither provides separate receiver firmware. Local artifacts: research/ajazz-current/official-new-unpacked and official-older-unpacked.

After the owner reported 73% over Bluetooth and an unchanged widget after switching back, the exact AJAZZ receiver was queried again in three rounds. Legacy 20 01 still returned a zero battery field; AA 10 18 still returned an echo. Transcript: build/ajazz-after-bluetooth-probe.txt. A fresh Wedgu --list independently reported AJAZZ AK820 Pro [2.4 GHz receiver] unknown, with no live AJAZZ Bluetooth result (build/ajazz-after-bluetooth-device-list.txt).

The visible 73% is consistent with the explicit last-known-value retention in main.cpp OnResults: unknown percentage does not overwrite TrayEntry.lastPct. It is not evidence of a successful radio reading. Bluetooth warm-up did not produce a radio percentage in this check. No firmware or device settings were modified.
