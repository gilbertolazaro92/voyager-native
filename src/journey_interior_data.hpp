#pragma once
#include "journey.hpp"
namespace vy::expedition {
//180 Ephemeral paint values only. No inventory/owner pointer or transfer method.
struct JourneyInteriorData {
 struct Slot {int id=-1,n=0;bool favorite=false;};
 std::array<Slot,24>slots{};bool cash=false,awake=false;int remainder=0;std::string model,result,beaconBearing;std::optional<notes200::Text>note;bool noteRead=false;double age=0;
 static bool accepts(const std::string&m){return m=="beaconLog"||m=="name"||m=="locker"||m=="chest"||m=="passcode";}
 static JourneyInteriorData project(const Journey&j){JourneyInteriorData d;auto m=j.modal();if(!accepts(m))return d;auto v=j.surface();
  auto copy=[&](const Inventory&b,int first){for(size_t k=0;k<b.slots.size();++k){const auto&a=b.slots[k];d.slots.at(first+k)={a.id,a.n,a.favorite};}};
  if(m=="beaconLog"){if(auto row=notes200::room(v)){d.note=notes200::text(v.world(),notes200::points(*v.ruins(),v.beacon()),*row);d.noteRead=row->read;}auto dir=beacon199::bearing(v.world(),v.beacon(),v.ruins(),v.rooms());d.beaconBearing=dir&&*dir=="bWest"?"OESTE":"ESTE";}
  else if(m=="locker"){copy(*v.habitatLocker(),0);copy(j.evaStock(),8);}
  else if(m=="chest"){auto&r=*v.rooms();auto site=size_t(r.inside->site);int box=v.roomChest();d.cash=v.ruins()->sites[site].kind=="lab";if(d.cash)d.remainder=(*r.cash)[site][box];else copy((*r.boxes)[site][box],0);}
  else if(m=="passcode"){auto&g=*v.roomGate();d.model=g.model;d.result=g.result;d.age=g.age;d.awake=g.age>=gate::readyAt(g);}
  return d;
 }
};
}
