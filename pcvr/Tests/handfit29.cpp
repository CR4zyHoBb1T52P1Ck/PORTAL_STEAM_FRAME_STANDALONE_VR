#include "gunhandfit29.h"
#include "vrmenupaint.h"
#include <cassert>
#include <cstring>
#include <cstdio>
#include <unordered_map>
#include <limits>
std::unordered_map<std::string,std::string> Map(const std::string& text){std::unordered_map<std::string,std::string> m;std::istringstream f(text);std::string line;while(std::getline(f,line)){auto at=line.find('=');if(at!=std::string::npos)m[line.substr(0,at)]=line.substr(at+1);}return m;}
bool equal(const matrix3x4_t&a,const matrix3x4_t&b){return !memcmp(&a,&b,sizeof(a));}
int main(){
 using namespace VrMenu;Settings settings;settings.gunX=-6.5f;settings.gunZ=-12.5f;settings.gunPitch=-10;
 unsigned cases=0;
 for(int i=0;i<720;++i){auto frame=NativeFit::Gun(HandPose::Frame({1,0,0},{0,1,0},{0,0,1},{float(i%13),float(i%7),float(i%11)}),float(i%25),float(i%17),float(i%23));
  for(int logical=0;logical<2;++logical)for(bool mode:{false,true}){auto result=GunHandFit29::Apply(frame,settings,GunHandFit29::PhysicalLeft(logical,mode),52.5f);assert(equal(frame,result));++cases;}}
 assert(GunHandFit29::PhysicalLeft(0,false)&&!GunHandFit29::PhysicalLeft(1,false));assert(!GunHandFit29::PhysicalLeft(0,true)&&GunHandFit29::PhysicalLeft(1,true));
 Settings tuned=settings;tuned.gunLeftForwardCM=.1f;tuned.gunLeftRightCM=-.2f;tuned.gunLeftUpCM=.3f;tuned.gunLeftPitch=1;tuned.gunLeftYaw=-2;tuned.gunLeftRoll=3;
 auto frame=NativeFit::Gun(HandPose::Frame({1,0,0},{0,1,0},{0,0,1},{10,20,30}),10,25,-15);assert(!equal(frame,GunHandFit29::Apply(frame,tuned,true,52.5f)));assert(equal(frame,GunHandFit29::Apply(frame,tuned,false,52.5f)));
 for(int i=0;i<200;++i){int hand=i%2;bool mode=(i/2)%2;auto expected=GunHandFit29::PhysicalLeft(hand,mode);auto result=GunHandFit29::Apply(frame,tuned,expected,52.5f);assert(equal(result,frame)==!expected);++cases;} // repeated handoffs have no profile leakage
 auto saved=Save(tuned,"CustomUnrelated=keep\nGunForwardCM=-6.5\nGunUpCM=-12.5\nGunPitch=-10\n");auto map=Map(saved);assert(map["CustomUnrelated"]=="keep");Settings loaded;Load(loaded,map);assert(loaded.gunX==settings.gunX&&loaded.gunZ==settings.gunZ&&loaded.gunPitch==settings.gunPitch);assert(loaded.gunLeftForwardCM==tuned.gunLeftForwardCM&&loaded.gunLeftPitch==1&&loaded.gunRightForwardCM==0);
 auto rightBefore=GunHandFit29::Apply(frame,loaded,false,52.5f);Settings defaults;for(int i:On(LeftGunFit))Set(loaded,Options()[i],Get(defaults,Options()[i]));assert(GunHandFit29::Select(loaded,true).Neutral());assert(equal(rightBefore,GunHandFit29::Apply(frame,loaded,false,52.5f)));assert(loaded.gunX==-6.5f&&loaded.gunPitch==-10);
 assert(On(LeftGunFit).size()==6&&On(RightGunFit).size()==6);std::unordered_map<std::string,int> keys;
 for(const auto& option:Options())assert(++keys[option.key]==1);
 for(int page=0;page<PageCount;++page){auto rows=Rows(settings,Page(page));assert(rows.size()<=VrGraphics::Rows);assert(Title(Page(page)));++cases;}
 for(auto key:{"GunLeftForwardCM","GunRightForwardCM"}){auto bad=map;bad[key]="nan";Settings s;Load(s,bad);assert(std::isfinite(s.gunLeftForwardCM)&&std::isfinite(s.gunRightForwardCM));}
 tuned.gunLeftYaw=std::numeric_limits<float>::quiet_NaN();assert(equal(frame,GunHandFit29::Apply(frame,tuned,true,52.5f)));
 printf("HandFit29 PASS %u neutral/handoff/menu cases;common/right bitexact;12unique saved keys;per-page reset;invalid guard;physical handedness;all pages bounded.\n",cases);
}
