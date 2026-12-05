#include "../src/drivers/drivers.h"
#include "../src/drivers/sennheiser_protocol.h"
#include <cassert>
#include <cstdio>
static std::vector<std::vector<BYTE>> pending, configured;
static int opens = 0, writes = 0;
static bool writeOk = true;
bool HidDev::Open(const HidColl& c) { c_ = c; h_ = (HANDLE)1; ++opens; return true; }
void HidDev::Close() { h_ = INVALID_HANDLE_VALUE; }
void HidDev::Flush() { pending.clear(); }
bool HidDev::SetOutputReport(const std::vector<BYTE>& q) {
    ++writes;
    // Golden frame generated independently by the published Python encoder.
    std::vector<BYTE> golden(107, 0);
    const BYTE prefix[] = {1,0xEB,0xFE,1,0,4,0,0x0E,0,4,0,0xA5,0,0x12,0,3,0};
    std::copy(std::begin(prefix), std::end(prefix), golden.begin());
    assert(q == golden); pending = configured; return writeOk;
}
int HidDev::Read(std::vector<BYTE>& r, int timeout) {
    assert(timeout == 50);
    if (pending.empty()) { Sleep(1); return -1; }
    r = pending.front(); pending.erase(pending.begin()); return (int)r.size();
}
static std::vector<BYTE> Reply() {
    std::vector<BYTE> r(107, 0);
    const BYTE prefix[] = {1,0xEB,0xFE,1,0,4,0,0,0,6,0,0xBF,0,0x12,0,3,0,73,0};
    std::copy(std::begin(prefix), std::end(prefix), r.begin()); return r;
}
static HidColl Collection() {
    HidColl c; c.vid=0x1395; c.pid=0x0300; c.iface=5;
    c.caps.UsagePage=0xFFFF; c.caps.Usage=1;
    c.caps.InputReportByteLength=c.caps.OutputReportByteLength=107; return c;
}
static PollContext Poll(HidColl c = Collection()) {
    opens=writes=0; PollContext ctx; ctx.colls={c,c}; PollSennheiser(ctx); return ctx;
}
int main() {
    auto good=Reply(); assert(sennheiser::BatteryReply(good)==73);
    for (int offset : {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,18}) {
        auto bad=good; bad[offset]^=1; assert(sennheiser::BatteryReply(bad)==-1);
    }
    for (size_t length : {size_t(0),size_t(18),size_t(106),size_t(108)}) {
        auto bad=good; bad.resize(length); assert(sennheiser::BatteryReply(bad)==-1);
    }
    for (int pct : {0,100,101,255}) {
        auto r=good; r[17]=pct; r[11]=sennheiser::Crc(r.data()+13,6);
        assert(sennheiser::BatteryReply(r)==(pct<=100?pct:-1));
    }
    auto ack=sennheiser::BatteryRequest(); ack[5]=5; ack[6]=0x30; ack[7]=3;
    assert(sennheiser::BatteryReply(ack)==-1);
    assert(sennheiser::BatteryReply(sennheiser::BatteryRequest())==-1);
    configured={ack,good}; auto ctx=Poll();
    assert(ctx.out.size()==1&&ctx.out[0].percent==73&&ctx.out[0].kind==DeviceKind::Headset);
    assert(ctx.IsClaimed(0x1395,0x0300)&&opens==1&&writes==1&&!ctx.out[0].charging);
    for (int field=0;field<7;++field) {
        auto c=Collection();
        switch(field){case 0:c.vid=1;break;case 1:c.pid=0x8300;break;case 2:c.iface=4;break;
            case 3:c.caps.UsagePage=1;break;case 4:c.caps.Usage=2;break;
            case 5:c.caps.InputReportByteLength=106;break;case 6:c.caps.OutputReportByteLength=106;break;}
        ctx=Poll(c); assert(ctx.out.empty()&&opens==0&&writes==0);
    }
    writeOk=false; ctx=Poll(); assert(ctx.out.empty()&&ctx.claimed.empty()); writeOk=true;
    configured={ack}; auto start=GetTickCount64(); ctx=Poll();
    assert(ctx.out.empty()&&ctx.claimed.empty()&&GetTickCount64()-start<2000);
    puts("GSP 670 tests passed: independent frame, CRC, strict reply correlation, ACK/echo rejection, bounds, descriptor gates, timeout. Hardware unconfirmed.");
}
