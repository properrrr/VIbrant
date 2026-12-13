// VIbrant - Emergency Lighting Enhancement by Proper
// Derived in part from supplied lightbar.luau, VISE MIT source and ViceNativeELS.
// GPL-3.0; see LICENSE.txt and UPSTREAM.txt for upstream notices.
#include "state.hpp"
#include "lighting.hpp"
#include "stick.hpp"
#include "cache.hpp"
#include "ai.hpp"
#include "native_lighting.hpp"
#include "retry.hpp"
#include "parked.hpp"
#include "hotkeys.hpp"
#include "pattern_guard.hpp"
#include "restore_check.hpp"
#include "pattern_chirp.hpp"
#include "chirp_wav.hpp"
using byte=unsigned char; using up=unsigned long long; using DWORD=unsigned long; using BOOL=int; using PTR=void*;
#define IMP extern "C" __declspec(dllimport)
IMP PTR __stdcall GetCurrentProcess();
IMP DWORD __stdcall GetCurrentProcessId();
IMP short __stdcall GetAsyncKeyState(int);
IMP PTR __stdcall GetForegroundWindow();
IMP DWORD __stdcall GetWindowThreadProcessId(PTR,DWORD*);
IMP u64 __stdcall GetTickCount64();
IMP void __stdcall Sleep(DWORD);
IMP PTR __stdcall CreateThread(PTR,u64,DWORD(__stdcall*)(PTR),PTR,DWORD,DWORD*);
IMP BOOL __stdcall CloseHandle(PTR);
IMP PTR __stdcall LoadLibraryExW(const wchar_t*,PTR,DWORD);
IMP PTR __stdcall GetProcAddress(PTR,const char*);
IMP BOOL __stdcall FreeLibrary(PTR);
IMP PTR __stdcall CreateEventW(PTR,BOOL,BOOL,const wchar_t*);
IMP BOOL __stdcall SetEvent(PTR);
IMP DWORD __stdcall WaitForSingleObject(PTR,DWORD);
IMP BOOL __stdcall DisableThreadLibraryCalls(PTR);
IMP BOOL __stdcall GetModuleHandleExA(DWORD,const char*,PTR*);
IMP DWORD __stdcall GetModuleFileNameA(PTR,char*,DWORD);
IMP unsigned int __stdcall GetPrivateProfileIntA(const char*,const char*,int,const char*);
IMP PTR __stdcall CreateFileA(const char*,DWORD,DWORD,PTR,DWORD,DWORD,PTR);
IMP BOOL __stdcall WriteFile(PTR,const void*,DWORD,DWORD*,PTR);
IMP PTR __stdcall VirtualAlloc(PTR,u64,DWORD,DWORD);
IMP BOOL __stdcall VirtualProtect(PTR,u64,DWORD,DWORD*);
IMP BOOL __stdcall VirtualFree(PTR,u64,DWORD);
IMP BOOL __stdcall FlushInstructionCache(PTR,const void*,u64);
struct MBI{PTR base,allocation;DWORD allocProtect;unsigned short partition; unsigned short pad;u64 size;DWORD state,protect,type,pad2;};
IMP u64 __stdcall VirtualQuery(const void*,MBI*,u64);
extern "C" unsigned __int64 __readgsqword(unsigned long);
#pragma intrinsic(__readgsqword)
// Windows x64 ABI requires DF clear. Use explicit string instructions rather
// than a compiler-recognized memset intrinsic that could recurse into itself.
extern "C" void* memset(void* p,int c,u64 n){auto* d=(byte*)p;__asm__ volatile("rep stosb" : "+D"(d),"+c"(n) : "a"((byte)c) : "memory");return p;}
extern "C" void* memcpy(void* p,const void* s,u64 n){auto* d=(byte*)p;auto* r=(const byte*)s;__asm__ volatile("rep movsb" : "+D"(d),"+S"(r),"+c"(n) : : "memory");return p;}
static unsigned rangeMeters=38,intensityPercent=800,clearanceCm=150,spreadPercent=160,stage1Pattern=7,stage2Pattern=7,colorScheme=1;
static unsigned blueIntensityPercent=104,longitudinalSpreadPercent=125,parkedRange=80;
static bool stages=true,environmental=true,parkedEngineEnabled=true,allowStickBlip=true,blipAvailable=false;
static bool keyFactory=true, keyPrevious=true, patternGuardEnabled=true, patternSound=true, modeSound=true;
static DWORD processId=0;
static bool factoryEnabled=false,aiFlagEnabled=true,modeReadEnabled=false,phaseProbeConfigured=false,phaseProbeEnabled=false;static unsigned factoryFirst=2;
static bool aiEnabled=true;static unsigned aiLimit=4,aiRange=80,aiPattern=7,aiLodDistance=25,playerEmitters=1,aiLightRange=32,aiScanActive=750,aiScanIdle=1250;
static unsigned blipUpdates=0,blipDebounces=0;static PTR self;static PTR logfile=(PTR)-1;static byte* base;
static constexpr u32 imageSize=0x0b06d000,stamp=0x6af783d4;
static constexpr byte prologue[]={0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x56,0x57,0x55,0x53,0x48,0x81,0xec,0xd8,0x04,0,0};
static char reportBuffer[8192];static unsigned reportSize=0;static bool batchingReport=false;
static void flushReport(){if(reportSize&&logfile!=(PTR)-1){DWORD w;WriteFile(logfile,reportBuffer,reportSize,&w,nullptr);}reportSize=0;}
static void log(const char* s){if(logfile==(PTR)-1)return;DWORD n=0,w;while(s[n])++n;
 if(batchingReport&&n+2<=sizeof(reportBuffer)){if(reportSize+n+2>sizeof(reportBuffer))flushReport();memcpy(reportBuffer+reportSize,s,n);reportSize+=n;reportBuffer[reportSize++]='\r';reportBuffer[reportSize++]='\n';return;}
 WriteFile(logfile,s,n,&w,nullptr);WriteFile(logfile,"\r\n",2,&w,nullptr);}

// Built-in PCM tone. Audio is initialized off the game thread; only an event
// signal is sent on confirmed manual selection or observed mode transition. No polling, file reads or audio
// playback on the script hook. Auto-reset event coalesces rapid requests.
using PlaySoundFn=BOOL(__stdcall*)(const char*,PTR,DWORD);
static PlaySoundFn playTone=nullptr;static PTR toneEvent=nullptr;
static DWORD __stdcall toneWorker(PTR event){
 while(WaitForSingleObject(event,0xffffffffUL)==0){
  // SND_MEMORY | SND_NODEFAULT | SND_NOSTOP; synchronous on this worker only.
  playTone(reinterpret_cast<const char*>(chirp_wav),nullptr,0x16);
 }
 return 0;
}
static void initTone(){
 if(!patternSound&&!modeSound)return;
 PTR module=LoadLibraryExW(L"winmm.dll",nullptr,0x800); // System32 only
 if(!module){log("pattern sound unavailable; WinMM load failed");return;}
 playTone=reinterpret_cast<PlaySoundFn>(GetProcAddress(module,"PlaySoundA"));
 if(!playTone){FreeLibrary(module);log("pattern sound unavailable; playback export missing");return;}
 toneEvent=CreateEventW(nullptr,0,0,nullptr);
 if(!toneEvent){FreeLibrary(module);playTone=nullptr;log("pattern sound unavailable; event creation failed");return;}
 PTR thread=CreateThread(nullptr,0,&toneWorker,toneEvent,0,nullptr);
 if(!thread){CloseHandle(toneEvent);toneEvent=nullptr;FreeLibrary(module);playTone=nullptr;log("pattern sound unavailable; worker creation failed");return;}
 CloseHandle(thread); // module, event and pinned mod live for the game process
 log("pattern confirmation sound ready; event-driven audio worker");
}
static void openlog(){char path[1024]{};DWORD n=GetModuleFileNameA(self,path,1000);if(!n||n>=1000)return;while(n&&path[n-1]!='\\'&&path[n-1]!='/')--n;const char name[]="VIbrant.log";memcpy(path+n,name,sizeof(name));logfile=CreateFileA(path,0x40000000,3,nullptr,2,0x80,nullptr);}
static void config(){char path[1024]{};DWORD n=GetModuleFileNameA(self,path,1000);if(!n||n>=1000){environmental=false;stages=false;return;}while(n&&path[n-1]!='\\'&&path[n-1]!='/')--n;const char name[]="VIbrant.ini";memcpy(path+n,name,sizeof(name));
 colorScheme=GetPrivateProfileIntA("Lighting","ColorScheme",1,path);if(colorScheme<1||colorScheme>2)colorScheme=1;
 phaseProbeConfigured=GetPrivateProfileIntA("Diagnostics","PhaseCapture",0,path)==1;
 factoryFirst=valid_factory_pattern(GetPrivateProfileIntA("FactoryPatterns","LightsOnly",2,path));
 aiFlagEnabled=GetPrivateProfileIntA("Lighting","AIFlagFallback",1,path)==1;
 stages=GetPrivateProfileIntA("Siren","ThreeStage",1,path)==1;
 allowStickBlip=GetPrivateProfileIntA("Siren","StickBlip",1,path)!=0;
 parkedEngineEnabled=GetPrivateProfileIntA("Siren","ParkedKeepEngine",1,path)==1;
 environmental=GetPrivateProfileIntA("Lighting","Enabled",1,path)==1;
 rangeMeters=GetPrivateProfileIntA("Lighting","RangeMeters",38,path);if(rangeMeters<1||rangeMeters>60)rangeMeters=38;
 intensityPercent=GetPrivateProfileIntA("Lighting","IntensityPercent",800,path);if(intensityPercent>1200)intensityPercent=1200;
 blueIntensityPercent=GetPrivateProfileIntA("Lighting","BlueIntensityPercent",104,path);if(blueIntensityPercent<50||blueIntensityPercent>150)blueIntensityPercent=104;
 longitudinalSpreadPercent=GetPrivateProfileIntA("Lighting","LongitudinalSpreadPercent",125,path);if(longitudinalSpreadPercent<30||longitudinalSpreadPercent>150)longitudinalSpreadPercent=125;
 parkedRange=GetPrivateProfileIntA("Lighting","ParkedRangeMeters",80,path);if(parkedRange>200)parkedRange=80;
 clearanceCm=GetPrivateProfileIntA("Lighting","BodyClearanceCm",150,path);if(clearanceCm<50||clearanceCm>500)clearanceCm=150;
 spreadPercent=GetPrivateProfileIntA("Lighting","SpreadPercent",160,path);if(spreadPercent<50||spreadPercent>300)spreadPercent=160;
 stage1Pattern=GetPrivateProfileIntA("Patterns","LightsOnly",7,path);if(stage1Pattern<1||stage1Pattern>7)stage1Pattern=7;
 aiEnabled=GetPrivateProfileIntA("Lighting","AIEnabled",1,path)==1;
 aiLimit=GetPrivateProfileIntA("Lighting","MaxAIVehicles",4,path);if(aiLimit>4)aiLimit=4;
 aiRange=GetPrivateProfileIntA("Lighting","AIRangeMeters",80,path);if(aiRange<10||aiRange>120)aiRange=80;
 aiLodDistance=GetPrivateProfileIntA("Performance","AISingleEmitterDistance",25,path);if(aiLodDistance&&(aiLodDistance<20||aiLodDistance>120))aiLodDistance=25;
 playerEmitters=GetPrivateProfileIntA("Performance","PlayerEmitters",1,path);if(playerEmitters!=1)playerEmitters=2;
 aiLightRange=GetPrivateProfileIntA("Performance","AILightRangeMeters",32,path);if(aiLightRange>60)aiLightRange=32; // 0 uses player range
 aiScanActive=GetPrivateProfileIntA("Performance","AIActiveScanMs",750,path);if(aiScanActive<500||aiScanActive>2000)aiScanActive=750;
 aiScanIdle=GetPrivateProfileIntA("Performance","AIIdleScanMs",1250,path);if(aiScanIdle<1000||aiScanIdle>3000)aiScanIdle=1250;
 aiPattern=GetPrivateProfileIntA("Patterns","AI",7,path);if(aiPattern<1||aiPattern>7)aiPattern=7;
 patternSound=GetPrivateProfileIntA("Audio","PatternSound",1,path)==1;
 modeSound=GetPrivateProfileIntA("Audio","ModeSound",1,path)==1;
 keyFactory=GetPrivateProfileIntA("Hotkeys","EndFactoryCycle",1,path)==1;
 keyPrevious=GetPrivateProfileIntA("Hotkeys","PageDownFactoryPrevious",1,path)==1;
 patternGuardEnabled=GetPrivateProfileIntA("FactoryPatterns","ProtectFromManualSiren",1,path)==1;
 stage2Pattern=GetPrivateProfileIntA("Patterns","LightsAndSiren",7,path);if(stage2Pattern<1||stage2Pattern>7)stage2Pattern=7;
}
template<class T> static T read(const void* p){T t;__builtin_memcpy_inline(&t,p,sizeof(t));return t;}
static bool readable(up p,u64 n){MBI m{};return p>=0x10000&&p+n>=p&&VirtualQuery((PTR)p,&m,sizeof(m))&&m.state==0x1000&&!(m.protect&0x101)&&(m.protect&0xee)&&p+n<=(up)m.base+m.size;}
static bool executable(up p){MBI m{};return VirtualQuery((PTR)p,&m,sizeof(m))&&m.state==0x1000&&!(m.protect&0x101)&&(m.protect&0xf0);}
static bool image_match(byte* b){__try{if(!readable((up)b,0x1000)||read<unsigned short>(b)!=0x5a4d)return false;u32 pe=read<u32>(b+0x3c);if(pe>0xe00||read<u32>(b+pe)!=0x4550||read<unsigned short>(b+pe+4)!=0x8664)return false;return read<u32>(b+pe+8)==stamp&&read<u32>(b+pe+24+56)==imageSize;}__except(1){return false;}}
static byte* findimage(){up at=0x10000,last=0;MBI m{};while(at<0x7fffffff0000ULL&&VirtualQuery((PTR)at,&m,sizeof(m))){up b=(up)m.allocation;if(b&&b!=last){last=b;if(image_match((byte*)b))return (byte*)b;}up next=(up)m.base+m.size;if(next<=at)break;at=next;}return nullptr;}
struct Native { u32 rva;u64 hash;};
static constexpr Native natives[]={
{0x04504480,0x6471F11FF69D8A77ULL},{0x04BF5050,0xE5D157829F6B52FEULL},{0x04A85110,0x8F49AC9944BF22DDULL},{0x04A89010,0x1A222320871FDED3ULL},{0x04A862E0,0xB9A1D69F41F0839EULL},{0x04A8A7E0,0x2BD8340A7E0612F6ULL},{0x04A8A780,0xC32047AEEAF9E21BULL},{0x04A93600,0xA8F21F3C1960BF50ULL},{0x04A94780,0x1B9107B9A2DDFF65ULL},{0x03C07510,0xD1F0E9882BD42914ULL},{0x03E85700,0x030EFF3E882056A7ULL},{0x03C155C0,0x53A80D1BF83F0785ULL},{0x03C0BD10,0x4F1ED7B7E7660CD7ULL},{0x03C07A90,0xF206D80B2D261FB3ULL},{0x04BCB6A0,0x05DEF27D30079634ULL},{0x03C0A460,0x6DEF2C9A2589560CULL},{0x03E867B0,0x2FAB58182347222AULL},{0x04A83F70,0x67AB7A0838693A63ULL},{0x04BCA980,0xACD84A9C13C36472ULL},{0x04BC94F0,0xF863094301664992ULL},{0x04BC9230,0xDD8467BEF78551EAULL},{0x03C15620,0x448FEFF7E78952C7ULL},{0x04A93B50,0x17C5DC7CEAB64580ULL},{0x04A839C0,0xD33613CFE552CF8AULL},{0x04A88110,0xFC9D0AD97D30A03CULL},{0x04A8F360,0x23E82748BCEE97B8ULL}};
static bool verify(Native n){__try{byte* p=base+n.rva;if(!executable((up)p))return false;for(int i=0;i<=28;i++){if(read<u32>(p+i)!=0x00107983)continue;for(int j=i+4;j<i+16&&j+2<=48;j++){byte* t=nullptr;if(p[j]==0x78)t=p+j+2+(signed char)p[j+1];else if(p[j]==0x0f&&p[j+1]==0x88&&j+6<=48)t=p+j+6+read<int>(p+j+2);if(!t)continue;if(t<base||t+24>base+imageSize)return false;for(int k=0;k<=14;k++)if((t[k]==0x48||t[k]==0x49)&&t[k+1]>=0xb8&&t[k+1]<=0xbf&&read<u64>(t+k+2)==n.hash)return true;return false;}return false;}return false;}__except(1){return false;}}
static constexpr int pat[]={0x56,0x48,0x83,0xec,0x30,0x48,0x8d,0x74,0x24,0x2c,0x48,0x89,0xf1,0xe8,-1,-1,-1,-1,0x8b,0x0e,0xe8,-1,-1,-1,-1,0x48,0x85,0xc0,0x74,-1,0x48,0x8b,0x80,0x78,0x03,0,0};
using Probe=PTR(*)(); static Probe probe;
static Probe scanprobe(){byte* found=nullptr;up at=(up)base,end=at+imageSize;MBI m{};while(at<end&&VirtualQuery((PTR)at,&m,sizeof(m))){up hi=(up)m.base+m.size;if(hi>end)hi=end;if(hi<=at)break;if(m.state==0x1000&&!(m.protect&0x101)&&(m.protect&0xe0)){for(up a=at;a+sizeof(pat)/sizeof(int)<=hi;a++){auto p=(byte*)a;if(*p!=pat[0])continue;unsigned j=1;for(;j<sizeof(pat)/sizeof(int);j++)if(pat[j]>=0&&p[j]!=pat[j])break;if(j==sizeof(pat)/sizeof(int)){if(found)return nullptr;found=p;}}}at=hi;}return (Probe)found;}
struct Ctx {u64* args;u64* result;int count,reserved;};
using NativeFn=void(*)(Ctx*);
struct Result {u64 a,b;};
static unsigned activeNative=0,nativeCalls=0,modelQueries=0;
static Result call(unsigned i,int n=0,u64 a=0,u64 b=0,u64 c=0,u64 d=0,u64 e=0,u64 f=0,u64 g=0){alignas(32) u64 args[32]{};alignas(32) u64 res[16]{};args[0]=a;args[1]=b;args[2]=c;args[3]=d;args[4]=e;args[5]=f;args[6]=g;Ctx ctx{args,res,n,0};activeNative=i;++nativeCalls;if(i==15)++modelQueries;((NativeFn)(base+natives[i].rva))(&ctx);return {res[0],res[1]};}
static u32 bits(float x){return read<u32>(&x);}
static float asfloat(u32 x){return read<float>(&x);}
static u64 pack(float x,float y){return (u64)bits(x)|((u64)bits(y)<<32);}
static bool position_ok(Result r){float x=asfloat((u32)r.a),y=asfloat((u32)(r.a>>32)),z=asfloat((u32)r.b);return x>=-100000&&x<=100000&&y>=-100000&&y<=100000&&z>=-10000&&z<=10000&&(x!=0||y!=0||z!=0);}
static void lognum(const char* prefix,unsigned v){char b[100]{};unsigned n=0;while(prefix[n]&&n<75){b[n]=prefix[n];++n;}char d[12];unsigned k=0;do{d[k++]=char('0'+v%10);v/=10;}while(v);while(k)b[n++]=d[--k];log(b);}
static Handle handle(Result r){return {r.a,r.b};}
static bool yes(Result r){return (u32)r.a!=0;}
static unsigned detectReason=0;static EmergencyMemo emergencyMemo;
struct Game {TickQueries cache;Handle cachedPed{};bool pedKnown=false;u64 now=0;void begin(u64 t){now=t;cache.begin();pedKnown=false;}Handle ped(){if(!pedKnown){cachedPed=handle(call(0));pedKnown=true;}return cachedPed;} Handle driven(){Handle p=ped();if(!p.valid()){detectReason=1;return {};}Handle v=handle(call(1,3,p.lo,p.hi,0));if(!v.valid()){detectReason=2;return {};}if(!exists(v)){detectReason=3;return {};}if(!(handle(call(2,3,v.lo,v.hi,0xffffffffu))==p)){detectReason=4;return {};}if(!emergencyMemo.get(v,now,[&]{return yes(call(3,2,v.lo,v.hi))||(u32)call(4,2,v.lo,v.hi).a==18;})){detectReason=5;return {};}detectReason=6;return v;}
 bool occupied(Handle h){return handle(call(2,3,h.lo,h.hi,0xffffffffu)).valid();}
 bool exists(Handle h){return cache.get(h,1,[&]{return yes(call(9,2,h.lo,h.hi));});}
 bool nearby(Handle h,unsigned range){Handle ped=this->ped();if(!ped.valid()||!exists(ped))return false;
 Result a=call(12,4,ped.lo,ped.hi,pack(0,0),bits(0)),b=call(12,4,h.lo,h.hi,pack(0,0),bits(0));
 if(!position_ok(a)||!position_ok(b))return false;
 return nearby_positions(asfloat((u32)a.a),asfloat((u32)(a.a>>32)),asfloat((u32)a.b),asfloat((u32)b.a),asfloat((u32)(b.a>>32)),asfloat((u32)b.b),(float)range);}
 bool lights(Handle h){return cache.get(h,2,[&]{return yes(call(5,2,h.lo,h.hi));});}bool sound(Handle h){return cache.get(h,4,[&]{return yes(call(6,2,h.lo,h.hi));});}
 bool engineRunning(Handle h){return yes(call(23,2,h.lo,h.hi));}
 void keepEngine(Handle h,bool b){call(22,3,h.lo,h.hi,b);}
 void mute(Handle h,bool b){call(7,3,h.lo,h.hi,b);cache.invalidate(h);}void special(Handle h,bool b){call(8,3,h.lo,h.hi,b);cache.invalidate(h);}void log(const char* s){::log(s);}
};
static State state;static Game game;static u64 nextTick=0, nextReport=0;static unsigned hookHits=0,readyHits=0,ticks=0,lastReason=99;static bool worldLogged=false;static Handle current{};static volatile long busy=0;static bool disabled=false;static u64 started;using Tick=void(*)(PTR);static Tick original;
extern "C" long _InterlockedCompareExchange(volatile long*,long,long);extern "C" long _InterlockedExchange(volatile long*,long);
#pragma intrinsic(_InterlockedCompareExchange,_InterlockedExchange)
static unsigned readyReason=0,worldCalls=0,skippedPositions=0;
// VISE's actual script bridge uses valid title TLS, a resource container and a
// running interpreter with a live program. It does not require pointer identity
// between the interpreter argument and TLS+0x1478 (v0.1's blocking check).
static bool ready(PTR thread){__try{
 auto tls=(up*)__readgsqword(0x58);
 if(!tls||!readable((up)tls,sizeof(up))||!tls[0]||!readable(tls[0]+0x1454,4)){readyReason=1;return false;}
 if(read<u32>((PTR)(tls[0]+0x1454))==0xffffffffu){readyReason=2;return false;}
 if(!readable((up)thread,0x50)||read<byte>((byte*)thread+0x10)!=1){readyReason=4;return false;}
 up frame=read<up>((byte*)thread+0x40),cur=read<up>((byte*)thread+0x48);
 if(frame<0x10000||cur<frame||!readable(cur,8)){readyReason=7;return false;}
 up vt=read<up>(thread);if(vt<(up)base||vt+0x28>(up)base+imageSize||!readable(vt+0x20,8)){readyReason=8;return false;}
 up fn=read<up>((PTR)(vt+0x20));if(fn<(up)base||fn>=(up)base+imageSize||!executable(fn)){readyReason=8;return false;}
 if(!probe()){readyReason=5;return false;}
 up prog=((up(*)(PTR))fn)(thread);if(!readable(prog,0x150)){readyReason=9;return false;}
 u32 count=read<u32>((PTR)(prog+0x144));up tab=read<up>((PTR)(prog+0x148));
 if(!count||count>64||!readable(tab,24ULL*count)){readyReason=9;return false;}
 readyReason=0;return true;
 }__except(1){readyReason=6;return false;}}
struct StickGame {
 float read(u32 action){return asfloat((u32)call(18,2,0,action).a);}
 void disable(u32 action){call(19,3,0,action,0);}
 void debounce(u32 action){call(20,2,0,action);++blipDebounces;}
};
static void updateStick(){if(!blipAvailable||!current.valid())return;StickGame pad;hold_stick(pad);++blipUpdates;}
static void cast(Handle h,float x,float y,float z,bool red,unsigned range,unsigned intensity){
 if(!intensity)return;
 Result v=call(12,4,h.lo,h.hi,pack(x,y),bits(z));if(!position_ok(v)){++skippedPositions;return;}
 RGB c=color_for(red,colorScheme);
 call(13,7,v.a,(u32)v.b,c.r,c.g,c.b,bits((float)range),bits(intensity/100.0f));
 ++worldCalls;
 if(!worldLogged){worldLogged=true;log("world-light native returned; visual result unverified");}}
static FlashClock playerClock;static ParkedTarget parked;static ParkedEngineKeep parkedEngine;static unsigned parkedBatches=0;
static GeometryMemo geometry;
// Cache only validated dimensions, keyed by the full 64-bit model hash.
struct ModelBounds {u64 model;Bounds b;};
static ModelBounds modelBounds[32]{};static unsigned cacheNext=0,boundsReads=0,boundsErrors=0;
static bool modelGeometry(Handle h,Bounds& out){
 u64 model=call(15,2,h.lo,h.hi).a;if(!model){++boundsErrors;return false;}
 for(const auto& e:modelBounds)if(e.model==model){out=e.b;return true;}
 Bounds b{};++boundsReads;call(16,3,model,(up)&b.lo,(up)&b.hi);
 if(!valid_bounds(b)){++boundsErrors;return false;}
 modelBounds[cacheNext++%32]={model,b};out=b;return true;
}
static FlagMemo aiFlags;
static unsigned aiFlagPositive=0,factoryRequests=0,factoryUnsupported=0,factoryObserved=0;
static bool aiLights(Handle h,u64 now){
 if(game.lights(h))return true;
 if(!aiFlagEnabled)return false;
 bool active=false;
 __try{active=aiFlags.get(h,now,[&]{return any_factory_pattern([&](u32 hash){return yes(call(17,3,h.lo,h.hi,hash));});});}
 __except(1){aiFlagEnabled=false;log("AI flag fallback fault; conventional detection retained");return false;}
 if(active)++aiFlagPositive;return active;
}
static bool exactCode(u32 rva,const byte* bytes,unsigned n){
 if(!executable((up)(base+rva))||!readable((up)(base+rva),n))return false;
 for(unsigned i=0;i<n;++i)if(base[rva+i]!=bytes[i])return false;
 return true;
}
static bool verifyModeReader(){
 static constexpr byte resolver[]={0x56,0x48,0x83,0xec,0x20,0xe8,0x46,0x5c,0x7e,0xff,0x48,0x85,0xc0,0x74,0x1e,0x48,0x89,0xc6,0x48,0x8b,0x00,0xba,0xdb,0xcd,0x23,0x94,0x48,0x89,0xf1,0xff,0x50,0x08,0x84,0xc0,0x74,0x09,0x48,0x89,0xf0,0x48,0x83,0xc4,0x20,0x5e,0xc3,0x31,0xf6,0xeb,0xf3};
 static constexpr byte getter[]={0x89,0xc8,0x25,0x0,0x0,0x3e,0x0,0x3d,0x0,0x0,0x4,0x0,0x75,0x3a,0x81,0xe1,0xff,0xff,0x1,0x0,0xf,0xaf,0xd,0xe9,0x3,0xd2,0x5,0x48,0x8b,0x5,0xee,0x3,0xd2,0x5,0x83,0xc1,0x1c,0xf,0xb7,0x4,0x48,0x48,0x3d,0xff,0xff,0x0,0x0,0x74,0x17,0x48,0x8b,0xd,0xe8,0x3,0xd2,0x5,0x48,0xf,0xaf,0x81,0xc8,0x1,0x0,0x0,0x48,0x3,0x81,0xc0,0x1,0x0,0x0,0xc3,0x31,0xc0,0xc3};
 return exactCode(0x00C51680,resolver,sizeof(resolver))&&exactCode(0x04E9DBE0,getter,sizeof(getter));
}
// Previously captured generic entity resolver and vehicle lighting getter.
// No persistent pointers; only call in accepted script context.
static up lightingComponent(Handle h){
 if(!modeReadEnabled||!h.valid())return 0;
 up e=((up(*)(const Handle*))(base+0x00C51680))(&h);
 if(!readable(e,0xa0))return 0;
 u32 id=read<u32>((PTR)(e+0x9c));
 if((id&0x003e0000u)!=0x00040000u)return 0;
 up c=((up(*)(u32))(base+0x04E9DBE0))(id);
 return readable(c,0x78)?c:0;
}
static unsigned actualPattern(Handle h){
 if(!modeReadEnabled)return 0xffffffffu;
 __try{up c=lightingComponent(h);return c?(read<byte>((PTR)(c+0x60))>>3)&7:0xffffffffu;}
 __except(1){modeReadEnabled=false;phaseProbeEnabled=false;log("lighting component reader fault; mode verification disabled");return 0xffffffffu;}
}

static FactoryChoice factoryChoice;static RestoreCheck restoreCheck;static PatternChirp pendingChirp;
static unsigned restoreRetries=0,restoreMatches=0,restoreUnconfirmed=0;
static Handle protectedCar{};static unsigned protectedStage=0,protectedPattern=0,guardWrites=0;
static bool guardLive=false,guardFault=false;
// This is a process-wide code branch in the player siren routine, not an audio
// patch. Only own it while a confirmed custom pattern is selected in a driven
// cruiser. Never overwrite unexpected bytes or another mod's patch.
static void setPatternGuard(bool want){
 if(want==guardLive||guardFault)return;
 __try{
  byte* p=base+horn_pattern_branch;
  if(!executable((up)p)||!readable((up)p,2)||!expected_branch(read<unsigned short>(p),guardLive)){
   guardFault=true;log("manual-siren pattern guard conflict or byte mismatch; no write; restart if previously active");return;
  }
  DWORD old=0;if(!VirtualProtect(p,2,0x40,&old)){log("pattern guard page protection failed; restart if previously active");if(!guardLive)guardFault=true;return;}
  unsigned short value=want?held_branch:stock_branch;
  // One 16-bit store (address is not guaranteed atomic across all CPUs).
  *reinterpret_cast<volatile unsigned short*>(p)=value;
  guardLive=want;++guardWrites;
  DWORD tmp=0;BOOL restored=VirtualProtect(p,2,old,&tmp);BOOL flushed=FlushInstructionCache(GetCurrentProcess(),p,2);
  if(!restored||!flushed)log("pattern guard protection/cache warning; restart game");
  log(want?"manual-siren pattern guard installed":"manual-siren pattern guard restored stock branch");
 }__except(1){guardFault=true;log("pattern guard fault; restart game");}
}
static void updatePatternGuard(){
 bool want=patternGuardEnabled&&factoryEnabled&&protect_pattern(current,protectedCar,state.stage,protectedStage,protectedPattern,current.valid()&&game.lights(current),state.restoring!=0);
 setPatternGuard(want);
}
static void requestFactory(unsigned p,bool initial){
 if(!yes(call(24,3,current.lo,current.hi,factory_patterns[p]))){++factoryUnsupported;restoreCheck.reset();lognum("factory pattern unavailable; retaining game choice: ",p);return;}
 // Set audio policy BEFORE requesting the pattern. Do not toggle lights again.
 if(initial)game.mute(current,state.stage==1);
 call(25,5,current.lo,current.hi,p,0,0);++factoryRequests;game.cache.invalidate(current);
 protectedCar=current;protectedStage=state.stage;protectedPattern=p;
 updatePatternGuard();
 lognum(initial?"factory pattern requested: ":"factory pattern restoration retry: ",p);
 if(yes(call(17,3,current.lo,current.hi,factory_patterns[p]))){++factoryObserved;log("requested factory group active immediately (not flash-phase proof)");}
}
static void updateFactory(u64 now){
 if(!factoryEnabled){pendingChirp.reset();return;}
 __try{
  bool on=current.valid()&&game.lights(current);
  unsigned desired=state.stage==1?factoryFirst:pursuit_pattern;
  if(pendingChirp.pattern)pendingChirp.valid(current,state.stage,desired,on,state.restoring!=0,now);
  if(!on||state.restoring||!(current==protectedCar)||state.stage!=protectedStage){protectedCar={};protectedStage=protectedPattern=0;}
  if(!restoreCheck.same(current,state.stage,desired,on,state.restoring!=0))restoreCheck.reset();
  unsigned p=factoryChoice.due(current,state.stage,on,state.restoring!=0,now,factoryFirst);
  if(p){restoreCheck.arm(current,state.stage,p,now);requestFactory(p,true);return;}
  if(!restoreCheck.due(now))return;
  unsigned actual=actualPattern(current);
  // Unknown mode is not proof of a mismatch. No blind repeat writes.
  lognum("factory restore expected mode: ",restoreCheck.pattern);
  lognum("factory restore actual mode (4294967295=unknown): ",actual);
  auto action=restoreCheck.observe(now,actual);
  if(action==RestoreAction::Retry){++restoreRetries;requestFactory(desired,false);}
  else if(action==RestoreAction::Match){++restoreMatches;
   if(pendingChirp.confirmed(actual)&&toneEvent)SetEvent(toneEvent);
  }
  else if(action==RestoreAction::Unconfirmed){++restoreUnconfirmed;log("factory restore not confirmed; bounded checks ended");}
 }__except(1){factoryEnabled=false;restoreCheck.reset();pendingChirp.reset();log("factory selection fault; disabled for session; restart if abnormal");}
}
// Opt-in diagnostic only. Sample bounded vehicle lighting component words,
// not arbitrary pointer targets. Log initial image then only changed words.
// This may expose phase/timer candidates; no field is assumed to be a pulse.
static unsigned phaseSamples=0;static u64 phaseStart=0,phaseNext=0;static Handle phaseCar{};static unsigned phaseMode=0;static up phaseComponent=0;static u32 phaseWords[0x1c8/4]{};
static void phaseHex(const char* prefix,u32 x){char b[100]{};unsigned n=0;while(prefix[n]&&n<80){b[n]=prefix[n];++n;}const char* d="0123456789ABCDEF";for(int i=7;i>=0;--i)b[n++]=d[(x>>(i*4))&15];log(b);}
static void capturePhase(u64 now){
 if(!phaseProbeEnabled||phaseSamples>=120)return;
 if(!current.valid()||state.stage!=1||state.restoring||!game.lights(current)||!protectedPattern)return;
 if(now<phaseNext)return;phaseNext=now+33;
 up c=lightingComponent(current);if(!readable(c,0x1c8))return;
 if(!phaseSamples){phaseCar=current;phaseMode=protectedPattern;phaseComponent=c;phaseStart=now;log("PHASE CAPTURE BEGIN: component words; not confirmed flash phase");}
 if(!(current==phaseCar)||phaseMode!=protectedPattern||c!=phaseComponent||now-phaseStart>5000){log("PHASE CAPTURE END: target changed or time limit");phaseProbeEnabled=false;return;}
 lognum("phase sample index: ",phaseSamples);lognum("phase sample relative ms: ",(unsigned)(now-phaseStart));
 for(unsigned i=0;i<0x1c8/4;++i){u32 v=read<u32>((PTR)(c+4ULL*i));if(!phaseSamples||v!=phaseWords[i]){lognum("phase word offset decimal: ",i*4);phaseHex("phase word: ",v);}phaseWords[i]=v;}
 ++phaseSamples;if(phaseSamples==120){log("PHASE CAPTURE END: sample limit");phaseProbeEnabled=false;}
}
static unsigned aiSingleBatches=0,playerSingleBatches=0;
static void draw(Handle h,u64 now,FlashClock& clock,GeometryMemo& memo,bool npc,bool single=false){
 bool on=h.valid()&&game.exists(h)&&(npc?aiLights(h,now):game.lights(h));
 unsigned pattern=npc?aiPattern:stage1Pattern;
 if(!npc&&stage1Pattern!=stage2Pattern&&(stages&&h==current?state.stage==2:(on&&game.sound(h))))pattern=stage2Pattern;
 Pulse p=clock.update(h,on,now,pattern);if(!on){memo.reset();return;}if(!p.red&&!p.blue)return;
 Bounds b{};if(!memo.get(h,now,b,[&](Bounds& out){return modelGeometry(h,out);}))return;
 ExteriorPair positions=exterior_pair(b,p.red,clearanceCm/100.0f,spreadPercent/100.0f,longitudinalSpreadPercent/100.0f);
 unsigned phaseIntensity=phase_intensity(intensityPercent,p.red,colorScheme,blueIntensityPercent);
 unsigned drawRange=npc&&aiLightRange?aiLightRange:rangeMeters;
 if(single){auto lamp=combined_exterior(positions);cast(h,lamp.x,lamp.y,lamp.z,p.red,drawRange,phaseIntensity*lamp.weight/100);if(npc)++aiSingleBatches;else ++playerSingleBatches;}
 else for(const auto& lamp:positions.lamps)cast(h,lamp.x,lamp.y,lamp.z,p.red,drawRange,phaseIntensity*lamp.weight/100);
 if(!npc&&!(h==current))++parkedBatches;
}
static u64 lastVehicleTick=0;static unsigned maxVehicleTickGap=0;
static FrameCoverage coverage;static bool frameCounterAvailable=false;static Handle frameCar{};
static unsigned noResourceRejections=0;
static bool frameSampled=false;static u32 frameSample=0;
static u32 sampledFrame(){if(!frameSampled){frameSample=(u32)call(10).a;frameSampled=true;}return frameSample;}
static bool lightingFrame(){
 Handle target=parked.car;
 if(!(target==frameCar)){coverage.inactive();frameCar=target;}
 if(!target.valid()||!game.exists(target)||!game.lights(target)){coverage.inactive();return true;}
 if(!frameCounterAvailable)return true;
 return coverage.observe(sampledFrame());
}
static void updateLighting(u64 now){
 if(!environmental)return;
 if(!parked.car.valid()||(stages&&current.valid()&&state.stage==0)){coverage.inactive();playerClock.active=false;geometry.reset();return;}
 bool drawNow=true;
 __try{drawNow=lightingFrame();}__except(1){frameCounterAvailable=false;coverage.inactive();log("frame counter probe fault; frame dedup disabled");}
 if(!drawNow)return;
 __try{draw(parked.car,now,playerClock,geometry,false,playerEmitters==1);}__except(1){environmental=false;lognum("world light fault, disabled; native index ",activeNative);}
}
// Bounded nearby-vehicle scan, based on the supplied VISE managed scrArray ABI.
// Copy handles before other native calls; do not retain array pointers.
static AITracker ai;static FrameCoverage aiCoverage;static u64 aiNextScan=0;
static unsigned aiScans=0,aiDraws=0,aiArrayErrors=0,aiCandidates=0,aiLightCalls=0;
static unsigned aiExcluded=0,aiMissing=0,aiNotEmergency=0,aiLightsOff=0,aiOutOfRange=0,aiInvalidPos=0,aiQualifying=0,aiTruncated=0,aiPeak=0,aiNoDraw=0,aiNegativeSkips=0;
static void scanAI(u64 now){
 if(now<aiNextScan)return;aiNextScan=now+(ai.count?aiScanActive:aiScanIdle);++aiScans;
 AISelection selected;Handle ped=game.ped();
 if(!ped.valid()||!game.exists(ped)){ai.replace(selected.handles,0);return;}
 alignas(16) u64 raw[8]{};call(14,3,ped.lo,ped.hi,(up)raw);up arr=raw[0];
 if(!readable(arr,0x30)){++aiArrayErrors;ai.replace(selected.handles,0);return;}
 u64 n=read<u64>((PTR)(arr+16));
 if(n>512||(n&&!readable(arr+0x28,n*16))){++aiArrayErrors;ai.replace(selected.handles,0);return;}
 Handle candidates[96]{};unsigned copied=(unsigned)(n>96?96:n);if(n>96)++aiTruncated;
 for(unsigned i=0;i<copied;++i)candidates[i]=read<Handle>((PTR)(arr+0x28+i*16));
 Result origin{};bool originKnown=false;
 for(unsigned i=0;i<copied;++i){Handle h=candidates[i];
  if(!AITracker::eligible(h,current,parked.car)){++aiExcluded;continue;}
  if(emergencyMemo.cachedNegative(h,now)){++aiCandidates;++aiNotEmergency;++aiNegativeSkips;continue;}
  if(!game.exists(h)){++aiMissing;continue;}
  ++aiCandidates;
  if(!emergencyMemo.get(h,now,[&]{return yes(call(3,2,h.lo,h.hi))||(u32)call(4,2,h.lo,h.hi).a==18;})){++aiNotEmergency;continue;}
  if(!aiLights(h,now)){++aiLightsOff;continue;}
  if(!originKnown){origin=call(12,4,ped.lo,ped.hi,pack(0,0),bits(0));originKnown=true;}
  Result pos=call(12,4,h.lo,h.hi,pack(0,0),bits(0));
  if(!position_ok(origin)||!position_ok(pos)){++aiInvalidPos;continue;}
  float dx=asfloat((u32)origin.a)-asfloat((u32)pos.a),dy=asfloat((u32)(origin.a>>32))-asfloat((u32)(pos.a>>32)),dz=asfloat((u32)origin.b)-asfloat((u32)pos.b);
  float distance=dx*dx+dy*dy+dz*dz;
  if(distance>(float)(aiRange*aiRange)){++aiOutOfRange;continue;}
  ++aiQualifying;selected.add(h,distance,aiLimit);
 }
 ai.replace(selected.handles,selected.count);
 for(unsigned i=0;i<ai.count;++i)ai.cars[i].far=distant_lighting(ai.cars[i].far,selected.distances[i],aiLodDistance);
 if(ai.count>aiPeak)aiPeak=ai.count;
}
static void updateAI(u64 now){
 if(!environmental||!aiEnabled)return;
 __try{
  scanAI(now);if(!ai.count){aiCoverage.inactive();return;}
  if(frameCounterAvailable&&!aiCoverage.observe(sampledFrame()))return;
  for(unsigned i=0;i<ai.count;++i){auto& e=ai.cars[i];if(!AITracker::eligible(e.h,current,parked.car))continue;
   unsigned before=worldCalls;draw(e.h,now,e.clock,e.geometry,true,e.far);unsigned delta=worldCalls-before;aiLightCalls+=delta;if(delta)++aiDraws;else ++aiNoDraw;
  }
 }__except(1){aiEnabled=false;ai.count=0;lognum("AI lighting fault; disabled; native index ",activeNative);}
}
// Read keyboard state only in the foreground game process, at most once
// per 30ms, from the existing accepted script path. No input consumption.
static KeyEdges keys;static u64 nextKeys=0;
static void updateHotkeys(u64 now){
 if(!(keyFactory||keyPrevious)||!stages||!current.valid()||state.stage!=1||state.restoring){keys.sample(false,0);return;}
 if(now<nextKeys)return;
 nextKeys=now+30;DWORD owner=0;PTR window=GetForegroundWindow();
 bool focused=window&&GetWindowThreadProcessId(window,&owner)&&owner==processId;
 unsigned down=0;
 if(focused){if(keyFactory&&(GetAsyncKeyState(key_end)&0x8000))down|=2;
  if(keyPrevious&&(GetAsyncKeyState(key_page_down)&0x8000))down|=4;}
 unsigned pressed=keys.sample(focused,down);if(!(pressed&6))return;
 bool active=stages&&hotkey_stage(current,state.stage,state.restoring!=0,current.valid()&&game.lights(current));
 if(!active){log(state.stage==2?"pursuit locked to factory pattern 1; return to lights only to select":"End/Page Down: activate lights only in driven cruiser first");return;}
 if(!factoryEnabled){log("factory selection unavailable");return;}
 unsigned& p=factoryFirst;
 unsigned candidate=p;bool found=false;
 for(unsigned i=0;i<4;++i){candidate=(pressed&2)?next_factory(candidate):prev_factory(candidate);
  if(yes(call(24,3,current.lo,current.hi,factory_patterns[candidate]))){found=true;break;}}
 if(!found){log("no selectable factory pattern found");return;}
 if(patternSound&&toneEvent&&modeReadEnabled)pendingChirp.arm(current,p,candidate,now);
 p=candidate;factoryChoice={};restoreCheck.reset();lognum("saved lights-only factory pattern: ",p);
}
static ContextRetry contextRetry;
static void detour(PTR thread){
 if(_InterlockedCompareExchange(&busy,1,0)==0){u64 now=GetTickCount64();++hookHits;
 if(!disabled&&now-started>=2000&&now>=nextTick&&contextRetry.allow()){
  bool accepted=ready(thread);contextRetry.result(accepted);
  if(accepted){++readyHits;game.begin(now);frameSampled=false;
   __try{if(stages){bool changed=state.tick(game);current=state.car;if(changed&&modeSound&&toneEvent)SetEvent(toneEvent);}else{current=game.driven();}++ticks;
    if(current.valid()){if(lastVehicleTick){u64 gap=now-lastVehicleTick;if(gap>maxVehicleTickGap&&gap<0xffffffffULL)maxVehicleTickGap=(unsigned)gap;}lastVehicleTick=now;}else lastVehicleTick=0;
    if(blipAvailable){__try{updateStick();}__except(1){blipAvailable=false;lognum("stick blip suppression fault; disabled; native index ",activeNative);}}
    if(detectReason!=lastReason){lastReason=detectReason;lognum("vehicle detection code: ",lastReason);}
   }__except(1){disabled=true;lognum("native fault; disabled, native index ",activeNative);}
   if(!disabled&&environmental){__try{Handle prior=parked.car;parked.tick(game,current,now,parkedRange);if(!(prior==parked.car)){geometry.reset();log(parked.car.valid()?"lighting target acquired":"lighting target released");}}__except(1){parked.car={};environmental=false;log("parked target query fault; lighting disabled");}}
   if(!disabled&&parkedEngineEnabled&&stages){__try{parkedEngine.tick(game,current,parked.car,state.stage,now,environmental);}__except(1){parkedEngineEnabled=false;log("parked engine retention fault; disabled; reload game to reset flag");}}
   if(!disabled){__try{updateHotkeys(now);}__except(1){keyFactory=keyPrevious=false;log("hotkey query fault; hotkeys disabled for session");}updateFactory(now);__try{capturePhase(now);}__except(1){phaseProbeEnabled=false;log("phase capture fault; disabled");}__try{updatePatternGuard();}__except(1){patternGuardEnabled=false;setPatternGuard(false);log("pattern guard query fault; disabled");}updateLighting(now);updateAI(now);}
   nextTick=now+tick_delay(current.valid(),parked.car.valid()||(aiEnabled&&ai.count!=0));
  }else if(readyReason==5)++noResourceRejections;
 }
 if(disabled&&guardLive)setPatternGuard(false);
 if(now>=nextReport){nextReport=now+15000;batchingReport=true;lognum("hook entries: ",hookHits);lognum("context guard attempts: ",contextRetry.attempts);lognum("context retry skips: ",contextRetry.skipped);lognum("ready entries: ",readyHits);lognum("resource context rejections: ",noResourceRejections);lognum("game ticks: ",ticks);lognum("native calls total: ",nativeCalls);lognum("same-tick query cache hits: ",game.cache.hits);lognum("same-tick query cache misses: ",game.cache.misses);lognum("model hash queries: ",modelQueries);lognum("geometry cache hits: ",geometry.hits);lognum("max emergency vehicle tick gap ms: ",maxVehicleTickGap);lognum("unique active game frames observed: ",coverage.unique);lognum("duplicate active frames skipped: ",coverage.duplicates);lognum("intervening game frames without accepted update: ",coverage.missed);lognum("max active game frame counter gap: ",coverage.maxGap);lognum("frame counter resets: ",coverage.resets);lognum("stick suppression updates: ",blipUpdates);lognum("stick debounces: ",blipDebounces);lognum("context gate code: ",readyReason);lognum("vehicle detection code: ",detectReason);lognum("exterior world light calls: ",worldCalls);lognum("parked lighting batches: ",parkedBatches);lognum("parked engine retain calls: ",parkedEngine.enables);lognum("parked engine release calls: ",parkedEngine.clears);lognum("invalid light positions: ",skippedPositions);lognum("model bounds reads: ",boundsReads);lognum("model bounds errors: ",boundsErrors);lognum("AI scans: ",aiScans);lognum("AI candidates inspected: ",aiCandidates);lognum("AI tracked vehicles: ",ai.count);lognum("AI lighting batches: ",aiDraws);lognum("AI exterior light calls: ",aiLightCalls);lognum("AI array errors: ",aiArrayErrors);lognum("AI peak tracked vehicles: ",aiPeak);lognum("AI scan excluded player/parked/invalid: ",aiExcluded);lognum("AI scan missing entity: ",aiMissing);lognum("AI scan non-emergency: ",aiNotEmergency);lognum("AI cached negative skips: ",aiNegativeSkips);lognum("AI scan lights off: ",aiLightsOff);lognum("AI scan out of range: ",aiOutOfRange);lognum("AI scan invalid position: ",aiInvalidPos);lognum("AI scan qualifying observations: ",aiQualifying);lognum("AI scan truncated arrays: ",aiTruncated);lognum("AI attempted batches with no light calls: ",aiNoDraw);lognum("AI flag fallback reads: ",aiFlags.reads);lognum("AI flag fallback cache hits: ",aiFlags.hits);lognum("AI flag positive observations: ",aiFlagPositive);lognum("factory pattern requests: ",factoryRequests);lognum("factory pattern unavailable: ",factoryUnsupported);lognum("factory requested group observed: ",factoryObserved);lognum("factory restore retries: ",restoreRetries);lognum("factory restore matching checks: ",restoreMatches);lognum("factory restore unconfirmed checks: ",restoreUnconfirmed);lognum("phase samples: ",phaseSamples);lognum("manual-siren guard live: ",guardLive);lognum("manual-siren guard writes: ",guardWrites);lognum("emergency classification cache hits: ",emergencyMemo.hits);lognum("emergency classification cache reads: ",emergencyMemo.reads);lognum("AI single-emitter batches: ",aiSingleBatches);lognum("player single-emitter batches: ",playerSingleBatches);batchingReport=false;flushReport();}
 _InterlockedExchange(&busy,0);}original(thread);
}
static void jump(byte* p,up dest){p[0]=0xff;p[1]=0x25;for(int j=2;j<6;j++)p[j]=0;memcpy(p+6,&dest,8);}
static bool install(){byte* p=base+0x03de2550;if(!executable((up)p))return false;for(unsigned i=0;i<sizeof(prologue);i++)if(p[i]!=prologue[i])return false;auto t=(byte*)VirtualAlloc(nullptr,64,0x3000,4);if(!t)return false;memcpy(t,p,sizeof(prologue));jump(t+sizeof(prologue),(up)(p+sizeof(prologue)));DWORD old;if(!VirtualProtect(t,64,0x20,&old)){VirtualFree(t,0,0x8000);return false;}FlushInstructionCache(GetCurrentProcess(),t,64);original=(Tick)t;byte patch[sizeof(prologue)];jump(patch,(up)&detour);for(unsigned i=14;i<sizeof(patch);i++)patch[i]=0x90;if(!VirtualProtect(p,sizeof(patch),0x40,&old)){VirtualFree(t,0,0x8000);return false;}memcpy(p,patch,sizeof(patch));DWORD tmp;VirtualProtect(p,sizeof(patch),old,&tmp);FlushInstructionCache(GetCurrentProcess(),p,sizeof(patch));return true;}
static DWORD __stdcall worker(PTR){openlog();log("VIbrant 0.13.0 - Emergency Lighting Enhancement by Proper - 1.0.2.1");config();processId=GetCurrentProcessId();lognum("color scheme: ",colorScheme);lognum("spread percent: ",spreadPercent);lognum("longitudinal spread percent: ",longitudinalSpreadPercent);lognum("base intensity percent: ",intensityPercent);lognum("blue intensity multiplier percent: ",blueIntensityPercent);lognum("range meters: ",rangeMeters);lognum("parked tracking range meters: ",parkedRange);lognum("lights only pattern: ",stage1Pattern);lognum("lights and siren pattern: ",stage2Pattern);
 for(unsigned i=0;i<300&&!base;i++){base=findimage();if(!base)Sleep(200);}if(!base){log("unsupported or absent game image; inactive");return 0;}
 for(unsigned i=0;i<10;++i)if(!verify(natives[i])){log("native hash verification failed; inactive");return 0;}
 environmental=environmental&&intensityPercent!=0&&verify(natives[12])&&verify(natives[13])&&verify(natives[15])&&verify(natives[16]);log(environmental?"world light enabled; configurable exterior emitter detail":"world light disabled by config or verification");
 frameCounterAvailable=environmental&&verify(natives[10]);log(frameCounterAvailable?"verified game frame counter; duplicate lighting frames suppressed":"frame counter unavailable; original lighting cadence retained");
 parkedEngineEnabled=parkedEngineEnabled&&verify(natives[22])&&verify(natives[23]);log(parkedEngineEnabled?"parked engine retention enabled":"parked engine retention disabled");log(stages?"four-step siren cycle enabled":"siren cycle disabled");
 blipAvailable=!allowStickBlip&&verify(natives[18])&&verify(natives[19])&&verify(natives[20]);log(blipAvailable?"stick blip suppression enabled":"stock stick blip retained");
 aiEnabled=environmental&&aiEnabled&&aiLimit&&verify(natives[14]);log(aiEnabled?"AI supplemental lighting enabled; bounded scan; visual result unverified":"AI supplemental lighting disabled");lognum("AI max vehicles: ",aiLimit);lognum("AI tracking range meters: ",aiRange);lognum("AI single-emitter distance meters: ",aiLodDistance);lognum("player emitter count: ",playerEmitters);lognum("AI light range meters (0=player): ",aiLightRange);lognum("AI active scan ms: ",aiScanActive);lognum("AI idle scan ms: ",aiScanIdle);aiFlagEnabled=aiEnabled&&aiFlagEnabled&&verify(natives[17]);log(aiFlagEnabled?"AI named factory flag fallback enabled":"AI flag fallback disabled");factoryEnabled=stages&&verify(natives[17])&&verify(natives[24])&&verify(natives[25]);log(factoryEnabled?"optional native pattern selection enabled":"native pattern selection disabled or signature mismatch");modeReadEnabled=factoryEnabled&&verifyModeReader();phaseProbeEnabled=modeReadEnabled&&phaseProbeConfigured;log(modeReadEnabled?"factory mode reader signature verified":"factory mode reader unavailable; no blind retries");log(phaseProbeEnabled?"optional read-only phase capture enabled":"phase capture disabled");lognum("factory lights only requested: ",factoryFirst);lognum("fixed pursuit pattern: ",pursuit_pattern);log("no factory color/intensity/range overrides or audio input patches; independent wash timing");lognum("End factory next enabled: ",keyFactory);lognum("Page Down factory previous enabled: ",keyPrevious);lognum("manual-siren pattern guard configured: ",patternGuardEnabled);lognum("effective red phase intensity percent: ",phase_intensity(intensityPercent,true,colorScheme,blueIntensityPercent));lognum("effective blue phase intensity percent: ",phase_intensity(intensityPercent,false,colorScheme,blueIntensityPercent));log("same-tick query cache; 500ms model geometry memo; 12ms active / 40ms idle cadence");
 probe=scanprobe();if(!probe){log("script context pattern missing or ambiguous; inactive");return 0;}PTR pinned=nullptr;if(!GetModuleHandleExA(5,(const char*)&worker,&pinned)){log("module pin failed; inactive");return 0;}if(patternSound&&!(factoryEnabled&&modeReadEnabled)){patternSound=false;log("pattern sound disabled; verified mode read unavailable");}if(!stages)modeSound=false;initTone();started=GetTickCount64();if(!install()){log("script hook mismatch or conflict; inactive");return 0;}log("hook installed; use game's siren toggle");return 0;
}
extern "C" BOOL __stdcall DllMain(PTR module,DWORD reason,PTR){if(reason==1){self=module;DisableThreadLibraryCalls(module);PTR t=CreateThread(nullptr,0,&worker,nullptr,0,nullptr);if(t)CloseHandle(t);}return 1;}

extern "C" { int _fltused=0; }
