#pragma once
#include "workshop.hpp"
#include "reactor.hpp"
#include "alcaudon_model.hpp"
// Original1.7.50 exchange table; existing transactional economics/mill retained.
// Named items map to stable native IDs, never original JS object order.
namespace vy::supply {
using J=catalog::J;
struct Context {bool walk=false;std::string node,near,kind,page;double saleTime=0,millTime=0;uint32_t seed=0;bool paused=false,invOpen=false,inside=false,travel=false,map=false;};
struct State {
 Inventory eva{16},cargo{32};workshop::Record work;workshop::Stats stats;
 double health=17,shield=23,jetFuel=31,shieldRechargeDelay=4;
 bool toolAvailable=true;std::vector<int>fitRequests; // boundary requests, not tool simulation
 double millCount=0;Context ctx;reactor::Record core;parts::Sources storage;alcaudon::Record alcaudon;
};
//254 Dev banco (entrada a la expedición; jamás en marcha): aplica las mejoras
//del taller, créditos y Alcaudón. Función pura sobre el registro, sin efectos
//ni publicaciones; los dueños la llaman en memoria o al sintetizar.
inline void devBenchGrantState(State&s,const workshop::DevSeed&seed){
 auto&w=s.work;
 for(int i=0;i<6;++i)w.levels[i]=std::max(w.levels[i],seed.work.levels[i]);
 w.mine=std::max(w.mine,seed.work.mine);
 for(int i=0;i<3;++i)w.env[i]=w.env[i]||seed.work.env[i];
 w.credits=std::max(w.credits,seed.work.credits);
 s.stats=workshop::suitStats(w);
 if(seed.ac){auto&a=s.alcaudon;a.issued=true;a.installed=true;a.hull=vy::alcaudon::HULL;a.shield=vy::alcaudon::SHIELD;a.laser=vy::alcaudon::LASER;a.missiles=vy::alcaudon::MISSILES;a.delay=0;}
 else if(seed.ammo){auto&a=s.alcaudon;if(a.installed){a.hull=vy::alcaudon::HULL;a.shield=vy::alcaudon::SHIELD;a.laser=vy::alcaudon::LASER;a.missiles=vy::alcaudon::MISSILES;a.delay=0;}}
}
inline bool atFixture(const State&s,const char*room,const char*target){return s.ctx.walk&&s.ctx.node==room&&s.ctx.near==target;}
inline bool atOrbe(const State&s){return atFixture(s,"A-01","drum");}
inline bool blocked(const State&s){return s.ctx.paused||s.ctx.invOpen||s.ctx.inside||s.ctx.travel||s.ctx.map;}
struct KitQuote {int avail=0;std::string why;std::optional<Inventory>stock;};
inline KitQuote shopQuote(const Inventory&inv){int n=reactor::spendable(inv,4);if(n<20)return {n,"ioShort",{}};auto next=inv;if(reactor::removeFree(next,4,20)!=20||next.add(5,1,true)!=1)return {n,"ioFull",{}};return {n,"",std::move(next)};}
inline std::string vendKit(State&s){if(!atOrbe(s)||s.ctx.saleTime>0||s.ctx.kind!="shop")return "ioNoSale";auto q=shopQuote(s.eva);if(!q.why.empty())return q.why;s.eva=std::move(*q.stock);s.ctx.saleTime=2.1;return "";}
struct Exchange {int cost=0,free=0,lots=0,remainder=0;};
struct ExchangeItem {const char*id;int item,cost;};
inline constexpr ExchangeItem EXCHANGE_ITEMS[]={{"scrap",3,1},{"iron",13,1},{"gold",14,1},{"copper",12,2},{"iolite",4,3},{"termoxita",2,4},{"vesperita",items::VESPERITA,4}};
inline std::optional<Exchange>exchangeQuote(const Inventory&inv,const std::string&id){
 for(const auto&q:EXCHANGE_ITEMS)if(id==q.id){int free=reactor::spendable(inv,q.item);return Exchange{q.cost,free,free/q.cost,free%q.cost};}
 return {};
}

inline int recycle(State&s,const std::string&id="scrap",const std::string&batch="all"){
 if(!atOrbe(s)||s.ctx.kind!="recycle"||s.ctx.saleTime>0||blocked(s))return 0;
 auto q=exchangeQuote(s.eva,id);auto balance=s.work.credits;if(!q||!q->lots||(batch!="one"&&batch!="all")||balance<0||balance>workshop::MAX_CREDITS)return 0;
 int credits=batch=="one"?1:q->lots;if(balance>workshop::MAX_CREDITS-credits)return 0;
 // Ascending slot order, NOT reactor/mill smallest-first order. Never mix materials.
 int item=-1;for(int i=0;i<int(std::size(items::catalog));++i)if(id==items::catalog[i].id)item=i;
 auto next=s.eva;int left=credits*q->cost;for(size_t i=0;i<next.slots.size()&&left;++i){auto&a=next.slots[i];if(!a||a.favorite||a.id!=item)continue;int n=std::min(left,a.n);if(!next.removeAt(i,item,n))return 0;left-=n;}if(left)return 0;s.eva=std::move(next);s.work.credits=balance+credits;return credits;
}
//147 Original1750 port_counter/orbe_metals. Quotes never mutate; publish only
// a complete protected-slot-aware candidate. Receipt is UI, not a paid resource.
inline constexpr int LOT_CR=10,LOT_UNITS=20;
inline std::string lotReason(const State&s){
 if(s.ctx.kind!="orbeOre"||!atOrbe(s)||s.ctx.saleTime>0||blocked(s))return "ioNoSale";
 if(s.ctx.page=="receipt")return "lotReceipt";
 if(s.work.credits<LOT_CR||s.work.credits>workshop::MAX_CREDITS)return "lotShort";
 if(s.eva.room(2,true)<LOT_UNITS)return "lotFull";return "";
}
inline std::string buyLot(State&s){auto why=lotReason(s);if(!why.empty())return why;auto next=s.eva;if(next.add(2,LOT_UNITS,true)!=LOT_UNITS)return "lotFull";std::string receipt="receipt";s.eva=std::move(next);s.work.credits-=LOT_CR;s.ctx.page.swap(receipt);return "";}
struct MetalQuote{int item=-1,price=0,free=0;std::string why;std::optional<int64_t>after;};
inline std::optional<MetalQuote>metalQuote(const State&s,const std::string&id){
 int item=id=="copper"?12:id=="iron"?13:-1;if(item<0)return {};
 MetalQuote q;q.item=item;q.price=item==12?1:2;q.free=reactor::spendable(s.eva,item);
 q.why=s.work.credits<0||s.work.credits>workshop::MAX_CREDITS?"orbeInvalid":s.work.credits<q.price?"orbeNoCash":s.eva.room(item,true)<1?"orbeNoRoom":"";
 if(q.why.empty())q.after=s.work.credits-q.price;return q;
}
inline int buyMetal(State&s,const std::string&id){
 if(s.ctx.kind!="orbeMetals"||!atOrbe(s)||s.ctx.saleTime>0||blocked(s))return 0;
 auto q=metalQuote(s,id);if(!q||!q->why.empty())return 0;
 auto next=s.eva;if(next.add(q->item,1,true)!=1)return 0;s.eva=std::move(next);s.work.credits=*q->after;return 1;
}
inline std::string fitUpgrade(State&s,const std::string&id){
 if(!atFixture(s,"B-01","bench")||s.ctx.kind!="workbench"||s.ctx.page=="env")return "ioNoSale";
 auto q=workshop::upgradeQuote(s.work,id,&s.eva);if(!q||!q->why.empty())return q?q->why:"ioNoSale";
 auto work=s.work;work.credits-=*q->price;if(id=="mine")work.mine=q->n+1;else work.levels[workshop::branch(id)]=q->n+1;
 auto requests=s.fitRequests;if(id=="charger"&&s.toolAvailable)requests.push_back(workshop::shotLimit(work));
 // ALL allocation and mineral debits finish on a private candidate before any
 // stock, balance, rank or fit request is published. Favorites/cargo stay intact.
 std::optional<Inventory>trial;if(q->copper||q->iron){trial.emplace(s.eva);if(reactor::removeFree(*trial,12,q->copper)!=q->copper||reactor::removeFree(*trial,13,q->iron)!=q->iron)return "evaMaterialsShort";}
 if(trial)s.eva=std::move(*trial);s.work=work;s.stats=workshop::suitStats(work);s.fitRequests=std::move(requests);return "";
}
inline std::string fitLiner(State&s,const std::string&id){if(!atFixture(s,"B-01","bench")||s.ctx.kind!="workbench"||s.ctx.page!="env"||blocked(s))return "ioNoSale";auto q=workshop::linerQuote(s.work,id);if(!q||!q->why.empty())return q?q->why:"ioNoSale";s.work.credits-=q->price;s.work.env[workshop::channel(id)]=true;return "";}
inline uint32_t millSerial(double n){return safeInteger(n)&&n>=0&&n<4294967295.?uint32_t(n):0;}
inline int millRoll(uint32_t seed,uint32_t serial){Rng rng(seed^((serial+1u)*0x85ebca6bu)^0x0e0a51d7u);return rng.next()<.5?2:4;}
struct Mix {int d=0,s=0,lo=0,hi=0,soil=0,stone=0;bool ready=false;};
inline Mix millQuote(const Inventory&inv,const J&want={}){int d=reactor::spendable(inv,6),s=reactor::spendable(inv,7),lo=std::max(0,8-s),hi=std::min(8,d);double n=want.type==J::Number&&std::isfinite(want.number)&&std::floor(want.number)==want.number?want.number:4;int soil=int(std::min(double(hi),std::max(double(lo),n)));return {d,s,lo,hi,soil,8-soil,d+s>=8};}
struct MillResult {std::string error;int ore=-1,soil=0,stone=0;};
inline MillResult millTrade(State&s,const J&want={}){if(!s.ctx.walk||s.ctx.near!="millHopper")return {"station",-1,0,0};auto q=millQuote(s.eva,want);if(!q.ready)return {"short",-1,0,0};auto serial=millSerial(s.millCount);int ore=millRoll(s.ctx.seed,serial);auto next=s.eva;if(reactor::removeFree(next,6,q.soil)!=q.soil||reactor::removeFree(next,7,q.stone)!=q.stone||next.add(ore,1,true)!=1)return {"space",-1,0,0};s.eva=std::move(next);s.millCount=millSerial(double(serial)+1);s.ctx.millTime=.95;return {"",ore,q.soil,q.stone};}
inline std::string buyCore(State&s){reactor::State r;r.core=s.core;r.eva=s.eva;r.cargo=s.cargo;r.credits=s.work.credits;r.storage=s.storage;r.service={s.ctx.kind,s.ctx.page,s.ctx.node,s.ctx.near,s.ctx.walk};auto why=reactor::buyCore(r);if(why.empty()){s.eva=std::move(r.eva);s.work.credits=r.credits;}return why;}
//165 1.8.1 alcaudon_model.js buyAlcaudon: shipyard + página shrike, M-01/coreCradle,
// sin modal, sin viaje. Débito atómico sobre una copia candidata; favorite=true igual
// que la web, para que el lote no se venda al moler chatarra por accidente.
inline std::string buyAlcaudon(State&s){
 if(s.ctx.kind!="shipyard"||s.ctx.page!="shrike"||!s.ctx.walk||s.ctx.node!="M-01"||s.ctx.near!="coreCradle"||blocked(s))return "acAtBench";
 auto q=alcaudon::alcaudonQuote(s.eva,&s.cargo,s.work.credits,s.alcaudon.issued,s.alcaudon.installed,s.storage);
 if(!q.why.empty())return q.why;
 s.eva=std::move(*q.stock);s.work.credits-=alcaudon::CREDITS;s.alcaudon.issued=true;return "";
}
} // namespace vy::supply
