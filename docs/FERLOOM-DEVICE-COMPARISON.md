# Additional ferloom drivers — 2026-12-06

Compared snapshots:

- Imported Windows C++ driver set: krisgfx9/Wireless-Device-Battery-Monitor, `73c0b83f64c38c95152cba1918a650795187b9e2`.
- Audited Rust implementation: ferloom/Wireless-Device-Battery-Monitor, `01cc08f688ba1d47e506390b40caae3fba3f3d45`.

These are **additional native protocol implementations in the Rust project**, absent from the imported C++ driver snapshot. All eight families below have now been **ported into the Wedgu 1.1.3 preview**. Protocol fixtures, descriptor gating and Windows builds are checked; **independent testing on these physical devices is still pending**. A generic Bluetooth or HeadsetControl fallback may already cover a model in another connection mode. A matching brand name does not imply that every receiver revision is supported. Hardware-test claims remain those of the respective upstream project.

| Additional native driver / model | Connection / receiver | Rust source |
|---|---|---|
| ATK N9 V2 Ultimate / PRO / Ultra | 2.4 GHz, `373B:1262`, `12D4`, `12D6` | [atk_n9v2.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/atk_n9v2.rs) |
| MCHOSE X9 | 2.4 GHz, `3837:6045`; related `55 65` headset protocol | [mchose_x9.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/mchose_x9.rs) |
| Logitech G321 LIGHTSPEED | 2.4 GHz, `046D:0B39` | [logitech_g321.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/logitech_g321.rs) |
| A4Tech Bloody wireless mice | Vendor `1956`; requires matching `FF02:0001` feature and `FF01:0001` input collections | [bloody.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/bloody.rs) |
| Alienware AW610M | Receiver `0461:4EC0`, cable `0461:4E9D` | [aw610m.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/aw610m.rs) |
| HyperX Cloud Flight 2 | Receiver `03F0:0AC1`; passive reports | [hyperx_flight2.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/hyperx_flight2.rs) |
| Bang & Olufsen Beoplay Portal | PC / PlayStation edition; LE battery discovery associated with Link C / cable | [beoplay_portal.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/beoplay_portal.rs) |
| Baseus Eli 10i Fit | Own BLE service for left/right/case levels | [baseus.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/baseus.rs) |

This is a source-checked shortlist, not an exhaustive count of all different USB IDs. The Rust catalogue also has extra revisions within shared families. An automated ID comparison produced candidates, but ids are not blindly appended to C++ model tables: matching transport and response semantics must first be established.

See the complete [Rust device catalogue and its untested/unsupported notes](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/README.md#supported-devices). This audit does not claim that CIDOO QK75 or Sennheiser GSP 670 radio battery reporting was solved.

## Windows implementation and requirements

- `ferloom_hid.cpp` handles ATK N9 V2, MCHOSE X9, G321, Bloody and AW610M. Requests are restricted to matching receiver IDs and HID collections; no device is displayed until a valid reply is received. AW610M prefers the cable reading when both transports are present.
- `hyperx_flight2.cpp` keeps a passive input reader alive for Cloud Flight 2. It sends no queries. Its level appears after the receiver delivers a battery event.
- `ferloom_ble.cpp` handles Beoplay Portal PC/PS and Baseus Eli 10i Fit through Windows Bluetooth LE. A working Bluetooth adapter is required even when Portal audio uses its USB Link C dongle (`0CD4:1038`) or cable (`0CD4:1036`). This is not support for the Xbox Portal edition.
- Baseus must already be connected to Windows through Bluetooth. Its custom GATT service supplies left/right/case readings; the widget uses the lower available earbud level. Missing components are omitted. Commands are limited to the source protocol's battery requests `BA 02` and `BA 27`; notification subscription is restored afterward.
- BLE identification deliberately refuses ambiguous advertisements from multiple matching nearby devices. Failed reads do not create empty placeholder widgets, and stale readings expire.

Protocol discovery and original model-specific credits belong to the linked ferloom sources and their contributors. The Windows adaptation retains GPL-3.0 licensing. These additions do not establish support for every firmware or receiver revision.
