# CIDOO QK75 — experimental radio integration

This integration is **not hardware-confirmed**. The keyboard is with a remote tester. It must not be described as working radio support until their capture confirms the transport and response.

## Evidence and target selection

- The manufacturer's [QK75 VIA JSON](https://cidootech.com/pages/downloads) identifies the keyboard as **36B0:30CC**. This is not proof of the receiver ID or of a battery command.
- Related keyboards use a shared **36B0:3002**, interface 1, **FF60:0061**, 33-byte input/output raw HID transport. Protocol facts: [GPL C++ implementation](https://github.com/symNistaken/TaskbarVitals/blob/95f5523ecc763476399e5f3d129b9e185ee3c534/src/drivers/via_dongle.cpp), [HaloBattery URX implementation](https://github.com/HeyOkay/HaloBattery/blob/main/providers/urx.py).
- A generic product descriptor must be exactly Wireless 2.4G Dongle (ignoring whitespace/case). PMO session identification must report paired **36B0:30CC** before a battery request is sent. Other paired models are skipped and the session is closed.
- VIA custom GET 08 00 07 is tried only when the product string exactly names CIDOO QK75, optionally with Wireless or 2.4G. A generic shared receiver is never assumed to be QK75 from a VIA battery response alone.
- PMO accepts a validated 0–100 reading; VIA accepts 1–100 until captures distinguish a measured zero from a request echo. Charging is not inferred. Missing or rejected responses add no placeholder and do not invent sleep.
- There is no firmware update, lighting configuration or key remapping. PMO sessions are closed on both success and failure. Each exchange has a fixed deadline; the normal single-collection query remains below two seconds including write timeouts.

## Tester steps

1. Quit the previous Wedgu copy. Insert the QK75 radio receiver, select 2.4 GHz on the keyboard and press a few keys.
2. Run Run-CIDOO-diagnostic.cmd from the test package. It writes cidoo-diagnostic.txt next to the program and opens it in Notepad. The log contains HID IDs, report sizes, product names and the model-gated battery exchange; it does not record typing.
3. Run the test Wedgu.exe. Check whether CIDOO QK75 and a plausible percentage appear. Compare with the keyboard's Fn+Enter battery indication (a coarse 10% scale).
4. Return the diagnostic text and result to the developer. If the receiver uses different IDs or the query times out, the log is needed to implement that revision; do not send random HID commands.

No GitHub release has been published for this experimental integration.
## Resume status — 2026-11-28

Work paused at the owner's request while investigating AJAZZ AK820 Pro. Keep the experimental CIDOO changes in the working tree; do not publish them as verified support.

Test archive: dist/Wedgu-CIDOO-QK75-test/Wedgu-CIDOO-QK75-test-portable.zip. All ten test groups passed. The keyboard is with the user's friend. Await cidoo-diagnostic.txt generated next to Run-CIDOO-diagnostic.cmd after extraction. Next: inspect real receiver VID/PID, interface/report sizes, paired model and response bytes; adjust the driver only from that evidence, rebuild and ask the friend to retest. Current code paths and limitations are documented above.

## Friend's hardware capture — 2026-11-30

The first log confirms receiver 36B0:3002, product Wireless 2.4G Dongle, interface 1 FF60:0061 with 33-byte input/output. A second vendor collection exists on interface 2 FF00:0001 with 64-byte input/output; it has not been probed because its protocol is not established. The initial diagnostic logged PMO start AA 10 and close AA 11, with no RX frames. It did not log write outcomes, so the capture cannot distinguish failed writes from read timeouts. No percentage or paired model was obtained.

Diagnostic v2 adds explicit write results/timeouts and diagnostic-only VIA protocol-version GET (01) and custom GET (08 00 07). These remain 33-byte read requests, sent only to the observed interface 1 vendor collection, through WriteFile and control SET_REPORT. The custom value's meaning on QK75 remains unconfirmed; a plausible byte alone is not enough to advertise support. The generic shared receiver is still not accepted as QK75 in the application based on this probe.

The additional VIA probes require `--confirmed-qk75`, provided by the test CMD only after the tester confirms ownership of a QK75 receiver. Running the EXE alone inventories devices without querying them. No standard typing collection is read. No commands are sent on the unexplained 64-byte interface. No firmware, pairing, lighting or keymap changes are made.

New diagnostic package: dist/Wedgu-CIDOO-QK75-diagnostic-v2.zip. Ask the tester to quit Wedgu and VIA / keyboard configuration software, keep the keyboard awake on 2.4 GHz, run the CMD, and return cidoo-diagnostic-v2.txt together with the keyboard battery indication. The local original log is retained only under ignored research/cidoo-friend-diagnostic-2026-11-30.txt.

## Second hardware capture — 2026-11-30

The tester returned a complete v2 log. All PMO and VIA WriteFile operations on the 33-byte interface fail with Windows error 995 after the bounded operation is cancelled; this is not a successful request with an empty battery answer. Both VIA control SET_REPORT attempts fail with error 31. Neither protocol-version data nor battery data is received. The capture does not establish the ultimate cause (endpoint availability, report-ID/framing, forwarding restrictions or receiver firmware). Do not describe error 31 as proof of physical hardware failure.

Original log is local-only research/cidoo-qk75/friend-diagnostic-v2-2026-11-30.txt. No validated CIDOO radio integration is ready. Stop repeating these identical requests. Before another active test, inspect the receiver's actual report IDs/endpoint descriptors or obtain a capture of working manufacturer battery telemetry. The 64-byte FF00 vendor interface remains unexplained and must not be sent guessed commands.

Independent related evidence: https://github.com/devclinic/evoworks-control/blob/main/docs/RESEARCH.md reports another 36B0:3002 receiver not answering VIA and leaves its radio battery protocol unresolved. That is EVO80 evidence, not proof of identical CIDOO firmware. The official QK75 JSON only identifies the wired model 36B0:30CC and lighting custom menus; it does not establish host-readable radio battery telemetry.
