#pragma once
#include "beacon_record.hpp"
#include "water.hpp"
namespace vy::beacon198 {
// The only caller is the explicit NEW profiled surface factory, after ruins,
// geology and native liquids. No restored or parked terrain is seeded here.
inline std::optional<Record> generate(const generation::Planet&base,const World&edited,const catalog::Origin&o,double berth,const heat::Record&hot,const io::Record&ore,const vesper::Record&geo,const ruins::Record&ruins,const water::Flow&water){
 if(!o.stellar||!o.surfaceWidth)return {};auto b=catalog::originSurface(o);if(!beacon::beaconWorld(b))return {};
 auto prepared=home197::snapshot(base,o,berth,hot,ore,geo);prepared.planet.world=edited;
 std::vector<double>crust(base.world.surface.begin(),base.world.surface.end());std::set<int>wet;for(const auto&[cell,amount]:water.cells)if(amount>0)wet.insert(cell%base.world.cols);
 auto star=catalog::originStar(o.systemSeed,*o.stellar).id;beacon::Snapshot s{prepared.planet,b,star,prepared.layout,ruins.sites,crust,wet,berth,prepared.layout.doorFoot};auto q=beacon::placeBeacon(s);
 if(!q)return {};Record r;r.signals=true;r.site=*q;validate(r,base,o,ruins);return r;
}
}
