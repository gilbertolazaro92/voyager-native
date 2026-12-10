#pragma once
#include "yard_visit.hpp"
#include <set>
//154 Dormant ordinary-station memory, NEVER a Session, receipt, inventory,
// account, tool, service permission, or seed supplied by a caller.
namespace vy::yard {
struct Region {
 uint64_t visits=0;std::vector<std::string>seen;double clock=0,sale=0,mill=0;
 void validate(uint32_t seed)const{
  auto need=[](bool b){if(!b)throw std::runtime_error("Invalid ordinary station memory");};
  need(visits>0&&std::isfinite(clock)&&clock>=0&&clock<=1e10&&std::isfinite(sale)&&sale>=0&&sale<=2.1&&std::isfinite(mill)&&mill>=0&&mill<=.95);
  auto def=catalog::makeYard(seed);std::set<std::string>unique;
  for(const auto&id:seen){bool found=false;for(const auto&node:def.nodes)if(node.id==id)found=true;need(found&&unique.insert(id).second);}
 }
 catalog::J json(uint32_t seed)const{
  validate(seed);auto j=catalog::object();catalog::put(j,"visits",catalog::json(std::to_string(visits)));catalog::put(j,"seen",catalog::json(seen));catalog::put(j,"clock",catalog::json(clock));catalog::put(j,"sale",catalog::json(sale));catalog::put(j,"mill",catalog::json(mill));return j;
 }
 static Region read(const catalog::J&j,uint32_t seed){
  auto need=[](bool b){if(!b)throw std::runtime_error("Invalid ordinary station memory");};
  need(j.type==catalog::J::Object&&j.keys.size()==5&&j.values.size()==5);for(auto k:{u"visits",u"seen",u"clock",u"sale",u"mill"})need(j.has(k));
  auto&v=j.get(u"visits");need(v.type==catalog::J::String&&v.string.size()<=20&&!v.string.empty());auto raw=web::narrow(v.string);Region r;r.visits=std::stoull(raw);need(std::to_string(r.visits)==raw);
  auto&rows=j.get(u"seen");need(rows.type==catalog::J::Array&&rows.values.size()<=64);for(const auto&id:rows.values){need(id.type==catalog::J::String&&id.string.size()<=64);r.seen.push_back(web::narrow(id.string));}
  auto number=[&](const char16_t*k){auto&n=j.get(k);need(n.type==catalog::J::Number);return n.number;};r.clock=number(u"clock");r.sale=number(u"sale");r.mill=number(u"mill");r.validate(seed);return r;
 }
};
}
