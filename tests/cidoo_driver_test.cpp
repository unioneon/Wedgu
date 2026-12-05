#include "../src/drivers/drivers.h"
#include <cassert>
#include <cstdio>
#include <map>
static std::map<int,std::vector<std::vector<BYTE>>> replies;
static std::vector<std::vector<BYTE>> pending;
static std::vector<int> sent;
static std::wstring product=L"Wireless 2.4G Dongle";
static int opens=0,failCommand=-1;
std::wstring HidProduct(const HidColl&){return product;}
bool HidDev::Open(const HidColl& c){c_=c;h_=(HANDLE)1;++opens;return true;}
void HidDev::Close(){h_=INVALID_HANDLE_VALUE;}
void HidDev::Flush(){pending.clear();}
bool HidDev::Write(const std::vector<BYTE>& q,int ms){
    assert(ms==150&&q.size()==33&&q[0]==0);int cmd=q[1]==8?8:q[2];sent.push_back(cmd);
    auto expected=std::vector<BYTE>(33,0);
    if(cmd==8){expected[1]=8;expected[3]=7;}
    else {assert(cmd==0x10||cmd==0x30||cmd==0x11);expected[1]=0xAA;expected[2]=(BYTE)cmd;expected[5]=0x18;}
    assert(q==expected);pending=replies[cmd];return cmd!=failCommand;
}
int HidDev::Read(std::vector<BYTE>& r,int ms){assert(ms>0&&ms<=50);if(pending.empty()){Sleep(1);return -1;}r=pending.front();pending.erase(pending.begin());return (int)r.size();}
static std::vector<BYTE> Pmo(BYTE cmd,BYTE pct=72,USHORT pid=0x30CC,USHORT vid=0x36B0){
    std::vector<BYTE> r(32,0);r[0]=0xAA;r[1]=cmd;r[7]=0x55;r[8]=pct;r[9]=(BYTE)vid;r[10]=(BYTE)(vid>>8);r[11]=(BYTE)pid;r[12]=(BYTE)(pid>>8);return r;
}
static std::vector<BYTE> Via(BYTE pct){std::vector<BYTE> r(32,0);r[0]=8;r[2]=7;r[3]=pct;return r;}
static HidColl Coll(){HidColl c;c.vid=0x36B0;c.pid=0x3002;c.iface=1;c.caps.UsagePage=0xFF60;c.caps.Usage=0x61;c.caps.InputReportByteLength=c.caps.OutputReportByteLength=33;return c;}
static PollContext Poll(HidColl c=Coll()){PollContext ctx;ctx.colls={c};sent.clear();opens=0;PollCidoo(ctx);return ctx;}
static void Reset(){product=L"Wireless 2.4G Dongle";failCommand=-1;replies={{0x10,{Pmo(0x10)}},{0x30,{Pmo(0x30)}},{0x11,{Pmo(0x11)}}};}
int main(){
    Reset();auto ctx=Poll();assert(ctx.out.size()==1&&ctx.out[0].percent==72&&ctx.out[0].name==L"CIDOO QK75");
    assert(ctx.out[0].key==L"keyboard:36B0:30CC"&&ctx.out[0].kind==DeviceKind::Keyboard&&!ctx.out[0].charging&&!ctx.out[0].asleep);
    assert(ctx.IsClaimed(0x36B0,0x3002)&&sent==std::vector<int>({0x10,0x30,0x11}));
    for(BYTE pct:{0,100}){Reset();replies[0x30]={Pmo(0x30,pct)};ctx=Poll();assert(ctx.out.size()==1&&ctx.out[0].percent==pct);}
    for(BYTE pct:{101,255}){Reset();replies[0x30]={Pmo(0x30,pct)};ctx=Poll();assert(ctx.out.empty()&&ctx.claimed.empty()&&sent.back()==0x11);}
    // A shared VID/PID is not enough to call a different board CIDOO QK75.
    for(auto r:{Pmo(0x10,72,0x3009),Pmo(0x10,72,0x30CC,0x1234),std::vector<BYTE>{0xAA,0x10}}){Reset();replies[0x10]={r};ctx=Poll();assert(ctx.out.empty()&&sent==std::vector<int>({0x10,0x11}));}
    Reset();replies[0x10][0][7]=0;ctx=Poll();assert(ctx.out.empty()&&sent.back()==0x11);
    Reset();replies[0x30][0][7]=0;ctx=Poll();assert(ctx.out.empty()&&sent.back()==0x11);
    Reset();replies[0x30]={Pmo(0x11),Pmo(0x30,46)};ctx=Poll();assert(ctx.out.size()==1&&ctx.out[0].percent==46);
    Reset();failCommand=0x30;ctx=Poll();assert(ctx.out.empty()&&sent.back()==0x11);
    Reset();replies.clear();auto began=GetTickCount64();ctx=Poll();assert(ctx.out.empty()&&GetTickCount64()-began<1500&&sent.back()==0x11);
    // VIA is probed only with an exact CIDOO descriptor, never another model.
    Reset();product=L" cIdOo QK75 Wireless ";replies[8]={Via(83)};ctx=Poll();assert(ctx.out.size()==1&&ctx.out[0].percent==83&&sent==std::vector<int>({8}));
    for(BYTE pct:{0,101,255}){Reset();product=L"CIDOO QK75";replies.clear();replies[8]={Via(pct)};ctx=Poll();assert(ctx.out.empty());}
    Reset();product=L"CIDOO QK75 Pro";ctx=Poll();assert(opens==0&&sent.empty());
    Reset();product=L"URX Core75 Wireless";ctx=Poll();assert(opens==0);
    Reset();for(int field=0;field<7;++field){auto c=Coll();switch(field){case 0:c.vid=0x1234;break;case 1:c.pid=0x30CC;break;case 2:c.iface=2;break;case 3:c.caps.UsagePage=1;break;case 4:c.caps.Usage=2;break;case 5:c.caps.InputReportByteLength=65;break;case 6:c.caps.OutputReportByteLength=65;break;}ctx=Poll(c);assert(opens==0);}
    ctx={};ctx.colls={Coll(),Coll()};sent.clear();PollCidoo(ctx);assert(ctx.out.size()==1&&sent.size()==3);
    puts("CIDOO tests passed: model gate, PMO/VIA parsing, bounds, session cleanup, timeout and duplicate suppression. Hardware unverified.");
}
