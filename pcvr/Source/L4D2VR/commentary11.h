#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>
#include <algorithm>
#include <limits>
namespace Commentary11 {
constexpr uint32_t RetailTimestamp=0x68362d89,RetailImageSize=0x5d6000;
struct Sample {
 bool known=false,active=false,finished=false;uint32_t handle=0xffffffff;
 float start=0,end=0,now=0,fraction=0;int elapsed=0,total=0,remaining=0;
 char speaker[128]{},node[64]{};
};
template<class T,class Reader> bool Load(uintptr_t at,T& value,Reader read) {
 value={};if(!at||at>std::numeric_limits<uintptr_t>::max()-sizeof(T)||!read(at,sizeof(T)))return false;
 memcpy(&value,reinterpret_cast<const void*>(at),sizeof(T));return true;
}
template<class Reader> bool Bytes(uintptr_t at,const unsigned char* bytes,size_t n,Reader read) {
 return at&&at<=std::numeric_limits<uintptr_t>::max()-n&&read(at,n)&&!memcmp(reinterpret_cast<const void*>(at),bytes,n);
}
template<class Reader> bool Text(uintptr_t at,char* result,size_t capacity,Reader read) {
 if(!capacity)return false;result[0]=0;
 for(size_t i=0;i<capacity-1;++i){char c=0;if(!Load(at+i,c,read))return false;result[i]=c;if(!c)return true;}
 result[capacity-1]=0;return false;
}
inline bool Timing(Sample& s) {
 const float duration=s.end-s.start;
 if(!std::isfinite(s.start)||!std::isfinite(s.end)||!std::isfinite(s.now)
    ||!std::isfinite(duration)||duration<=0||duration>7200||s.start<0||s.now<s.start-.25f)return false;
 s.fraction=std::clamp((s.now-s.start)/duration,0.f,1.f);
 s.total=int(std::ceil(duration));s.elapsed=int(std::floor(std::clamp(s.now-s.start,0.f,duration)));
 s.remaining=int(std::ceil(std::max(0.f,s.end-s.now)));s.finished=s.now>=s.end;return true;
}
struct Binding {
 uintptr_t client=0;
 explicit operator bool()const{return client!=0;}
 template<class Reader> static Binding Resolve(uintptr_t base,Reader read) {
  if(!base||base>UINTPTR_MAX-RetailImageSize)return {};
  uint16_t mz=0,machine=0,magic=0;uint32_t nt=0,signature=0,timestamp=0,imageSize=0;
  if(!Load(base,mz,read)||mz!=0x5a4d||!Load(base+0x3c,nt,read)||nt>4096
    ||!Load(base+nt,signature,read)||signature!=0x4550||!Load(base+nt+4,machine,read)||machine!=0x14c
    ||!Load(base+nt+8,timestamp,read)||timestamp!=RetailTimestamp||!Load(base+nt+24,magic,read)||magic!=0x10b
    ||!Load(base+nt+80,imageSize,read)||imageSize!=RetailImageSize)return {};
  // Native HUD lookup: PUSH CHudCommentary; MOV ECX,gHUD; CALL FindElement.
  unsigned char lookup[15]{};if(!read(base+0xe090c,sizeof(lookup)))return {};memcpy(lookup,reinterpret_cast<void*>(base+0xe090c),sizeof(lookup));
  uint32_t name=0,hud=0;int32_t call=0;memcpy(&name,lookup+1,4);memcpy(&hud,lookup+6,4);memcpy(&call,lookup+11,4);
  if(lookup[0]!=0x68||lookup[5]!=0xb9||lookup[10]!=0xe8||name!=base+0x3ae970||hud!=base+0x501b78
    ||base+0xe091b+call!=base+0x145950)return {};
  static const unsigned char stores[]={0xf3,0x0f,0x10,0x45,0x18,0x8d,0x86,0xc0,0x01,0,0,0x68,0,0x02,0,0,0x50,0xff,0x75,0x0c,0xf3,0x0f,0x11,0x86,0xb8,0x01,0,0,0xf3,0x0f,0x10,0x45,0x1c,0xf3,0x0f,0x11,0x86,0xbc,0x01,0,0};
  if(!Bytes(base+0xe10f6,stores,sizeof(stores),read))return {};
  uint32_t pointer=0;if(!Load(base+0xe11ba,pointer,read)||pointer!=base+0x4ab294)return {};
  static const unsigned char clock[]={0x83,0xc4,0x20,0xf3,0x0f,0x10,0x4d,0x18};
  unsigned char opcode=0;if(!Load(base+0xe11b9,opcode,read)||opcode!=0xa1||!Bytes(base+0xe11be,clock,sizeof(clock),read))return {};
  uint16_t entriesOpcode=0;if(!Load(base+0xe09df,entriesOpcode,read)||entriesOpcode!=0x358b||!Load(base+0xe09e1,pointer,read)||pointer!=base+0x4ab590)return {};
  static const unsigned char serial[]={0x8b,0xc1,0x25,0xff,0x0f,0,0,0xc1,0xe9,0x0c,0x03,0xc0,0x39,0x4c,0xc6,0x08,0x75,0x06,0x8b,0x4c,0xc6,0x04};
  if(!Bytes(base+0xe09e5,serial,sizeof(serial),read))return {};
  uint16_t assign=0;if(!Load(base+0xdfa51,assign,read)||assign!=0x07c7||!Load(base+0xdfa53,pointer,read)||pointer!=base+0x3ae5e8)return {};
  if(!Load(base+0x3ae608,pointer,read)||pointer!=base+0x2e5120)return {};
  static const unsigned char getName[]={0x8b,0x41,0x10,0xc3};if(!Bytes(base+0x2e5120,getName,sizeof(getName),read))return {};
  char label[32]{};if(!Text(base+0x3ae970,label,sizeof(label),read)||strcmp(label,"CHudCommentary"))return {};
  return {base};
 }
 template<class Reader> Sample Read(Reader read)const {
  Sample s;if(!client)return s;
  uintptr_t list=0;int count=0;
  if(!Load(client+0x501b78+0x1c,list,read)||!Load(client+0x501b78+0x28,count,read)||count<0||count>256
    ||(count&&(!list||list>UINTPTR_MAX-size_t(count)*4||!read(list,size_t(count)*4))))return s;
  uintptr_t panel=0;
  for(int i=0;i<count;++i){uintptr_t entry=0,vtable=0;if(!Load(list+i*4,entry,read)||!entry||!Load(entry,vtable,read))continue;
   if(vtable==client+0x3ae5e8){if(panel)return s;panel=entry;}}
  s.known=true;if(!panel)return s;
  if(panel>UINTPTR_MAX-0x480)return Sample{};
  if(!Load(panel+0x1b0,s.handle,read))return Sample{};
  if(s.handle==0xffffffff)return s;
  uintptr_t entries=0,node=0;uint32_t serial=0;
  if(!Load(client+0x4ab590,entries,read)||!entries||entries>UINTPTR_MAX-0x10000)return Sample{};
  const auto row=entries+size_t(s.handle&0xfff)*16;
  if(!Load(row+8,serial,read)||serial!=(s.handle>>12)||!Load(row+4,node,read)||!node)return s;
  if(node>UINTPTR_MAX-0xb80)return Sample{};
  uint8_t active=0;float nodeStart=0;uintptr_t clock=0;
  if(!Load(node+0x860,active,read)||active>1||!Load(node+0x864,nodeStart,read)
    ||!Load(panel+0x1b8,s.start,read)||!Load(panel+0x1bc,s.end,read)
    ||!Load(client+0x4ab294,clock,read)||!clock||clock>UINTPTR_MAX-16||!Load(clock+0xc,s.now,read))return Sample{};
  if(!active)return s;
  if(!std::isfinite(nodeStart)||std::abs(nodeStart-s.start)>.02f||!Timing(s))return Sample{};
  s.active=true;
  // Native HUD already converted speakers/node text to UTF-16; sanitize into
  // the small ASCII diagnostic panel. Timing never depends on label conversion.
  auto label=[&](uintptr_t at,char* out,size_t capacity,size_t maxWide) {
   for(size_t i=0;i<std::min(capacity-1,maxWide);++i){uint16_t c=0;if(!Load(at+i*2,c,read)||!c)break;out[i]=c=='\\'?'/':c>=32&&c<127?char(c):'?';}
  };
  label(panel+0x1c0,s.speaker,sizeof(s.speaker),256);label(panel+0x3c0,s.node,sizeof(s.node),64);
  return s;
 }
};
struct Lifecycle {
 uint32_t handle=0xffffffff;float start=-1;bool finishSent=false;uint64_t nextPoll=0;
 void Reset(){*this=Lifecycle{};}
 bool Poll(uint64_t now){if(now<nextPoll)return false;nextPoll=now+100;return true;}
 bool Complete(const Sample& s) {
  if(!s.known)return false; // A transient unreadable sample cannot rearm completion.
  if(!s.active){handle=0xffffffff;start=-1;finishSent=false;return false;}
  if(handle!=s.handle||start!=s.start){handle=s.handle;start=s.start;finishSent=false;}
  if(!s.finished||finishSent)return false;finishSent=true;return true;
 }
};
}
