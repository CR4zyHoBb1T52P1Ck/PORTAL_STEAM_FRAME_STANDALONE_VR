#pragma once
#include "stall28.h"
#include <chrono>
namespace Stall28Native {
struct Clock {uint64_t operator()()const{return uint64_t(std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());}};
struct Sink {void operator()(const char* stage,uint64_t us)const{PortalVrLog("Portal stall28 stage=%s elapsedMS=%f thread=%lu passive=1",stage,double(us)/1000,GetCurrentThreadId());}};
struct Scope:Stall28::Scope<Clock,Sink>{Scope(const char* label,bool enabled):Stall28::Scope<Clock,Sink>(label,Clock{},Sink{},enabled){}};
template<class Fn>decltype(auto)Run(const char* label,bool enabled,Fn&& fn){return Stall28::Run(label,std::forward<Fn>(fn),Clock{},Sink{},enabled);}
struct Frame {
 Stall28::Boundary& boundary;bool enabled;Scope total;
 static Stall28::Boundary& State(){static thread_local Stall28::Boundary value;return value;}
 Frame(bool enabled):boundary(State()),enabled(enabled),total("vr-update-total",enabled){boundary.Begin(Clock{}(),enabled,Sink{});}
 ~Frame(){boundary.End(Clock{}(),enabled);}
};
}
