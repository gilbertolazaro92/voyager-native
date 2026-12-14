#pragma once
#include "surface_state.hpp"
#include "vestige_room_tick.hpp"
namespace vy::notes200 {
inline const Link*room(const std::optional<Record>&n,const std::optional<ruins::Record>&r,const std::optional<rooms::Record>&inside){if(!n||!r||!inside||!inside->inside)return nullptr;int k=inside->inside->site;if(k<0||size_t(k)>=r->sites.size())return nullptr;return find(*n,r->sites[size_t(k)].id);}
template<class View>const Link*room(const View&v){return room(v.fieldNotes(),v.ruins(),v.rooms());}
template<class View>std::string relay(const View&v){if(!v.fieldNotes()||!v.beacon()||!v.ruins()||v.beacon()->site.stage!="online"||v.interior()||v.beaconLogOpen()||v.roomChest()>=0||v.roomGate()||v.recovery().phase||v.vital().health<=0||!v.access().free())return {};auto at=beacon::beaconNear(v.world(),v.beacon()->site,{v.passenger().x,v.passenger().y,true,false,false});if(at!=std::optional<std::string>{"bRead"})return {};auto row=find(*v.fieldNotes(),"B:"+std::to_string(v.beacon()->site.tx));return row?text(v.world(),points(*v.ruins(),v.beacon()),*row).heading:"";}
inline bool open(surface::State&s){if(!room(s.fieldNotes,s.ruins,s.rooms)||!s.rooms||s.habitatVisit||s.roomGate.modal||s.roomChest>=0||s.rescue.phase||!s.vital.enabled||s.vital.health<=0||!s.access.free()||s.rooms->inside->flash>0||std::abs(s.rooms->inside->x-beacon::LOG_X)>19)return false;auto id=s.ruins->sites[size_t(s.rooms->inside->site)].id;for(auto&q:s.fieldNotes->links)if(q.from==id){q.read=true;s.beaconLogOpen=true;return true;}return false;}
inline void relayRead(surface::State&s){if(!s.fieldNotes||!s.beacon||s.beacon->site.stage!="online")return;auto id="B:"+std::to_string(s.beacon->site.tx);for(auto&q:s.fieldNotes->links)if(q.from==id){q.read=true;return;}}
}
