#pragma once
#include "ice_beacon.hpp"
#include "vestige_surface.hpp"
#include "planet_identity.hpp"
#include <iomanip>
namespace vy::beacon198 {
// Environmental quest state, never an Inventory slot or a portable receipt.
struct Record {bool signals=false;beacon::Beacon site;bool wet=false;double at=0,next=25,light=0;};
inline int endpoint(int tx,int lead,int cols){if(cols<=0)throw std::runtime_error("Invalid B03 width");return int(((int64_t(tx)+lead)%cols+cols)%cols);}
inline bool online(const Record&r){return r.site.stage=="online";}
inline void shape(const Record&r,int cols,int rows){const auto&q=r.site;
 if(cols<=0||rows<3||q.tx<0||q.tx>=cols||q.lead < -8||q.lead > 8||(q.lead > -5&&q.lead < 5)||q.end!=endpoint(q.tx,q.lead,cols)||q.x!=vestiges::px(q.tx)||q.ex!=vestiges::px(q.end)||!std::isfinite(q.y)||q.y<0||q.y>=rows*TILE||q.y/TILE!=std::floor(q.y/TILE)||q.row<1||q.row>=rows-1||(q.stage!="field"&&q.stage!="carried"&&q.stage!="online")||(q.said&&(!r.signals||!online(r)||r.wet)))throw std::runtime_error("Invalid B03 geometry/state");
 if(!std::isfinite(r.at+r.next+r.light)||r.at<0||r.at>=r.next||r.next<25||r.next>170||r.light<0||r.light>1||(!online(r)&&(r.wet||r.at||r.next!=25||r.light)))throw std::runtime_error("Invalid B03 sky");
}
inline void write(std::ostream&out,const Record&r,int cols,int rows){shape(r,cols,rows);const auto&q=r.site;out<<(r.signals?"BEACON40 1 ":"BEACON39 1 ")<<q.tx<<' '<<q.lead<<' '<<q.y<<' '<<q.row<<' '<<q.stage<<' '<<r.wet<<' '<<r.at<<' '<<r.next<<' '<<r.light;if(r.signals)out<<' '<<q.said;out<<'\n';}
inline Record read(std::istream&in,int cols,int rows,bool signals=false){Record r;auto&q=r.site;std::string tag;int rev,wet;if(!(in>>tag>>rev>>q.tx>>q.lead>>q.y>>q.row>>q.stage>>wet>>r.at>>r.next>>r.light)||tag!=(signals?"BEACON40":"BEACON39")||rev!=1||(wet!=0&&wet!=1))throw std::runtime_error("Invalid B03 record");if(cols<=0||q.tx<0||q.tx>=cols||q.lead < -8||q.lead > 8||(q.lead > -5&&q.lead < 5))throw std::runtime_error("Invalid B03 indices");r.wet=wet;r.signals=signals;if(signals){int said;if(!(in>>said)||(said!=0&&said!=1))throw std::runtime_error("Invalid B03 warning latch");q.said=said;}q.end=endpoint(q.tx,q.lead,cols);q.x=vestiges::px(q.tx);q.ex=vestiges::px(q.end);shape(r,cols,rows);return r;}
inline beacon::Beacon canonical(const Record&r,const generation::Planet&p,const catalog::Origin&o,const ruins::Record&ruins){
 shape(r,p.world.cols,p.world.rows);auto b=catalog::originSurface(o);if(!o.stellar||!o.surfaceWidth||!beacon::beaconWorld(b))throw std::runtime_error("B03 needs an expanded profiled frozen planet");
 std::vector<double>crust(p.world.surface.begin(),p.world.surface.end());std::set<int>wet;field::Layout field;auto star=catalog::originStar(o.systemSeed,*o.stellar).id;
 beacon::Snapshot s{p,b,star,field,ruins.sites,crust,wet};auto q=beacon::fit(s,r.site.tx,r.site.lead,r.site.stage);q.said=r.site.said;
 if(q.y!=r.site.y||q.row!=r.site.row||p.biomes.at(size_t(q.end))!=generation::IceWaste)throw std::runtime_error("B03 immutable anchor mismatch");return q;
}
inline void validate(const Record&r,const generation::Planet&p,const catalog::Origin&o,const ruins::Record&ruins){auto q=canonical(r,p,o,ruins);if(q.lab!=r.site.lab)throw std::runtime_error("B03 lab provenance mismatch");}
inline bool foot(const World&w,const Record*r,int tx,int ty,const std::vector<float>&crust){if(!r)return false;auto&q=r->site;int col=wrapi(tx,w.cols);double top=crust.at(size_t(col))/TILE;return (vestiges::gap(w,vestiges::px(col),q.x)<=TILE&&ty>=top&&ty<=top+1)||(q.stage=="field"&&col==q.end&&ty==q.row+1);}
inline Record capture(Record r,const weather::Field&w){if(online(r)){r.wet=w.active;r.at=w.t;r.next=w.next;r.light=w.intensity;if(r.wet)r.site.said=false;}return r;}
inline void resume(const Record&r,weather::Field&w){if(online(r)){w.active=r.wet;w.t=r.at;w.next=r.next;w.intensity=r.light;w.kind=weather::Snow;}}
}
