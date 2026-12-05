// Read-only protocol diagnostic. Does not retrieve serial numbers, pair or configure devices.
#define SENNHEISER_DIAGNOSTIC
#include "../src/drivers/sennheiser.cpp"
#include <cstdio>
int main() {
    puts("Wedgu GSP 670 / GSA 70 diagnostic - experimental, battery support unconfirmed.");
    puts("Turn on and connect the headset via its GSA 70 receiver. Close EPOS Gaming Suite first.");
    bool found = false;
    for (const auto& c : EnumHid()) {
        if (c.vid != 0x1395) continue;
        printf("%04X:%04X IF=%d PAGE=%04X USAGE=%04X IN=%u OUT=%u FEAT=%u\n", c.vid, c.pid, c.iface,
               c.page(), c.usage(), c.inLen(), c.outLen(), c.featLen());
        if (!SennCollection(c)) continue;
        found = true;
        HidDev d;
        if (!d.Open(c)) { printf("OPEN failed, Windows error %lu\n", GetLastError()); continue; }
        for (int round = 0; round < 3; ++round) {
            printf("Battery query %d\n", round + 1);
            printf("Validated percentage: %d (-1 means no valid battery data)\n", SennBattery(d));
            Sleep(500);
        }
        puts("Listening for 15 seconds. Press the headset battery-status button once now."); fflush(stdout);
        const auto end = GetTickCount64() + 15000;
        unsigned frames = 0;
        while (GetTickCount64() < end && frames < 256) {
            std::vector<BYTE> r;
            if (d.Read(r, 100) > 0) { SennTrace("PASSIVE RX", r); ++frames; }
        }
        printf("Passive reports: %u\n", frames);
    }
    if (!found) puts("No matching GSA 70 control collection (1395:0300, interface 5, FFFF:0001, 107-byte reports).");
    puts("Done. Send gsp670-diagnostic.txt to the Wedgu developer. No firmware/settings were changed.");
}
