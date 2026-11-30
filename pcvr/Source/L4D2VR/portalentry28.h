#pragma once
#include <cmath>
namespace PortalEntry28 {
// A native linked-portal trace must prove the actual eye path completely clear.
// Keep hull collision everywhere else and retain exit-side/centre obstructions.
inline bool Retry(bool enabled,bool nativeEnvironment,bool nativeHullTrace,float fraction,bool startSolid,bool allSolid){
 return enabled&&nativeEnvironment&&nativeHullTrace&&std::isfinite(fraction)&&fraction>=0&&fraction<=1&&(startSolid||allSolid||fraction<1);
}
inline bool PreferPoint(bool nativePointTrace,float fraction,bool startSolid,bool allSolid){
 return nativePointTrace&&std::isfinite(fraction)&&fraction==1.f&&!startSolid&&!allSolid;
}
}
