#pragma once
#include "vestige_room_tick.hpp"
namespace vy::surface {
//161 Adapter only, on the existing owner's staged candidate. Mechanical gate
// functions and Watch runtime are reused; no alternate stock, save or rewards.
inline gate::Identity gateIdentity(const State&s){
 const auto&o=*s.catalogueOrigin;std::string star="G00";
 if(o.stellar)star=catalog::originStar(o.systemSeed,*o.stellar).id;
 return {o.systemSeed,web::u16(star),web::u16(o.body)};
}
inline bool gateEligible(const State&s){
 if(!insideRoom(s)||!s.catalogueOrigin||s.roomChest>=0||s.rescue.phase||!s.access.free()||!s.vital.enabled||s.vital.health<=0||!s.encounter.enabled)return false;
 const auto&g=s.rooms->guards.at(size_t(s.rooms->inside->site));return g.hp>0&&g.answer.empty();
}
inline gate::Effects roomGateStep(State&s,double dt,const gate::Input&input){
 gate::Effects out;if(!s.roomGate.modal&&!gateEligible(s))return out;
 auto&a=*s.rooms->inside;auto k=size_t(a.site);const auto&q=s.ruins->sites.at(k);auto&u=s.encounter.unit;
 std::optional<gate::Inside> inside=gate::Inside{q.id,"",q.kind,"",a.x,s.roomRuntime};
 std::vector<chests::Resident> residents(1);residents[0].site.id=q.id;residents[0].site.kind=q.kind;residents[0].guard=s.rooms->guards.at(k);
 watchroom::Tool tool{u.fire,u.waitRelease,0,u.heat,u.lock,u.delay,u.angle,u.flash};
 gate::Context context{inside,residents,tool,s.roomGate};gate::Flags flags;
 if(!s.roomGate.modal)out=gate::gateEnter(context,gateIdentity(s),flags);
 else out=gate::gateStep(context,flags,dt,input);
 s.rooms->guards[k]=std::move(residents[0].guard);s.roomRuntime=std::move(inside->watch);
 u.fire=tool.fire;u.waitRelease=tool.waitRelease;u.heat=tool.heat;u.lock=tool.lock;u.delay=tool.delay;u.angle=tool.angle;u.flash=tool.flash;
 s.roomAim={};s.padFireAim.reset();s.drillRun.reset();s.floraTool.reset();return out;
}
}
