#pragma once
#include "surface_state.hpp"
#include "vestige_room_tick.hpp"
namespace vy::surface {
inline beacon::Access beaconAccess(const State&s){return {s.player.x,s.player.y,s.access.free()&&s.vital.enabled&&s.vital.health>0&&!s.rescue.phase&&!s.roomGate.modal&&s.roomChest<0,insideRoom(s),false};}
inline std::optional<std::string> beaconNear(const State&s){if(!s.beacon)return {};return beacon::beaconNear(s.world,s.beacon->site,beaconAccess(s));}
// Caller owns the staged candidate; receiver is per-world quest state and never
// duplicates inventory/credits or follows the current resource owner to S0.
inline bool beaconContext(State&s){auto at=beaconNear(s);if(!at)return false;auto q=std::optional<beacon::Beacon>{s.beacon->site};auto event=beacon::useBeacon(s.world,q,beaconAccess(s),*at);if(!event)return false;s.beacon->site=*q;if(beacon198::online(*s.beacon)){auto r=beacon198::capture(*s.beacon,s.weather);beacon198::shape(r,s.world.cols,s.world.rows);*s.beacon=std::move(r);}return true;}
}
