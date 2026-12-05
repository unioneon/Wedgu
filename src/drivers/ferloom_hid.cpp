// Additional native HID drivers from ferloom/BatteryHub; see ferloom_protocol.h.
#include "drivers.h"
#include "ferloom_protocol.h"

namespace {
using ferloom::Reading;
DeviceStatus Status(const wchar_t* key,const wchar_t* name,DeviceKind kind,const wchar_t* via,const Reading& r){
    DeviceStatus s;s.key=key;s.name=name;s.kind=kind;s.via=via;s.percent=r.percent;
    s.charging=r.charging;s.full=r.full;s.connected=!r.off;s.graceSec=300;return s;
}
template<class Parser>
Reading Receive(HidDev& d,DWORD timeout,Parser parser){
    auto end=GetTickCount64()+timeout;
    while(GetTickCount64()<end){std::vector<BYTE> r;if(d.Read(r,std::min<DWORD>(100,(DWORD)(end-GetTickCount64())))<=0)continue;
        auto got=parser(r);if(got.valid)return got;}
    return {};
}
void Headsets(PollContext& ctx){
    struct Model{USHORT vid,pid;const wchar_t* name;};
    for(auto m:{Model{0x373B,0x1262,L"ATK N9 V2 Ultimate"},Model{0x373B,0x12D4,L"ATK N9 V2 PRO"},
                Model{0x373B,0x12D6,L"ATK N9 V2 Ultra"},Model{0x3837,0x6045,L"MCHOSE X9"}}){
        if(ctx.IsClaimed(m.vid,m.pid))continue;
        for(auto c:ctx.Find(m.vid,m.pid,[](const HidColl& h){return h.page()==0xFF90&&h.usage()==1&&h.inLen()==64&&h.outLen()==64;})){
            HidDev d;if(!d.Open(*c))continue;d.Flush();if(!d.Write({0x55,0x65,1},300))continue;
            auto r=Receive(d,1500,ferloom::Headset55);if(!r.valid)continue;
            auto s=Status(L"",m.name,DeviceKind::Headset,L"2.4 GHz receiver",r);
            s.key=L"headset55:"+Hex4(m.vid)+L":"+Hex4(m.pid);ctx.Add(s,m.vid,m.pid);break;
        }
    }
}
void G321(PollContext& ctx){
    if(ctx.IsClaimed(0x046D,0x0B39))return;
    for(auto c:ctx.Find(0x046D,0x0B39,[](const HidColl& h){return h.iface==3&&h.page()==0xFF00&&h.usage()==0x0212&&h.featLen()>=3&&h.inLen()>14;})){
        HidDev d;if(!d.Open(*c))continue;d.Flush();if(!d.SetFeature({0x24,0x2B,0}))continue;
        auto r=Receive(d,800,ferloom::G321);if(!r.valid)continue;
        ctx.Add(Status(L"logi-g321:0B39",L"Logitech G321 LIGHTSPEED",DeviceKind::Headset,L"2.4 GHz receiver",r),0x046D,0x0B39);break;
    }
}
void Aw610m(PollContext& ctx){
    for(USHORT pid:{USHORT(0x4E9D),USHORT(0x4EC0)}){
        if(ctx.IsClaimed(0x0461,pid))continue;
        bool found=false;
        for(auto c:ctx.Find(0x0461,pid,[](const HidColl& h){return h.page()==0xFF00&&h.usage()==1&&h.inLen()==65&&h.outLen()==65;})){
            HidDev d;if(!d.Open(*c))continue;Reading r;
            for(int i=0;i<3&&!r.valid;++i){d.Flush();if(!d.Write({0,0xC0,0x0A},300))break;r=Receive(d,300,ferloom::Aw610m);}
            if(!r.valid)continue;
            ctx.Add(Status(L"alienware:aw610m",L"Alienware AW610M",DeviceKind::Mouse,pid==0x4E9D?L"USB cable":L"2.4 GHz receiver",r),0x0461,pid);
            if(pid==0x4E9D)ctx.Claim(0x0461,0x4EC0);
            found=true;break;
        }
        if(found)break;
    }
}
void Bloody(PollContext& ctx){
    for(auto [vid,pid]:ctx.Products(0x1956)){
        auto commands=ctx.Find(vid,pid,[](const HidColl& c){return c.page()==0xFF02&&c.usage()==1&&c.featLen()==9;});
        auto inputs=ctx.Find(vid,pid,[](const HidColl& c){return c.page()==0xFF01&&c.usage()==1&&c.inLen()>=4;});
        if(commands.empty()||inputs.empty())continue;
        HidDev input,output;if(!input.OpenReadOnly(*inputs[0])||!output.OpenFeatureOnly(*commands[0]))continue;
        input.Flush();Reading r;
        for(int i=0;i<3&&!r.valid;++i){
            if(!output.SetFeature({0,0x80,0,0,0,0,0,0,0x7F})||!output.SetFeature({0,0x80,0xFF,0,0,0,0,0,0x80}))break;
            r=Receive(input,700,ferloom::Bloody);
        }
        if(!r.valid)continue;
        auto s=Status(L"",L"A4Tech Bloody mouse",DeviceKind::Mouse,L"2.4 GHz receiver",r);
        s.key=L"bloody:"+Hex4(pid);auto name=HidProduct(*commands[0]);if(!name.empty())s.name=name;ctx.Add(s,vid,pid);
    }
}
}
void PollFerloomHid(PollContext& ctx){Headsets(ctx);G321(ctx);Aw610m(ctx);Bloody(ctx);}
