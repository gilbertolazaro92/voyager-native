#pragma once
#include "vestige_sites.hpp"
#include "weather.hpp"
// B-03 original core. Caller supplies the true post-restoration surface/fluids/berth.
// No game binding, save IO, terrain edits, renderer/audio calls or inventory economy.
namespace vy::beacon {
using catalog::J;
inline constexpr int LOG_X=212,SNOW_LEAD=20;
struct Beacon {
  int tx=0,lead=0,end=0,row=0;
  double x=0,ex=0,y=0;
  std::string stage="field";
  std::optional<std::string> lab;
  bool said=false;
};
struct Snapshot {
  const generation::Planet &planet;
  const horizons::Surface &body;
  std::string starId;
  const field::Layout &field;
  const std::vector<vestiges::Site> &ruins;
  const std::vector<double> &crust;
  const std::set<int> &wetColumns;
  double shipX=0,doorFoot=0;
  std::optional<double> habitation;
};
inline bool beaconWorld(const horizons::Surface &b){return b.body.kind=="planeta"&&b.body.type=="frozen"&&horizons::addedSpan(b)>0;}
inline void validate(const Snapshot &s){
  const auto &p=s.planet;
  if(p.options.seed!=s.body.body.seed||p.options.type!=s.body.body.type||p.options.width!=s.body.body.width||p.options.baseWidth!=horizons::base(s.body)||p.world.cols!=p.options.width||p.heights.size()!=size_t(p.world.cols)||p.biomes.size()!=size_t(p.world.cols)||s.crust.size()!=size_t(p.world.cols)||!std::isfinite(s.shipX)||!std::isfinite(s.doorFoot))throw std::runtime_error("Beacon surface snapshot mismatch");
  for(double y:s.crust)if(!std::isfinite(y)||y<0||y>=p.world.height()||std::floor(y/TILE)!=y/TILE)throw std::runtime_error("Invalid original crust profile");
  for(int c:s.wetColumns)if(c<0||c>=p.world.cols)throw std::runtime_error("Invalid wet column");
}
inline Beacon fit(const Snapshot &s,int tx,int lead,const std::string &stage){
  const auto &w=s.planet.world;Beacon q;q.tx=tx;q.lead=lead;q.end=wrapi(tx+lead,w.cols);q.x=vestiges::px(tx);q.ex=vestiges::px(q.end);q.y=s.crust.at(tx);q.row=int(s.crust.at(q.end)/TILE)+1;q.stage=stage;
  const vestiges::Site *best=nullptr;
  for(const auto &r:s.ruins)if(r.kind=="lab"){
    double d=vestiges::gap(w,r.doorX,q.x),old=best?vestiges::gap(w,best->doorX,q.x):INFINITY;
    if(!best||d<old||(d==old&&r.tx<best->tx))best=&r;
  }
  if(best)q.lab=best->id;
  return q;
}
inline std::optional<Beacon> placeBeacon(const Snapshot &s,const J &own,const J &loading,bool known){
  if(!beaconWorld(s.body))return {};
  validate(s);const auto &p=s.planet;const auto &w=p.world;
  if(known){const auto &a=own.get(u"iceBeacon"),&tx=a.get(u"tx"),&lead=a.get(u"lead"),&stage=a.get(u"stage");
    if(!horizons::equalNumber(a.get(u"v"),1)||!a.get(u"star").is(s.starId.c_str())||!horizons::equalNumber(a.get(u"seed"),p.options.seed)||!a.get(u"body").is(s.body.body.id.c_str())||!horizons::equalNumber(a.get(u"w"),w.cols)||tx.type!=J::Number||!std::isfinite(tx.number)||std::floor(tx.number)!=tx.number||tx.number<0||tx.number>=w.cols||lead.type!=J::Number||!std::isfinite(lead.number)||std::floor(lead.number)!=lead.number||std::abs(lead.number)<5||std::abs(lead.number)>8||(!stage.is("field")&&!stage.is("carried")&&!stage.is("online")))return {};
    auto q=fit(s,int(tx.number),int(lead.number),web::narrow(stage.string));
    if(!horizons::equalNumber(a.get(u"y"),q.y)||!horizons::equalNumber(a.get(u"row"),q.row)||p.biomes[q.end]!=generation::IceWaste)return {};
    return q;
  }
  const auto &entry=loading.get(u"entry");
  if(loading.truth()&&!(horizons::equalNumber(entry.get(u"v"),1)&&entry.get(u"firstSurface").type==J::Bool&&entry.get(u"firstSurface").boolean&&horizons::equalNumber(entry.get(u"iceSurvey"),1)))return {};
  Rng r(p.options.seed^0x538cc27bu);
  if(r.next()>=.6)return {};
  int lead=(r.next()<.5?-1:1)*(5+int(std::floor(r.next()*4))),sign=r.next()<.5?-1:1;
  double aim=wrap(s.doorFoot+sign*(38+std::floor(r.next()*48))*TILE,w.width());
  vestiges::Zones zones{{w.spawnX,177},{s.shipX,190},{s.doorFoot,84}};
  if(s.habitation)zones.push_back({*s.habitation,122});
  const auto &f=s.field;
  if(f.site){zones.push_back({f.site->x,172});zones.push_back({f.site->habX+93,192});zones.push_back({vestiges::px(f.site->tx),76});}
  if(f.post)zones.push_back({f.post->base,128});
  for(const auto &q:s.ruins)zones.push_back({q.x,128});
  bool crowd=f.robots.size()>12;
  for(const auto &q:f.robots)zones.push_back({q.base,crowd?21.:q.cave?64.:140.});
  for(const auto &q:f.veins)zones.push_back({q.x,48});
  for(const auto &q:f.heatVeins)zones.push_back({vestiges::px(q.tx),48});
  for(const auto &q:p.trees)zones.push_back({double(q.x),40});
  for(const auto &q:p.plants)zones.push_back({double(q.x),40});
  int start=int(std::floor(aim/TILE)),lo=std::min(0,lead)-2,hi=std::max(0,lead)+2;
  for(double shrink:std::vector<double>(crowd?std::vector<double>{1,.5,0}:std::vector<double>{1})){
    for(int i=0;i<w.cols;++i){int tx=wrapi(start+sign*(i%2?-(i+1)/2:i/2),w.cols);bool ok=true;int min=INT_MAX,max=0;std::optional<int> last;
      for(int j=lo;j<=hi;++j){int col=wrapi(tx+j,w.cols),h=p.heights[col];min=std::min(min,h);max=std::max(max,h);bool clear=true;
        if(shrink)for(auto z:zones)if(vestiges::gap(w,vestiges::px(col),z[0])<=z[1]*shrink)clear=false;
        if(p.biomes[col]!=generation::IceWaste||s.wetColumns.count(col)||!clear||max-min>3||(last&&std::abs(h-*last)>1)||!w.at(col,h+1)){ok=false;break;}last=h;
      }
      if(!ok)continue;
      int end=wrapi(tx+lead,w.cols),top=p.heights[end];int a=w.at(end,top),b=w.at(end,top+1),c=w.at(end,top+2);
      if((a!=6&&a!=7)||(b!=6&&b!=7)||!c||c>=9)continue;
      return fit(s,tx,lead,"field");
    }
  }return {};
}
inline std::optional<Beacon> placeBeacon(const Snapshot &s,const J &own=J{},const J &loading=J{}){return placeBeacon(s,own,loading,own.type!=J::Null);}
inline J beaconRecord(const Snapshot &s,const std::optional<Beacon> &q,const weather::Field &w){
  if(!q)return {};
  auto j=catalog::object();catalog::put(j,"v",catalog::json(1));catalog::put(j,"star",catalog::json(s.starId));catalog::put(j,"body",catalog::json(s.body.body.id));catalog::put(j,"seed",catalog::json(s.planet.options.seed));catalog::put(j,"w",catalog::json(s.planet.world.cols));catalog::put(j,"tx",catalog::json(q->tx));catalog::put(j,"lead",catalog::json(q->lead));catalog::put(j,"y",catalog::json(q->y));catalog::put(j,"row",catalog::json(q->row));catalog::put(j,"stage",catalog::json(q->stage));
  if(q->stage=="online"){auto sky=catalog::object();catalog::put(sky,"wet",catalog::json(w.active));catalog::put(sky,"at",catalog::json(w.t));catalog::put(sky,"next",catalog::json(w.next));catalog::put(sky,"light",catalog::json(w.intensity));catalog::put(sky,"said",catalog::json(q->said));catalog::put(j,"sky",sky);}return j;
}
inline void resumeBeaconSky(std::optional<Beacon> &q,weather::Field &w,const J &rec){
  const auto &a=rec.get(u"sky"),&wet=a.get(u"wet"),&said=a.get(u"said"),&next=a.get(u"next"),&at=a.get(u"at"),&light=a.get(u"light");
  auto finite=[](const J &v){return v.type==J::Number&&std::isfinite(v.number);};
  if(!q||q->stage!="online"||wet.type!=J::Bool||said.type!=J::Bool||!finite(next)||next.number<25||next.number>95||!finite(at)||at.number<0||at.number>=next.number||!finite(light)||light.number<0||light.number>1)return;
  w.active=wet.boolean;w.t=at.number;w.next=next.number;w.intensity=light.number;w.kind=weather::Snow;q->said=!wet.boolean&&said.boolean;
}
inline bool snowNotice(std::optional<Beacon> &q,const weather::Field &w,bool worldVisible,double spaceBlend){
  if(!q||q->stage!="online")return false;
  if(w.active){q->said=false;
  return false;}
  if(q->said||w.kind!=weather::Snow||w.next-w.t>SNOW_LEAD||!worldVisible||spaceBlend>=.5)return false;
  q->said=true;
  return true;
}
inline bool beaconReserve(const World &w,const std::optional<Beacon> &q,double x,double padding=0){return q&&vestiges::gap(w,q->x+q->lead*TILE/2,x)<=std::abs(q->lead)*TILE/2+TILE+padding;}
inline bool beaconFoot(const Snapshot &s,const std::optional<Beacon> &q,int tx,int ty){
  if(!q)return false;
  int col=wrapi(tx,s.planet.world.cols);double top=s.crust.at(col)/TILE;
  return (vestiges::gap(s.planet.world,vestiges::px(col),q->x)<=TILE&&ty>=top&&ty<=top+1)||(q->stage=="field"&&col==q->end&&ty==q->row+1);
}
inline bool uncovered(const World &w,const std::optional<Beacon> &q){return q&&w.at(q->end,q->row-1)==0&&w.at(q->end,q->row)==0;}
struct Access {double x=0,y=0;bool free=true,inside=false,yard=false;};
inline std::optional<std::string> beaconNear(const World &w,const std::optional<Beacon> &q,const Access &e){
  if(!q||!e.free||e.inside||e.yard)return {};
  if(vestiges::gap(w,q->x,e.x)<27&&std::abs(e.y-q->y)<31)return q->stage=="carried"?"bFit":q->stage=="online"?"bRead":"bMast";
  if(q->stage=="field"&&vestiges::gap(w,q->ex,e.x)<28&&e.y>=(q->row-1)*TILE-19&&e.y<=(q->row+1)*TILE+12)return uncovered(w,q)?"bLift":"bDig";
  return {};
}
struct Event {
  std::string toast;int tone=0;
  const char *color="#98e0ed",*wave="triangle",*channel="world";
  double toastSeconds=3.4,toneSeconds=.1,gain=.16;
};
// Accepted core action yields the original UI event data; caller decides presentation.
inline std::optional<Event> useBeacon(const World &w,std::optional<Beacon> &q,const Access &e,const std::string &at){
  auto near=beaconNear(w,q,e);
  if(at.empty()||at=="bDig"||!near||at!=*near)return {};
  if(at=="bLift")q->stage="carried";else if(at=="bFit")q->stage="online";
  return Event{at=="bLift"?"bLifted":at=="bFit"?"bOnline":at=="bMast"?"bFollow":"bListening",at=="bFit"?760:490};
}
inline std::optional<std::string> logBearing(const World &w,const std::optional<Beacon> &q,const std::vector<vestiges::Site> &ruins,const std::string &insideSite,const std::string &room){
  if(!q||!q->lab||insideSite!=*q->lab||room!="lab")return {};
  for(const auto &r:ruins)if(r.id==*q->lab)return wrapDelta(r.doorX,q->x,w.width())<0?"bWest":"bEast";
  return {};
}
}
