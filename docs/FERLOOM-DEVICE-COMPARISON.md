# ferloom device comparison — 2026-12-06

Compared snapshots:

- Imported Windows C++ driver set: krisgfx9/Wireless-Device-Battery-Monitor, `73c0b83f64c38c95152cba1918a650795187b9e2`.
- Audited Rust implementation: ferloom/Wireless-Device-Battery-Monitor, `01cc08f688ba1d47e506390b40caae3fba3f3d45`.

These are **additional native protocol implementations in the Rust project**, absent from the imported C++ driver snapshot. They have **not been ported into Wedgu** by this audit. A generic Bluetooth or HeadsetControl fallback may already cover a model in another connection mode. A matching brand name does not imply that every receiver revision is supported. Hardware-test claims remain those of the respective upstream project.

| Additional native driver / model | Connection / receiver | Rust source |
|---|---|---|
| ATK N9 V2 Ultimate / PRO / Ultra | 2.4 GHz, `373B:1262`, `12D4`, `12D6` | [atk_n9v2.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/atk_n9v2.rs) |
| MCHOSE X9 | 2.4 GHz, `3837:6045`; related `55 65` headset protocol | [mchose_x9.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/mchose_x9.rs) |
| Logitech G321 LIGHTSPEED | 2.4 GHz, `046D:0B39` | [logitech_g321.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/logitech_g321.rs) |
| A4Tech Bloody wireless mice | Dedicated vendor `1956` protocol; exact model restrictions apply | [bloody.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/bloody.rs) |
| Alienware AW610M | Receiver `0461:4EC0`, cable `0461:4E9D` | [aw610m.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/aw610m.rs) |
| HyperX Cloud Flight 2 | Receiver `03F0:0AC1`; passive reports | [hyperx_flight2.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/hyperx_flight2.rs) |
| Bang & Olufsen Beoplay Portal | PC / PlayStation edition; LE battery discovery associated with Link C / cable | [beoplay_portal.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/beoplay_portal.rs) |
| Baseus Eli 10i Fit | Own BLE service for left/right/case levels | [baseus.rs](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/baseus.rs) |

This is a source-checked shortlist, not an exhaustive count of all different USB IDs. The Rust catalogue also has extra revisions within shared families. An automated ID comparison produced candidates, but ids are not blindly appended to C++ model tables: matching transport and response semantics must first be established.

See the complete [Rust device catalogue and its untested/unsupported notes](https://github.com/ferloom/Wireless-Device-Battery-Monitor/blob/01cc08f688ba1d47e506390b40caae3fba3f3d45/README.md#supported-devices). This audit does not claim that CIDOO QK75 or Sennheiser GSP 670 radio battery reporting was solved.
