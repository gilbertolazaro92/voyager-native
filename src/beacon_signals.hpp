#pragma once
#include "beacon_record.hpp"
#include "vestige_rooms.hpp"
namespace vy::beacon199 {
// Facts only, not queued commands, resource receipts or replayable archive data.
enum class Event {None,Found,Follow,Lifted,Online,Listening,Snow,LogEast,LogWest};
inline double tone(Event e){return e==Event::Online?760:e==Event::Follow||e==Event::Lifted||e==Event::Listening?490:0;}
inline const char*text(Event e){switch(e){case Event::Found:return "Sensor al descubierto.";case Event::Follow:return "B-03: falta el sensor. Sigue el cable azul.";case Event::Lifted:return "Sensor sujeto al traje. Vuelve a la veleta.";case Event::Online:return "B-03 en linea. Alondra recibe la senal.";case Event::Listening:return "B-03 transmite el parte a Alondra.";case Event::Snow:return "Alondra: se acerca una nevada.";case Event::LogEast:return "Deje la veleta al este de esta esclusa.";case Event::LogWest:return "Deje la veleta al oeste de esta esclusa.";default:return "";}}
inline std::optional<std::string> bearing(const World&w,const std::optional<beacon198::Record>&r,const std::optional<ruins::Record>&ruins,const std::optional<rooms::Record>&rooms){
 if(!r||!ruins||!rooms||!rooms->inside)return {};auto n=rooms->inside->site;if(n<0||size_t(n)>=ruins->sites.size())return {};const auto&q=ruins->sites[size_t(n)];return beacon::logBearing(w,r->site,ruins->sites,q.id,q.kind);
}
template<class View>Event near(const View&v){
 if(!v.beacon()||!v.access().free()||v.recovery().phase||v.vital().health<=0||v.roomGate()||v.roomChest()>=0)return Event::None;
 if(auto dir=bearing(v.world(),v.beacon(),v.ruins(),v.rooms())){if(v.rooms()->inside->flash<=0&&std::abs(v.rooms()->inside->x-beacon::LOG_X)<=19)return *dir=="bWest"?Event::LogWest:Event::LogEast;}
 auto at=beacon::beaconNear(v.world(),v.beacon()->site,{v.passenger().x,v.passenger().y,true,v.interior(),false});if(!at)return Event::None;
 return *at=="bFit"?Event::Online:*at=="bLift"?Event::Lifted:*at=="bMast"?Event::Follow:*at=="bRead"?Event::Listening:Event::None;
}
inline bool snow(beacon198::Record&r,const weather::Field&w,bool visible,double blend){
 if(!r.signals)return false;std::optional<beacon::Beacon>q=r.site;bool warn=beacon::snowNotice(q,w,visible,blend);r.site.said=q->said;return warn;
}
struct Delivery {Event event=Event::None;uint64_t generation=0,serial=0;};
struct Receiver {uint64_t generation=0,serial=0;bool accept(const Delivery&d){if(d.event==Event::None||!d.serial||(generation==d.generation&&d.serial<=serial))return false;generation=d.generation;serial=d.serial;return true;}};
}
