#pragma once
#include "surface_state.hpp"
namespace vy::surface {
inline bool insideVestige(const State&s){return s.rooms&&s.rooms->inside.has_value();}
inline bool insideRoom(const State&s){return bool(s.habitatVisit)||insideVestige(s);}
inline void interruptRoom(State&s){s.roomChest=-1;s.roomGate={};s.roomRuntime.reset();s.roomAim={};s.encounter.interrupt();s.padFireAim.reset();s.drillRun.reset();s.floraTool.reset();}
inline bool nearName(const State&s){return s.habitat&&s.habitat->t==1&&s.vital.health>0&&!s.rescue.phase&&s.access.free()&&!s.roomGate.modal&&s.habitatVisit&&s.habitatVisit->bunk&&std::abs(s.habitatVisit->x-247)<=25;}
inline bool nameChange(State&s,int operation,const std::string&text={}){
 if(operation==0){if(s.roomChest!=habitat167::OPEN)return false;s.roomChest=-1;return true;}
 if(!nearName(s))return false;
 if(operation==1){if(s.roomChest>=0||s.habitatVisit->flash>0)return false;s.roomChest=habitat167::OPEN;s.encounter.interrupt();return true;}
 if(operation!=2||s.roomChest!=habitat167::OPEN)return false;auto name=habitat167::normalize(text);if(name.empty())return false;s.habitatName=std::move(name);s.roomChest=-1;return true;
}
inline bool nearLocker(const State&s){return s.habitat&&s.habitat->t==1&&s.vital.health>0&&!s.roomGate.modal&&habitat166::near(s.habitatVisit?&*s.habitatVisit:nullptr,true,s.access.free(),bool(s.rescue.phase));}
inline int lockerChange(State&s,int operation,int slot=0,int qty=1){
 if(operation==0){if(s.roomChest!=habitat166::OPEN)return -1;s.roomChest=-1;return 0;}
 if(!nearLocker(s))return -1;
 if(operation==1){if(s.roomChest>=0||s.habitatVisit->flash>0)return -1;if(!s.habitatLocker)s.habitatLocker.emplace(8);s.roomChest=habitat166::OPEN;s.encounter.interrupt();return 0;}
 if(s.roomChest!=habitat166::OPEN||!s.habitatLocker)return -1;
 return habitat166::change(s.inventory,*s.habitatLocker,operation,slot,qty);
}
inline int nearChest(const State&s){
 if(!insideVestige(s)||s.habitatVisit||!s.ruins||s.rescue.phase||!s.access.free())return -1;const auto&a=*s.rooms->inside;bool lab=s.ruins->sites.at(size_t(a.site)).kind=="lab";
 for(int k=0;k<2;++k)if(std::abs(a.x-(lab?(k?280:145):(k?258:137)))<=25)return k;return -1;
}
inline int chestChange(State&s,int operation,int slot=0,int qty=1,std::optional<int64_t>account={}){
 if(s.roomGate.modal||s.roomChest>=habitat166::OPEN)return -1;
 if(operation==0){if(s.roomChest<0)return -1;s.roomChest=-1;return 0;}
 int box=nearChest(s);if(box<0)return -1;
 bool lab=s.ruins->sites[size_t(s.rooms->inside->site)].kind=="lab";
 if(lab){
  if(!account||*account<0||*account>rooms::CREDIT_LIMIT)return -1;
  if(operation==1){if(s.roomChest>=0)return -1;if(!s.rooms->cash)s.rooms->cash=rooms::freshCash(*s.ruins,catalog::originBody(*s.catalogueOrigin).seed);s.credits=*account;s.roomChest=box;s.encounter.interrupt();s.roomAim={};return 0;}
  if(operation!=2||s.roomChest!=box||!s.rooms->cash||!s.credits||*s.credits!=*account||slot!=0||qty<1||qty>64)return -1;
  auto&cash=(*s.rooms->cash)[size_t(s.rooms->inside->site)][box];return rooms::takeCash(*s.credits,cash,qty);
 }
 if(operation==1){if(s.roomChest>=0)return -1;if(!s.rooms->boxes)s.rooms->boxes=rooms::freshBoxes(*s.ruins,catalog::originBody(*s.catalogueOrigin).seed);s.roomChest=box;s.encounter.interrupt();s.roomAim={};return 0;}
 if(operation!=2||s.roomChest!=box||!s.rooms->boxes||slot<0||slot>=8||qty<1||qty>64||s.inventory.stockEpoch>=9007199254740991ULL)return -1;
 auto&bag=(*s.rooms->boxes)[size_t(s.rooms->inside->site)][box];auto n=bag.transferAt(slot,s.inventory,qty);bag.stockEpoch=0;return n;
}
// Called only on an owner's staged candidate. All allocations precede commit.
inline bool roomContext(State&s){
 if(s.habitatVisit)return false;
 if(s.roomGate.modal||s.rescue.phase||!s.rescue.enabled||!s.vital.enabled||!s.encounter.enabled||!s.access.free()||!s.ruins)return false;
 if(insideRoom(s)){
  auto a=*s.rooms->inside;const auto&q=s.ruins->sites.at(size_t(a.site));double door=q.kind=="lab"?34:36;
  if(a.flash>0||std::abs(a.x-door)>25)return false;
  s.rooms->inside.reset();s.player.x=q.doorX;s.player.y=s.player.fallStartY=q.door;s.player.vx=s.player.vy=s.player.power=s.player.land=s.player.prep=s.player.buffer=0;s.player.onGround=true;s.player.evaScale=1;s.player.facing=-1;
  interruptRoom(s);return true;
 }
 const auto*q=ruins::near(s.world,*s.ruins,s.player,true);if(!q)return false;
 if(!s.rooms)s.rooms=rooms::fresh(*s.ruins);
 int k=int(q-s.ruins->sites.data());s.rooms->inside=rooms::Visit{k};interruptRoom(s);return true;
}
inline bool roomReach(const State&s,uint64_t id,bool exterior){
 if(s.habitatVisit)return false;
 const auto*l=rooms::locator(s.rooms?&*s.rooms:nullptr,id);
 if(!insideRoom(s))return !l&&exterior;
 return l&&s.rooms->inside->site==l->site&&std::abs(s.rooms->inside->x-l->x)<=24;
}
inline int roomCollect(State&s,uint64_t id,const recovery::Context&ctx){
 auto*l=rooms::locator(s.rooms?&*s.rooms:nullptr,id);
 if(!l)return insideRoom(s)?-1:recovery::collect(s.rescue,s.inventory,ctx,s.player,id,true);
 if(!roomReach(s,id,false))return -1;auto*q=s.rescue.get(id);if(!q)return -1;
 auto p=recovery::plan(s.inventory,*q);if(p.missing)return p.missing;
 s.rescue.echo=*q;s.rescue.echoTime=0;s.inventory.slots=std::move(p.slots);++s.inventory.stockEpoch;
 auto&rows=s.rescue.rows;rows.erase(std::remove_if(rows.begin(),rows.end(),[&](auto&q){return q.id==id;}),rows.end());if(s.rescue.selected==id)s.rescue.selected=rows.empty()?0:rows.back().id;
 auto&loads=s.rooms->loads;loads.erase(std::remove_if(loads.begin(),loads.end(),[&](auto&q){return q.id==id;}),loads.end());return 0;
}
struct RoomStep {watchroom::Events events;bool sealed=false;};
inline RoomStep roomTick(State&s,double dt,double drive,bool held,bool pointer,bool pad,double aimX,double aimY,double w,double h,const suit::Capabilities&caps){
 auto&record=*s.rooms;auto&a=*record.inside;auto&g=record.guards.at(size_t(a.site));const auto&site=s.ruins->sites.at(size_t(a.site));
 s.player.events={};auto body=s.body();body.capabilities=caps;service(body,dt);s.access.clock+=dt;s.access.elapsed+=dt;s.access.fuel=std::min(100.,s.access.fuel+20*dt);
 rooms::walk(a,rooms::width(site.kind),caps.walkFactor(),dt,drive);
 watchroom::pc::Deck deck{a.x,s.clock,a.phase,a.walk,a.direction};watchroom::pc::Controls controls;controls.mode=pad?pc::Mode::Pad:pointer?pc::Mode::Mouse:pc::Mode::Keys;controls.stick=pad?std::array<double,2>{aimX,aimY}:std::array<double,2>{0,0};if(pointer)controls.pointer=std::array<double,2>{aimX,aimY};controls.mouseDown=pointer&&held;controls.held=held;
 auto&u=s.encounter.unit;watchroom::Tool tool{u.fire,u.waitRelease,caps.shots(),u.heat,u.lock,u.delay,u.angle,u.flash};watchroom::Suit vital{s.vital.health,s.encounter.shield.value,s.encounter.shield.delay,s.vital.grace,false};
 watchroom::Room room{rooms::width(site.kind),{{"ground",site.kind=="lab"?34.:36.},{"box0",site.kind=="lab"?145.:137.},{"box1",site.kind=="lab"?280.:258.}}};
 auto result=watchroom::pc::step(&g,s.roomRuntime,tool,vital,s.inventory,deck,s.roomAim,room,{w,h,w,h},dt,controls);
 a.direction=deck.direction;u.fire=tool.fire;u.waitRelease=tool.waitRelease;u.heat=tool.heat;u.lock=tool.lock;u.delay=tool.delay;u.angle=tool.angle;u.flash=tool.flash;
 s.vital.health=vital.health;s.encounter.shield.value=vital.shield;s.encounter.shield.delay=vital.delay;
 RoomStep out;out.events=std::move(result.events);
 if(s.vital.enabled&&s.vital.health<=0){
  // Existing ledger seals the physical doorway; the separate locator is the
  // ONLY permission to collect it, in this same room within 24 units.
  auto proxy=s.player;proxy.x=site.doorX;proxy.y=site.door;proxy.onGround=true;uint64_t serial=s.rescue.serial;
  if(recovery::seal(s.rescue,s.inventory,s.body().context(),proxy)){if(s.rescue.serial!=serial)record.loads.push_back({s.rescue.serial,a.site,a.x});s.encounter.clear();s.encounter.interrupt();out.sealed=true;}
 }
 return out;
}
}
