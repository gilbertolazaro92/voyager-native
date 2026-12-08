#pragma once
#include "catalog_json.hpp"
#include "planet_identity.hpp"
// Explicit provenance for NEW catalogue-start games. Never infer/adopt a local legacy world.
namespace vy::catalog {
struct Origin {uint32_t systemSeed=0;std::string body;int recipe=1;};
inline bool operator==(const Origin&a,const Origin&b){return a.systemSeed==b.systemSeed&&a.body==b.body&&a.recipe==b.recipe;}
inline Celestial originBody(const Origin&o){
 if(o.body.empty()||o.body.size()>8)throw std::runtime_error("Invalid catalogue origin id");
 auto s=makeSystem(o.systemSeed);auto b=s.find(o.body);
 if(o.recipe!=1&&o.recipe!=2)throw std::runtime_error("Unsupported catalogue surface recipe");
 if(!b||(b->kind!="planeta"&&b->kind!="luna")||!validPlanetType(b->type))throw std::runtime_error("A natural catalogue body is required");
 if(o.recipe==1&&(s.start!=o.body||b->kind!="planeta"||b->danger!=0||b->fortress.value_or(false)))throw std::runtime_error("Native25 only supports actual safe catalogue start");
 return *b;
}
inline Origin startOrigin(uint32_t seed){auto s=makeSystem(seed);return {seed,s.start};}
// Empty choice explicitly means the historical recommended-start recipe, never an invalid-id fallback.
inline Origin selectedOrigin(uint32_t seed,const std::string &body){
 if(body.empty())return startOrigin(seed);
 Origin o{seed,body,2};originBody(o);return o;
}
inline std::vector<std::string> originChoices(uint32_t seed){
 auto s=makeSystem(seed);std::vector<std::string> out{""};for(const auto &b:s.bodies)if(b.id!=s.start&&(b.kind=="planeta"||b.kind=="luna"))out.push_back(b.id);return out;
}
inline generation::Planet originPlanet(const Origin&o){
 originBody(o);return makeSurface(makeSystem(o.systemSeed),o.body);
}
inline void validateOrigin(const Origin&o,const PlanetIdentity&id){
 validateIdentity(id);auto b=originBody(o);const auto &p=id.options;generation::Options defaults;
 if(p.seed!=b.seed||p.type!=b.type||p.width!=b.width||p.baseWidth!=b.width||p.air!=defaults.air||p.ground!=defaults.ground)throw std::runtime_error("Catalogue origin does not match surface identity");
 // Fingerprint is checked by the ordinary identity regeneration/apply loader, not trusted here.
}
inline void writeOrigin(std::ostream&out,const Origin&o,const PlanetIdentity&id){validateOrigin(o,id);out<<(o.recipe==1?"CATALOG25 1 ":"CATALOG26 2 ")<<o.systemSeed<<' '<<o.body<<'\n';}
inline Origin readOrigin(std::istream&in,const PlanetIdentity&id,int native=25){
 if(native!=25&&native!=26)throw std::runtime_error("Unsupported origin native version");
 std::string tag,seed;int v;Origin o;
 if(!(in>>tag>>v>>seed>>o.body)||tag!=(native==26?"CATALOG26":"CATALOG25")||v!=(native==26?2:1)||!parseSeed(seed,o.systemSeed))throw std::runtime_error("Invalid catalogue origin record");
 o.recipe=native==26?2:1;validateOrigin(o,id);return o;
}
} // namespace vy::catalog
