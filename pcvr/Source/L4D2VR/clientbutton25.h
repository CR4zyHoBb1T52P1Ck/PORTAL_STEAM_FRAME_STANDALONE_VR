#pragma once
#include "buttonio25.h"
#include "modelpath.h"
namespace ClientButton25 {
inline const char* ModelName(Game* game,void* entity){
 if(!game||!entity||!SigScanner::IsReadable(reinterpret_cast<uintptr_t>(entity)+4,4))return nullptr;
 auto* renderable=static_cast<unsigned char*>(entity)+4;const auto fn=SigScanner::GetVirtualFunction(renderable,Portal1::VTableIndex::kClientRenderable_GetModel);
 auto* model=fn?reinterpret_cast<model_t*(__thiscall*)(void*)>(fn)(renderable):nullptr;auto* info=game->GetModelInfo();return model&&info?info->GetModelName(model):nullptr;
}
inline uintptr_t Table(void* entity){return entity&&SigScanner::IsReadable(reinterpret_cast<uintptr_t>(entity),4)?*reinterpret_cast<const uintptr_t*>(entity):0;}
inline bool UseDoor(void* entity){static const auto rotating=SigScanner::FindRttiVtable("server.dll",".?AVCRotDoor@@");static const auto sliding=SigScanner::FindRttiVtable("server.dll",".?AVCBaseDoor@@");const auto table=Table(entity);return table&&((rotating&&table==rotating)||(sliding&&table==sliding));}
struct Metadata {ButtonIO25::Binding field;const uintptr_t* entries=nullptr;};
inline Metadata Server(Game* game){
 static thread_local uintptr_t owner=0;static thread_local Metadata metadata;static thread_local uint64_t retry=0;
 const auto base=game?game->m_BaseServer:0;const auto now=GetTickCount64();
 if(owner!=base||((!metadata.field||!metadata.entries)&&now>=retry)){owner=base;retry=now+1000;const auto read=[](uintptr_t p,size_t n){return SigScanner::IsReadable(p,n);};metadata.field=ButtonIO25::Resolve(base,read);metadata.entries=ServerParent24::EntityTable(base,read);static thread_local unsigned logs=0;if(logs++<16&&game&&game->m_VR&&game->m_VR->m_Graphics.frameTimingLog)PortalVrLog("Button25 metadata ready=%d table=%d open=0x%x close=0x%x name=0x%x",bool(metadata.field),bool(metadata.entries),metadata.field.open,metadata.field.close,metadata.field.name);}
 return metadata;
}
inline bool Cap(Game* game,void* entity){
 static const auto type=SigScanner::FindRttiVtable("server.dll",".?AVCDynamicProp@@");if(!type||Table(entity)!=type)return false;
 const auto handle=ServerParent24::Reference(entity,[](uintptr_t p,size_t n){return SigScanner::IsReadable(p,n);});return handle!=0xffffffffu&&ModelPath::Equal(ModelName(game,game->GetClientEntity(handle&0xfffu)),"models/props/switch001.mdl");
}
inline void Audit(Game* game,int stage,uint32_t source,const ButtonIO25::Text* target=nullptr,uint32_t cap=0xffffffffu){
 static thread_local unsigned counts[6]{};if(stage<0||stage>=6||counts[stage]++>=8||!game||!game->m_VR||!game->m_VR->m_Graphics.frameTimingLog)return;
 PortalVrLog("Button25 link reject stage=%d source=0x%x target=%s cap=0x%x",stage,source,target?target->value:"unknown",cap);
}
struct Cache {void* source=nullptr;uint32_t sourceHandle=0xffffffffu;ButtonIO25::Text target;ServerParent24::Entity cap;uint64_t retry=0,stamp=0;bool reported=false;};
inline void* LinkedSwitch(Game* game,void* source){
 if(!game||!UseDoor(source))return nullptr;const auto read=[](uintptr_t p,size_t n){return SigScanner::IsReadable(p,n);};const auto meta=Server(game);
 const auto own=ServerParent24::Reference(source,read);auto live=ServerParent24::Lookup(meta.entries,own,false,read);if(!meta.field||!live||live.pointer!=source){Audit(game,!meta.field?0:1,own);return nullptr;}
 const auto link=ButtonIO25::Targets(source,meta.field,read);if(link.status!=ButtonIO25::Status::Linked){Audit(game,link.status==ButtonIO25::Status::Unknown?2:3,own);return nullptr;}
 static thread_local Cache cache[16];static thread_local uint64_t serial=0;Cache* slot=nullptr;
 for(auto& item:cache)if(item.source==source&&item.sourceHandle==own&&ButtonIO25::Equal(item.target,link.target)){slot=&item;break;}
 if(!slot){slot=&cache[0];for(auto& item:cache)if(item.stamp<slot->stamp)slot=&item;*slot={};slot->source=source;slot->sourceHandle=own;slot->target=link.target;}
 slot->stamp=++serial;const auto now=GetTickCount64();
 if(slot->cap){ButtonIO25::Text name;auto check=ServerParent24::Lookup(meta.entries,slot->cap.handle,false,read);
  if(!check||check.pointer!=slot->cap.pointer||ServerParent24::Reference(check.pointer,read)!=check.handle||!ButtonIO25::Name(check.pointer,meta.field,name,read)||!ButtonIO25::Equal(name,link.target)||!Cap(game,check.pointer)){slot->cap={};slot->reported=false;}}
 if(!slot->cap&&now>=slot->retry){slot->retry=now+250;slot->cap=ButtonIO25::FindNamed(meta.entries,meta.field,link.target,read,[&](void* e){static const auto dynamic=SigScanner::FindRttiVtable("server.dll",".?AVCDynamicProp@@");return dynamic&&Table(e)==dynamic;});
  if(slot->cap&&!Cap(game,slot->cap.pointer))slot->cap={};}
 if(!slot->cap){Audit(game,4,own,&link.target);return nullptr;}
 const auto confirm=ButtonIO25::Targets(source,meta.field,read);if(confirm.status!=ButtonIO25::Status::Linked||!ButtonIO25::Equal(confirm.target,link.target)||ServerParent24::Reference(source,read)!=own){Audit(game,5,own,&link.target,slot->cap.handle);return nullptr;}
 if(!slot->reported){slot->reported=true;PortalVrLog("Button25 IO link source=0x%x target=%s cap=0x%x verified=1",own,link.target.value,slot->cap.handle);}
 return slot->cap.pointer;
}
inline bool InvisibleUseBrush(Game* game,void* entity){
 static const auto clientDoor=SigScanner::FindRttiVtable("client.dll",".?AVC_BaseDoor@@");if(!game||!clientDoor||Table(entity)!=clientDoor)return false;
 const char* name=ModelName(game,entity);if(!name||name[0]!='*')return false;const auto read=[](uintptr_t p,size_t n){return SigScanner::IsReadable(p,n);};const auto received=ServerParent24::Reference(entity,read);const auto meta=Server(game);const auto source=ServerParent24::Lookup(meta.entries,received,true,read);
 return source&&UseDoor(source.pointer)&&ServerParent24::Reference(source.pointer,read)==source.handle&&LinkedSwitch(game,source.pointer)&&ServerParent24::Reference(entity,read)==received;
}
struct Filter:CTraceFilter {Game* game;bool enabled;Filter(Game* g,void* p,bool active):CTraceFilter(reinterpret_cast<IHandleEntity*>(p),0),game(g),enabled(active){}bool ShouldHitEntity(IHandleEntity* e,int)override{return e!=m_pPassEnt&&!(enabled&&InvisibleUseBrush(game,e));}};
}
