#pragma once
#include "journey_scene.hpp"
#include "field_sound.hpp"
#include "action_sound.hpp"
#include "audio241.hpp"
#include "grotto_field.hpp"
namespace vy::expedition {
//150 Main-thread acoustic projection of accepted owner ticks. Never owns, ticks,
// writes or retains pointers to a world. All RNG below belongs ONLY to sound.
struct JourneySoundscape {
 struct Commands {
  struct Cue {const char*id;double gain,pan,pitch;};
  std::array<Cue,32>items{};size_t size=0;bool stop=false;double jet=0;bool dry=false;
  double drill=0,drillRate=1,drillPan=0; //242 1.8.1 drillBeam bed: .36, rate .90+.28·progress, pan al tile
  void play(const char*id,double gain=1,double pan=0,double pitch=1){if(size<items.size())items[size++]={id,gain,pan,pitch};}
  void stopPrecipitation(){stop=true;}
 };
 struct Exposure {double sky=0,wind=0,front=0,amount=0;int kind=-1;};
 static Exposure exposure(const World&w,const ship::Flight&s,const ship::Passenger&e,const weather::Field&c,bool moon){
  double x=s.aboard()?s.x:e.x,y=s.aboard()?s.y:e.y;
  double cover=clamp(1-std::max(0.,y-w.surfaceAt(x)-14)/82,0.,1.);
  double sky=moon?0:cover*(s.aboard()?.22*clamp(1-s.altitude/320,0.,1.):1);
  double soon=c.active?clamp(1-c.t/4,0.,1.):clamp(1-(c.next-c.t)/4,0.,1.);
  return {sky,std::abs(c.wind)/38,std::max(soon,c.intensity),c.intensity,int(c.kind)};
 }
 sound::Field field;sound::Wildlife wildlife;
 audio241::HabitatEdges habitat_;audio241::LavaSizzle lava_;audio241::WaterEdge water_;
 audio241::LandfallStamp landfall_; //276 chartStamp: landfall web (touchdown/landed, una vez por vuelo).
 bool valid=false,moon=false,full=false;uint32_t seed=0;uint64_t generation=0,sequence=0,steps=0;
 Journey::Phase phase=Journey::Phase::Flight;double clock=-1;
 void reset(){valid=false;wildlife.reset();habitat_.reset();lava_.reset();water_.reset();landfall_.reset();}
 Commands observe(const Journey&j,uint64_t gen,const JourneyController::Result::GroundFeedback*ground,double elapsed,bool accepted){
  Commands out;
  if(!accepted||!std::isfinite(elapsed)||elapsed<=0||elapsed>1)return out;
  if((j.phase()!=Journey::Phase::Flight&&j.phase()!=Journey::Phase::Return)||(j.phase()==Journey::Phase::Return&&!j.returning().arrived())){reset();return out;}
  const auto&f=j.phase()==Journey::Phase::Flight?j.flight():j.returning().trajectory();const auto&s=f.ship();
  if(j.surfaceActive()&&j.surface().interior()){reset();out.stop=true;return out;}
  bool active=j.surfaceActive();double now=ground&&ground->tick&&active?j.surface().clock():s.clock;
  bool prime=!valid||gen!=generation||phase!=j.phase()||seed!=f.world().seed||full!=active;
  if(prime){field.reset(f.world().seed);wildlife.reset();habitat_.reset();lava_.reset();water_.reset();moon=f.retainedMeta().origin&&catalog::originBody(*f.retainedMeta().origin).kind=="luna";sequence=0;clock=-1;}
  valid=true;generation=gen;phase=j.phase();seed=f.world().seed;full=active;
  if(ground&&ground->tick){if(ground->generation!=gen||ground->sequence<=sequence)return out;sequence=ground->sequence;}
  if(!prime&&now==clock)return out;clock=now;++steps;
  //276 chartStamp (scene_game 1.8.4: landfall===1 → play('chartStamp',.36)).
  if(landfall_.step(s.phase))out.play("chartStamp",.36);
  if(!active||s.mooredWreck){wildlife.reset();habitat_.reset();lava_.reset();water_.reset();out.stop=true;return out;}
  auto v=j.surface();const auto&e=v.passenger();
  // Only the current owner's actual climate: no particles-as-rain, historical
  // stock/metadata import or independent climate simulation during flight.
  auto a=exposure(v.world(),s,e,v.weather(),moon);
  field.step(elapsed,a.sky,a.wind,a.front,a.amount,a.kind,out);
  wildlife.step(v.world(),v.prairie(),v.sails(),s.free(),!v.recovery().phase,
                {s.aboard()?s.x:e.x,s.aboard()?s.y:e.y,s.aboard()?0:e.h},out);
  if(ground&&ground->tick&&!v.recovery().phase){
   out.jet=s.free()?e.power:0;out.dry=e.jetLatch;
   if(ground->boot)out.play(sound::bootCue(ground->bootTile),.7);
   if(ground->jump)out.play("jump",.7);if(ground->land)out.play("land",.7);
   if(ground->excavated)out.play(sound::mineralCue(ground->tile,Inventory::item(minedItem(ground->tile))?items::catalog[minedItem(ground->tile)].id:""),.8);
   //276 mineOre: la web no lo usa en 1.8.4 (mineralCue=…→mineStone); el cue
   //cierra el inventario y suena junto a mineStone como variante mineral.
   if(ground->excavated&&ground->tile==3)out.play("mineOre",.5);
   //241 Cableado 1.8.1 sobre comportamiento existente (play-form + tone specs en el banco).
   if(ground->cutTree)out.play("treeChop",.22);
   if(ground->plantRemoved)out.play(ground->plantRemoved->item==10?"mineCrystal":"minePlant",.88);
   if(ground->wheelPulses>0)out.play("robotBeam",.16); // 1.8.1 patrol·138 wheel rover (tone 394 tri .12/.16)
   if(ground->firing){out.drill=.36;out.drillRate=.90+.28*clamp(ground->drillProgress,0.,1.);out.drillPan=ground->drillPan;} // 1.8.1 scene_game·1289
   //276 drillTick: pulso grabado mientras el taladro dispara (cada 3 ticks
   //de feedback con progreso>0); suena aunque el bed esté desactivado.
   if(ground->firing&&sequence>0&&(sequence%3==0)&&ground->drillProgress>.05)out.play("drillTick",.18,ground->drillPan);
   if(ground->weaponFired){out.play("toolShot",.16);if(ground->weaponLocked)out.play("toolLock",.065);}
   if(ground->weaponReady)out.play("toolReady",.85); // 1.8.1 screw listo (wasLocked→0)·scene_game 1116
   if(ground->combatWarnings>0)out.play("robotAlert",.12); // wind-up del enemigo (1.8.1 wakeRobot·530)
   if(ground->combatShots>0)out.play("robotShot",.12); // pulso disparado (1.8.1 patrol·266)
   if(ground->kills>0)out.play("robotBurst",.85); // enemigo destruido (1.8.1 field_combat·410)
   if(ground->hits>0)out.play("pursuitServo",.56); // impacto sin derribo (1.8.1 field_combat·370)
   if(ground->walls>0)out.play("wall",.88); // bólido contra muro (1.8.1 field_combat·285 / patrol·70)
   if(ground->pickupsItem>0)out.play("pickupItem",.13); // 1.8.1 salvage·535
   if(ground->pickupsHeart>0)out.play("pickupHeart",.13); // 1.8.1 salvage·745
   if(ground->fallHit>0)out.play("fallHit",.35); // 1.8.1 scene_game·140 sawtooth
   switch(ground->shieldCue){ // 1.8.1 suitHitCue (prioridad escudo-roto > suit directo > roce)
    case 2:out.play("shieldBreak",1);break;
    case 3:out.play("suitHit",1);break;
    case 1:out.play("shieldHit",.86);break;
    default:break;
   }
   switch(lava_.step(ground->inLava,elapsed)){
    case audio241::LavaSizzle::Enter:out.play("lavaSplash",.88,0,.94);out.play("lavaBurn",.86,0,1);break;
    case audio241::LavaSizzle::Reburn:out.play("lavaBurn",.52,0,lava_.flip?.93:1.07);out.play("hazardBurn",.4,0,lava_.flip?.93:1.07);break; //276 gemelo continuo (familia 6)
    default:break;
   }
   switch(water_.step(ground->inWater)){
    case audio241::WaterEdge::Enter:out.play("waterSplash",.42,0,1.06);break; // gain fija: sin velocidad vertical en el port
    case audio241::WaterEdge::Exit:out.play("waterSplash",.26,0,1.22);break;
    default:break;
   }
   //241 Hábitat 1.8.1: nearSound(nivel 1.04, alcance 270, caída ^1.25) en los bordes 0.07/0.3/0.64/1.
   if(const auto*hab=v.habitat()?&*v.habitat():nullptr){
    unsigned crossed=habitat_.step(hab->t);
    if(crossed){
     bool aboard=v.access().aboard();
     sound::Listener ear{aboard?v.access().x:e.x,aboard?v.access().y:e.y,aboard?0.:e.h};
     for(size_t i=0;i<audio241::HabitatEdges::kEdges.size();++i)
      if(crossed&(1u<<i))sound::near(out,v.world(),ear,audio241::HabitatEdges::kEdges[i].id,hab->x,hab->y,1.04,270,1);
    }
   }else habitat_.reset();
   //243 Gruta 1.8.1 (grotto_drip.js hearDrips): sólo con la "cueva del faro de casco"
   // (chest bajo el crust NATURAL, nunca dentro de un tile sólido), una vez por tick
   // aceptado, y sólo formaciones Drip en fase 0 a <236 px horizontales (wrapDelta).
   // Húmedo→cavePlink (.9) / seco→caveTap (.65), alcance 236, pitch 0.91+(v%13)*0.014.
   if(const auto*g=v.grotto()?&*v.grotto():nullptr){
    const auto&e=v.passenger();const World&w=v.world();
    if(v.access().free()&&!g->beds.empty()){
     const auto&crust=v.crust();
     double chest=e.y-e.h*.55;
     int col=wrapi(int(std::floor(e.x/TILE)),w.cols);
     double floorY=size_t(col)<crust.size()?crust[size_t(col)]:w.surfaceAt(e.x);
     bool inSolid=w.at(int(std::floor(e.x/TILE)),int(std::floor(chest/TILE)))!=0;
     if(!inSolid&&chest>=floorY+2){
      sound::Listener ear{e.x,e.y,e.h};
      const auto&flow=v.water();
      for(const auto&q:g->forms){
       if(q.kind!=grotto::Drip)continue;
       if(grotto::dripPhase(q,g->t)!=0)continue;
       if(std::abs(wrapDelta(e.x,(q.x+.5)*TILE,w.width()))>=236)continue;
       auto f=grotto::dripFrame(w,&flow,q,g->t);
       if(!f)continue;
       bool wet=f->wet>0;
       sound::near(out,w,ear,wet?"cavePlink":"caveTap",f->x,f->y,wet?.9:.65,236,0.91+(q.v%13)*0.014);
      }
     }
    }
   }
  }
  return out;
 }
};
} // namespace vy::expedition
