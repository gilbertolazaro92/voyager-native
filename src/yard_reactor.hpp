#pragma once
#include "yard_visit.hpp"
#include "reactor.hpp"
// In-memory owner connecting the actual mechanical visit to the067 purchase transaction.
// No App entry, no fake planet, no disk sidecar, no catalogue console as a service context.
namespace vy::yard {
class ReactorVisit {
 Visit visit_;
 reactor::State state_;
 std::string modal_,page_;
public:
 ReactorVisit(uint32_t systemSeed,reactor::State state,const J&crew={},const J&seen={},const J&levels={}):visit_(systemSeed,crew,seen,levels),state_(std::move(state)){}
 const Visit&visit()const{return visit_;}
 const reactor::State&state()const{return state_;}
 const std::string&modal()const{return modal_;}
 const std::string&page()const{return page_;}
 void close(){modal_.clear();page_.clear();}
 std::string step(double dt,double move,bool a,bool b){
  if(!modal_.empty())return ""; // A future caller must not advance the deck behind a service panel.
  auto panel=visit_.step(dt,move,a,b);if(!panel.empty()){modal_=panel;page_=panel=="shipyard"?"reactor":"";}return panel;
 }
 reactor::CoreQuote quote()const{return reactor::coreQuote(state_);}
 // No public string setter can fabricate room/near/phase. Modal only opens through Visit::step.
 std::string buy(){
  auto n=visit_.near();auto staged=state_;staged.service={modal_,page_,visit_.node,n?n->to:"",visit_.walk()};
  auto why=reactor::buyCore(staged);if(why.empty()){state_.eva=std::move(staged.eva);state_.credits=staged.credits;}return why;
 }
};
} // namespace vy::yard
