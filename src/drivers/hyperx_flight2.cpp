// Passive Cloud Flight 2 battery listener; protocol: ferloom/hyperx_flight2.rs.
// This device is never sent a request. It reports battery on changes/reconnects.
#include "drivers.h"
#include "ferloom_protocol.h"
#include <mutex>
#include <atomic>
namespace {
std::mutex flightMutex;
ferloom::Flight2State flightState;
std::wstring flightPath;
HANDLE flightWorker=nullptr;
std::atomic<bool> flightStop{false};
DWORD WINAPI FlightListen(LPVOID param){
    auto c=*static_cast<HidColl*>(param);delete static_cast<HidColl*>(param);
    HidDev d;if(!d.OpenReadOnly(c))return 0;
    unsigned failures=0;
    while(!flightStop.load()&&failures<10){
        std::vector<BYTE> r;auto began=GetTickCount64();int n=d.Read(r,200);
        if(n>0){failures=0;std::lock_guard<std::mutex> lock(flightMutex);flightState.Apply(r);}
        else if(GetTickCount64()-began<100){++failures;Sleep(100);}else failures=0;
    }
    return 0;
}
void StopFlight(){
    flightStop=true;
    if(flightWorker){WaitForSingleObject(flightWorker,INFINITE);CloseHandle(flightWorker);flightWorker=nullptr;}
    flightPath.clear();std::lock_guard<std::mutex> lock(flightMutex);flightState={};
}
}
void ShutdownFlight2(){StopFlight();}
void PollHyperXFlight2(PollContext& ctx){
    if(ctx.IsClaimed(0x03F0,0x0AC1)){StopFlight();return;}
    auto colls=ctx.Find(0x03F0,0x0AC1,[](const HidColl& c){return c.page()==0xFF90&&c.inLen()>=64;});
    if(colls.empty()){StopFlight();return;}
    auto c=colls[0];
    if(flightWorker&&WaitForSingleObject(flightWorker,0)==WAIT_OBJECT_0)StopFlight();
    if(flightPath!=c->path){
        StopFlight();flightStop=false;flightPath=c->path;auto copy=new HidColl(*c);
        flightWorker=CreateThread(nullptr,0,FlightListen,copy,0,nullptr);
        if(!flightWorker){delete copy;flightPath.clear();return;}
    }
    ferloom::Flight2State state;{std::lock_guard<std::mutex> lock(flightMutex);state=flightState;}
    // Avoid an empty taskbar entry before the first actual battery report.
    if(state.percent<0&&!state.off){ctx.Claim(c->vid,c->pid);return;}
    DeviceStatus s;s.key=L"hyperx:cloud-flight-2";s.name=L"HyperX Cloud Flight 2";s.kind=DeviceKind::Headset;
    s.via=L"2.4 GHz receiver";s.percent=state.percent;s.charging=state.charging;s.connected=!state.off;s.graceSec=3600;
    ctx.Add(s,c->vid,c->pid);
}
