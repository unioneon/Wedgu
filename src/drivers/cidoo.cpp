// Experimental CIDOO QK75 radio support; hardware confirmation is still required.
// Official CIDOO QK75 VIA JSON: 36B0:30CC (cidootech.com/pages/downloads).
// Shared 36B0:3002 transport / PMO session facts:
// https://github.com/symNistaken/TaskbarVitals/blob/95f5523ecc763476399e5f3d129b9e185ee3c534/src/drivers/via_dongle.cpp (GPL-3.0-or-later).
// VIA custom GET 08 00 07 facts: github.com/HeyOkay/HaloBattery/providers/urx.py (MIT).
// QK75 use of either battery command is unverified. Only read commands are used.
// A generic dongle must identify paired VID/PID 36B0:30CC before battery is read;
// a VIA read additionally requires the exact QK75 product descriptor.
#include "drivers.h"
#include <algorithm>
#include <cwctype>
#ifdef CIDOO_DIAGNOSTIC
#include <cstdio>
#endif

namespace {
std::wstring Normalized(std::wstring name) {
    std::wstring out;
    for (wchar_t ch:name) if (!iswspace(ch)) out+=towlower(ch);
    return out;
}
bool NamedQk75(const std::wstring& name) {
    return name==L"cidooqk75" || name==L"cidooqk75wireless" || name==L"cidooqk752.4g";
}
void Trace(const char* label,const std::vector<BYTE>& bytes) {
#ifdef CIDOO_DIAGNOSTIC
    printf("%s (%zu):",label,bytes.size());for(BYTE b:bytes)printf(" %02X",b);puts("");fflush(stdout);
#else
    (void)label;(void)bytes;
#endif
}
std::vector<BYTE> Ask(HidDev& d,const std::vector<BYTE>& q,std::initializer_list<BYTE> header,int ms) {
    d.Flush();Trace("TX",q);if(!d.Write(q,150)){
#ifdef CIDOO_DIAGNOSTIC
        printf("WRITE_FAILED (Windows last error %lu; may reflect timeout/cleanup)\n",GetLastError());fflush(stdout);
#endif
        return {};
    }
#ifdef CIDOO_DIAGNOSTIC
    puts("WRITE_OK");fflush(stdout);
#endif
    const ULONGLONG end=GetTickCount64()+ms;
    while(GetTickCount64()<end) {
        std::vector<BYTE> r;int left=(int)(end-GetTickCount64());if(left<=0)break;
        if(d.Read(r,std::min(left,50))<0)continue;
        Trace("RX",r);
        if(r.size()>=32 && std::equal(header.begin(),header.end(),r.begin()))return r;
    }
#ifdef CIDOO_DIAGNOSTIC
    puts("No matching response before deadline.");fflush(stdout);
#endif
    return {};
}
std::vector<BYTE> Frame(BYTE cmd) {
    std::vector<BYTE> q(33,0);q[1]=0xAA;q[2]=cmd;q[5]=0x18;return q;
}
bool Ok(const std::vector<BYTE>& r){return r.size()>=32 && r[7]==0x55;}
int Pmo(HidDev& d) {
    // PMO session identification precedes the battery request. Always close the
    // session, including timeouts, malformed replies and a different paired model.
    auto start=Ask(d,Frame(0x10),{0xAA,0x10,0,0},300);
    bool mine=Ok(start)&&start[9]==0xB0&&start[10]==0x36&&start[11]==0xCC&&start[12]==0x30;
    int pct=-1;
    if(mine){auto r=Ask(d,Frame(0x30),{0xAA,0x30,0,0},300);if(Ok(r)&&r[8]<=100)pct=r[8];}
    Ask(d,Frame(0x11),{0xAA,0x11,0,0},100);
    return pct;
}
int Via(HidDev& d) {
    std::vector<BYTE> q(33,0);q[1]=8;q[3]=7;
    auto r=Ask(d,q,{8,0,7},300);
    // A zero-filled request echo cannot establish a measured 0% on this
    // unverified firmware. Keep it unknown until a hardware capture settles it.
    return !r.empty()&&r[3]>=1&&r[3]<=100?r[3]:-1;
}
}

void PollCidoo(PollContext& ctx) {
    for(const auto& c:ctx.colls) {
        if(c.vid!=0x36B0||c.pid!=0x3002||ctx.IsClaimed(c.vid,c.pid)||
           c.iface!=1||c.page()!=0xFF60||c.usage()!=0x61||c.inLen()!=33||c.outLen()!=33)continue;
        const auto name=Normalized(HidProduct(c));const bool named=NamedQk75(name);
        if(!named&&name!=L"wireless2.4gdongle")continue;
        HidDev d;if(!d.Open(c))continue;
        int pct=named?Via(d):-1;if(pct<0)pct=Pmo(d);
        if(pct<0)continue; // no placeholder, invented charge, or invented sleep
        DeviceStatus s;s.key=L"keyboard:36B0:30CC";s.name=L"CIDOO QK75";
        s.kind=DeviceKind::Keyboard;s.via=L"2.4 GHz receiver";s.percent=pct;s.graceSec=1800;
        ctx.Add(s,c.vid,c.pid);
    }
}
