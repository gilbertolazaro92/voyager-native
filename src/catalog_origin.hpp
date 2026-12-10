#pragma once
#include "catalog_json.hpp"
#include "planet_identity.hpp"
#include "galaxy.hpp"
// Explicit provenance for NEW catalogue-start games. Never infer/adopt a local legacy world.
namespace vy::catalog {
//151 Explicit provenance for NEW profiled branches. Never infer this from a UI
// chart, terrain seed, name or a historical Native/Journey record.
struct StellarOrigin {uint32_t galaxySeed=0;int star=0;};
inline bool operator==(const StellarOrigin&a,const StellarOrigin&b){return a.galaxySeed==b.galaxySeed&&a.star==b.star;}
inline bool operator!=(const StellarOrigin&a,const StellarOrigin&b){return !(a==b);}
struct Origin {uint32_t systemSeed=0;std::string body;int recipe=1;std::optional<StellarOrigin>stellar;std::optional<int>surfaceWidth;};
inline galaxy::Star originStar(uint32_t seed,const StellarOrigin&o){
 if(o.star<0||o.star>=32)throw std::runtime_error("Unsupported initial galaxy star");
 auto a=galaxy::makeGalaxy(o.galaxySeed);auto s=a.stars.at(size_t(o.star));
 if(s.seed!=seed)throw std::runtime_error("Stellar provenance/system seed mismatch");return s;
}
inline System originSystem(uint32_t seed,const std::optional<StellarOrigin>&stellar={}){if(!stellar)return makeSystem(seed);auto star=originStar(seed,*stellar);auto s=galaxy::systemFor(star);if(star.i==0)s.starTint="#ffdb8f";return s;}
inline System originSystem(const Origin&o){return originSystem(o.systemSeed,o.stellar);}
inline bool operator==(const Origin&a,const Origin&b){return a.systemSeed==b.systemSeed&&a.body==b.body&&a.recipe==b.recipe&&a.stellar==b.stellar&&a.surfaceWidth==b.surfaceWidth;}
inline Celestial originBody(const Origin&o){
 if(o.body.empty()||o.body.size()>8)throw std::runtime_error("Invalid catalogue origin id");
 auto s=originSystem(o);auto b=s.find(o.body);
 if(o.stellar&&o.recipe!=2)throw std::runtime_error("Profiled worlds require explicit current recipe");
 if(o.recipe!=1&&o.recipe!=2)throw std::runtime_error("Unsupported catalogue surface recipe");
 if(!b||(b->kind!="planeta"&&b->kind!="luna")||!validPlanetType(b->type))throw std::runtime_error("A natural catalogue body is required");
 if(o.stellar&&b->fortress.value_or(false))throw std::runtime_error("Fortress origins deferred");
 if(o.recipe==1&&(s.start!=o.body||b->kind!="planeta"||b->danger!=0||b->fortress.value_or(false)))throw std::runtime_error("Native25 only supports actual safe catalogue start");
 if(o.surfaceWidth){
  int maximum=b->kind=="planeta"?std::min(1024,b->width+horizons::span(b->size)):b->width;
  if(!o.stellar||o.recipe!=2||(*o.surfaceWidth!=b->width&&*o.surfaceWidth!=maximum))throw std::runtime_error("Invalid fixed surface horizon");
 }
 return *b;
}
inline Origin startOrigin(uint32_t seed){auto s=makeSystem(seed);return {seed,s.start};}
// Empty choice explicitly means the historical recommended-start recipe, never an invalid-id fallback.
inline Origin selectedOrigin(uint32_t seed,const std::string &body,const std::optional<StellarOrigin>&stellar={}){
 if(!stellar&&body.empty())return startOrigin(seed);
 auto s=originSystem(seed,stellar);Origin o{seed,body.empty()?s.start:body,2,stellar};auto b=originBody(o);
 if(stellar&&b.fortress.value_or(false))throw std::runtime_error("Fortress origins deferred");return o;
}
inline std::vector<std::string> originChoices(uint32_t seed,const std::optional<StellarOrigin>&stellar={}){
 auto s=originSystem(seed,stellar);std::vector<std::string> out{""};for(const auto &b:s.bodies)if(b.id!=s.start&&(!stellar||!b.fortress.value_or(false))&&(b.kind=="planeta"||b.kind=="luna"))out.push_back(b.id);return out;
}
//155 Explicit first-visit seal. Never called by a loader or on a parked world.
inline Origin firstVisit(Origin o){auto b=originBody(o);if(!o.stellar||o.surfaceWidth)throw std::runtime_error("First horizon needs new profiled origin");o.surfaceWidth=horizons::proposedWidth(o.systemSeed,{b,b.width});return o;}
inline horizons::Surface originSurface(const Origin&o){auto b=originBody(o);int base=b.width;if(o.surfaceWidth)b.width=*o.surfaceWidth;return {b,base};}
inline generation::Planet originPlanet(const Origin&o){
 auto s=originSurface(o);generation::Options p;p.seed=s.body.seed;p.type=s.body.type;p.width=s.body.width;p.baseWidth=s.baseWidth;
 generation::Planet planet(p);planet.name=s.body.name;return planet;
}
inline void validateOrigin(const Origin&o,const PlanetIdentity&id){
 validateIdentity(id);auto b=originBody(o);const auto &p=id.options;generation::Options defaults;
 if(p.seed!=b.seed||p.type!=b.type||p.width!=o.surfaceWidth.value_or(b.width)||p.baseWidth!=b.width||p.air!=defaults.air||p.ground!=defaults.ground)throw std::runtime_error("Catalogue origin does not match surface identity");
 // Fingerprint is checked by the ordinary identity regeneration/apply loader, not trusted here.
}
inline void writeOrigin(std::ostream&out,const Origin&o,const PlanetIdentity&id){
 validateOrigin(o,id);out<<(o.recipe==1?"CATALOG25 1 ":o.surfaceWidth?"CATALOG26 4 ":o.stellar?"CATALOG26 3 ":"CATALOG26 2 ")<<o.systemSeed<<' '<<o.body;
 if(o.stellar)out<<' '<<o.stellar->galaxySeed<<' '<<o.stellar->star;
 if(o.surfaceWidth)out<<" 1 "<<originBody(o).seed<<' '<<*o.surfaceWidth;out<<'\n';
}
inline Origin readOrigin(std::istream&in,const PlanetIdentity&id,int native=25){
 if(native!=25&&native!=26)throw std::runtime_error("Unsupported origin native version");
 std::string tag,seed;int v;Origin o;
 if(!(in>>tag>>v>>seed>>o.body)||tag!=(native==26?"CATALOG26":"CATALOG25")||(native==26?(v!=2&&v!=3&&v!=4):v!=1)||!parseSeed(seed,o.systemSeed))throw std::runtime_error("Invalid catalogue origin record");
 o.recipe=native==26?2:1;
 if(v==3||v==4){std::string galaxy,index;uint32_t n=0;StellarOrigin star;if(!(in>>galaxy>>index)||!parseSeed(galaxy,star.galaxySeed)||!parseSeed(index,n)||n>=32)throw std::runtime_error("Invalid stellar origin record");star.star=int(n);o.stellar=star;}
 if(v==4){std::string revision,seed,width;uint32_t n=0,w=0;if(!(in>>revision>>seed>>width)||revision!="1"||!parseSeed(seed,n)||!parseSeed(width,w)||w>1024||n!=originBody(o).seed)throw std::runtime_error("Invalid fixed horizon stamp");o.surfaceWidth=int(w);}
 validateOrigin(o,id);return o;
}
} // namespace vy::catalog
