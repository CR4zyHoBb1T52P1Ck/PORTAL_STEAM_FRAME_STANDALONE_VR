#pragma once
#include "serverparent24.h"
#include <cmath>
namespace ButtonIO25 {
constexpr int MaxActions=64,NameBytes=64;
struct Text {char value[NameBytes]{};};
inline bool Equal(const Text& a,const Text& b){return !strcmp(a.value,b.value);}
inline bool Literal(const Text& s){if(!s.value[0])return false;for(char c:s.value){if(!c)break;if(c=='!'||c=='*'||c=='?'||c==','||c==0x1b)return false;}return true;}
inline bool InputIs(const Text& value,const char* expected){for(int i=0;i<NameBytes;++i){unsigned char a=value.value[i],c=expected[i];if(a>='A'&&a<='Z')a+=32;if(c>='A'&&c<='Z')c+=32;if(a!=c)return false;if(!a)return true;}return false;}
template<class Reader> bool String(uintptr_t at,Text& out,Reader read){out={};if(!at||at>UINTPTR_MAX-NameBytes)return false;for(int i=0;i<NameBytes;++i){char c=0;if(!ServerParent24::Value(at+i,c,read))return false;if(!c)return true;if(static_cast<unsigned char>(c)<32||static_cast<unsigned char>(c)>126)return false;out.value[i]=c;}out={};return false;}
template<class Reader> bool Descriptor(uintptr_t server,uintptr_t rva,int type,int offset,const char* name,Reader read){
 uint32_t t=0,p=0,o=0;if(!ServerParent24::Value(server+rva,t,read)||!ServerParent24::Value(server+rva+4,p,read)||!ServerParent24::Value(server+rva+8,o,read))return false;
 Text text;return int(t)==type&&int(o)==offset&&String(p,text,read)&&!strcmp(text.value,name);
}
struct Binding {int open=-1,close=-1,name=-1;explicit operator bool()const{return open>=0&&close>=0&&name>=0;}};
template<class Reader> Binding Resolve(uintptr_t server,Reader read){
 if(!ServerParent24::Resolve(server,read)||!read(server+0x13ae00,19))return {};
 const unsigned char head[]={0x8b,0x41,0x14,0x85,0xc0,0x74,0x1e,0x56};const unsigned char next[]={0x8b,0x70,0x18};
 if(memcmp(reinterpret_cast<const void*>(server+0x13ae00),head,sizeof(head))||memcmp(reinterpret_cast<const void*>(server+0x13ae10),next,sizeof(next)))return {};
 if(!Descriptor(server,0x66864c,11,0x4b0,"m_OnOpen",read)||!Descriptor(server,0x668618,11,0x498,"m_OnClose",read)||!Descriptor(server,0x662544,2,0x108,"m_iName",read))return {};
 const char* names[]={"m_iTarget","m_iTargetInput","m_iParameter","m_flDelay","m_nTimesToFire","m_iIDStamp"};const int types[]={2,2,2,1,5,5};
 for(int i=0;i<6;++i)if(!Descriptor(server,0x666774+i*52,types[i],i*4,names[i],read))return {};
 return {0x4b0,0x498,0x108};
}
struct Action {uint32_t target=0,input=0,parameter=0;float delay=0;int times=0,id=0;uint32_t next=0;};
static_assert(sizeof(Action)==28,"Qualified retail event action layout");
enum class Status {Unknown,None,Linked};
struct List {uintptr_t root=0,head=0;uintptr_t addresses[MaxActions]{};Action rows[MaxActions]{};int count=0;Text target;Status status=Status::None;};
template<class Reader> List ReadList(uintptr_t root,const char* animation,Reader read){
 List out;out.root=root;uint32_t current=0;if(!ServerParent24::Value(root,current,read)){out.status=Status::Unknown;return out;}out.head=current;
 while(current){
  if(out.count>=MaxActions){out.status=Status::Unknown;return out;}
  for(int i=0;i<out.count;++i)if(out.addresses[i]==current){out.status=Status::Unknown;return out;}
  Action action;if(!ServerParent24::Value(current,action,read)||!std::isfinite(action.delay)||action.delay<0||action.times< -1){out.status=Status::Unknown;return out;}
  out.addresses[out.count]=current;out.rows[out.count++]=action;
  Text input;if(!String(action.input,input,read)){out.status=Status::Unknown;return out;}
  if(InputIs(input,"SetAnimation")&&action.times!=0){
   Text parameter;if(!String(action.parameter,parameter,read)){out.status=Status::Unknown;return out;}
   if(!strcmp(parameter.value,animation)){
    Text target;if(action.delay>.05f||!String(action.target,target,read)||!Literal(target)){out.status=Status::Unknown;return out;}
    if(out.status==Status::Linked&&!Equal(out.target,target)){out.status=Status::Unknown;return out;}
    out.target=target;out.status=Status::Linked;
   }
  }
  current=action.next;
 }
 return out;
}
template<class Reader> bool Stable(const List& list,Reader read){
 uint32_t head=0;if(!ServerParent24::Value(list.root,head,read)||head!=list.head)return false;
 for(int i=0;i<list.count;++i){Action now;if(!ServerParent24::Value(list.addresses[i],now,read)||memcmp(&now,&list.rows[i],sizeof(now)))return false;}return true;
}
struct Link {Status status=Status::Unknown;Text target;};
template<class Reader> Link Targets(const void* object,Binding binding,Reader read){
 if(!object||!binding)return {};const auto base=reinterpret_cast<uintptr_t>(object);if(base>UINTPTR_MAX-uintptr_t(binding.open)-24||base>UINTPTR_MAX-uintptr_t(binding.close)-24)return {};
 auto open=ReadList(base+binding.open+20,"down",read);auto close=ReadList(base+binding.close+20,"up",read);
 if(open.status==Status::Unknown||close.status==Status::Unknown||!Stable(open,read)||!Stable(close,read))return {};
 if(open.status!=Status::Linked||close.status!=Status::Linked||!Equal(open.target,close.target))return {Status::None,{}};
 return {Status::Linked,open.target};
}
template<class Reader> bool Name(const void* entity,Binding binding,Text& name,Reader read){
 const auto base=reinterpret_cast<uintptr_t>(entity);uint32_t value=0;return entity&&binding&&base<=UINTPTR_MAX-binding.name-4&&ServerParent24::Value(base+binding.name,value,read)&&String(value,name,read);
}
template<class Reader,class Eligible> ServerParent24::Entity FindNamed(const uintptr_t* global,Binding binding,const Text& target,Reader read,Eligible eligible){
 uintptr_t table=0;if(!global||!binding||!Literal(target)||!ServerParent24::Value(reinterpret_cast<uintptr_t>(global),table,read)||!table||table>UINTPTR_MAX-2048*16)return {};
 ServerParent24::Entity result;
 for(unsigned i=1;i<2048;++i){uintptr_t pointer=0;uint32_t serial=0;if(!ServerParent24::Value(table+i*16+4,pointer,read)||!ServerParent24::Value(table+i*16+8,serial,read))return {};
  if(!pointer||serial>0xfffffu||!read(pointer,4)||!eligible(reinterpret_cast<void*>(pointer)))continue;
  Text actual;if(!Name(reinterpret_cast<void*>(pointer),binding,actual,read)||!Equal(actual,target))continue;
  auto row=ServerParent24::Lookup(global,(serial<<12)|i,false,read);
  if(!row||ServerParent24::Reference(row.pointer,read)!=row.handle)return {};
  if(result&&result.pointer!=row.pointer)return {};result=row;
 }
 uintptr_t check=0;return ServerParent24::Value(reinterpret_cast<uintptr_t>(global),check,read)&&check==table?result:ServerParent24::Entity{};
}
}
