#pragma once
#include "star_system.hpp"
#include "web_json.hpp"
namespace vy::catalog {
using J=web::Json;
inline J object(){J v;v.type=J::Object;return v;}
inline J array(){J v;v.type=J::Array;return v;}
inline J json(const std::string &s){J v;v.type=J::String;v.string=web::u16(s);return v;}
inline J json(const char *s){return json(std::string(s));}
inline J json(double d){J v;v.type=J::Number;v.number=d;return v;}
inline J json(int d){return json(double(d));}
inline J json(uint32_t d){return json(double(d));}
inline J json(bool b){J v;v.type=J::Bool;v.boolean=b;return v;}
inline J json(const std::optional<std::string> &s){return s?json(*s):J{};}
inline J json(const std::vector<std::string> &s){auto v=array();for(const auto &x:s)v.values.push_back(json(x));return v;}
inline void put(J &o,const char *key,J v){o.put(web::u16(key),std::move(v));}
inline J json(const Station &s){
  auto o=object();put(o,"id",json(s.id));put(o,"kind",json(s.kind));put(o,"parent",json(s.parent));put(o,"fortress",json(s.fortress));
  put(o,"seed",json(s.seed));put(o,"name",json(s.name));put(o,"dist",json(s.dist));put(o,"ang",json(s.ang));put(o,"speed",json(s.speed));
  put(o,"r",json(s.r));put(o,"tint",json(s.tint));put(o,"schema",json(s.schema));
  auto nodes=object();
  for(const auto &n:s.nodes){auto a=object();put(a,"id",json(n.id));put(a,"type",json(n.type));put(a,"width",json(n.width));put(a,"code",json(n.code));
    auto doors=array();for(const auto &d:n.doors){auto b=object();put(b,"id",json(d.id));put(b,"x",json(d.x));put(b,"to",json(d.to));put(b,"arrive",json(d.arrive));doors.values.push_back(b);}put(a,"doors",doors);
    auto anchors=array();for(const auto &d:n.anchors){auto b=object();put(b,"id",json(d.id));put(b,"kind",json(d.kind));put(b,"room",json(d.room));put(b,"x",json(d.x));put(b,"floor",json(d.floor));put(b,"w",json(d.w));put(b,"h",json(d.h));anchors.values.push_back(b);}put(a,"anchors",anchors);
    put(a,"height",json(n.height));put(a,"skin",json(n.skin));put(a,"rib",json(n.rib));put(a,"windowSeed",json(n.windowSeed));put(a,"lamp",json(n.lamp));nodes.put(web::u16(n.id),a);
  }
  put(o,"nodes",nodes);put(o,"rooms",json(s.rooms));auto wings=object();put(wings,"A",json(s.wings[0]));put(wings,"B",json(s.wings[1]));put(o,"wings",wings);put(o,"shipX",json(s.shipX));
  auto hull=object();const char *names[]={"mast","crane","tanks","solar","bridge","sun"};for(int i=0;i<6;++i)put(hull,names[i],json(s.hull[i]));put(o,"hull",hull);put(o,"serial",json(s.serial));return o;
}
inline J json(const Celestial &b){
  auto o=object();put(o,"id",json(b.id));put(o,"kind",json(b.kind));put(o,"name",json(b.name));put(o,"seed",json(b.seed));put(o,"type",json(b.type));put(o,"widthTiles",json(b.width));put(o,"tamano",json(b.size));put(o,"dist",json(b.dist));put(o,"ang",json(b.ang));put(o,"speed",json(b.speed));put(o,"r",json(b.r));put(o,"tint",json(b.tint));put(o,"moons",json(b.moons));put(o,"parent",json(b.parent));put(o,"zone",json(b.zone));put(o,"temperatureC",json(b.temperature));
  if(b.rings){put(o,"rings",json(*b.rings));put(o,"ringTilt",json(b.ringTilt));}
  put(o,"danger",json(b.danger));if(b.fortress)put(o,"fortress",json(*b.fortress));return o;
}
inline J json(const System &s){
  auto o=object();put(o,"seed",json(s.seed));put(o,"yard",s.yard?json(*s.yard):J{});put(o,"seleneId",json(s.selene));
  auto band=object();put(band,"near",json(s.band.near));put(band,"far",json(s.band.far));put(band,"inner",json(s.band.inner));put(band,"outer",json(s.band.outer));put(o,"band",band);
  auto star=object();put(star,"name",json(s.starName));put(star,"r",json(20));put(star,"tint",json(s.starTint));put(o,"star",star);
  auto bodies=array(),ids=object();for(const auto &b:s.bodies){auto v=json(b);bodies.values.push_back(v);ids.put(web::u16(b.id),v);}if(s.yard)ids.put(web::u16(s.yard->id),json(*s.yard));
  put(o,"bodies",bodies);put(o,"porId",ids);put(o,"inicio",json(s.start));put(o,"fortalezas",json(s.fortresses));return o;
}
inline J json(const Layout &l){auto o=object();put(o,"cx",json(l.cx));put(o,"cy",json(l.cy));put(o,"escala",json(l.scale));put(o,"aplastar",json(l.flatten));put(o,"maxDist",json(l.maxDist));put(o,"gap",json(l.gap));put(o,"solarR",json(l.solarR));return o;}
inline J json(const Position &p){auto o=object();put(o,"x",json(p.x));put(o,"y",json(p.y));put(o,"r",json(p.r));return o;}
inline std::optional<Profile> profile(const std::string &key,bool port=false){
  if(key=="home")return {};
  if(key=="K")return Profile{"K","#ffad7c",.17,.44,port};
  if(key=="G")return Profile{"G","#ffdb8f",1./3,2./3,port};
  if(key=="A")return Profile{"A","#addcf9",.49,.83,port};
  throw std::runtime_error("Unknown catalogue stellar profile");
}
// Diagnostic native CLI, deliberately outside App: no SDL, assets, settings, saves or world.
inline J query(const std::vector<std::string> &args){
  std::string seedText,key="home",id;bool port=false,haveSeed=false;std::set<std::string> seen;
  for(size_t i=0;i<args.size();++i){
    const auto &a=args[i];if(!seen.insert(a).second)throw std::runtime_error("Duplicate catalogue option");
    if(a=="--catalog-port"){port=true;continue;}
    if(a!="--catalog-seed"&&a!="--catalog-profile"&&a!="--catalog-body")throw std::runtime_error("Catalogue query cannot be mixed with game options");
    if(++i==args.size())throw std::runtime_error("Missing catalogue option value");
    if(a=="--catalog-seed"){seedText=args[i];haveSeed=true;}else if(a=="--catalog-profile")key=args[i];else id=args[i];
  }
  if(!haveSeed||seedText.empty()||seedText.size()>10)throw std::runtime_error("Catalogue seed must be uint32");
  uint64_t n=0;for(char c:seedText){if(c<'0'||c>'9')throw std::runtime_error("Catalogue seed must be uint32");n=n*10+unsigned(c-'0');}
  if(n>4294967295ull)throw std::runtime_error("Catalogue seed must be uint32");
  if(port&&key=="home")throw std::runtime_error("Home already includes its historical yard");
  if(id.size()>64)throw std::runtime_error("Catalogue body id too long");
  auto s=makeSystem(uint32_t(n),"normal",profile(key,port));auto loc=resolve(s,id);auto l=layout(s,480,270);
  auto out=object();put(out,"mode",json("catalogue-read-only"));put(out,"localSaveBound",json(false));put(out,"system",json(s));put(out,"visitables",json(visitables(s)));put(out,"selected",json(loc.station?s.yard->id:s.bodies[loc.index].id));
  auto projection=object();put(projection,"layout",json(l));put(projection,"time",json(0));auto positions=object();for(const auto &key:visitables(s))positions.put(web::u16(key),json(position(s,resolve(s,key),0,l)));put(projection,"positions",positions);put(out,"projection",projection);return out;
}
} // namespace vy::catalog
