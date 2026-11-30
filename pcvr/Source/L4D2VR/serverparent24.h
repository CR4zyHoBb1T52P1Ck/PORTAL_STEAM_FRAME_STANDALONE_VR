#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>
namespace ServerParent24 {
constexpr uintptr_t InitRva=0x10176a,DescRva=0x662474,NameRva=0x50662c;
constexpr unsigned SolidContactMask=0x0600400b,LegacyGunMask=0x0601400b;
inline unsigned GunMask(bool physicalButtons){return physicalButtons?SolidContactMask:LegacyGunMask;}
struct Binding {int offset=-1;bool liveDescriptor=false;explicit operator bool()const{return offset>=0;}};
template<class T,class Reader> bool Value(uintptr_t at,T& value,Reader read){value={};if(!at||at>UINTPTR_MAX-sizeof(T)||!read(at,sizeof(T)))return false;memcpy(&value,reinterpret_cast<const void*>(at),sizeof(T));return true;}
template<class Reader> Binding Resolve(uintptr_t base,Reader read){
 if(!base||base>UINTPTR_MAX-0x83e000)return {};
 uint16_t mz=0,machine=0,magic=0;uint32_t nt=0,sig=0,stamp=0,size=0;
 if(!Value(base,mz,read)||mz!=0x5a4d||!Value(base+0x3c,nt,read)||nt<64||nt>4096
  ||!Value(base+nt,sig,read)||sig!=0x4550||!Value(base+nt+4,machine,read)||machine!=0x14c
  ||!Value(base+nt+8,stamp,read)||stamp!=0x67578384||!Value(base+nt+24,magic,read)||magic!=0x10b
  ||!Value(base+nt+24+56,size,read)||size!=0x83e000||!read(base+InitRva,30)||!read(base+NameRva,14))return {};
 const auto* code=reinterpret_cast<const unsigned char*>(base+InitRva);
 const uint32_t destinations[3]={uint32_t(base+DescRva),uint32_t(base+DescRva+4),uint32_t(base+DescRva+8)};
 const uint32_t values[3]={13,uint32_t(base+NameRva),0x13c};
 for(int i=0;i<3;++i){uint32_t destination=0,value=0;memcpy(&destination,code+i*10+2,4);memcpy(&value,code+i*10+6,4);
  if(code[i*10]!=0xc7||code[i*10+1]!=0x05||destination!=destinations[i]||value!=values[i])return {};}
 if(memcmp(reinterpret_cast<const void*>(base+NameRva),"m_hMoveParent",14))return {};
 // The guarded initializer itself proves the field contract even before its
 // lazy datamap runs. If initialized, require its live head to agree as well.
 uint32_t type=0,name=0,offset=0;if(!Value(base+DescRva,type,read)||!Value(base+DescRva+4,name,read)||!Value(base+DescRva+8,offset,read))return {};
 const bool live=type||name||offset;
 if(live&&(type!=13||name!=uint32_t(base+NameRva)||offset!=0x13c))return {};
 return {0x13c,live};
}
template<class Reader> bool Parent(const void* object,Binding binding,uint32_t& handle,Reader read){
 handle=0xffffffffu;const auto base=reinterpret_cast<uintptr_t>(object);
 return object&&binding&&base<=UINTPTR_MAX-uintptr_t(binding.offset)-4&&Value(base+binding.offset,handle,read)&&handle!=0xffffffffu;
}
struct Entity {void* pointer=nullptr;uint32_t handle=0xffffffffu;explicit operator bool()const{return pointer&&handle!=0xffffffffu;}};
template<class Reader> Entity Lookup(const uintptr_t* global,uint32_t handle,bool networkSerial,Reader read){
 static_assert(sizeof(void*)==4,"Retail x86 entity table");
 if(!global||handle==0xffffffffu||(handle&0xfffu)==0||(handle&0xfffu)>=2048||(networkSerial&&(handle>>12)>0x3ffu))return {};
 uintptr_t table=0;if(!Value(reinterpret_cast<uintptr_t>(global),table,read)||!table)return {};
 const uintptr_t index=handle&0xfffu;if(table>UINTPTR_MAX-index*16-16)return {};
 const uintptr_t row=table+index*16;uintptr_t pointer=0;uint32_t serial=0;
 if(!Value(row+4,pointer,read)||!Value(row+8,serial,read)||!pointer||!read(pointer,4)||serial>0xfffffu)return {};
 if(networkSerial?((serial&0x3ffu)!=(handle>>12)):(serial!=(handle>>12)))return {};
 return {reinterpret_cast<void*>(pointer),(serial<<12)|uint32_t(index)};
}
// Inspect only a trivial native GetRefEHandle getter; never execute a newly
// guessed virtual method. Unknown thunk/shape fails closed.
template<class Reader> uint32_t Reference(void* object,Reader read){
 const auto base=reinterpret_cast<uintptr_t>(object);uintptr_t table=0,fn=0;
 if(!Value(base,table,read)||!table||table>UINTPTR_MAX-12||!Value(table+8,fn,read)||!fn||!read(fn,7))return 0xffffffffu;
 const auto* code=reinterpret_cast<const unsigned char*>(fn);uint32_t offset=0;
 if(code[0]==0x8d&&code[1]==0x41&&code[3]==0xc3&&code[2]<128)offset=code[2];
 else if(code[0]==0x8d&&code[1]==0x81&&code[6]==0xc3)memcpy(&offset,code+2,4);
 else return 0xffffffffu;
 uint32_t handle=0xffffffffu;
 return offset<=4096&&base<=UINTPTR_MAX-offset-4&&Value(base+offset,handle,read)?handle:0xffffffffu;
}
template<class Reader> const uintptr_t* EntityTable(uintptr_t server,Reader read){
 // Existing qualified CGrabController::GetAttachedObject resolver. This getter
 // is not detoured; target/detach functions need not remain unpatched.
 if(!Resolve(server,read)||!read(server+0x463060,43))return nullptr;
 const unsigned char prefix[]={0x8b,0x91,0x50,0x20,0,0,0x83,0xfa,0xff,0x74,0x1d,0xa1};
 const unsigned char serial[]={0x8b,0xca,0x81,0xe1,0xff,0x0f,0,0,0xc1,0xea,0x0c,0x03,0xc9,0x39,0x54,0xc8,0x08,0x75,0x05,0x8b,0x44,0xc8,0x04,0xc3,0x33,0xc0,0xc3};
 uint32_t global=0;memcpy(&global,reinterpret_cast<const void*>(server+0x46306c),4);
 return !memcmp(reinterpret_cast<const void*>(server+0x463060),prefix,sizeof(prefix))
  &&!memcmp(reinterpret_cast<const void*>(server+0x463070),serial,sizeof(serial))&&global==server+0x66c9fc&&read(global,4)?reinterpret_cast<const uintptr_t*>(global):nullptr;
}
}
