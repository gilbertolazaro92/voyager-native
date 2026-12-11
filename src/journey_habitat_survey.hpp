#pragma once
#include "journey.hpp"
#include "habitat_survey.hpp"
namespace vy::expedition {
//164 Transient replanteo; remains consultative without a selected free EVA kit.
// Only the owner can found. Neither a preview nor a selection reserves stock.
struct JourneyHabitatSurvey {
 bool open=false,confirm=false;int slot=-1;double offset=0;
 static bool available(const Journey&j){
  if(!j.surfaceActive()||!j.modal().empty())return false;
  auto v=j.surface();return v.access().free()&&v.passenger().onGround&&!v.recovery().phase&&v.vital().health>0&&!(v.rooms()&&v.rooms()->inside)&&std::abs(v.passenger().y-actorSurface(v.world(),v.passenger().x-v.passenger().w/2,v.passenger().x+v.passenger().w/2))<=2;
 }
 void close()noexcept{open=false;offset=0;slot=-1;confirm=false;}
 bool show(const Journey&j,double width=674){if(!available(j)){close();return false;}slot=-1;confirm=false;offset=j.surface().passenger().facing*std::min(93.,habitat163::range(width));open=true;return true;}
 void move(double delta,double width=674){if(open&&delta!=0){confirm=false;offset=habitat163::offset(offset,delta,width);}}
 static habitat163::Snapshot snapshot(const GroundSurfaceView&v){
  habitat163::Snapshot s{v.world()};const auto&p=v.passenger();s.playerX=p.x;s.playerY=p.y;s.playerWidth=p.w;s.shipX=v.access().x;s.free=v.access().free();s.onGround=p.onGround;
  s.hab=bool(v.habitat());
  for(const auto&t:v.vegetation().nativeTrees)if(!t.cut)s.trees.push_back(t.x);
  for(const auto&t:v.vegetation().nativePlants)if(!t.cut)s.plants.push_back(t.x);
  if(v.encounter().post)s.post=v.encounter().post->base;
  if(v.ruins())for(const auto&r:v.ruins()->sites)s.reserved.push_back({r.x,r.kind=="lab"?61.:40.});
  if(v.iolite())for(const auto&q:v.iolite()->veins)if(v.world().at(q.tx,q.ty)==14)s.veins.push_back(q.x);
  return s; // No fieldLayout generation or reservations for absent Web entities.
 }
 habitat163::Plan project(const Journey&j)const{if(!open||!available(j))throw std::runtime_error("Survey is not available");auto v=j.surface();return habitat163::footprint(snapshot(v),v.passenger().x+offset);}
 static std::pair<int,int>kits(const Journey&j){int free=0,protectedN=0;for(const auto&a:j.evaStock().slots)if(a&&a.id==5)(a.favorite?protectedN:free)+=a.n;return {free,protectedN};}
 template<class R>void draw(const Journey&j,double cx,double cy,R rect)const{
  if(!open||!available(j))return;auto p=project(j);double x=std::floor(wrapDelta(cx,p.x,j.surface().world().width())+.5),y=std::floor(p.y-cy+.5);uint32_t c=p.why.empty()?0xa6f6d2dd:0xff956edd;
  auto r=[&](double a,double b,double w,double h,uint32_t color){rect(x+a,y+b,w,h,color);};
  // Deliberately a blueprint, not a built/collidable habitat. Feet, entrance and
  // extent use the original footprint; no terrain or liquid is edited.
  r(-64,-46,119,1,c);r(-64,-46,1,46,c);r(54,-46,1,46,c);r(-64,-1,119,1,c);
  for(int k:{-1,1}){r(k*52-(k==1?8:0),-50,8,1,c);r(k*52,-50,1,7,c);}
  for(size_t i=0;i<habitat163::FEET.size();++i){int d=habitat163::FEET[i];double h=p.feet[i]-p.y;r(d-1,0,2,std::max(1.,h),c);r(d-5,h,11,2,c);}
  double h=p.door-p.y;r(-61,h-11,11,1,c);r(-56,h-11,1,6,c);r(-58,h-5,5,1,c);
 }
};
}
