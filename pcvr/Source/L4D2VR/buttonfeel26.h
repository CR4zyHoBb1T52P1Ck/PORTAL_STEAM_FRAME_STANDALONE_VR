#pragma once
#include <cmath>
#include <algorithm>
// Button-only acquisition tolerance. Never used by world collision/physics.
namespace ButtonFeel26 {
constexpr unsigned SampleMS=10;
constexpr double DwellSeconds=0;
constexpr float AcquisitionCM=1.f,RecheckCM=.5f;
inline float RadiusCM(float saved,bool gun,bool recheck){
 if(!std::isfinite(saved))return 0;
 return std::clamp(saved,1.f,gun?9.f:6.f)+AcquisitionCM+(recheck?RecheckCM:0.f);
}
}
