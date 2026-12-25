#pragma once
#include "yard_visit.hpp"
#include "yard_economy.hpp"
#include "cargo_command.hpp"
#include "alcaudon_model.hpp"
// Ordinary mechanical yard owner069. No public mutable Visit, modal or context injection.
namespace vy::yard {
class Session; //070 transaction coordinator; no new public mutable access.
class WorkshopVisit {
 friend class Session;
 friend class SessionArchive;
 Visit visit_;supply::State state_;std::string modal_,page_;
 supply::State staged()const{auto s=state_;auto n=visit_.near();s.ctx={visit_.walk(),visit_.node,n?n->to:"",modal_,page_,visit_.saleTime,visit_.millTime,visit_.def().seed,false,false,false,false,false};return s;}
 void publish(supply::State s){state_=std::move(s);visit_.saleTime=state_.ctx.saleTime;visit_.millTime=state_.ctx.millTime;auto q=state_.stats;visit_.eva.maxHealth=q.maxHealth;visit_.eva.maxShield=q.maxShield;visit_.eva.maxJet=q.maxJet;visit_.eva.walkFactor=q.walkFactor;visit_.eva.flightFactor=q.flightFactor;}
 static J crew(const supply::State&s,double fuel){auto j=catalog::object();catalog::put(j,"fuel",catalog::json(fuel));catalog::put(j,"health",catalog::json(s.health));catalog::put(j,"shield",catalog::json(s.shield));catalog::put(j,"jetFuel",catalog::json(s.jetFuel));catalog::put(j,"shieldRechargeDelay",catalog::json(s.shieldRechargeDelay));return j;}
 static J levels(const supply::State&s){return workshop::json(s.work).get(u"levels");}
public:
 WorkshopVisit(uint32_t systemSeed,supply::State s,double fuel=100):visit_(systemSeed,crew(s,fuel),{},levels(s)),state_(std::move(s)){
  if(!state_.eva.valid()||state_.eva.slots.size()!=16||!state_.cargo.valid()||state_.cargo.slots.size()!=32||state_.work.credits<0||state_.work.credits>workshop::MAX_CREDITS)throw std::runtime_error("Invalid owned workshop state");
  if(state_.work.mine<0||state_.work.mine>2)throw std::runtime_error("Invalid owned mining upgrade");
  for(auto n:state_.work.levels)if(n<0||n>3)throw std::runtime_error("Invalid owned workshop levels");
  state_.stats=workshop::suitStats(state_.work);state_.health=visit_.eva.health;state_.shield=visit_.eva.shield;state_.jetFuel=visit_.eva.jetFuel;state_.shieldRechargeDelay=visit_.eva.shieldRechargeDelay;
 }
 const Visit&visit()const{return visit_;}const supply::State&state()const{return state_;}const std::string&modal()const{return modal_;}const std::string&page()const{return page_;}
 void close(){modal_.clear();page_.clear();}
 bool exchange(bool open){if(open&&modal_=="shop"){modal_="recycle";return true;}if(!open&&modal_=="recycle"){modal_="shop";return true;}return false;}
 // Closed transitions: a caller cannot fabricate an ORBE context/modal.
 bool counter(const std::string&id){if(modal_=="shop"&&(id=="ore"||id=="metals")){modal_=id=="ore"?"orbeOre":"orbeMetals";page_.clear();return true;}if(id.empty()&&(modal_=="orbeOre"||modal_=="orbeMetals")){modal_="shop";page_.clear();return true;}return false;}
 std::string buyLot(){auto s=staged();auto why=supply::buyLot(s);if(why.empty()){std::string receipt="receipt";publish(std::move(s));page_.swap(receipt);}return why;}
 int buyMetal(const std::string&id){auto s=staged();int n=supply::buyMetal(s,id);if(n)publish(std::move(s));return n;}
 bool environment(bool open){if(modal_!="workbench")return false;page_=open?"env":"modules";return true;}
 std::string step(double dt,double move,bool a,bool b){if(!modal_.empty())return "";auto panel=visit_.step(dt,move,a,b);if(!panel.empty()){modal_=panel;page_=panel=="shipyard"?"reactor":panel=="chest"?"chest":"modules";}return panel;}
 //285 Cofre F0: la toma muta la mochila del taller y el registro de la visita;
 //se revalida igual que cargoChange antes de publicar.
 int fortChestTake(int slot,double qty){
  if(modal_!="chest"||!visit_.fortBoxOpenNow())return 0;
  auto s=state_;
  int n=visit_.fortTake(slot,qty,s.eva);
  if(n){if(!s.eva.valid()||s.eva.slots.size()!=16)throw std::runtime_error("Invalid staged fort chest take");publish(std::move(s));}
  return n;
 }
 void fortChestClose(){visit_.fortCloseBox();close();}
 //088 Derived from the real MooredShip/Visit, including cabin during capture/release.
 cargo::Context cargoContext()const{
  cargo::Context c;c.aboard=visit_.aboard();c.free=visit_.walk();c.phase=visit_.shipPhase();
  c.yard=true;c.yardD0=visit_.node=="D0";c.foot=visit_.doorFoot();c.footY=0;c.x=visit_.eva.x;c.y=visit_.eva.y;return c;
 }
 std::string cargoReason(cargo::Operation op,int index,int qty=1)const{
  if(!modal_.empty())return "service";
  return cargo::commandReason(state_.eva,state_.cargo,cargoContext(),op,index,qty);
 }
 cargo::Change cargoChange(cargo::Operation op,int index,int qty=1){
  auto why=cargoReason(op,index,qty);if(!why.empty())return {0,std::move(why),false};
  auto s=state_;auto r=cargo::change(s.eva,s.cargo,cargoContext(),op,index,qty);
  if(r.changed){if(!s.eva.valid()||!s.cargo.valid()||s.eva.slots.size()!=16||s.cargo.slots.size()!=32)throw std::runtime_error("Invalid staged yard cargo");publish(std::move(s));}return r;
 }
 //089 Systems card authority comes from this actual moored cabin, never catalogue UI.
 reactor::State reactorState()const{
  reactor::State r;r.core=state_.core;r.eva=state_.eva;r.cargo=state_.cargo;r.credits=state_.work.credits;r.storage=state_.storage;
  r.cabin={visit_.aboard(),false,false,visit_.shipPhase()};auto n=visit_.near();r.service={modal_,page_,visit_.node,n?n->to:"",visit_.walk()};return r;
 }
 std::string systemsReason(bool open)const{
  if(!open)return modal_=="systems"?"":"riAtCard";
  if(!modal_.empty())return "service";
  return reactor::inCabin(reactorState().cabin)?"":"riAboard";
 }
 bool systems(bool open){if(!systemsReason(open).empty())return false;if(open){modal_="systems";page_="reactor";}else close();return true;}
 std::string installReason(int index)const{if(!modal_.empty())return "service";return reactor::installReason(reactorState(),index);}
 reactor::ChargeQuote chargeQuote()const{
  auto r=reactorState();if(r.service.kind!="systems")return {"riAtCard",reactor::spendable(r.eva,reactor::ORE_ITEM),0};return reactor::chargeQuote(r);
 }
 cargo::Change reactorChange(bool install,int index=0){
  auto why=install?installReason(index):chargeQuote().why;if(!why.empty())return {0,std::move(why),false};
  auto r=reactorState();int n=1;
  if(install){why=reactor::installCore(r,index);if(!why.empty())return {0,std::move(why),false};}
  else {auto charged=reactor::rechargeCore(r);if(!charged.why.empty())return {0,std::move(charged.why),false};n=charged.n;}
  auto next=state_;next.eva=std::move(r.eva);next.core=r.core;
  if(!next.eva.valid()||next.eva.slots.size()!=16||next.core.charge<0||next.core.charge>reactor::CAPACITY||(!next.core.installed&&next.core.charge))throw std::runtime_error("Invalid staged station reactor");
  publish(std::move(next));return {n,"",true};
 }
 // La página del shipyard alterna RI-01 / AC-01 como las pestañas de la web;
 // sólo en modal shipyard y con page_ ya abierto por step().
 bool shipyardPage(bool shrike){if(modal_!="shipyard")return false;page_=shrike?"shrike":"reactor";return true;}
 std::string buyAlcaudon(){auto s=staged();auto why=supply::buyAlcaudon(s);if(why.empty())publish(std::move(s));return why;}
 std::string alcaudonReason(int index)const{
  if(!modal_.empty())return "service";
  return alcaudon::installReason(state_.eva,reactor::Cabin{visit_.aboard(),false,false,visit_.shipPhase()},state_.alcaudon,index);
 }
 std::string alcaudonChange(int index){
  auto why=alcaudonReason(index);if(!why.empty())return why;
  auto s=state_;auto cabin=reactor::Cabin{visit_.aboard(),false,false,visit_.shipPhase()};
  why=alcaudon::installAlcaudon(s.eva,s.alcaudon,cabin,index);if(!why.empty())return why; // sólo por carrera imposible
  publish(std::move(s));return "";
 }
 std::string vendKit(){auto s=staged();auto why=supply::vendKit(s);if(why.empty())publish(std::move(s));return why;}
 int recycle(const std::string&id="scrap",const std::string&batch="all"){auto s=staged();int n=supply::recycle(s,id,batch);if(n)publish(std::move(s));return n;}
 std::string upgrade(const std::string&id){auto s=staged();auto why=supply::fitUpgrade(s,id);if(why.empty())publish(std::move(s));return why;}
 std::string liner(const std::string&id){auto s=staged();auto why=supply::fitLiner(s,id);if(why.empty())publish(std::move(s));return why;}
 supply::MillResult mill(const J&want={}){if(modal_!="mineralMill")return {"station",-1,0,0};auto s=staged();auto r=supply::millTrade(s,want);if(r.error.empty())publish(std::move(s));return r;}
 std::string buyCore(){auto s=staged();auto why=supply::buyCore(s);if(why.empty())publish(std::move(s));return why;}
};
} // namespace vy::yard
