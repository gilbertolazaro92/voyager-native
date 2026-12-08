#include "../src/surface_tick.hpp"
#include <fstream>
#include <iostream>
using namespace vy;
static int checks=0;static void ck(bool b,const char*m){++checks;if(!b)throw std::runtime_error(m);}
static std::string raw105(int v){std::ifstream f("reference/handoff-native-072/native"+std::to_string(v)+".vyn",std::ios::binary);ck(bool(f),"105 retained Native fixture exists");return {std::istreambuf_iterator<char>(f),{}};}
static std::string bytes105(const surface::State&s){auto m=s.capture(true,1800000000000ULL);int bag[5]{};for(int n=0;n<5;++n)bag[n]=s.inventory.count(bagItemIds[n]);return serializePrototype(s.world,s.player,bag,&m);}
// Independent operation list from pre105 App::stepGame. Kernel implementations
// are shared unchanged; this checks their integration ORDER, not a new JS oracle.
static void previous105(surface::State&s,const surface::TickInput&i,const suit::Capabilities&caps={}){
 auto b=s.body();b.capabilities=caps;s.clock+=i.dt;s.played+=i.dt;
 if(s.rescue.phase){auto r=surface::rescue(b,i.dt);if(r.restored){s.cameraX=wrap(s.player.x-i.width/2,s.world.width());s.cameraY=s.player.y-i.followY;}return;}
 surface::service(b,i.dt);s.trail.step(s.world,i.dt);s.player.events={};
 if(!s.access.free()){s.drillRun.reset();s.floraTool.reset();surface::move(b,i.dt,i.drive,i.jump,i.thrust,-i.thrust);}
 else{if(s.encounter.enabled&&s.encounter.unit.fire){s.drillRun.reset();s.floraTool.reset();}else surface::tool(s.toolView(),{i.dt,i.toolHeld,i.pointer,i.toolX,i.toolY,i.drive,i.pad,true},[&](int tile){return s.yield(tile);});surface::move(b,i.dt,i.drive,i.jump,i.thrust,i.swim);}
 if(s.player.events.boot)s.trail.stamp(s.world,s.player.x,s.player.y,s.player.facing,s.player.events.side);
 surface::thermal(b,i.dt,s.drillRun.swing);
 if(s.encounter.enabled){surface::encounters(b,i.dt,i.aim.view);surface::fire(b,i.dt,i.fireHeld,i.aim,s.padFireAim);}
 surface::finishVitals(b,i.dt);
 s.cameraX+=wrapDelta(s.cameraX+i.width/2,s.player.x,s.world.width())*(1-std::exp(-7*i.dt));s.cameraX=wrap(s.cameraX,s.world.width());
 s.cameraY+=(s.player.y-i.followY-s.cameraY)*(1-std::exp(-6*i.dt));s.cameraY=clamp(s.cameraY,0.,s.world.height()-i.height);
 surface::grow(s.vegetation->nativeTrees,i.dt);s.weather.step(s.world,i.dt,s.cameraX,s.cameraY,{0,0,0},i.weatherParticles);
 surface::wildlife(s.ecosystem(),{i.dt,i.width,i.height,s.weather.kind==weather::Rain,s.weather.active,s.weather.intensity,s.weather.next-s.weather.t});s.drillRun.finish(i.dt);
}
static void equal105(const surface::State&a,const surface::State&b){
 ck(bytes105(a)==bytes105(b),"105 full Native metadata/environment/resources equal preApp order");
 ck(a.weather.random.a==b.weather.random.a&&a.weather.t==b.weather.t&&a.weather.next==b.weather.next&&a.weather.wind==b.weather.wind&&a.weather.intensity==b.weather.intensity&&a.weather.active==b.weather.active,"105 unarchived weather RNG/clock exactly matches original order");
 ck(a.drillRun.swing==b.drillRun.swing&&a.drillRun.progress==b.drillRun.progress&&a.floraRandom.a==b.floraRandom.a&&a.padFireAim==b.padFireAim,"105 transient tools and RNG match original loop");
}
int main(){try{
 auto climate=[](double){return BiomeMix{0,0,0};};int ticks=0;
 for(int v=24;v<=29;++v){auto a=surface::State::open(raw105(v)),b=a;a.weather.next=b.weather.next=.2;
  for(int n=0;n<180;++n){surface::TickInput i;i.dt=.02;i.drive=n<70?.8:n<140?-.65:0;i.thrust=n>90&&n<105?.7:0;i.swim=-i.thrust;i.jump=n==10;i.toolHeld=n%31<12;i.pointer=n%2;i.toolX=a.player.x+16;i.toolY=a.player.y-9;i.aim.view={a.cameraX,a.cameraY,480,270};i.aim.x=240;i.aim.y=150;i.fireHeld=n%17<6;i.weatherParticles=80;
   if(n==110&&a.encounter.enabled){a.encounter.unit.toggle();b.encounter.unit.toggle();}
   surface::advance(a,i,climate);previous105(b,i);++ticks;if(n%30==0)equal105(a,b);
  }equal105(a,b);
 }
 auto a=surface::State::open(raw105(29)),b=a;a.vital.health=b.vital.health=0;a.inventory.add(7,3);b.inventory.add(7,3);
 for(int n=0;n<140;++n){surface::TickInput i;i.dt=.02;auto r=surface::advance(a,i,climate);previous105(b,i);++ticks;if(n%20==0)equal105(a,b);if(r.recovery.restored)ck(a.vital.health==100&&a.player.fuel==100,"105 real recovery restores same base suit");}
 equal105(a,b);ck(!a.rescue.phase&&!a.inventory.used(),"105 complete rescue cycle never revives sealed stock");
 auto before=bytes105(a);auto time=a.weather.t;for(int n=0;n<9;++n){surface::TickInput i;i.dt=.02;if(n==0)i.dt=0;if(n==1)i.dt=1.1;if(n==2)i.drive=2;if(n==3)i.thrust=std::numeric_limits<double>::quiet_NaN();if(n==4)i.toolX=std::numeric_limits<double>::infinity();if(n==5)i.width=0;if(n==6)i.followY=300;if(n==7)i.weatherParticles=-1;if(n==8)i.aim.x=std::numeric_limits<double>::quiet_NaN();bool bad=false;try{surface::advance(a,i,climate);}catch(const std::exception&){bad=true;}ck(bad&&bytes105(a)==before&&a.weather.t==time,"105 invalid resolved input rejects before any mechanical clock/resource/world mutation");}
 // Extended profile comes from caller-owner context, never saved as arbitrary maxima.
 auto extended=surface::State::open(raw105(29));extended.encounter.shield.value=120;extended.vital.health=120;extended.player.fuel=120;extended.encounter.shield.delay=0;
 auto caps=suit::Capabilities::fromLevels({1,1,1,1,1,1});surface::TickInput i;i.dt=.02;surface::advance(extended,i,climate,caps);ck(extended.vital.health==120&&extended.player.fuel<=120&&extended.encounter.shield.value==120,"105 complete tick accepts owner-derived extended current capabilities, no implicit base reset");
 std::cout<<"SURFACE_TICK105_CPU_PASS checks="<<checks<<" ticks="<<ticks<<" pointerBits="<<sizeof(void*)*8<<" COMPLETE_APP_ORDER=1 NO_JOURNEY_EVA=1\n";return 0;
}catch(const std::exception&e){std::cerr<<"SURFACE_TICK105_FAIL "<<e.what()<<'\n';return 1;}}
