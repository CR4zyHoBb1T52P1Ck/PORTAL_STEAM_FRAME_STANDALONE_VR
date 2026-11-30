#pragma once
#include "groundstate08.h"
#include <limits>
namespace RecvProps11 {
using Prop=GroundState08::Prop;using Table=GroundState08::Table;using Class=GroundState08::Class;
using GroundState08::Equal;
struct Field {
 int offset=-1,type=-1;const Table* table=nullptr;
 explicit operator bool()const{return offset>=0;}
};
template<class Reader> void Walk(Table* table,int base,const char* member,int expectedType,Table* path[16],int depth,int& budget,Field& result,bool& bad,Reader read) {
 if(!table||depth>=16||!read(reinterpret_cast<uintptr_t>(table),sizeof(Table))){bad=true;return;}
 for(int i=0;i<depth;++i)if(path[i]==table){bad=true;return;}
 if(table->count<0||table->count>1024||(!table->props&&table->count)||(table->count&&!read(reinterpret_cast<uintptr_t>(table->props),size_t(table->count)*sizeof(Prop)))){bad=true;return;}
 path[depth]=table;
 for(int i=0;i<table->count;++i) {
  if(budget--<=0){bad=true;return;}
  const auto& prop=table->props[i];if(prop.offset<0||prop.offset>65535-base){bad=true;continue;}const int at=base+prop.offset;
  if(Equal(prop.name,member,read)) {
   if(prop.type!=expectedType||(result&&result.offset!=at)){bad=true;continue;}
   result.offset=at;result.type=prop.type;result.table=table;
  }
  if(prop.type==6&&prop.table)Walk(prop.table,at,member,expectedType,path,depth+1,budget,result,bad,read);
 }
}
template<class Reader> Field Resolve(void* client,const char* rootTable,const char* member,int expectedType,Reader read) {
 // VClient017 slot8 was verified against the owned retail client. Read its
 // trivial MOV/RET getter; never call shifted legacy SDK methods.
 Field out;bool bad=false;auto* entry=GroundState08::Getter(client,8,read);Class* visited[1024]{};int count=0;
 for(;entry&&count<1024;entry=entry->next) {
  if(!read(reinterpret_cast<uintptr_t>(entry),sizeof(Class))){bad=true;break;}
  bool repeat=false;for(int i=0;i<count;++i)if(visited[i]==entry)repeat=true;
  if(repeat){bad=true;break;}visited[count++]=entry;
  auto* table=entry->table;
  if(table&&read(reinterpret_cast<uintptr_t>(table),sizeof(Table))&&Equal(table->name,rootTable,read)) {
   Table* path[16]{};int budget=4096;Walk(table,0,member,expectedType,path,0,budget,out,bad,read);
  }
 }
 if(entry&&count==1024)bad=true;return bad?Field{}:out;
}
template<class T,class Reader> bool Read(const void* object,Field field,T& value,Reader read) {
 value={};const auto base=reinterpret_cast<uintptr_t>(object);
 if(!object||!field||base>std::numeric_limits<uintptr_t>::max()-uintptr_t(field.offset))return false;
 const auto at=base+uintptr_t(field.offset);if(!read(at,sizeof(T)))return false;
 memcpy(&value,reinterpret_cast<const void*>(at),sizeof(T));return true;
}
}
