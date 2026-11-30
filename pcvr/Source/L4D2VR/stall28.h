#pragma once
#include <cstdint>
#include <utility>
// Passive completed-call timings only. No waits, thread, timer, deadline or process control.
namespace Stall28 {
constexpr uint64_t ThresholdUS=100000;
struct Delta {
 static uint64_t Slow(uint64_t before,uint64_t after){return after>=before&&after-before>=ThresholdUS?after-before:0;}
};
template<class Clock,class Sink> struct Scope {
 const char* label;Clock clock;Sink sink;bool enabled;uint64_t begin;
 Scope(const char* label,Clock clock,Sink sink,bool enabled):label(label),clock(clock),sink(sink),enabled(enabled),begin(enabled?clock():0){}
 ~Scope()noexcept{if(enabled)try{if(auto elapsed=Delta::Slow(begin,clock()))sink(label,elapsed);}catch(...){} }
 Scope(const Scope&)=delete;Scope& operator=(const Scope&)=delete;
};
template<class Fn,class Clock,class Sink> decltype(auto) Run(const char* label,Fn&& fn,Clock clock,Sink sink,bool enabled){
 Scope<Clock,Sink> scope(label,clock,sink,enabled);return std::forward<Fn>(fn)();
}
struct Boundary {
 uint64_t end=0;
 template<class Sink>void Begin(uint64_t now,bool enabled,Sink sink){if(enabled&&end)if(auto elapsed=Delta::Slow(end,now))sink("outside-vr-update",elapsed);if(!enabled)end=0;}
 void End(uint64_t now,bool enabled){end=enabled?now:0;}
};
}
