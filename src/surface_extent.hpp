#pragma once
#include "catalog_json.hpp"
// Original surface_extent v1. Data-only policy; no current game or filesystem access.
namespace vy::horizons {
using catalog::J;
inline int span(const std::string &size) {
  return size=="mediano"?96:size=="grande"?192:size=="enorme"?320:0;
}
inline double tier(const std::string &size) {
  return size=="mediano"?.34:size=="grande"?.66:size=="enorme"?.82:0;
}
struct Surface {
  catalog::Celestial body;
  int baseWidth=0;
};
inline int base(const Surface &b){return b.baseWidth?b.baseWidth:b.body.width;}
inline int proposedWidth(uint32_t systemSeed,const Surface &b){
  double t=b.body.kind=="planeta"?tier(b.body.size):0;
  if(!t)return base(b);
  Rng rng(b.body.seed^(systemSeed*0x85ebca6bu)^0x58ac7d93u);
  return rng.next()<t?std::min(1024,base(b)+span(b.body.size)):base(b);
}
inline int addedSpan(const Surface &b){return b.baseWidth?std::max(0,b.body.width-b.baseWidth):0;}
inline int fieldBudget(const Surface &b){return std::min(3,addedSpan(b)/96);}
inline int vestigeBudget(const Surface &b){
  if(b.body.kind!="planeta"&&b.body.kind!="luna")return 0;
  return b.body.kind=="luna"?std::max(1,fieldBudget(b)):fieldBudget(b);
}
inline double scaledQuota(double n,const Surface &b){
  return addedSpan(b)?std::ceil(n*b.body.width/b.baseWidth):n;
}
inline J surfaceStamp(const Surface &b){
  auto j=catalog::object();catalog::put(j,"v",catalog::json(1));catalog::put(j,"seed",catalog::json(b.body.seed));catalog::put(j,"w",catalog::json(b.body.width));return j;
}
inline bool equalNumber(const J &v,double n){return v.type==J::Number&&v.number==n;}
struct System {
  catalog::System catalogue;
  std::vector<int> bases;
  Surface at(size_t i)const{return {catalogue.bodies.at(i),bases.at(i)};}
  Surface body(const std::string &id)const{
    for(size_t i=0;i<catalogue.bodies.size();++i)if(catalogue.bodies[i].id==id)return at(i);
    throw std::runtime_error("Horizon requires a natural body id");
  }
};
// records must belong to THIS star. Presence (even null) locks historical terrain.
// A committed loading.entry is considered only for the active body and entry.v===1.
inline System resolveSurfaces(System s,const J &records,const J &loading=J{},const std::string &current=""){
  if(records.type!=J::Object)throw std::runtime_error("Horizon records must be a per-star object");
  if(s.bases.empty())s.bases.resize(s.catalogue.bodies.size());
  if(s.bases.size()!=s.catalogue.bodies.size())throw std::runtime_error("Horizon base count mismatch");
  for(size_t i=0;i<s.catalogue.bodies.size();++i){
    Surface b=s.at(i);int original=base(b);auto key=web::u16(b.body.id);
    bool own=records.has(key),active=loading.truth()&&current==b.body.id;
    const auto &entry=loading.get(u"entry");
    J stamp=own?records.get(key).get(u"surface"):
      active&&equalNumber(entry.get(u"v"),1)?entry.get(u"surface"):J{};
    s.bases[i]=original;
    int maximum=b.body.kind=="planeta"?std::min(1024,original+span(b.body.size)):original;
    s.catalogue.bodies[i].width=own||active?
      (equalNumber(stamp.get(u"v"),1)&&equalNumber(stamp.get(u"seed"),b.body.seed)&&equalNumber(stamp.get(u"w"),maximum)?maximum:original):proposedWidth(s.catalogue.seed,b);
  }
  return s;
}
inline System resolveSurfaces(catalog::System s,const J &records,const J &loading=J{},const std::string &current=""){
  return resolveSurfaces(System{std::move(s),{}},records,loading,current);
}
inline J json(const System &s){
  if(s.bases.size()!=s.catalogue.bodies.size())throw std::runtime_error("Unresolved horizon");
  auto out=catalog::json(s.catalogue),bodies=catalog::array(),ids=catalog::object();
  for(size_t i=0;i<s.catalogue.bodies.size();++i){auto b=catalog::json(s.catalogue.bodies[i]);catalog::put(b,"baseWidth",catalog::json(s.bases[i]));bodies.values.push_back(b);ids.put(web::u16(s.catalogue.bodies[i].id),b);}
  if(s.catalogue.yard)ids.put(web::u16(s.catalogue.yard->id),catalog::json(*s.catalogue.yard));
  catalog::put(out,"bodies",bodies);catalog::put(out,"porId",ids);return out;
}
inline generation::Planet makeSurface(const System &s,const std::string &id){
  auto b=s.body(id);generation::Options o;o.seed=b.body.seed;o.type=b.body.type;o.width=b.body.width;o.baseWidth=base(b);
  generation::Planet p(o);p.name=b.body.name;return p;
}
}
