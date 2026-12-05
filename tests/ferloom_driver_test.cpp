// Captured response fixtures and transport-gating tests for the additional ferloom ports.
#include "../src/drivers/drivers.h"
#include "../src/drivers/ferloom_protocol.h"
#include <cassert>
#include <cstdio>
static std::vector<std::vector<BYTE>> frames,pending,sent;
static std::vector<USHORT> opened;
static bool writeOk=true;
bool HidDev::Open(const HidColl& c){c_=c;h_=(HANDLE)1;opened.push_back(c.pid);return true;}
bool HidDev::OpenReadOnly(const HidColl& c){return Open(c);}
bool HidDev::OpenFeatureOnly(const HidColl& c){return Open(c);}
void HidDev::Close(){h_=INVALID_HANDLE_VALUE;}
void HidDev::Flush(){pending.clear();}
bool HidDev::Write(const std::vector<BYTE>& q,int){sent.push_back(q);pending=frames;return writeOk;}
bool HidDev::SetFeature(const std::vector<BYTE>& q){sent.push_back(q);pending=frames;return writeOk;}
int HidDev::Read(std::vector<BYTE>& r,int){if(pending.empty()){Sleep(1);return -1;}r=pending.front();pending.erase(pending.begin());return (int)r.size();}
std::wstring HidProduct(const HidColl&){return L"A4Tech Bloody mouse";}
std::wstring Hex4(USHORT v){wchar_t b[8];swprintf(b,8,L"%04X",v);return b;}
static HidColl Coll(USHORT vid,USHORT pid,USHORT page,USHORT usage,USHORT in,USHORT out,USHORT feat=0,int iface=-1){
    HidColl c;c.vid=vid;c.pid=pid;c.iface=iface;c.caps.UsagePage=page;c.caps.Usage=usage;
    c.caps.InputReportByteLength=in;c.caps.OutputReportByteLength=out;c.caps.FeatureReportByteLength=feat;return c;
}
static PollContext Poll(std::vector<HidColl> colls,std::vector<std::vector<BYTE>> replies){
    frames=replies;pending.clear();sent.clear();opened.clear();PollContext ctx;ctx.colls=std::move(colls);PollFerloomHid(ctx);return ctx;
}
int main(){
    auto headset=Coll(0x373B,0x1262,0xFF90,1,64,64);
    auto ctx=Poll({headset},{{0x55,0x65,1,0},{0x55,0x65,46,2}});
    assert(ctx.out.size()==1&&ctx.out[0].percent==46&&!ctx.out[0].charging&&sent[0]==std::vector<BYTE>({0x55,0x65,1}));
    for(USHORT pid:{USHORT(0x1262),USHORT(0x12D4),USHORT(0x12D6)}){headset.pid=pid;ctx=Poll({headset},{{0x55,0x65,70,3}});assert(ctx.out.size()==1&&ctx.out[0].charging);}
    headset.pid=0x1262;ctx=Poll({headset},{{0x55,0x65,0,4}});assert(ctx.out.size()==1&&ctx.out[0].percent==100&&ctx.out[0].full);
    ctx=Poll({headset},{{0x55,0x0A}});assert(ctx.out.size()==1&&!ctx.out[0].connected);
    auto mchose=headset;mchose.vid=0x3837;mchose.pid=0x6045;ctx=Poll({mchose},{{0x55,0x65,68,2}});assert(ctx.out.size()==1&&ctx.out[0].name==L"MCHOSE X9");
    auto g321=Coll(0x046D,0x0B39,0xFF00,0x0212,61,0,67,3);
    std::vector<BYTE> recorded={0x27,0x2B,0,0x0B,0,0,0,0,0,0,1,1,1,0,0x4D};
    ctx=Poll({g321},{{0x24,0x2B,0},recorded});assert(ctx.out.size()==1&&ctx.out[0].percent==77&&sent[0]==std::vector<BYTE>({0x24,0x2B,0}));
    auto aw=Coll(0x0461,0x4EC0,0xFF00,1,65,65);auto cable=aw;cable.pid=0x4E9D;
    std::vector<BYTE> awCaptured={0,0xC0,0x0A,4,0,1,0x46,1,0,0xE2,2,0x43};
    ctx=Poll({aw,cable},{awCaptured});assert(ctx.out.size()==1&&ctx.out[0].percent==67&&ctx.out[0].charging&&opened[0]==0x4E9D&&ctx.IsClaimed(0x0461,0x4EC0));
    auto cmd=Coll(0x1956,0x3031,0xFF02,1,0,0,9);auto input=Coll(0x1956,0x3031,0xFF01,1,8,0);
    ctx=Poll({cmd,input},{{6,0x56,63,1}});assert(ctx.out.size()==1&&ctx.out[0].percent==63&&ctx.out[0].charging&&sent.size()==2);
    assert(sent[0]==std::vector<BYTE>({0,0x80,0,0,0,0,0,0,0x7F})&&sent[1]==std::vector<BYTE>({0,0x80,255,0,0,0,0,0,0x80}));
    ctx=Poll({cmd},{{6,0x56,63,1}});assert(ctx.out.empty()&&opened.empty());
    for(int fault=0;fault<6;++fault){auto c=headset;if(fault==0)++c.vid;if(fault==1)c.pid=0xFFFF;if(fault==2)++c.caps.UsagePage;
        if(fault==3)++c.caps.Usage;if(fault==4)--c.caps.InputReportByteLength;if(fault==5)--c.caps.OutputReportByteLength;
        ctx=Poll({c},{{0x55,0x65,46,2}});assert(ctx.out.empty()&&opened.empty());}
    writeOk=false;ctx=Poll({headset},{{0x55,0x65,46,2}});assert(ctx.out.empty());writeOk=true;
    for(auto r:{std::vector<BYTE>{},std::vector<BYTE>{0x55},std::vector<BYTE>{0x55,0x65,101,2},std::vector<BYTE>{0x55,0x65,50,1}})assert(!ferloom::Headset55(r).valid);
    recorded[14]=101;assert(!ferloom::G321(recorded).valid);assert(!ferloom::Aw610m({0xC0,0x0A,3,0,1,0,0,0,0,0,40}).valid);
    ferloom::Flight2State f;assert(f.Apply({0xFB,0x13,0,40,0x5F})&&f.percent==40);
    assert(f.Apply({0xFB,9,1})&&f.charging);assert(f.Apply({0xFB,10,0})&&f.off);
    assert(f.Apply({0x51,2,44})&&f.percent==44&&!f.off);assert(!f.Apply({0xFB,0x13,0,200})&&!f.Apply({0x45,2,0,0}));
    ferloom::BaseusLevels b;b.Apply({0xAA,2,90,0,80});b.Apply({0xAA,0x27,76});assert(b.left==90&&b.right==80&&b.box==76&&b.Percent()==80);
    b.Apply({0xAA,2,0,0,70});assert(b.left==-1&&b.Percent()==70);b.Apply({0xBA,2});assert(b.Percent()==70);
    const BYTE portal[]={0x60,0x15,0,0};assert(ferloom::PortalData(portal,4)&&!ferloom::PortalData(portal,1));
    assert(ferloom::PortalName(L"Beoplay Portal PC/P")&&!ferloom::PortalName(L"Beocom EX"));
    assert(ferloom::BaseusName(L"Baseus Eli 10i Fit")&&!ferloom::BaseusName(L"Other buds"));
    puts("Ferloom ports: captured frames, charging/full/off, boundaries, exact collections, cable precedence, passive Flight 2, BLE identities and Baseus components passed. Hardware unverified.");
}
