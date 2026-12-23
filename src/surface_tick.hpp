#pragma once
#include "surface_state.hpp"
#include "beacon_signals.hpp"
#include "vestige_room_tick.hpp"
#include "habitat_interior.hpp"
#include "vestige_gate.hpp"

namespace vy::surface {
//105 One complete CPU mechanical tick used by App. Input is already resolved by
// its real controller. No SDL, IO, renderer, audio or mutable-owner callback.
struct TickInput {
 bool gateEnabled=false;gate::Input gateInput;
 double dt=0,drive=0,thrust=0,swim=0;
 bool jump=false,toolHeld=false,pointer=false,pad=false,fireHeld=false,toolTap=false;
 double toolX=0,toolY=0,width=480,height=270,followY=182;
 int weatherParticles=80;AimInput aim{{0,0,480,270},false,0,0};uint64_t generation=0;bool beaconVisible=true;double beaconBlend=0;
};
struct TickResult {
 selene201::Event seleneEvent=selene201::Event::None;
 beacon199::Event beaconEvent=beacon199::Event::None;
 bool gateActive=false;bool recovering=false,toolUsed=false,lavaEntry=false,motionWet=false,landAudible=false,freeMotion=false;
 //241 Aditivo (audio): estado de medios tras el tick; no participa en la simulación.
 bool inLava=false,inWater=false;
 int bootTile=0;ToolResult tool;RescueResult recovery;EncounterResult encounter;FireResult fire;VitalsResult vitals;
 watchroom::Events roomEvents;
 ship::Passenger motion;std::vector<size_t>grown;
};
inline void validate(const TickInput&i){
 if(!std::isfinite(i.beaconBlend)||i.beaconBlend<0||i.beaconBlend>1)throw std::runtime_error("Invalid B03 visibility");
 tick(i.dt);axis(i.drive);axis(i.thrust);axis(i.swim);aimInput(i.aim);viewport({0,0,i.width,i.height});
 for(double n:{i.toolX,i.toolY,i.followY})if(!std::isfinite(n)||std::abs(n)>1e9)throw std::runtime_error("Invalid complete surface tick input");
 if(i.followY<0||i.followY>i.height||i.weatherParticles<0||i.weatherParticles>10000)throw std::runtime_error("Invalid complete surface tick view");
}
// ClimateAt takes ONLY a coordinate and supplies the owner's existing immutable
// biome mapping. It receives no State/resource handle and cannot import stock.
// This is the legacy in-place App contract, NOT an OOM-atomic Journey transaction.
// A future Journey owner must run this on its complete staged candidate and then
// publish/archive environment and current resources together before enabling EVA.
template<class ClimateAt>TickResult advance(State&s,const TickInput&i,ClimateAt climateAt,const suit::Capabilities&caps={}){
 validate(i);TickResult out;if(s.beaconLogOpen)return out;bool covered=s.beacon&&s.beacon->site.stage=="field"&&!beacon::uncovered(s.world,s.beacon->site);
 if(s.roomGate.modal||(i.gateEnabled&&gateEligible(s))){auto e=roomGateStep(s,i.dt,i.gateInput);out.gateActive=true;out.roomEvents=std::move(e.audio);return out;}
 auto b=s.body();b.capabilities=caps;
 s.clock+=i.dt;s.played+=i.dt;if(s.habitat)s.habitat->t=habitat164::progress(s.habitat->t,i.dt);
 if(s.grotto&&!s.grotto->beds.empty())s.grotto->t=(s.grotto->t+1)%1440; //1.8.1 scene_game·933 (worldVisible, spaceBlend<1)
 if(s.rescue.phase){
  out.recovering=true;out.recovery=rescue(b,i.dt);
  if(out.recovery.restored){s.habitatVisit.reset();if(s.rooms)s.rooms->inside.reset();interruptRoom(s);s.cameraX=wrap(s.player.x-i.width/2,s.world.width());s.cameraY=s.player.y-i.followY;}
  return out;
 }
 if(s.habitatVisit){habitatTick(s,i.dt,i.drive,caps);return out;}
 if(insideRoom(s)){if(s.roomGeneration!=i.generation){if(s.roomRuntime){watchroom::cancelAim(*s.roomRuntime);s.roomRuntime->bolts.clear();}s.roomAim={};s.encounter.interrupt();s.roomGeneration=i.generation;}auto r=roomTick(s,i.dt,i.drive,i.fireHeld,i.pointer,i.pad,i.aim.x,i.aim.y,i.width,i.height,caps);out.roomEvents=std::move(r.events);out.vitals.sealed=r.sealed;return out;}
 service(b,i.dt);s.trail.step(s.world,i.dt);s.player.events={};
 if(!s.access.free()||(s.encounter.enabled&&s.encounter.unit.fire)){s.drillRun.reset();s.floraTool.reset();}
 else{out.toolUsed=true;out.tool=tool(s.toolView(),{i.dt,i.toolHeld,i.pointer,i.toolX,i.toolY,i.drive,i.pad,true,i.toolTap},[&](int tile){return s.yield(tile);},caps.miningFactor());}
 move(b,i.dt,i.drive,i.jump,i.thrust,s.access.free()?i.swim:-i.thrust);
 out.motion=s.player;out.freeMotion=s.access.free();out.motionWet=water::sampleLiquids(s.world,s.surfaceWater,s.surfaceLava,s.player).fill!=0;
 out.landAudible=!s.vital.enabled||!recovery::Vital::damage(std::max(0.,s.player.y-(s.player.events.fallReset?s.player.events.fallY:s.vital.fall)));
 if(s.player.events.boot){
  s.trail.stamp(s.world,s.player.x,s.player.y,s.player.facing,s.player.events.side);
  int row=int(std::floor((s.player.y+.08)/TILE));for(int off:{4,0,-5}){out.bootTile=s.world.at(int(std::floor((s.player.x+off*s.player.facing)/TILE)),row);if(out.bootTile)break;}
 }
 Medium hitOrFloat{};
 out.lavaEntry=thermal(b,i.dt,s.drillRun.swing,&hitOrFloat);
 out.inLava=!b.access.aboard()&&s.thermalContact.in;
 out.inWater=!b.access.aboard()&&hitOrFloat.water>0;
 if(s.encounter.enabled){out.encounter=encounters(b,i.dt,i.aim.view);out.fire=fire(b,i.dt,i.fireHeld,i.aim,s.padFireAim);}
 out.vitals=finishVitals(b,i.dt);
 s.cameraX+=wrapDelta(s.cameraX+i.width/2,s.player.x,s.world.width())*(1-std::exp(-7*i.dt));s.cameraX=wrap(s.cameraX,s.world.width());
 s.cameraY+=(s.player.y-i.followY-s.cameraY)*(1-std::exp(-6*i.dt));s.cameraY=clamp(s.cameraY,0.,s.world.height()-i.height);
 out.grown=grow(s.vegetation->nativeTrees,i.dt);
 s.weather.step(s.world,i.dt,s.cameraX,s.cameraY,climateAt(s.access.aboard()?s.access.x:s.player.x),i.weatherParticles);
 wildlife(s.ecosystem(),{i.dt,i.width,i.height,s.weather.kind==weather::Rain,s.weather.active,s.weather.intensity,s.weather.next-s.weather.t});
 if(s.selene&&s.vital.health>0&&i.beaconVisible&&i.beaconBlend<.5&&selene201::survey(*s.selene,s.world,s.access.aboard()?s.access.x:s.player.x,s.access.aboard()?s.access.y:s.player.y))out.seleneEvent=selene201::Event::Found;
 if(s.beacon){if(covered&&out.tool.excavated&&beacon::uncovered(s.world,s.beacon->site))out.beaconEvent=beacon199::Event::Found;if(beacon199::snow(*s.beacon,s.weather,i.beaconVisible,i.beaconBlend))out.beaconEvent=beacon199::Event::Snow;}
 s.drillRun.finish(i.dt);return out;
}
} // namespace vy::surface
