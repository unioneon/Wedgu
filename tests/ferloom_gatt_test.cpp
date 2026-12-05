#include "../src/drivers/marshall.cpp"
#include <cassert>
#include <cstdio>
using namespace marshall_abi;
bool EnsureBleWatcher() { return false; }
struct Args final : IGattChangedArgs {
 BatteryBuffer* b; explicit Args(BatteryBuffer* v):b(v){}
 HRESULT STDMETHODCALLTYPE QueryInterface(REFIID,void**)override{return E_NOINTERFACE;}
 ULONG STDMETHODCALLTYPE AddRef()override{return 1;} ULONG STDMETHODCALLTYPE Release()override{return 1;}
 HRESULT STDMETHODCALLTYPE GetIids(ULONG*,IID**)override{return E_NOTIMPL;}
 HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING*)override{return E_NOTIMPL;}
 HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel*)override{return E_NOTIMPL;}
 HRESULT STDMETHODCALLTYPE get_Value(IBufferAbi** out)override{b->AddRef();*out=b;return S_OK;}
 HRESULT STDMETHODCALLTYPE get_Timestamp(INT64*)override{return E_NOTIMPL;}
};
int main(){
 auto b=new BatteryBuffer({0xBA,2});IBufferAbi* buffer=b;UINT32 n=0;
 assert(SUCCEEDED(buffer->get_Length(&n))&&n==2);assert(buffer->put_Length(3)==E_INVALIDARG);
 IBufferByteAccessAbi* a=nullptr;assert(SUCCEEDED(buffer->QueryInterface(IID_BufferByteAccess,(void**)&a)));
 BYTE* p=nullptr;assert(SUCCEEDED(a->Buffer(&p))&&p[0]==0xBA&&p[1]==2);a->Release();assert(b->refs==1);
 auto sink=std::make_shared<BatteryFrames>();auto handler=new BatteryChanged(sink);Args args(b);
 assert(SUCCEEDED(handler->Invoke(nullptr,&args))&&sink->frames[0]==std::vector<BYTE>({0xBA,2}));
 for(int i=0;i<200;++i)handler->Invoke(nullptr,&args);
 assert(sink->frames.size()==128&&b->refs==1);handler->Release();assert(sink->frames.size()==128);b->Release();
 assert(!AwaitGattStatus(nullptr,0));puts("Baseus WinRT buffer ABI, byte access, callback ownership and frame cap passed; hardware unverified.");
}
