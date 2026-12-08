#pragma once
#include "catalog_risk.hpp"
#include "station_plan.hpp"
#include "world_generation.hpp"
#include <set>
namespace vy::catalog {
inline constexpr double TAU = 3.141592653589793 * 2;
struct Orbit { double dist=0, ang=0, speed=0; int r=0; };
struct Celestial : Body, Orbit {
  std::string name, size, tint, zone;
  std::optional<std::string> parent;
  std::vector<std::string> moons;
  int width=0, temperature=0;
  std::optional<bool> rings, fortress;
  double ringTilt=0;
};
struct Band { double near=0, far=0, inner=0, outer=0; };
struct Profile {
  std::string name, color;
  double inner=1./3, outer=2./3;
  bool port=false;
};
struct System {
  uint32_t seed=0;
  std::optional<Station> yard;
  std::optional<std::string> selene;
  Band band;
  std::string starName="SOL", starTint="#ffd27a", start;
  std::vector<Celestial> bodies;
  std::vector<std::string> fortresses;
  const Celestial *find(const std::string &id) const {
    for (const auto &b:bodies) if(b.id==id) return &b;
    return nullptr;
  }
};
inline bool colorHex(const std::string &s) {
  if(s.size()!=7||s[0]!='#') return false;
  for(size_t i=1;i<s.size();++i) if(!((s[i]>='0'&&s[i]<='9')||(s[i]>='a'&&s[i]<='f')||(s[i]>='A'&&s[i]<='F')))return false;
  return true;
}
inline std::string blend(const std::string &a,const std::string &b,double t) {
  static const char *hex="0123456789abcdef";
  auto rgb=[](const std::string &s) {return unsigned(std::stoul(s.substr(1),nullptr,16));};
  unsigned x=rgb(a),y=rgb(b); std::string out="#";
  for(int shift:{16,8,0}) {
    double A=(x>>shift)&255,B=(y>>shift)&255;
    int v=int(std::floor(A+(B-A)*t+.5));out+=hex[v>>4];out+=hex[v&15];
  }
  return out;
}
inline Band solarBand(const std::vector<Celestial> &bodies,const std::optional<Profile> &profile) {
  std::vector<double> distances;
  for(const auto &b:bodies) if(b.kind=="planeta")distances.push_back(b.dist);
  if(distances.empty())throw std::runtime_error("Solar band needs planets");
  auto mm=std::minmax_element(distances.begin(),distances.end());
  Band b; b.near=*mm.first;b.far=*mm.second;double span=b.far-b.near;
  b.inner=b.near+span/3;b.outer=b.far-span/3;
  if(profile){b.inner=b.near+span*profile->inner;b.outer=b.near+span*profile->outer;}
  bool mild=false;for(double d:distances)if(d>=b.inner&&d<=b.outer)mild=true;
  if(!mild){
    double mid=profile?(b.inner+b.outer)/2:(b.near+b.far)/2,closest=distances.front();
    for(double d:distances)if(std::abs(closest-mid)>std::abs(d-mid))closest=d;
    b.inner=std::min(b.inner,closest);b.outer=std::max(b.outer,closest);
  }
  return b;
}
inline void classify(Celestial &body,double distance,const Band &band) {
  const auto &b=band;bool moon=body.kind=="luna";
  body.zone=distance<b.inner?"hot":distance>b.outer?"cold":"mild";
  double mean=body.zone=="hot"?52+(96*(b.inner-distance))/(b.inner-b.near):
              body.zone=="cold"?-35-(102*(distance-b.outer))/(b.far-b.outer):
              24-(19*(distance-b.inner))/(b.outer-b.inner);
  Rng rng(body.seed^0x2f5fc913u);double roll=rng.next();
  body.temperature=int(std::floor(mean+(moon?-12-24*roll:4*roll-2)+.5));
  body.type=body.zone=="hot"?"scorched":body.zone=="cold"?"frozen":!moon?"garden":body.temperature<-8?"frozen":"regolith";
  body.tint=body.type=="scorched"?"#df905b":body.type=="frozen"?"#9cc9ea":body.type=="garden"?"#6aa8a0":"#aaa1a6";
}
inline std::vector<std::string> assignFortress(std::vector<Celestial> &bodies,const std::string &start,uint32_t seed) {
  std::vector<size_t> planets,candidates;
  for(size_t i=0;i<bodies.size();++i)if(bodies[i].kind=="planeta"){
    bodies[i].fortress=false;planets.push_back(i);if(bodies[i].id!=start)candidates.push_back(i);
  }
  // Native catalogue ids are P0..P5. Numeric creation order, independent of vector order.
  auto rank=[&](size_t a,size_t b){return std::stoi(bodies[a].id.substr(1))<std::stoi(bodies[b].id.substr(1));};
  std::sort(candidates.begin(),candidates.end(),rank);
  if(candidates.empty())return {};
  Rng rng(seed^0x5be1f0a7u);
  size_t first=candidates[size_t(std::floor(rng.next()*candidates.size()))%candidates.size()];
  std::vector<size_t> chosen{first};
  if(planets.size()>=4&&candidates.size()>1&&rng.next()<.45){
    candidates.erase(std::find(candidates.begin(),candidates.end(),first));
    chosen.push_back(candidates[size_t(std::floor(rng.next()*candidates.size()))%candidates.size()]);
  }
  std::sort(chosen.begin(),chosen.end(),rank);std::vector<std::string> out;
  for(auto i:chosen){bodies[i].fortress=true;out.push_back(bodies[i].id);}return out;
}
inline System makeSystem(uint32_t seed,const std::string &initialType="normal",const std::optional<Profile> &profile={}) {
  if(!initialType.empty()&&initialType!="normal"&&initialType!="garden"&&initialType!="desert"&&initialType!="barren"&&initialType!="scorched"&&initialType!="frozen"&&initialType!="regolith")throw std::runtime_error("Invalid catalogue initial type");
  if(profile&&(!std::isfinite(profile->inner)||!std::isfinite(profile->outer)||profile->inner<0||profile->outer>=1||profile->inner>=profile->outer||profile->name.size()>64||!colorHex(profile->color)))throw std::runtime_error("Invalid stellar profile");
  System s;s.seed=seed;Rng rng(seed^0x517370u);
  int count=4+int(std::floor(rng.next()*3));double dist=62;
  std::vector<std::string> planetIds;std::set<std::string> lowMoons;
  const char *types[]={"normal","normal","desert","barren","normal"};
  for(int i=0;i<count;++i){
    Celestial b;b.id="P"+std::to_string(i);b.kind="planeta";
    b.type=i==0?(initialType.empty()?"normal":initialType):types[int(std::floor(rng.next()*5))%5];
    double size=rng.next();int widths[2];
    if(size<.28){b.size="pequeno";widths[0]=192;widths[1]=224;}
    else if(size<.62){b.size="mediano";widths[0]=288;widths[1]=320;}
    else if(size<.88){b.size="grande";widths[0]=448;widths[1]=512;}
    else{b.size="enorme";widths[0]=640;widths[1]=704;}
    b.name=generation::randomName(seed+uint32_t(i)*7919u);
    b.seed=i==0?seed:seed+uint32_t(i)*104729u+17u;
    b.width=widths[int(std::floor(rng.next()*2))%2];b.dist=dist;b.ang=rng.next()*3.141592653589793*2;
    b.speed=(.06+rng.next()*.07)/std::sqrt(dist/62);b.r=7+int(std::floor(rng.next()*7+.5));
    planetIds.push_back(b.id);s.bodies.push_back(b);size_t host=s.bodies.size()-1;
    int moons=rng.next()<.34?0:rng.next()<.72?1:2;
    for(int m=0;m<moons;++m){
      Celestial q;q.id=b.id+"L"+std::to_string(m);q.kind="luna";q.name=b.name+" "+char(98+m);
      q.seed=b.seed+uint32_t(m+1)*31337u;q.type=rng.next()<.5?"barren":"normal";
      const int widthsMoon[]={128,160,192};q.width=widthsMoon[int(std::floor(rng.next()*3))%3];q.size="luna";
      q.dist=b.r+12+m*9;q.ang=rng.next()*3.141592653589793*2;q.speed=.9+rng.next()*.8;
      q.r=3+int(std::floor(rng.next()*2+.5));q.tint="#b9c2cc";q.parent=b.id;
      if(q.type=="barren")lowMoons.insert(q.id);
      s.bodies.push_back(q);s.bodies[host].moons.push_back(q.id);
    }
    dist+=34+rng.next()*26;
  }
  s.band=solarBand(s.bodies,profile);
  // Parent orbit comes from the already-created catalogue; no terrain or body seed substitution.
  for(auto &b:s.bodies){double d=b.parent?s.find(*b.parent)->dist:b.dist;classify(b,d,s.band);}
  std::vector<size_t> hosts;
  for(size_t i=0;i<s.bodies.size();++i){auto &b=s.bodies[i];if(b.kind!="planeta")continue;
    Rng r(b.seed^0x157f46a9u);const char *colors[]={"#8bd6c8","#c09ae2","#e5af7d","#86baee","#ef997e","#a6bc90"};
    auto accent=colors[int(std::floor(r.next()*6))];b.tint=blend(b.tint,accent,.38);
    b.rings=r.next()<.34;double sign=r.next()<.5?-1:1;b.ringTilt=sign*(.15+r.next()*.26);
    if(!b.moons.empty())hosts.push_back(i);
  }
  if(!hosts.empty()){
    bool any=false,all=true;for(auto i:hosts){any=any||*s.bodies[i].rings;all=all&&*s.bodies[i].rings;}
    if(!any)s.bodies[hosts.back()].rings=true;
    if(hosts.size()>1&&all)s.bodies[hosts.front()].rings=false;
  }
  std::vector<std::string> moons;
  for(const auto &b:s.bodies)if(b.kind=="luna")moons.push_back(b.id);
  if(moons.empty()){
    size_t i=0;for(size_t j=0;j<s.bodies.size();++j)if(s.bodies[j].rings.value_or(false)){i=j;break;}
    auto &b=s.bodies[i];Celestial q;q.id=b.id+"L0";q.kind="luna";q.name=b.name+" b";q.seed=b.seed+31337u;
    q.type="barren";q.width=128;q.size="luna";q.dist=b.r+12;q.ang=.67;q.speed=1.1;q.r=4;q.parent=b.id;
    classify(q,b.dist,s.band);b.moons.push_back(q.id);s.bodies.insert(s.bodies.begin()+i+1,q);moons.push_back(q.id);
  }
  std::vector<std::string> viable,ringMoons;
  for(const auto &id:moons)if(lowMoons.count(id))viable.push_back(id);
  if(viable.empty())viable=moons;
  for(const auto &id:viable)if(s.find(*s.find(id)->parent)->rings.value_or(false))ringMoons.push_back(id);
  const auto &seleneHosts=ringMoons.empty()?viable:ringMoons;
  if(!profile){Rng r(seed^0x25129871u);s.selene=seleneHosts[size_t(std::floor(r.next()*seleneHosts.size()))%seleneHosts.size()];}
  if(!profile||profile->port)s.yard=makeYard(seed);
  Rng start(seed^0x27a4d891u);s.start=planetIds[size_t(std::floor(start.next()*planetIds.size()))%planetIds.size()];
  std::vector<Body> risk;for(const auto &b:s.bodies)risk.push_back(b);assignRisk(risk,s.start,seed);
  for(size_t i=0;i<risk.size();++i)s.bodies[i].danger=risk[i].danger;
  s.fortresses=assignFortress(s.bodies,s.start,seed);
  if(profile){s.starName=profile->name.empty()?"SOL":profile->name;s.starTint=profile->color;}
  return s;
}
// Raw makeSystem catalogue surface, BEFORE galaxy.resolveSurfaces expansion.
// Does not install a body into App or manufacture expedition/save identity.
inline generation::Planet makeSurface(const System &s,const std::string &id) {
  auto b=s.find(id);if(!b)throw std::runtime_error("Surface needs a natural catalogue body");
  generation::Options o;o.seed=b->seed;o.type=b->type;o.width=o.baseWidth=b->width;
  generation::Planet p(o);p.name=b->name;return p;
}
struct Location { bool station=false; size_t index=0; };
inline Location resolve(const System &s,const std::string &id="") {
  for(size_t i=0;i<s.bodies.size();++i)if(s.bodies[i].id==id)return {false,i};
  if(s.yard&&s.yard->id==id)return {true,0};
  for(size_t i=0;i<s.bodies.size();++i)if(s.bodies[i].id==s.start)return {false,i};
  if(s.bodies.empty())throw std::runtime_error("Empty native catalogue");
  return {};
}
inline std::vector<std::string> visitables(const System &s) {
  std::vector<std::string> out;for(const auto &b:s.bodies)out.push_back(b.id);if(s.yard)out.push_back(s.yard->id);return out;
}
struct Layout { double cx=0,cy=0,scale=0,flatten=0,maxDist=0,gap=0,solarR=0; };
inline Layout layout(const System &s,int w,int h) {
  if(w<240||w>4096||h<135||h>2160)throw std::runtime_error("Invalid catalogue viewport");
  Layout l;for(const auto &b:s.bodies)if(b.kind=="planeta")l.maxDist=std::max(l.maxDist,b.dist);
  if(l.maxDist<=0)throw std::runtime_error("Empty catalogue layout");
  l.solarR=std::floor(std::max(5.,std::min(14.,(h-128)*.09))+.5);l.gap=l.solarR+5;
  l.scale=std::min(1.,(w/2.-26-10-l.gap)/l.maxDist);
  double vertical=std::min(.46*l.scale,std::max(10.,h/2.-61-l.gap)/l.maxDist);
  l.cx=std::floor(w/2.+.5);l.cy=std::floor(h/2.+.5)-7;l.flatten=vertical/l.scale;return l;
}
struct Position { double x=0,y=0;int r=0; };
inline Position position(const System &s,Location loc,double time,const Layout &l) {
  if(!std::isfinite(time)||std::abs(time)>1e9)throw std::runtime_error("Invalid catalogue time");
  if(loc.station&&!s.yard)throw std::runtime_error("No station in catalogue");
  if(!loc.station&&loc.index>=s.bodies.size())throw std::runtime_error("Invalid catalogue index");
  double dist,ang,speed;int r;
  if(loc.station){const auto &b=*s.yard;dist=b.dist;ang=b.ang;speed=b.speed;r=b.r;}
  else{const auto &b=s.bodies[loc.index];dist=b.dist;ang=b.ang;speed=b.speed;r=b.r;
    if(b.kind=="luna"&&b.parent){
      auto pp=position(s,resolve(s,*b.parent),time,l);double a=ang+time*speed;
      return {pp.x+std::cos(a)*dist,pp.y+std::sin(a)*dist*.6,r};
    }
  }
  double a=ang+time*speed,rx=l.gap+dist*l.scale,ry=l.gap+dist*l.scale*l.flatten;
  return {l.cx+std::cos(a)*rx,l.cy+std::sin(a)*ry,r};
}
} // namespace vy::catalog
