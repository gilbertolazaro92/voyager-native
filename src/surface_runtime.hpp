#pragma once
#include "selene_record.hpp"
#include "habitat_record.hpp"
#include "ship_access.hpp"
#include "vegetation_tool.hpp"
#include "harvest.hpp"
#include "thermoxite.hpp"
#include "iolite_surface.hpp"
#include "vesperite.hpp"
#include "vestige_surface.hpp"
#include "lava.hpp"
#include "scorch.hpp"
#include "combat.hpp"
#include "tool_art.hpp"
#include "sail.hpp"
#include "cultivation.hpp"

//097 Synchronous borrowed views of the EXISTING surface owner's state. No SDL,
// IO, second inventory, restore/import privilege, or ownership beyond a call.
// App consumes this kernel now. A future complete Journey surface owner must
// stage its own full frame/resources before using it; this is NOT that owner.
namespace vy::surface {
inline void tick(double dt,bool zero=false){
 if(!std::isfinite(dt)||dt<0||(!zero&&dt==0)||dt>1)throw std::runtime_error("Invalid surface runtime tick");
}
inline void axis(double value){if(!std::isfinite(value)||std::abs(value)>1)throw std::runtime_error("Invalid surface runtime axis");}
struct Body {
 World&world;ship::Access&access;ship::Passenger&player;
 water::Flow&water;water::Flow&lava;lava::Contact&contact;scorch::Marks&marks;
 recovery::State&rescue;recovery::Vital&vital;combat::Field&combat;Inventory&bag;
 const std::vector<float>&crust;
 suit::Capabilities capabilities{}; // derived from actual workshop owner, base by default
 recovery::Context context()const{return {world,water,crust,ship::foot(world,access.x),ship::footY(world,access.x),player.h,&lava};}
};
inline IceBreak iceBreaker(World&w,water::Flow&flow){
 return [wp=&w,fp=&flow](double x,double y,double width,double apex){
  bool broke=fp->frost.breakUnder(*fp,*wp,x,y,width,apex);if(broke)fp->frost.sync(*fp,*wp);return broke;
 };
}
inline void service(Body b,double dt){
 tick(dt);if(b.combat.enabled)b.combat.shield.service(dt,b.capabilities);
 if(b.vital.grace>0)b.vital.grace=std::max(0.,b.vital.grace-dt);
}
// Ground-access movement only; Flight retains its separate physical owner.
inline void move(Body b,double dt,double drive,bool jump,double thrust,double swimAxis){
 tick(dt);axis(drive);axis(thrust);axis(swimAxis);
 auto&w=b.world;auto&a=b.access;auto&p=b.player;
 if(!a.free())a.step(w,p,dt,water::sampleLiquids(w,b.water,b.lava,p,a.aboard()),iceBreaker(w,b.water),b.capabilities);
 else{
  p.step(w,dt,drive,jump,thrust,std::nullopt,water::sampleLiquids(w,b.water,b.lava,p),swimAxis,p.fallStartY,iceBreaker(w,b.water),b.capabilities);
  a.clock+=dt;a.elapsed+=dt;a.y=ship::floor(w,a.x);a.fuel=std::min(100.,a.fuel+20*dt);
  if(p.onGround)p.fallStartY=p.y;
 }
}
struct ToolView {
 World&world;Player&player;Inventory&bag;
 std::vector<generation::Tree>&trees;std::vector<generation::Plant>&plants;
 const std::vector<bool>&forest;botany::Library&library;Rng&random;
 drill::Run&drill;ecology::Tool&flora;water::Flow&water;water::Flow&lava;
 const heat::Record&heat;const std::optional<io::Record>&iolite;const vesper::Record*geodes=nullptr;const ruins::Record*ruins=nullptr;const habitat164::Record*habitat=nullptr;const beacon198::Record*beacon=nullptr;const std::vector<float>*crust=nullptr;const selene201::Record*selene=nullptr;
};
struct ToolInput {double dt=0;bool held=false,pointer=false;double x=0,y=0,drive=0;bool pad=false,free=true;bool tap=false;};
struct ToolResult {
 bool floraOwned=false,firing=false,backpackFull=false;
 std::optional<ecology::Target>harvest;ecology::Loot loot;
 std::optional<drill::Target>excavated;int tile=0;
 //242 Aditivo (audio): progreso y pan del rayo 1.8.1 (bed drillBeam); nunca serializado.
 double progress=0,pan=0;
};
// Original App ordering of ALL mechanical edits is retained. Host feedback and
// derived renderer invalidation follow the returned facts, never drive stock.
// This in-place kernel does not promise rollback of allocation failures mid-frame.
// The yield function is the owner's existing immutable recipe, not UI input.
template<class Yield>ToolResult tool(ToolView v,const ToolInput&i,Yield yield,double miningFactor=1){
 tick(i.dt,true);axis(i.drive);
 if(!std::isfinite(i.x)||!std::isfinite(i.y)||std::abs(i.x)>1e9||std::abs(i.y)>1e9)throw std::runtime_error("Invalid surface tool aim");
 ToolResult out;auto&w=v.world;auto&p=v.player;auto&d=v.drill;auto&f=v.flora;
 if(!i.free){d.reset();f.reset();return out;}
 if(!i.held)d.clear();
 //276 toolTapPressed sin puntero (scene_game 1.8.4): tala/recoge instantáneo
 //por alcance (árbol primero, árbol de 20 como chopTree); si cosecha, el
 //gesto no encadena al picado (drillRun stopped). Sin objetivo: flujo normal.
 if(i.tap&&!i.pointer){
  f.reset();
  std::optional<ecology::Target>denied;ecology::Loot deniedLoot;
  auto tryHarvest=[&](const std::optional<ecology::Target>&t)->bool{
   if(!t)return false;
   auto loot=t->tree?ecology::chop(v.trees.at(t->index),v.bag,p.onGround,v.random):ecology::collect(v.plants.at(t->index),v.bag);
   if(loot.changed){out.floraOwned=true;out.harvest=t;out.loot=loot;d.stopped=true;return true;}
   if(!denied){denied=t;deniedLoot=loot;}
   return false;
  };
  bool done=tryHarvest(f.treeInReach(v.trees,w.width(),p.x,20));
  if(!done)done=tryHarvest(f.plantInReach(v.plants,w.width(),p.x,20));
  if(done)return out;
  if(denied){out.floraOwned=true;out.harvest=denied;out.loot=deniedLoot;return out;}
 }
 auto facet=v.geodes?(i.pointer?vesper::facet(w,*v.geodes,i.x,i.y):vesper::facet(w,*v.geodes,p.x+p.facing*13,p.y-3)):std::optional<drill::Target>{};
 if(!i.pointer&&!facet&&v.geodes)facet=vesper::facet(w,*v.geodes,p.x,p.y-2);
 if(v.selene){auto q=i.pointer?selene201::facet(w,*v.selene,i.x,i.y):selene201::facet(w,*v.selene,p.x+p.facing*13,p.y-3);if(!i.pointer&&!q)q=selene201::facet(w,*v.selene,p.x,p.y-2);if(q)facet=q;}
 if(!facet)facet=i.pointer?heat::facet(w,v.heat,i.x,i.y):heat::facet(w,v.heat,p.x+p.facing*13,p.y-3);
 if(!i.pointer&&!facet)facet=heat::facet(w,v.heat,p.x,p.y-2);
 if(!facet&&v.iolite){facet=i.pointer?io::facet(w,*v.iolite,i.x,i.y):io::facet(w,*v.iolite,p.x+p.facing*13,p.y-3);if(!i.pointer&&!facet)facet=io::facet(w,*v.iolite,p.x,p.y-2);}
 if(v.ruins||v.habitat||v.beacon){auto goal=d.target?d.target:facet?facet:i.pointer?drill::point(w,i.x,i.y):drill::pick(w,p.x,p.y,p.facing);
  if(goal&&((v.ruins&&ruins::fixed(w,*v.ruins,goal->x,goal->y))||habitat164::buriedFoot(w,v.habitat,goal->x,goal->y)||(v.beacon&&v.crust&&beacon198::foot(w,v.beacon,goal->x,goal->y,*v.crust)))){d.clear();d.stopped=i.held;f.reset();return out;}}
 if(facet)f.reset();
 out.floraOwned=!facet&&f.step(w,v.trees,v.plants,v.forest,v.library,p,i.dt,i.held,i.pointer,i.x,i.y,i.drive,!d.target&&!d.last&&!d.stopped,d.swing);
 if(out.floraOwned){
  d.clear();out.firing=f.firing;out.progress=f.firing?f.progress:0; // 1.8.1: bed sigue el progreso (trees/plantas también)
  if(f.completed){out.harvest=f.completed;const auto&t=*out.harvest;
   out.loot=t.tree?ecology::chop(v.trees.at(t.index),v.bag,p.onGround,v.random):ecology::collect(v.plants.at(t.index),v.bag);
  }
 }else{
  auto result=d.step(w,p,i.dt,i.held,i.pointer,i.x,i.y,i.drive,[&](int x,int y,int tile){return (!v.ruins||!ruins::fixed(w,*v.ruins,x,y))&&!habitat164::buriedFoot(w,v.habitat,x,y)&&(!v.beacon||!v.crust||!beacon198::foot(w,v.beacon,x,y,*v.crust))&&v.bag.room(minedItem(tile))>=yield(tile);},i.pad,facet,miningFactor);
  out.firing=d.firing;out.progress=d.firing?d.progress:0;
  if(out.firing&&d.target){double dx=wrapDelta(p.x,(double(d.target->x)+.5)*16,w.width());out.pan=clamp(dx/70,-.45,.45);}
  if(result){
   // 1.8.2 · El premio del tile y el botín de la flora que perderá su apoyo
   // se reservan como un único lote antes de excavar; si no cabe, no se
   // rompe nada (romperTileLocal de la version original).
   auto plan=ecology::floraPlan(w,v.trees,v.plants,result->x,result->y,&v.flora.treeIndex207,&v.flora.plantIndex207);
   int units=yield(result->tile);
   out.tile=mineToInventory(w,v.bag,*result,units,plan.drops);
   if(!out.tile){d.stopped=true;out.backpackFull=true;return out;}
   v.water.frost.terrain(v.water,w,wrapi(result->x,w.cols),result->y);
   water::openedLiquids(w,v.water,v.lava,result->y*w.cols+wrapi(result->x,w.cols));v.water.frost.sync(v.water,w);
   // La flora que pierde su apoyo se entrega en silencio (reportado sólo por
   // el saco, como en 1.8.1); el lote ya fue reservado y añadido por el
   // llamador (mina + flora) vía mineToInventory.
   ecology::undermine(w,v.trees,v.plants,v.bag,result->x,result->y,nullptr,nullptr,&plan,true);
   out.excavated=result;
  }
 }
 return out;
}
inline bool thermal(Body b,double dt,double swing,Medium* outMedium=nullptr){
 tick(dt);if(!std::isfinite(swing)||swing<0||swing>1)throw std::runtime_error("Invalid surface tool pose");
 water::stepLiquids(b.world,b.water,b.lava);b.water.frost.step(b.water,b.world,&b.player,b.access.aboard());b.water.frost.sync(b.water,b.world);
 auto medium=water::sampleLiquids(b.world,b.water,b.lava,b.player,b.access.aboard());
 bool entry=b.contact.step(b.vital,medium,dt,b.access.aboard());
 auto pose=scorch::pose(b.player,medium,b.access.free()?swing:0);auto rig=eva::plates(pose,.8*b.player.evaScale);
 scorch::step(b.marks,b.lava,b.player,dt,medium.hot?&rig:nullptr,b.access.aboard());
 if(outMedium)*outMedium=medium;
 return entry;
}
//098 Same current profile drives the real App weapon path, not a parallel tool.
inline bool weapon(Body b,double dt,bool held){tick(dt,true);return b.combat.unit.step(dt,held,b.capabilities);}
struct VitalsResult {int fallDamage=0;bool sealed=false;};
// Call AFTER encounter simulation, just as in the existing App. AI/fire, weather,
// ecology clocks and feedback keep their original explicit positions in its tick.
inline VitalsResult finishVitals(Body b,double dt){
 tick(dt);VitalsResult out;
 if(b.vital.enabled){
  if(b.player.events.fallReset)b.vital.fall=b.player.events.fallY;
  if(b.player.events.land){out.fallDamage=b.vital.hit(std::max(0.,b.player.y-b.vital.fall));if(out.fallDamage&&b.combat.enabled&&!b.vital.grace)b.combat.shield.delay=4;}
  if(b.player.onGround)b.vital.fall=b.player.y;
  if(b.vital.health<=0&&!b.access.aboard()&&recovery::seal(b.rescue,b.bag,b.context(),b.player)){b.combat.clear();b.combat.interrupt();out.sealed=true;}
 }
 recovery::maintain(b.rescue,b.context(),dt);return out;
}
struct RescueResult {bool restored=false,ready=false;};
//098 Restore maxima from the SAME derived profile as stride/shield/tool.
// Journey EVA remains disabled pending its complete terrain/resource/archive owner.
inline RescueResult rescue(Body b,double dt){
 tick(dt);if(b.rescue.phase!=1&&b.rescue.phase!=2)throw std::runtime_error("No active surface rescue");
 RescueResult out;auto&s=b.rescue;auto&a=b.access;auto&p=b.player;
 s.time+=dt;
 if(s.phase==1&&s.time+1e-9>=1.3){auto c=b.context();double x=wrap(c.doorX-12,b.world.width()),y=actorSurface(b.world,x-8,x+8),level=clamp(c.doorY,a.y-64,a.y+48);
  if(std::abs(y-level)>40||!c.safe({x,y},true)){auto shore=c.shore({c.doorX,level},true);if(shore)x=shore->x;}
  a.enter("outside");a.pilot=0;a.hatch=a.ramp=1;p.putOnSurface(b.world,x);b.contact.in=false;b.marks={};b.combat.clear();b.combat.interrupt();b.combat.shield={};b.combat.shield.value=b.capabilities.maxShield();b.vital.health=b.capabilities.maxHealth();b.vital.fall=p.y;p.fuel=b.capabilities.maxJet();
  p.vx=p.vy=p.air=p.fly=p.crouch=p.walk=p.impact=p.power=p.prep=p.land=p.buffer=0;p.jetLatch=false;s.phase=2;s.time=std::max(0.,s.time-1.3);out.restored=true;
 }
 if(s.phase==2&&s.time+1e-9>=.8){s.phase=0;s.time=0;b.vital.grace=3;out.ready=true;}
 return out;
}

//101 Host-independent encounter/aim and ecology paths consumed by real App.
// Values below are input/readback, never import authority, current resource copies
// or owners. Body and Ecosystem remain synchronous borrowed views.
inline void viewport(const combat::PatrolView&v){
 for(double x:{v.x,v.y,v.w,v.h})if(!std::isfinite(x)||std::abs(x)>1e9)throw std::runtime_error("Invalid surface viewport");
 if(v.w<16||v.h<16||v.w>8192||v.h>8192)throw std::runtime_error("Invalid surface viewport size");
}
struct EncounterResult {
 int warnings=0,pulses=0,patrolWarnings=0,dronePulses=0,wheelPulses=0,kills=0,hits=0,walls=0,pickups=0;
 double oldShield=0;bool suitHit=false;
 //241 Aditivo (audio): recogidas por clase, disparo enemigo y daño al traje (prioridad 1.8.1).
 int pickupsHeart=0,pickupsItem=0,shieldCue=0; // shieldCue: 0 ninguno, 1 shieldHit, 2 shieldBreak, 3 suitHit
};
inline EncounterResult encounters(Body b,double dt,const combat::PatrolView&view){
 tick(dt);viewport(view);auto&f=b.combat;EncounterResult out;if(!f.enabled)return out;
 const double shBefore=f.shield.value,hpBefore=b.vital.health;
 out={f.warnings,f.pulses,f.patrolWarnings,f.dronePulses,f.wheelPulses,f.kills,f.hits,f.walls,f.pickups,f.shield.value,false,f.pickupsHeart,f.pickupsItem,0};
 f.step(b.world,b.player,b.vital,b.bag,dt,b.access.free(),view,ship::foot(b.world,b.access.x));
 out.warnings=f.warnings-out.warnings;out.pulses=f.pulses-out.pulses;out.patrolWarnings=f.patrolWarnings-out.patrolWarnings;
 out.dronePulses=f.dronePulses-out.dronePulses;out.wheelPulses=f.wheelPulses-out.wheelPulses;
 out.kills=f.kills-out.kills;out.hits=f.hits-out.hits;out.walls=f.walls-out.walls;out.pickups=f.pickups-out.pickups;out.suitHit=f.suitHit!=0;
 out.pickupsHeart=f.pickupsHeart-out.pickupsHeart;out.pickupsItem=f.pickupsItem-out.pickupsItem;
 //241 1.8.1 suitHitCue: shieldBreak (escudo agotado) > suitHit (daño directo) > shieldHit (roce).
 if(shBefore>0&&f.shield.value<=0&&b.vital.health==hpBefore)out.shieldCue=2;
 else if(b.vital.health<hpBefore)out.shieldCue=3;
 else if(f.shield.value<shBefore)out.shieldCue=1;
 return out;
}
struct FireAim {eva::Point hand{},tip{};};
struct AimInput {combat::PatrolView view;bool pad=false;double x=0,y=0;};
using AimMemory=std::optional<std::array<double,2>>;
inline void aimInput(const AimInput&i){
 viewport(i.view);
 if(!std::isfinite(i.x)||!std::isfinite(i.y)||std::abs(i.x)>1e9||std::abs(i.y)>1e9)throw std::runtime_error("Invalid surface weapon aim");
 if(i.pad){axis(i.x);axis(i.y);}
}
inline FireAim fireAim(Body b,const AimInput&i,AimMemory&memory){
 aimInput(i);
 if(memory)for(double n:*memory)if(!std::isfinite(n)||std::abs(n)>1)throw std::runtime_error("Invalid retained surface aim");
 auto&world=b.world;auto&player=b.player;auto&access=b.access;auto&encounter=b.combat;
 auto medium=water::sampleLiquids(world,b.water,b.lava,player,access.aboard());auto pose=scorch::pose(player,medium,0);
 double x=i.view.w/2+wrapDelta(i.view.x+i.view.w/2,player.x,world.width()),y=player.y-i.view.y;
 auto grip=eva::grip(pose,x,y);double dx=player.facing,dy=0;
 if(i.pad){double px=i.x,py=i.y,n=std::hypot(px,py);if(n>.22)memory=std::array<double,2>{px/n,py/n};if(memory){dx=(*memory)[0];dy=(*memory)[1];}}
 else{memory.reset();double mx=i.x,my=i.y;dx=mx-x;if(std::abs(dx)>.8)player.facing=combat::sign(dx);pose.direction=player.facing;grip=eva::grip(pose,x,y);dx=(mx-grip[0])*player.facing<0?0:mx-grip[0];dy=my-grip[1];}
 if(std::abs(dx)>.001)player.facing=combat::sign(dx);
 pose.direction=player.facing;grip=eva::grip(pose,x,y);
 double raw=std::atan2(dy,std::abs(dx));eva::Point hand{wrap(i.view.x+grip[0],world.width()),i.view.y+grip[1]};
 if(i.pad)raw=combat::aimTargets(raw,player.facing,hand[0],hand[1],encounter,world,i.view,ship::foot(world,access.x));
 encounter.unit.angle=combat::barrel(raw);auto tip=tool::tip(tool::weapon(encounter.unit.angle,encounter.unit.appearance(b.capabilities)),grip,player.facing);
 return {hand,{wrap(i.view.x+tip[0],world.width()),i.view.y+tip[1]}};
}
struct FireResult {bool fired=false,locked=false,unlocked=false;FireAim ray;};
inline FireResult fire(Body b,double dt,bool held,const AimInput&i,AimMemory&memory){
 // Validate ALL externally supplied inputs before changing release fences or aim.
 tick(dt,true);aimInput(i);
 if(memory)for(double n:*memory)if(!std::isfinite(n)||std::abs(n)>1)throw std::runtime_error("Invalid retained surface aim");
 FireResult out;auto&u=b.combat.unit;
 if(!b.combat.enabled)return out;
 bool armed=b.access.free()&&u.fire&&b.vital.health>0;
 if(!b.access.free())u.interrupt();
 if(b.access.free()&&!held)u.waitRelease=false;
 if(armed)out.ray=fireAim(b,i,memory);
 bool locked=u.lock>0;
 if(weapon(b,dt,armed&&held&&!u.waitRelease)&&armed){
  b.combat.shoot(b.world,out.ray.hand[0],out.ray.hand[1],out.ray.tip[0],out.ray.tip[1],b.player.facing,u.angle);out.fired=true;out.locked=u.lock>0;
 }
 out.unlocked=locked&&!u.lock;return out;
}
inline std::vector<size_t>grow(std::vector<generation::Tree>&trees,double dt){return cultivation::grow(trees,dt);}
struct Ecosystem {
 const World&world;const std::vector<generation::Biome>&biomes;
 const std::vector<generation::Plant>&plants;const std::vector<generation::Tree>&trees;
 prairie::Life&prairie;sail::Flock&sails;sail::Habitat&habitat;botany::Library&library;
 const ship::Access&access;const ship::Passenger&player;const combat::Field&combat;
};
struct EcologyInput {double dt=0,width=480,height=270;bool rain=false,active=false;double intensity=0,until=0;};
inline void wildlife(Ecosystem b,const EcologyInput&i){
 tick(i.dt);viewport({0,0,i.width,i.height});
 if(!std::isfinite(i.intensity)||i.intensity<0||i.intensity>1||!std::isfinite(i.until)||std::abs(i.until)>1e9||b.biomes.size()!=size_t(b.world.cols))throw std::runtime_error("Invalid surface ecology context");
 const auto&w=b.world;const auto&a=b.access;const auto&p=b.player;
 auto eye=a.free()?std::optional<prairie::Eye>(prairie::Eye{p.x,p.y-p.h*.45}):std::nullopt;
 b.prairie.step(w,b.biomes,b.plants,i.dt,a.aboard()?a.x:p.x,a.aboard()?a.y:p.y,i.width,i.height,a.x,true,eye,
  prairie::Weather{i.rain&&i.active,i.rain?i.intensity:0},p.power,b.combat.unit.flash>0);
 b.sails.step(w,b.biomes,b.trees,b.habitat,b.library,
  sail::Weather{i.rain&&!i.active&&i.until>=0&&i.until<=4,i.rain&&i.active,i.rain?i.intensity:0},eye,
  sail::Base{a.x,true,std::nullopt},i.dt);
}
} // namespace vy::surface
