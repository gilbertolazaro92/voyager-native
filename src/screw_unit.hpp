#pragma once
#include "catalog_json.hpp"
// ScrewUnit field_combat.js1.6.11, independent from historical fixed-cap combat::Unit.
// No projectile, damage, World, render or App input mapping in this state machine.
namespace vy::yard {class SessionArchive;class Session;}
namespace vy::screw {
using J=catalog::J;
inline int shotLimit(const J&n){return n.type==J::Number&&std::isfinite(n.number)&&std::floor(n.number)==n.number?int(std::clamp(n.number,8.,64.)):8;}
inline double bounded(const J&n,double hi){return n.type==J::Number&&std::isfinite(n.number)?std::clamp(n.number,0.,hi):0;}
class Unit {
 friend class ::vy::yard::SessionArchive;
 friend class ::vy::yard::Session; //110 private exact current-surface bridge, no public resource import
 bool fire_=false,waitRelease_=true;int cap_=8;
 double heat_=0,lock_=0,delay_=0,angle_=0,flash_=0;
public:
 explicit Unit(const J&data={},const J&limit={}):fire_(data.get(u"mode").is("fuego")),cap_(shotLimit(limit)),lock_(bounded(data.get(u"lock"),2)),delay_(bounded(data.get(u"delay"),.18)){
  heat_=lock_?cap_:bounded(data.get(u"heat"),cap_);if(!lock_&&heat_==cap_)lock_=2;
 }
 int cap()const{return cap_;}double heat()const{return heat_;}double lock()const{return lock_;}double delay()const{return delay_;}double flash()const{return flash_;}double angle()const{return angle_;}bool waitRelease()const{return waitRelease_;}bool fire()const{return fire_;}
 J save()const{auto j=catalog::object();catalog::put(j,"v",catalog::json(1));catalog::put(j,"mode",catalog::json(fire_?"fuego":"broca"));catalog::put(j,"heat",catalog::json(heat_));catalog::put(j,"lock",catalog::json(lock_));catalog::put(j,"delay",catalog::json(delay_));return j;}
 double appearance()const{return lock_>0?8:std::min(7.99,heat_*8/cap_);}
 int bars()const{double filled=std::ceil((lock_?cap_*lock_/2:heat_)-1e-8);return int(std::max(0.,std::min(double(lock_?cap_:cap_-1),filled)));}
 int fit(const J&n){cap_=shotLimit(n);heat_=std::min(heat_,double(cap_));return cap_;}
 void interrupt(){waitRelease_=true;flash_=0;}
 void toggle(){fire_=!fire_;interrupt();}
 // forceFortressWeapon (fort_inside.js 1.8.4): fuerza el modo FUEGO; solo interrumpe
 // si cambia el modo y devuelve si cambió. (El padAim del JS vive en la memoria de
 // puntería del host y lo resetea el futuro call-site de interior, no esta unidad.)
 bool forceFire(){bool changed=!fire_;if(changed){fire_=true;interrupt();}return changed;}
 // External controller acknowledgement. Original step() does not clear waitRelease itself.
 void release(){waitRelease_=false;}
 bool step(double dt,bool held){
  if(!std::isfinite(dt)||dt<0||dt>3600)throw std::runtime_error("Invalid screw tick");
  flash_=std::max(0.,flash_-dt);delay_=std::max(0.,delay_-dt);
  if(lock_>0){lock_=std::max(0.,lock_-dt);if(lock_>1e-8)return false;lock_=heat_=0;}
  if(!held||!fire_){heat_=std::max(0.,heat_-dt*3.2);return false;}
  if(waitRelease_||delay_>1e-8)return false;
  flash_=.065;delay_=.18;heat_=std::min(double(cap_),heat_+1);if(heat_>=cap_-1e-8){heat_=cap_;lock_=2;}return true;
 }
};
} // namespace vy::screw
