#include "../src/journey_suit_art.hpp"
#include <iostream>
using namespace vy;using Suit125=expedition::JourneySuitArt;
static int checks=0;static void ck(bool ok,const char*why){++checks;if(!ok)throw std::runtime_error(why);}
#include "suit125_fixture.hpp"
static std::string bytes125(const water::Flow&f){std::ostringstream o;water::write(o,f);water::writeFrost(o,f);return o.str();}
using Commands125=std::vector<std::tuple<int,int,int,int,std::string,double>>;
static void suite125(){
 Scene125 s;auto oldTiles=s.w.tiles,oldOriginal=s.w.original;auto beforeWater=bytes125(s.water),beforeLava=bytes125(s.lava);int changed=0,fire=0;
 for(int dir:{-1,1})for(double scale:{.616,.8,1.})for(int mode=0;mode<6;++mode){
  eva::Pose pose;pose.time=2.31;pose.phase=3.2;pose.direction=dir;pose.lamp=1;pose.tool=.3;pose.walk=mode==1;pose.crouch=mode==2;pose.fly=mode==3;pose.thrust=mode==3?.8:0;pose.swim=mode==4;pose.stroke=.7;pose.air=mode==5;
  for(int type=0;type<3;++type){
   scorch::Marks marks;for(int i=0;i<14;++i)marks.p[i]=type==0?0:type==1?.9:scorch::SOOT;auto old=marks;
   double x=337.3,y=300.6;auto got=Suit125::body(pose,marks,x,y,scale,nullptr,nullptr,0,0);auto expected=eva::scaled(pose,scale);if(marks.any())scorch::paint(expected,pose,marks,x-jr(x-42*scale),y-jr(y-73*scale),scale);
   ck(got.image.data==expected.data&&got.left==jr(x-42*scale)&&got.top==jr(y-73*scale),"125 exact native scaled EVA + soot/ember layers and fractional rounded origin");
   auto clean=eva::scaled(pose,scale);ck(got.image.w==clean.w&&got.image.h==clean.h,"125 bounded native raster dimensions");if(type)changed+=got.image.data!=clean.data;
   for(size_t i=3;i<clean.data.size();i+=4)if(clean.data[i]!=got.image.data[i])throw std::runtime_error("125 scorch cannot alter alpha/silhouette");ck(marks==old,"125 scorch paint leaves owner marks unchanged");
  }
  Player a;a.x=30*16+8;a.y=638;scorch::View view{s.w,s.water,s.lava,a,true,false};Commands125 actual,expected;
  auto out=[&](int x,int y,int w,int h,const char*c,double alpha){actual.emplace_back(x,y,w,h,c,alpha);};
  Suit125::flames(view,pose,337.3,300.6,scale,out);scorch::flames(view,pose,eva::plates(pose,scale),337.3,300.6,scale,[&](int x,int y,int w,int h,const char*c,double alpha){expected.emplace_back(x,y,w,h,c,alpha);});
  ck(actual==expected,"125 flames native roots/rig and air/liquid clipping exact");fire+=!actual.empty();
  actual.clear();view.aboard=true;Suit125::flames(view,pose,337,300,scale,out);ck(actual.empty(),"125 no flame aboard");view.aboard=false;view.in=false;Suit125::flames(view,pose,337,300,scale,out);ck(actual.empty(),"125 no residual flame after contact ends");
  view.in=true;pose.time=1e12;actual.clear();expected.clear();Suit125::flames(view,pose,337,300,scale,out);scorch::flames(view,pose,eva::plates(pose,scale),337,300,scale,[&](int x,int y,int w,int h,const char*c,double a){expected.emplace_back(x,y,w,h,c,a);},true);ck(actual==expected,"125 long valid save time uses native reduced flame without int overflow");
 }
 ck(changed>50&&fire>20,"125 representative soot/ember and submerged flame cases exercised");
 for(int dir:{-1,1})for(int kind=0;kind<4;++kind){
  Raster r(30,12);for(size_t i=0;i<r.data.size();i+=4){r.data[i]=100;r.data[i+1]=120;r.data[i+2]=140;r.data[i+3]=(i/4)%3?255:0;}auto dry=r;
  water::Flow wet(s.w),hot(s.w);hot.lava=true;for(int y=0;y<4;++y)for(int x=0;x<64;++x){if(kind==1||kind==3)wet.put(y*64+x,16);if(kind==2)hot.put(y*64+x,16);if(kind==3)wet.frost.locked.insert(y*64+x);}
  Suit125::tint(r,&wet,&hot,dir==1?-5:25,20,0,0,dir);
  for(size_t i=0;i<r.data.size();i+=4){bool opaque=dry.data[i+3]!=0;int rgb[3]={100,120,140};if(opaque&&kind==1){rgb[0]=69;rgb[1]=122;rgb[2]=174;}if(opaque&&kind==2){rgb[0]=178;rgb[1]=104;rgb[2]=73;}for(int k=0;k<3;++k)if(r.data[i+k]!=rgb[k])throw std::runtime_error("125 tint uniform liquid sample including world seam and frozen water");ck(r.data[i+3]==dry.data[i+3],"125 medium tint preserves every alpha byte including transparent background");}
 }
 ck(bytes125(s.water)==beforeWater&&bytes125(s.lava)==beforeLava&&s.w.tiles==oldTiles&&s.w.original==oldOriginal,"125 render never advances flows/frost/terrain");
 int rejected=0;eva::Pose pose;scorch::Marks marks;for(double scale:{0.,-1.,1.01,std::numeric_limits<double>::quiet_NaN()})try{Suit125::body(pose,marks,0,0,scale,nullptr,nullptr,0,0);}catch(const std::runtime_error&){++rejected;}marks.p[0]=3;try{Suit125::body(pose,marks,0,0,.8,nullptr,nullptr,0,0);}catch(const std::runtime_error&){++rejected;}Raster r(1,1);water::Flow broken;try{Suit125::tint(r,&broken,nullptr,0,0,0,0);}catch(const std::runtime_error&){++rejected;}ck(rejected==6,"125 reject invalid placement/scale/marks/liquids without changing valid source state");
}
int main(){try{suite125();std::cout<<"SUIT125_CPU_PASS checks="<<checks<<" NATIVE_RASTER_FLAME_DIFFERENTIAL_READONLY=1\n";return 0;}catch(const std::exception&e){std::cerr<<"SUIT125_CPU_FAIL "<<e.what()<<'\n';return 1;}}
