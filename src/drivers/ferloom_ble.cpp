// Baseus Eli 10i Fit and Beoplay Portal PC/PS; protocol/discovery from ferloom.
// Pinned source and original credits: docs/FERLOOM-DEVICE-COMPARISON.md.
#include "drivers.h"
#include "ferloom_protocol.h"
#include "ferloom_ble.h"
#include "ble_adverts.h"
#include <setupapi.h>
#include <initguid.h>
#include <devpkey.h>
#include <roapi.h>
#include <mutex>
#include <map>
#include <atomic>
namespace {
const DEVPROPKEY connectedKey={{0x83DA6326,0x97A6,0x4088,{0x94,0x53,0xA1,0x92,0x3F,0x57,0x3B,0x29}},15};
std::mutex bleMutex;
std::map<UINT64,ULONGLONG> portalAddresses,baseusAddresses;
struct Cached {int percent=-1;ferloom::BaseusLevels buds;ULONGLONG success=0,attempt=0;};
Cached portalCache,baseusCache;
UINT64 currentBaseus=0;
HANDLE bleWorker=nullptr;
std::atomic<bool> bleStop{false};
struct Work {bool portal=false,baseus=false;UINT64 baseusIdentity=0;};
UINT64 UniqueRecent(const std::map<UINT64,ULONGLONG>& addresses){
    UINT64 chosen=0;auto now=GetTickCount64();
    for(auto [address,tick]:addresses)if(now-tick<=20000){if(chosen)return 0;chosen=address;}
    return chosen;
}
UINT64 AwaitAddress(bool portal){
    auto end=GetTickCount64()+6000;
    while(!bleStop&&GetTickCount64()<end){
        {std::lock_guard<std::mutex> lock(bleMutex);auto address=UniqueRecent(portal?portalAddresses:baseusAddresses);if(address)return address;}
        Sleep(100);
    }
    return 0;
}
DWORD WINAPI QueryBle(LPVOID param){
    Work work=*static_cast<Work*>(param);delete static_cast<Work*>(param);
    HRESULT initialized=RoInitialize(RO_INIT_MULTITHREADED);
    if(work.portal&&!bleStop){
        auto address=AwaitAddress(true);int pct=address&&!bleStop?ReadLeBatteryLevel(address,true,false):-1;
        if(pct>=0){std::lock_guard<std::mutex> lock(bleMutex);portalCache.percent=pct;portalCache.success=GetTickCount64();}
    }
    if(work.baseus&&!bleStop){
        auto address=AwaitAddress(false);ferloom::BaseusLevels buds;
        if(address&&!bleStop)for(const auto& frame:ReadBaseusLeFrames(address))buds.Apply(frame);
        if(buds.Percent()>=0){
            std::lock_guard<std::mutex> lock(bleMutex);
            if(currentBaseus==work.baseusIdentity){
                if(buds.box<0)buds.box=baseusCache.buds.box;
                baseusCache.buds=buds;baseusCache.percent=buds.Percent();baseusCache.success=GetTickCount64();
            }
        }
    }
    if(SUCCEEDED(initialized))RoUninitialize();
    return 0;
}
struct Presence{bool portal=false,cable=false;std::wstring baseusName;UINT64 baseusClassic=0;};
Presence FindPresence(){
    Presence result;HDEVINFO set=SetupDiGetClassDevsW(nullptr,nullptr,nullptr,DIGCF_ALLCLASSES|DIGCF_PRESENT);
    if(set==INVALID_HANDLE_VALUE)return result;
    SP_DEVINFO_DATA node{sizeof(node)};unsigned baseusCount=0;
    for(DWORD i=0;SetupDiEnumDeviceInfo(set,i,&node);++i){
        wchar_t id[512]{};if(!SetupDiGetDeviceInstanceIdW(set,&node,id,512,nullptr))continue;
        std::wstring instance=id;
        if(instance.rfind(L"USB\\VID_0CD4&PID_1038",0)==0)result.portal=true;
        if(instance.rfind(L"USB\\VID_0CD4&PID_1036",0)==0)result.cable=true;
        if(instance.rfind(L"BTHENUM\\DEV_",0)!=0)continue;
        DEVPROPTYPE type=0;DEVPROP_BOOLEAN connected=DEVPROP_FALSE;wchar_t name[256]{};
        if(!SetupDiGetDevicePropertyW(set,&node,&connectedKey,&type,(BYTE*)&connected,sizeof(connected),nullptr,0)||
           type!=DEVPROP_TYPE_BOOLEAN||!connected)continue;
        if(!SetupDiGetDevicePropertyW(set,&node,&DEVPKEY_Device_FriendlyName,&type,(BYTE*)name,sizeof(name),nullptr,0)||
           type!=DEVPROP_TYPE_STRING||!ferloom::BaseusName(name))continue;
        auto address=wcstoull(instance.substr(12).c_str(),nullptr,16);if(!address)continue;
        ++baseusCount;result.baseusClassic=address;result.baseusName=name;
    }
    SetupDiDestroyDeviceInfoList(set);
    if(baseusCount!=1){result.baseusName.clear();result.baseusClassic=0;}
    return result;
}
}
void FerloomOnBleName(UINT64 address,const std::wstring& name){
    bool portal=ferloom::PortalName(name),baseus=ferloom::BaseusName(name);if(!portal&&!baseus)return;
    std::lock_guard<std::mutex> lock(bleMutex);auto now=GetTickCount64();
    if(portal)portalAddresses[address]=now;
    if(baseus)baseusAddresses[address]=now;
}
void FerloomOnBleManufacturer(UINT64 address,USHORT company,const BYTE* data,UINT32 length){
    if(company!=0x0103||!ferloom::PortalData(data,length))return;
    std::lock_guard<std::mutex> lock(bleMutex);portalAddresses[address]=GetTickCount64();
}
void ShutdownFerloomBle(){bleStop=true;if(bleWorker){WaitForSingleObject(bleWorker,INFINITE);CloseHandle(bleWorker);bleWorker=nullptr;}}
void PollFerloomBle(PollContext& ctx){
    auto present=FindPresence();if(!present.portal&&!present.cable&&!present.baseusClassic)return;
    BleWantActiveScan();EnsureBleWatcher();auto now=GetTickCount64();Cached portal,buds;
    if(bleWorker&&WaitForSingleObject(bleWorker,0)==WAIT_OBJECT_0){CloseHandle(bleWorker);bleWorker=nullptr;}
    Work work;
    {std::lock_guard<std::mutex> lock(bleMutex);
        if(currentBaseus!=present.baseusClassic){baseusCache={};currentBaseus=present.baseusClassic;}
        work.baseusIdentity=currentBaseus;
        work.portal=(present.portal||present.cable)&&(portalCache.attempt==0||now-portalCache.attempt>=300000);
        work.baseus=present.baseusClassic&&(baseusCache.attempt==0||now-baseusCache.attempt>=60000);
        if(!bleWorker){if(work.portal)portalCache.attempt=now;if(work.baseus)baseusCache.attempt=now;}
        portal=portalCache;buds=baseusCache;
    }
    if(!bleWorker&&(work.portal||work.baseus)){
        bleStop=false;auto task=new Work(work);bleWorker=CreateThread(nullptr,0,QueryBle,task,0,nullptr);if(!bleWorker)delete task;
    }
    if((present.portal||present.cable)&&portal.percent>=0&&now-portal.success<=900000){
        DeviceStatus s;s.key=L"beoplay-portal";s.name=L"Beoplay Portal";s.kind=DeviceKind::Headset;s.percent=portal.percent;
        s.via=present.portal?L"2.4 GHz receiver":L"USB cable";s.charging=present.cable;s.graceSec=900;ctx.Add(s,0x0CD4,present.portal?0x1038:0x1036);
    }
    if(present.baseusClassic&&buds.percent>=0&&now-buds.success<=300000){
        DeviceStatus s;wchar_t key[64];swprintf(key,64,L"baseus:%012llX",present.baseusClassic);s.key=key;s.name=present.baseusName;
        s.kind=DeviceKind::Headset;s.via=L"Bluetooth";s.percent=buds.percent;s.graceSec=300;
        for(auto item:{std::make_pair(L"Left",buds.buds.left),std::make_pair(L"Right",buds.buds.right),std::make_pair(L"Case",buds.buds.box)})if(item.second>=0){
            s.batteries.push_back({item.first,item.second,false,false});if(!s.detail.empty())s.detail+=L", ";s.detail+=std::wstring(item.first)+L" "+std::to_wstring(item.second)+L"%";
        }
        ctx.out.push_back(s);
    }
}
