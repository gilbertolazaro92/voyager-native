#pragma once
#include "surface_state.hpp"
#include "vestige_room_tick.hpp"
namespace vy::selene201 {
template<class View>Event near(const View&v){if(!v.selene()||v.interior()||v.beaconLogOpen()||v.roomGate()||v.roomChest()>=0||v.recovery().phase||!v.vital().enabled||v.vital().health<=0||!at(*v.selene(),v.world(),v.passenger(),v.access().free())||(v.selene()->online&&v.access().canBoard(v.world(),v.passenger())))return Event::None;if(v.selene()->online)return Event::Already;if(v.evaStock().count(10))return v.evaStock().stockEpoch>=9007199254740991ULL?Event::None:Event::Lit;return hasVein(v.world(),*v.selene())?Event::Needs:Event::Import;}
inline Event context(surface::State&s){if(!s.selene||surface::insideRoom(s)||s.beaconLogOpen||s.roomGate.modal||s.roomChest>=0||s.rescue.phase||!s.vital.enabled||s.vital.health<=0||(s.selene->online&&s.access.canBoard(s.world,s.player))||(!s.selene->online&&s.inventory.count(10)&&s.inventory.stockEpoch>=9007199254740991ULL))return Event::None;auto e=interact(*s.selene,s.world,s.player,s.access.free(),s.inventory);if(e==Event::Lit)++s.inventory.stockEpoch;return e;}
}
