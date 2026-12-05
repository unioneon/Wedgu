// Standalone diagnostic: inventories HID descriptors, then traces only the
// documented read commands used by the experimental model-gated CIDOO driver.
#define CIDOO_DIAGNOSTIC
#include "../src/drivers/cidoo.cpp"
#include <cstdio>
#include <cstring>
static void ViaProbe(HidDev& d,bool control){
 for(int command:{1,8}){
  std::vector<BYTE> q(33,0);q[1]=(BYTE)command;if(command==8)q[3]=7;
  printf("VIA %s via %s\n",command==1?"protocol version GET":"candidate battery custom GET (QK75 meaning unconfirmed)",control?"control SET_REPORT":"WriteFile");
  d.Flush();Trace("TX",q);
  bool sent=control?d.SetOutputReport(q):d.Write(q,300);
  printf("SEND_%s WindowsLastError=%lu\n",sent?"OK":"FAILED",sent?0:GetLastError());fflush(stdout);
  if(!sent)continue;
  auto deadline=GetTickCount64()+1000;unsigned frames=0;
  while(GetTickCount64()<deadline){
   std::vector<BYTE> r;if(d.Read(r,50)<=0)continue;++frames;Trace("RX",r);
   if(command==1&&r.size()>=3&&r[0]==1)printf("VIA protocol version: %u\n",(unsigned)((r[1]<<8)|r[2]));
   if(command==8&&r.size()>=32&&r[0]==8&&r[1]==0&&r[2]==7&&r[3]>=1&&r[3]<=100)
    printf("Candidate battery byte: %u. Compare with the keyboard indicator; model-specific meaning not yet verified.\n",(unsigned)r[3]);
  }
  printf("Input reports: %u\n",frames);fflush(stdout);
 }
}
int main(int argc,char** argv){
 puts("Wedgu CIDOO QK75 diagnostic v2: experimental, hardware not confirmed.");
 PollContext ctx;ctx.colls=EnumHid();
 for(const auto& c:ctx.colls)printf("%04X:%04X IF=%d PAGE=%04X USAGE=%04X IN=%u OUT=%u FEAT=%u PRODUCT=%ls\n",c.vid,c.pid,c.iface,c.page(),c.usage(),c.inLen(),c.outLen(),c.featLen(),HidProduct(c).c_str());
 if(argc!=2||strcmp(argv[1],"--confirmed-qk75")){
  puts("Inventory only. Run the supplied CMD only when this receiver belongs to your CIDOO QK75.");return 2;
 }
 puts("=== CIDOO read-only protocol trace ===");PollCidoo(ctx);
 for(const auto& s:ctx.out)printf("CIDOO RESULT percent=%d charging=%d name=%ls key=%ls\n",s.percent,s.charging,s.name.c_str(),s.key.c_str());
 if(ctx.out.empty())puts("No validated QK75 battery reply. This does not prove the keyboard is unsupported; send this log to the Wedgu developer.");
 puts("=== Explicitly confirmed QK75: diagnostic-only VIA reads ===");
 // A shared dongle descriptor cannot identify the model in the production driver.
 // This additional probe is opt-in, only in the diagnostic for the owner's confirmed QK75.
 bool found=false;
 for(const auto& c:ctx.colls){
  if(c.vid!=0x36B0||c.pid!=0x3002||c.iface!=1||c.page()!=0xFF60||c.usage()!=0x61||c.inLen()!=33||c.outLen()!=33)continue;
  auto name=Normalized(HidProduct(c));if(!NamedQk75(name)&&name!=L"wireless2.4gdongle")continue;
  found=true;HidDev d;if(!d.Open(c)){printf("OPEN_FAILED WindowsLastError=%lu\n",GetLastError());continue;}
  ViaProbe(d,false);ViaProbe(d,true);
 }
 if(!found)puts("No matching QK75 candidate raw HID collection.");
 puts("DONE: send cidoo-diagnostic-v2.txt and the keyboard's battery indication. No firmware/settings changed.");
 return 0;
}
