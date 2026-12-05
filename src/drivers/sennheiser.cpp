// GSP 670 through the GSA 70 receiver. Experimental until confirmed on hardware.
// Only the documented battery GET is sent; no settings or firmware commands.
#include "drivers.h"
#include "sennheiser_protocol.h"
#ifdef SENNHEISER_DIAGNOSTIC
#include <cstdio>
static void SennTrace(const char* label, const std::vector<BYTE>& bytes) {
    printf("%s (%zu):", label, bytes.size());
    for (auto byte : bytes) printf(" %02X", byte);
    puts(""); fflush(stdout);
}
#else
static void SennTrace(const char*, const std::vector<BYTE>&) {}
#endif
static bool SennCollection(const HidColl& c) {
    return c.vid == 0x1395 && c.pid == 0x0300 && c.iface == 5 && c.page() == 0xFFFF && c.usage() == 1 &&
           c.inLen() == 107 && c.outLen() == 107;
}
static int SennBattery(HidDev& d) {
    const auto q = sennheiser::BatteryRequest();
    d.Flush(); SennTrace("TX battery GET", q);
    if (!d.SetOutputReport(q)) {
#ifdef SENNHEISER_DIAGNOSTIC
        printf("SET_REPORT failed, Windows error %lu\n", GetLastError());
#endif
        return -1;
    }
    const auto deadline = GetTickCount64() + 800;
    while (GetTickCount64() < deadline) {
        std::vector<BYTE> r;
        if (d.Read(r, 50) <= 0) continue;
        SennTrace("RX", r);
        const int pct = sennheiser::BatteryReply(r);
        if (pct >= 0) return pct;
    }
    return -1;
}
void PollSennheiser(PollContext& ctx) {
    if (ctx.IsClaimed(0x1395, 0x0300)) return;
    for (const auto& c : ctx.colls) {
        if (!SennCollection(c)) continue;
        HidDev d;
        if (!d.Open(c)) continue;
        const int pct = SennBattery(d);
        if (pct < 0) continue; // Receiver presence alone does not establish headset connection/battery.
        DeviceStatus s;
        s.key = L"sennheiser:1395:0300";
        s.name = L"Sennheiser GSP 670";
        s.via = L"2.4 GHz receiver";
        s.kind = DeviceKind::Headset;
        s.percent = pct;
        ctx.Add(s, c.vid, c.pid);
        break;
    }
}
