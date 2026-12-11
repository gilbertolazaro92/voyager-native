#pragma once
#include "vestige_room_tick.hpp"
namespace vy::surface {
// Only on staged owner candidates, using the same physical EVA and receipt.
inline bool habitatContext(State&s){
 if(s.roomGate.modal||s.roomChest>=0||s.rescue.phase||!s.rescue.enabled||!s.vital.enabled||s.vital.health<=0||!s.access.free()||!s.habitat||insideVestige(s))return false;
 if(s.habitatVisit){
  int result=habitat165::context(*s.habitatVisit);if(!result)return false;
  if(result==1){s.habitatVisit.reset();s.player.putOnSurface(s.world,wrap(s.habitat->x-56,s.world.width()));s.player.facing=-1;s.vital.fall=s.player.y;s.cameraX=wrap(s.player.x-337,s.world.width());s.cameraY=s.player.y-300;}
  interruptRoom(s);return true;
 }
 if(!habitat165::at(s.world,&*s.habitat,s.player,true))return false;
 s.habitatVisit=habitat165::Visit{};interruptRoom(s);return true;
}
inline void habitatTick(State&s,double dt,double drive,const suit::Capabilities&caps){
 // Like coolInside in the reference: no exterior physics, weather, mining,
 // regeneration, fuel service, combat or environmental damage inside N01.
 s.player.events={};s.thermalContact.in=false;scorch::step(s.thermalMarks,s.surfaceLava,s.player,dt,nullptr);
 habitat165::walk(*s.habitatVisit,caps.walkFactor(),dt,drive);
}
}
