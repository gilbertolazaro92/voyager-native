#pragma once
#include "surface_extent.hpp"
// Native data-only galaxy. No travel, fuel deduction, local save adoption or scene changes.
namespace vy::galaxy {
using catalog::J;
inline constexpr const char *HOME="G00";
inline constexpr int BAND_SIZE=18,BAND_CHARGE=20;
struct Star {
  std::string id,name;
  int i=0,sector=0,x=0,y=0,spec=0;
  uint32_t seed=0;
  bool port=false;
};
struct Atlas {
  uint32_t seed=0;
  std::vector<Star> stars;
  const Star *find(const std::string &id)const{
    for(const auto &s:stars)if(s.id==id)return &s;
    return nullptr;
  }
};
inline Atlas makeGalaxy(uint32_t seed,double sectorCount=4){
  int count=std::isfinite(sectorCount)&&std::floor(sectorCount)==sectorCount?
    int(std::max(4.,std::min(12.,sectorCount))):4;
  std::vector<std::string> tags={"ASTER","BRUMA","CAEL","CALIMA","DENEB","DORIA","ELIA","ERID","ESTELA","FARO","GEMA","HALO","IRIS","IZAR","JASPE","KAIR","LUMEN","MAIA","MERID","NACAR","NAIRA","ONICE","ORIEL","PRISMA","QUILLA","RIGEL","SIRMA","TALOS","UMBRIA","VEGA","YARA","ZAFIR"};
  Rng r(seed^0x7c319e3au);
  for(int i=31;i>0;--i){int j=int(std::floor(r.next()*(i+1)));std::swap(tags[i],tags[j]);}
  std::vector<int> ports{0};
  for(int k=1;k<count;++k){Rng p(seed^(uint32_t(k)*0x5327acb1u));ports.push_back(8*k+int(std::floor(p.next()*8)));}
  const int cells[][2]={{3,1},{2,1},{1,0},{3,0},{0,1},{2,0},{0,0},{1,1}};
  Atlas a;a.seed=seed;
  for(int i=0;i<count*8;++i){
    int sector=i>>3;uint32_t sysSeed=seed+uint32_t(i)*0x9e3779b9u;Rng q(sysSeed^0x633a92e7u);
    int x=(cells[i%8][0]+(sector%2)*4)*14+int(std::floor(q.next()*6+.5))-3;
    int y=(cells[i%8][1]+(sector>>1)*2)*14+int(std::floor(q.next()*6+.5))-3;
    if(i==1){x=a.stars[0].x-14;y=a.stars[0].y+int(std::floor(q.next()*4+.5))-2;}
    int spec=i==0?1:int(std::floor(q.next()*3));
    std::string name=i==0?"SOL":i<32?tags[i]:tags[i%32]+"-"+std::to_string(sector+1);
    a.stars.push_back({"G"+(i<10?std::string("0"):std::string())+std::to_string(i),name,i,sector,x,y,spec,sysSeed,std::find(ports.begin(),ports.end(),i)!=ports.end()});
  }
  return a;
}
inline std::optional<int> fare(const Star *a,const Star *b){
  if(!a||!b)return {};
  // Double products preserve JS distance arithmetic without signed overflow.
  double x=double(a->x)-b->x,y=double(a->y)-b->y,d=x*x+y*y;
  if(d==0)return 0;
  for(int k=1;k<=3;++k)if(d<=double(BAND_SIZE*k)*(BAND_SIZE*k))return k*BAND_CHARGE;
  return {};
}
inline catalog::System systemFor(const Star &s,const std::string &kind="normal"){
  if(s.id==HOME)return catalog::makeSystem(s.seed,kind);
  if(s.spec<0||s.spec>2)throw std::runtime_error("Unknown stellar spectrum");
  auto p=*catalog::profile(s.spec==0?"K":s.spec==1?"G":"A",s.port);p.name=s.name;
  if(s.spec==0&&s.seed%3==0)p.inner=0;
  return catalog::makeSystem(s.seed,"normal",p);
}
inline horizons::System chartedSystem(const Star &s,const std::string &kind="normal",const J &records=catalog::object(),const J &loading=J{}){
  auto raw=systemFor(s,kind);std::string current;
  if(loading.truth()){
    const auto &v=loading.get(u"cuerpo");auto loc=catalog::resolve(raw,v.type==J::String?web::narrow(v.string):"");
    current=loc.station?raw.yard->id:raw.bodies[loc.index].id;
  }
  return horizons::resolveSurfaces(std::move(raw),records,loading,current);
}
inline J json(const Star &s){
  auto o=catalog::object();catalog::put(o,"id",catalog::json(s.id));catalog::put(o,"i",catalog::json(s.i));catalog::put(o,"sector",catalog::json(s.sector));
  catalog::put(o,"x",catalog::json(s.x));catalog::put(o,"y",catalog::json(s.y));catalog::put(o,"seed",catalog::json(s.seed));catalog::put(o,"name",catalog::json(s.name));catalog::put(o,"spec",catalog::json(s.spec));catalog::put(o,"port",catalog::json(s.port));return o;
}
inline J json(const Atlas &a){
  auto o=catalog::object(),stars=catalog::array(),ids=catalog::object();
  catalog::put(o,"v",catalog::json(1));catalog::put(o,"seed",catalog::json(a.seed));
  for(const auto &s:a.stars){auto v=json(s);stars.values.push_back(v);ids.put(web::u16(s.id),v);}catalog::put(o,"stars",stars);catalog::put(o,"byId",ids);return o;
}
inline std::string bearing(const Atlas &a,const Star &s){
  const char *digits="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";uint32_t n=a.seed;std::string root;
  do{root=digits[n%36]+root;n/=36;}while(n);return "V1-"+root+"-"+s.id;
}
struct Restored {Atlas atlas;std::string here=HOME;J away=catalog::object();};
inline Restored restoreChart(uint32_t seed,const J &save){
  Restored r;r.atlas=makeGalaxy(seed);const auto &data=save.get(u"galaxy");
  if(horizons::equalNumber(data.get(u"v"),1)){
    const auto &here=data.get(u"system");if(here.type==J::String&&r.atlas.find(web::narrow(here.string)))r.here=web::narrow(here.string);
    for(const auto &s:r.atlas.stars){const auto &p=data.get(u"away").get(web::u16(s.id));if(s.id!=r.here&&p.type==J::Object)r.away.put(web::u16(s.id),p);}
  }
  return r;
}
inline J json(const Restored &r){auto o=catalog::object();catalog::put(o,"atlas",json(r.atlas));catalog::put(o,"here",catalog::json(r.here));catalog::put(o,"away",r.away);return o;}
inline J chartState(const std::string &starId,const J &distant,const J &mark=J{}){
  if(distant.type!=J::Object)throw std::runtime_error("Distant records must be an object");
  auto j=catalog::object();catalog::put(j,"v",catalog::json(1));catalog::put(j,"system",catalog::json(starId));catalog::put(j,"away",distant);catalog::put(j,"mark",mark.truth()?mark:J{});return j;
}
}
