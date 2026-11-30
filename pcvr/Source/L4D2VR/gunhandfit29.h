#pragma once
#include "nativefit.h"
#include "twohandaim.h"
namespace GunHandFit29 {
inline bool PhysicalLeft(int weaponHand,bool leftHanded){return (weaponHand==0)!=leftHanded;}
struct Fit {float forward,right,up,pitch,yaw,roll;bool Neutral()const{return forward==0&&right==0&&up==0&&pitch==0&&yaw==0&&roll==0;}};
inline Fit Select(const VrGraphics::Settings& s,bool left){return left?Fit{s.gunLeftForwardCM,s.gunLeftRightCM,s.gunLeftUpCM,s.gunLeftPitch,s.gunLeftYaw,s.gunLeftRoll}:Fit{s.gunRightForwardCM,s.gunRightRightCM,s.gunRightUpCM,s.gunRightPitch,s.gunRightYaw,s.gunRightRoll};}
inline matrix3x4_t Apply(const matrix3x4_t& frame,const VrGraphics::Settings& settings,bool physicalLeft,float units){
 const auto fit=Select(settings,physicalLeft);if(fit.Neutral())return frame;
 if(!std::isfinite(units)||units<=0||!std::isfinite(fit.forward)||!std::isfinite(fit.right)||!std::isfinite(fit.up)||!std::isfinite(fit.pitch)||!std::isfinite(fit.yaw)||!std::isfinite(fit.roll))return frame;
 const auto position=NativeFit::Offset(TwoHandAim::Position(frame),TwoHandAim::Axis(frame,2),-TwoHandAim::Axis(frame,0),TwoHandAim::Axis(frame,1),fit.forward,fit.right,fit.up,units);
 auto result=NativeFit::Gun(frame,fit.pitch,fit.yaw,fit.roll);for(int r=0;r<3;++r)result[r][3]=position[r];return result;
}
}
