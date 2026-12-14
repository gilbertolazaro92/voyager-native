#pragma once
#include "surface_state.hpp"
#include "beacon_signals.hpp"
#include "field_notes_runtime.hpp"
#include "vestige_room_tick.hpp"
namespace vy::surface {
inline beacon::Access beaconAccess(const State&s){return {s.player.x,s.player.y,s.access.free()&&s.vital.enabled&&s.vital.health>0&&!s.rescue.phase&&!s.roomGate.modal&&s.roomChest<0,insideRoom(s),false};}
inline std::optional<std::string> beaconNear(const State&s){if(!s.beacon)return {};return beacon::beaconNear(s.world,s.beacon->site,beaconAccess(s));}
// Caller owns the staged candidate; receiver is per-world quest state and never
// duplicates inventory/credits or follows the current resource owner to S0.
inline bool beaconContext(State&s){if(s.beaconLogOpen){s.beaconLogOpen=false;return true;}if(notes200::open(s))return true;if(s.beacon&&s.rooms&&s.rooms->inside&&!s.habitatVisit&&!s.roomGate.modal&&s.roomChest<0&&!s.rescue.phase&&s.vital.health>0&&s.access.free()&&s.rooms->inside->flash<=0&&std::abs(s.rooms->inside->x-beacon::LOG_X)<=19&&beacon199::bearing(s.world,s.beacon,s.ruins,s.rooms)){s.beaconLogOpen=true;return true;}auto at=beaconNear(s);if(!at)return false;auto q=std::optional<beacon::Beacon>{s.beacon->site};auto event=beacon::useBeacon(s.world,q,beaconAccess(s),*at);if(!event)return false;s.beacon->site=*q;s.beacon->signals=true;if(*at=="bRead")notes200::relayRead(s);if(beacon198::online(*s.beacon)){auto r=beacon198::capture(*s.beacon,s.weather);beacon198::shape(r,s.world.cols,s.world.rows);*s.beacon=std::move(r);}return true;}
}
