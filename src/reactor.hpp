#pragma once
#include "part_storage.hpp"
// reactor_model.js1.6.11 mechanical core. Not installed in App/native saves yet.
namespace vy::reactor {
using J=catalog::J;
inline constexpr int CORE_IO=30,CORE_CR=20,CAPACITY=100,BAND_CHARGE=20;
inline constexpr int CORE_ITEM=1,ORE_ITEM=2,IOLITE_ITEM=4;
struct Record {bool installed=false;int charge=0;};
inline int units(double n){return safeInteger(n)?int(std::clamp(n,0.,double(CAPACITY))):0;}
inline Record record(const J&raw){bool fitted=raw.get(u"installed").type==J::Bool&&raw.get(u"installed").boolean;const auto&v=raw.get(u"v"),&c=raw.get(u"charge");return {fitted,fitted&&v.type==J::Number&&v.number==2&&c.type==J::Number?units(c.number):0};}
inline J json(const Record&r){auto j=catalog::object();catalog::put(j,"v",catalog::json(2));catalog::put(j,"installed",catalog::json(r.installed));catalog::put(j,"charge",catalog::json(r.installed?units(r.charge):0));return j;}
struct Reading {int charge=0,jumps=0;std::string warning;std::array<int,5> segments{};};
inline Reading reserve(const Record&r){Reading q;q.charge=r.installed?units(r.charge):0;q.jumps=q.charge/BAND_CHARGE;q.warning=!r.installed?"":q.jumps==0?"riInsufficient":q.jumps==1?"riLast":"";for(size_t i=0;i<q.segments.size();++i)q.segments[i]=std::clamp(q.charge-int(i)*BAND_CHARGE,0,BAND_CHARGE);return q;}
struct Cabin {bool aboard=false,inside=false,travel=false;std::string phase="outside";};
inline bool inCabin(const Cabin&s){return s.aboard&&!s.inside&&!s.travel&&s.phase!="opening"&&s.phase!="closing"&&s.phase!="boarding"&&s.phase!="disembark";}
struct Service {std::string kind,page,node,near;bool walk=false;};
// Owned by value, no pointers to App, other sessions, world, files or remote progress.
struct State {
 Record core;
 Inventory eva{16},cargo{32};
 int64_t credits=0;
 parts::Sources storage;
 Cabin cabin;
 Service service;
};
inline int spendable(const Inventory&inv,int id){int n=0;for(auto&s:inv.slots)if(s&&s.id==id&&!s.favorite)n+=s.n;return n;}
inline int removeFree(Inventory&inv,int id,int n){
 if(n<1||!Inventory::item(id))return 0;
 std::vector<size_t> indices;for(size_t i=0;i<inv.slots.size();++i)if(inv.slots[i]&&inv.slots[i].id==id&&!inv.slots[i].favorite)indices.push_back(i);
 std::stable_sort(indices.begin(),indices.end(),[&](size_t a,size_t b){return inv.slots[a].n<inv.slots[b].n;});int left=n;
 for(auto i:indices){int k=std::min(inv.slots[i].n,left);if(!k)break;if(!inv.removeAt(i,id,k))break;left-=k;}return n-left;
}
struct CoreQuote {std::string why;std::optional<Inventory> stock;};
inline CoreQuote coreQuote(const State&s){
 if(s.core.installed||s.eva.has(CORE_ITEM)||s.cargo.has(CORE_ITEM)||parts::stored(s.storage,CORE_ITEM))return {"coreOwned",{}};
 if(spendable(s.eva,IOLITE_ITEM)<CORE_IO||s.credits<CORE_CR)return {"corePrice",{}};
 auto next=s.eva;if(removeFree(next,IOLITE_ITEM,CORE_IO)!=CORE_IO||next.add(CORE_ITEM,1)!=1)return {"coreFull",{}};
 return {"",std::move(next)};
}
inline std::string buyCore(State&s){
 // A drawing or a remote station plan does not satisfy a real yard visit.
 if(s.service.kind!="shipyard"||s.service.page=="shrike"||!s.service.walk||s.service.node!="M-01"||s.service.near!="coreCradle")return "coreAtLab";
 auto q=coreQuote(s);if(!q.why.empty())return q.why;
 s.eva=std::move(*q.stock);s.credits-=CORE_CR;return "";
}
inline std::string installReason(const State&s,double i){
 if(!inCabin(s.cabin))return "coreCabin";
 if(s.core.installed)return "coreOwned";
 if(!s.eva.index(i)||!s.eva.slots[size_t(i)]||s.eva.slots[size_t(i)].id!=CORE_ITEM)return "corePick";
 return s.eva.slots[size_t(i)].favorite?"coreUnmark":"";
}
inline std::string installCore(State&s,double i){
 auto why=installReason(s,i);if(!why.empty())return why;
 auto next=s.eva;if(!next.removeAt(i,CORE_ITEM,1))return "corePick";
 s.eva=std::move(next);s.core={true,0};return "";
}
struct ChargeQuote {std::string why;int free=0,n=0;};
inline ChargeQuote chargeQuote(const State&s){
 auto r=reserve(s.core);int free=spendable(s.eva,ORE_ITEM);std::string why=!s.core.installed?"riNotFitted":!inCabin(s.cabin)?"riAboard":r.charge>=CAPACITY?"riFull":free==0?(s.eva.has(ORE_ITEM)?"riMarked":"riNoOre"):"";
 return {why,free,why.empty()?std::min(CAPACITY-r.charge,free):0};
}
struct Recharge {int n=0;std::string why;std::optional<int> remaining;};
inline Recharge rechargeCore(State&s){
 if(s.service.kind!="systems"||s.service.page=="shrike")return {0,"riAtCard",{}};
 auto q=chargeQuote(s);if(!q.why.empty())return {0,q.why,{}};
 auto next=s.eva;if(removeFree(next,ORE_ITEM,q.n)!=q.n)return {0,"riNoOre",{}};
 s.eva=std::move(next);s.core.charge+=q.n;return {q.n,"",s.eva.count(ORE_ITEM)};
}
} // namespace vy::reactor
