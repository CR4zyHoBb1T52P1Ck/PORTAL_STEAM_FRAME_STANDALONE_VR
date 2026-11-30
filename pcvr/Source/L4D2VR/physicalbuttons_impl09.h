#pragma once
#include "physicalbuttons09.h"
#include "buttonfeel26.h"
#include "recvprops11.h"
#include "buttoncontact11.h"
#include "clientbutton25.h"
// Include from hooks.cpp after its existing anonymous-namespace helpers. Uses
// their qualified original native query and pose scope, never target Use calls.
namespace PhysicalButtonsRuntime09 {
static std::mutex mutex;
static ButtonPress09::Gate gate;
static ButtonPress09::Pulse pulse;
static uint64_t nextSample=0;
static bool queryConsumed=false;
inline bool Allowed() {
    auto* vr=Hooks::m_VR;auto* game=Hooks::m_Game;
    return vr&&game&&vr->m_Graphics.physicalButtons&&vr->InteractionAllowed()
        &&GetTickCount64()>=vr->m_ContactResetUntil&&GetTickCount64()-vr->m_ContactSnapshot<=120
        &&!vr->PortalContactClearance()&&!vr->m_PropHold.attached&&!vr->m_PropHold.use&&!vr->m_PropHold.release
        &&Hooks::hkFindUseEntity.isCreated()&&Hooks::hkEyePosition.isCreated()&&Hooks::hkEyeAngles.isCreated();
}
inline uint32_t Handle(void* entity) {
    const auto fn=SigScanner::GetVirtualFunction(entity,Portal1::VTableIndex::kServerEntity_GetRefEHandle);
    return fn?reinterpret_cast<const uint32_t&(__thiscall*)(void*)>(fn)(entity):0xffffffffu;
}
inline bool RedModel(void* entity) {
    auto* game=Hooks::m_Game;const int index=ServerEntityIndex(entity);
    if(!game||index<=0)return false;
    void* client=game->GetClientEntity(index);
    if(!client||!SigScanner::IsReadable(reinterpret_cast<uintptr_t>(client)+4,4))return false;
    auto* renderable=reinterpret_cast<unsigned char*>(client)+4;
    const auto fn=SigScanner::GetVirtualFunction(renderable,Portal1::VTableIndex::kClientRenderable_GetModel);
    auto* model=fn?reinterpret_cast<model_t*(__thiscall*)(void*)>(fn)(renderable):nullptr;
    auto* info=game->GetModelInfo();const char* name=model&&info?info->GetModelName(model):nullptr;
    return name&&ModelPath::Equal(name,"models/props/switch001.mdl");
}
inline bool RedDoor(void* entity){return ClientButton25::UseDoor(entity);}
inline void* RedParent(void* entity){return ClientButton25::LinkedSwitch(Hooks::m_Game,entity);}
struct SkipPair:CTraceFilter {
 void* exact;void* cap;
 SkipPair(void* player,void* source,void* visual):CTraceFilter(reinterpret_cast<IHandleEntity*>(player),0),exact(source),cap(visual){}
 bool ShouldHitEntity(IHandleEntity* entity,int)override{return entity!=m_pPassEnt&&entity!=exact&&!(RedDoor(entity)&&RedParent(entity)==cap);}
};
inline bool UsePressConsumed(void* player) {
    // Existing Portal1 PlayerUse hook, qualified retail instruction body. The
    // hook patches only the entry; these read-only flag loads at+20 are intact.
    const auto base=Hooks::m_Game?Hooks::m_Game->m_BaseServer:0;
    const unsigned char guard[]={0x8b,0x86,0x88,0x0a,0,0,0x0b,0x86,0x80,0x0a,0,0,0x8b,0x8e,0x84,0x0a,0,0,0x0b,0xc1,0xa8,0x20};
    const bool profile=base&&reinterpret_cast<uintptr_t>(Hooks::hkPlayerUse.pTarget)==base+0x441690
        &&SigScanner::IsReadable(base+0x4416b0,sizeof(guard))&&!memcmp(reinterpret_cast<const void*>(base+0x4416b0),guard,sizeof(guard));
    bool known=false;return ButtonContact11::ReadUsePressed(player,profile,[](uintptr_t p,size_t n){return SigScanner::IsReadable(p,n);},known)&&known;
}
static std::atomic<unsigned> rejects[8]{};
struct SourceAudit {std::atomic<unsigned> stage[8]{};std::atomic<unsigned> queued{},commands{},queries{},retired{};};
static SourceAudit sourceAudit[5];
inline bool Reject(int stage,int source=-1){rejects[stage].fetch_add(1,std::memory_order_relaxed);if(source>=0&&source<5)sourceAudit[source].stage[stage].fetch_add(1,std::memory_order_relaxed);return false;}
struct ContactAudit26 {int stage=-1;float gapCM=-1,radiusCM=0;};
inline bool Candidate(void* player,int source,ButtonPress09::Contact& out,bool recheck=false,ContactAudit26* audit=nullptr) {
    const auto reject=[&](int stage){if(audit)audit->stage=stage;return Reject(stage,source);};
    auto* vr=Hooks::m_VR;auto* game=Hooks::m_Game;
    if(!Allowed()||!player||source<0||source>=5||!vr->m_ContactValid[source]
        ||ServerEntityIndex(player)!=game->GetLocalPlayerIndex())return reject(0);
    if(source<2&&((!vr->m_Weapon.stowed&&source==vr->WeaponHand())
        ||(vr->m_OptionalSupportActive&&source!=vr->WeaponHand())||vr->m_PropHold.hand==source))return reject(1);
    if(source>=2&&(vr->m_Weapon.stowed||!vr->WeaponTracked()))return reject(1);
    auto* engine=game->GetServerEngineTrace();if(!engine)return reject(0);
    Vector eye;const auto* actual=Hooks::hkEyePosition.fOriginal(player,&eye);if(!actual)return reject(0);eye=*actual;
    const auto& eyeAngles=Hooks::hkEyeAngles.fOriginal(player);
    const auto end=PortalPose::Position(PortalPose::WorldHand(vr->m_ContactRelative[source],eye,eyeAngles));auto direction=end-eye;
    if(!TwoHandAim::Finite(end)||direction.LengthSqr()>vr->m_VRScale*vr->m_VRScale*2.25f||!TwoHandAim::Unit(direction))return reject(0);
    const float cm=ButtonFeel26::RadiusCM(source<2?vr->m_Graphics.contactRadiusCM:vr->m_Graphics.gunContactRadiusCM,source>=2,recheck);
    const float radius=vr->m_VRScale*cm/100;
    if(!std::isfinite(radius)||radius<=0)return reject(0);
    if(audit)audit->radiusCM=cm;
    Ray_t ray;ray.Init(eye,end+direction*radius);CGameTrace physical{};physical.fraction=1;
    CTraceFilterSkipEntity filter(reinterpret_cast<IHandleEntity*>(player),0);engine->TraceRay(ray,0x0601400b,&filter,&physical);
    if(!physical.m_pEnt)return reject(2);
    void* expected=nullptr;void* visual=nullptr;
    if(RedDoor(physical.m_pEnt)) {
        expected=physical.m_pEnt;visual=RedParent(expected);if(!visual)return reject(3);
        // Ignore ONLY this identity-qualified Use brush. Its padding is not a
        // physical button surface. Walls/other doors/props remain in the trace.
        SkipPair pairFilter(player,expected,visual);physical={};physical.fraction=1;
        engine->TraceRay(ray,ServerParent24::SolidContactMask,&pairFilter,&physical);
        if(physical.m_pEnt!=visual)return reject(4);
    } else if(RedModel(physical.m_pEnt))visual=physical.m_pEnt;
    else return reject(2);
    if(audit&&TwoHandAim::Finite(physical.endpos))audit->gapCM=sqrtf((physical.endpos-end).LengthSqr())*100/vr->m_VRScale;
    if(!TwoHandAim::Finite(physical.endpos)||!ButtonContact11::VisibleContact((physical.endpos-end).LengthSqr(),radius,physical.startsolid,physical.allsolid,physical.fraction))return reject(4);
    // Keep the REAL eye origin: native reach, usability, visibility and portal
    // checks choose the trigger. Only its query direction aims at the touch.
    PickupQueryPose query{player};query.origin=eye;QAngle::VectorAngles(direction,{0,0,1},query.angles);
    void* usable=nullptr;{ScopedPickupQuery scope(query);usable=Hooks::hkFindUseEntity.fOriginal(player);}
    if(!usable||!RedDoor(usable))return reject(5);
    void* parent=RedParent(usable);if(parent!=visual||!ButtonContact11::SameParent(Handle(visual),Handle(parent)))return reject(6);
    const unsigned handle=Handle(usable);if(handle==0xffffffffu)return reject(6);
    if(audit)audit->stage=7;rejects[7].fetch_add(1,std::memory_order_relaxed);sourceAudit[source].stage[7].fetch_add(1,std::memory_order_relaxed);out={usable,handle,source,true,true,true,true,visual,Handle(visual)};return out.Valid();
}
inline void Reset() {
    std::lock_guard<std::mutex> lock(mutex);gate.Reset();pulse.Reset();nextSample=0;queryConsumed=false;
}
inline void Sample(void* player) {
    if(!Hooks::m_Game||ServerEntityIndex(player)!=Hooks::m_Game->GetLocalPlayerIndex())return;
    const auto now=GetTickCount64();const bool allowed=Allowed()
        &&!Hooks::m_VR->PressedDigitalAction(Hooks::m_VR->m_ActionUse);
    if(!allowed){Reset();return;}
    {std::lock_guard<std::mutex> lock(mutex);if(now<nextSample)return;nextSample=now+ButtonFeel26::SampleMS;}
    ButtonPress09::Contact contacts[5];ContactAudit26 audit[5];
    for(int i=0;i<5;++i)Candidate(player,i,contacts[i],false,&audit[i]);
    std::lock_guard<std::mutex> lock(mutex);
    const auto request=gate.Step(double(now)/1000,true,contacts,5,ButtonFeel26::DwellSeconds);
    static uint64_t nextDiagnostic=0;
    if(Hooks::m_VR->m_Graphics.frameTimingLog&&now>=nextDiagnostic){nextDiagnostic=now+2000;
        PortalVrLog("Button26 probes gate=%u held=%u noSwitch=%u parent=%u contact=%u native=%u mismatch=%u qualified=%u request=%d",
          rejects[0].load(),rejects[1].load(),rejects[2].load(),rejects[3].load(),rejects[4].load(),rejects[5].load(),rejects[6].load(),rejects[7].load(),bool(request));
        for(int i=0;i<5;++i){auto& a=sourceAudit[i];PortalVrLog("Button26 source=%d gate=%u held=%u noSwitch=%u link=%u contact=%u native=%u mismatch=%u qualified=%u queued=%u commands=%u queries=%u retired=%u",i,a.stage[0].load(),a.stage[1].load(),a.stage[2].load(),a.stage[3].load(),a.stage[4].load(),a.stage[5].load(),a.stage[6].load(),a.stage[7].load(),a.queued.load(),a.commands.load(),a.queries.load(),a.retired.load());}
    }

    if(request&&pulse.Queue(request,double(now)/1000)){const auto n=++sourceAudit[request.source].queued;if(n<=32)PortalVrLog("Button26 queued source=%d native=0x%x cap=0x%x gapCM=%f radiusCM=%f dwellMS=%f",request.source,request.handle,request.groupHandle,audit[request.source].gapCM,audit[request.source].radiusCM,ButtonFeel26::DwellSeconds*1000);}
}
inline bool Command(bool manualUse) {
    const auto now=double(GetTickCount64())/1000;
    std::lock_guard<std::mutex> lock(mutex);const bool issued=pulse.Command(now,Allowed(),manualUse);if(issued&&pulse.active){const auto n=++sourceAudit[pulse.active.source].commands;if(n<=32)PortalVrLog("Button26 native input source=%d handle=0x%x",pulse.active.source,pulse.active.handle);}return issued;
}
inline bool Query(void* player,void*& target) {
    ButtonPress09::Request request;bool hasActive=false;
    {std::lock_guard<std::mutex> lock(mutex);hasActive=bool(pulse.active);request=pulse.Query(double(GetTickCount64())/1000);if(hasActive)queryConsumed=true;}
    if(!hasActive)return false;target=nullptr;
    // An expired injected command must fail closed, never fall through to the
    // ordinary gun-ray selection where it could pick up an unrelated prop.
    if(!request)return true;
    ButtonPress09::Contact candidate;ContactAudit26 audit;
    if(!Candidate(player,request.source,candidate,true,&audit)){static unsigned lost[5]{};if(lost[request.source]++<32)PortalVrLog("Button26 query rejected source=%d stage=%d gapCM=%f radiusCM=%f",request.source,audit.stage,audit.gapCM,audit.radiusCM);return true;}
    const bool sourceCurrent=s_PropBinding.Entity(request.handle)==request.entity;
    const bool groupCurrent=!request.group||(s_PropBinding.Entity(request.groupHandle)==request.group
        &&Handle(request.group)==request.groupHandle);
    if(!ButtonPress09::Selection(request,candidate,sourceCurrent,groupCurrent)){PortalVrLog("Button26 query identity rejected source=%d sourceCurrent=%d groupCurrent=%d",request.source,sourceCurrent,groupCurrent);return true;}
    if(request.group&&RedParent(request.entity)!=request.group)return true;
    target=candidate.entity;++sourceAudit[request.source].queries;
    Hooks::m_VR->WeaponHaptic(request.source<2?request.source:Hooks::m_VR->WeaponHand(),.45f,Hooks::m_VR->m_Graphics.contactHaptics);
    PortalVrLog("Physical red button native query verified entity=%p handle=0x%x source=%d queued=0x%x cap=0x%x gapCM=%f radiusCM=%f",target,candidate.handle,request.source,request.handle,request.groupHandle,audit.gapCM,audit.radiusCM);
    return true;
}
inline void Completed(void* player) {
    if(!Hooks::m_Game||ServerEntityIndex(player)!=Hooks::m_Game->GetLocalPlayerIndex())return;
    std::lock_guard<std::mutex> lock(mutex);
    // Server ticks can precede arrival of the newly issued client command.
    // Retire only after this exact guarded native selection consumed it.
    if(queryConsumed||(pulse.active&&UsePressConsumed(player))){if(pulse.active)++sourceAudit[pulse.active.source].retired;pulse.Completed();queryConsumed=false;}
}
}
