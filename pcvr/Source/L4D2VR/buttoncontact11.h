#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
namespace ButtonContact11 {
inline bool VisibleContact(float squaredDistance,float radius,bool startSolid,bool allSolid,float fraction) {
 return !startSolid&&!allSolid&&std::isfinite(squaredDistance)&&squaredDistance>=0&&std::isfinite(radius)&&radius>0&&radius<16
  &&std::isfinite(fraction)&&fraction>=0&&fraction<1&&squaredDistance<=radius*radius*1.78f;
}
inline bool SameParent(unsigned visual,unsigned parent){return visual!=0xffffffffu&&parent!=0xffffffffu&&visual==parent;}
struct Input {unsigned buttons=0,pressed=0,released=0;};
template<class Reader> bool ReadUsePressed(const void* player,bool qualified,Reader read,bool& known){
 known=false;const auto base=reinterpret_cast<uintptr_t>(player);
 if(!qualified||!player||base>UINTPTR_MAX-0xa8c||!read(base+0xa80,sizeof(Input)))return false;
 Input input;memcpy(&input,reinterpret_cast<const void*>(base+0xa80),sizeof(input));known=true;return (input.pressed&32)!=0;
}
}
