#pragma once
#include <vector>
#include <cstdint>
#include <string>
#include <cwctype>
#include <algorithm>

// Battery protocol facts ported from ferloom/BatteryHub, GPL-3.0:
// 01cc08f688ba1d47e506390b40caae3fba3f3d45/src/drivers/{atk_n9v2,mchose_x9,
// logitech_g321,bloody,aw610m,hyperx_flight2,beoplay_portal,baseus}.rs.
// Original protocol contributors and hardware limitations: docs/FERLOOM-DEVICE-COMPARISON.md.
namespace ferloom {
using Bytes=std::vector<uint8_t>;
struct Reading { int percent=-1; bool charging=false,full=false,off=false,valid=false; };
inline Reading Headset55(const Bytes& r) {
    if(r.size()>=2&&r[0]==0x55&&r[1]==0x0A)return {-1,false,false,true,true};
    if(r.size()<4||r[0]!=0x55||r[1]!=0x65)return {};
    if(r[3]==0x1A)return {-1,false,false,true,true};
    if(r[3]==4)return {100,false,true,false,true};
    if((r[3]!=2&&r[3]!=3)||r[2]<1||r[2]>100)return {};
    return {r[2],r[3]==3,false,false,true};
}
inline Reading G321(const Bytes& r) {
    return r.size()>14&&r[0]==0x27&&r[1]==0x2B&&r[2]==0&&r[3]==0x0B&&r[14]<=100 ?
        Reading{r[14],false,false,false,true}:Reading{};
}
inline Reading Bloody(const Bytes& r) {
    if(r.size()<4||r[0]!=6||r[1]!=0x56)return {};
    if(r[2]==255)return {-1,false,false,true,true};
    if(r[2]<1||r[2]>100||r[3]>1)return {};
    return {r[2],r[3]==1&&r[2]<100,false,false,true};
}
inline Reading Aw610m(const Bytes& r) {
    size_t o=!r.empty()&&r[0]==0?1:0;
    if(r.size()<o+11||r[o]!=0xC0||r[o+1]!=0x0A||r[o+2]!=4||r[o+6]>1||r[o+10]<1||r[o+10]>100)return {};
    return {r[o+10],r[o+6]==1,false,false,true};
}
struct Flight2State {
    int percent=-1;bool charging=false,off=false;
    bool Apply(const Bytes& r) {
        if(r.size()>=4&&r[0]==0xFB&&r[1]==0x13&&r[3]<=100){percent=r[3];off=false;return true;}
        if(r.size()>=3&&r[0]==0x51&&r[1]==2&&r[2]<=100){percent=r[2];off=false;return true;}
        if(r.size()>=3&&r[0]==0xFB&&r[1]==9&&r[2]<=1){charging=r[2]==1;return true;}
        if(r.size()>=3&&r[0]==0xFB&&r[1]==10&&r[2]<=1){off=r[2]==0;return true;}
        return false;
    }
};
inline bool PortalData(const uint8_t* p,size_t n){return n>=2&&p[0]==0x60&&p[1]==0x15;}
inline std::wstring Lower(std::wstring s){for(auto& c:s)c=towlower(c);return s;}
inline bool PortalName(const std::wstring& s){return Lower(s).rfind(L"beoplay portal",0)==0;}
inline bool BaseusName(const std::wstring& s){return Lower(s).find(L"eli 10i fit")!=std::wstring::npos;}
struct BaseusLevels {
    int left=-1,right=-1,box=-1;
    static int Level(uint8_t n){return n>=1&&n<=100?n:-1;}
    void Apply(const Bytes& r){
        if(r.size()>=5&&r[0]==0xAA&&r[1]==2){left=Level(r[2]);right=Level(r[4]);}
        if(r.size()>=3&&r[0]==0xAA&&r[1]==0x27)box=Level(r[2]);
    }
    int Percent()const{return left<0?right:right<0?left:std::min(left,right);}
};
}
