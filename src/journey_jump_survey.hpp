#pragma once
#include "journey.hpp"
//152 Read-only original1750 jumpQuote mirror. This is NOT a drive/permission,
// transaction, reservation, charge deduction, or a navigation command.
namespace vy::expedition {
struct JourneyJumpSurvey {
 struct Quote {std::optional<int>cost,left;int charge=0;std::string why;};
 struct Reading {bool installed=false,navigate=false,cabin=false;int charge=0,evaOre=0,holdOre=0;};
 static Quote quote(const galaxy::Star&from,const galaxy::Star*to,const Reading&r){
  auto cost=galaxy::fare(&from,to);int charge=r.installed?reactor::units(r.charge):0;auto left=cost?std::optional<int>{charge-*cost}:std::nullopt;
  std::string why=!to?"range":to->id==from.id?"here":to->i>=32?"closed":!cost?"range":!r.navigate||!r.cabin?"orbit":!r.installed?"core":*left<0?"short":"";
  return {cost,left,charge,why};
 }
 static Reading read(const Journey&j){
  Reading r;reactor::Record core;
  if(j.phase()==Journey::Phase::Return){auto&f=j.returning();core=f.resources().state().core;auto&s=f.trajectory().ship();r.navigate=bool(j.orbit());r.cabin=reactor::inCabin({s.aboard(),false,f.outbound(),s.phase});}
  else if(j.phase()==Journey::Phase::Station)core=j.station().session().yard().state().core;
  else if(j.phase()==Journey::Phase::Flight){auto&s=j.flight().ship();r.navigate=bool(j.orbit());r.cabin=reactor::inCabin({s.aboard(),false,false,s.phase});}
  // Initial Native Flight has no paid expedition core. Never read a frozen
  // trajectory's old inventory/core as the current Return resource owner.
  r.installed=core.installed;r.charge=reactor::reserve(core).charge;
  if(j.phase()==Journey::Phase::Flight||j.phase()==Journey::Phase::Return||j.phase()==Journey::Phase::Station){r.evaOre=reactor::spendable(j.evaStock(),reactor::ORE_ITEM);r.holdOre=reactor::spendable(j.holdStock(),reactor::ORE_ITEM);}
  return r;
 }
 static std::string reason(const Quote&q){
  if(q.why=="here")return "Esta es tu estrella actual";
  if(q.why=="closed")return "Estrella fuera de las32 abiertas";
  if(q.why=="range")return "Fuera de radio: busca una escala";
  if(q.why=="orbit")return "Requiere cabina y orbita navegable";
  if(q.why=="core")return "Instala RI-01; no es fuel de maniobra";
  if(q.why=="short")return "RI-01 insuficiente; faltan "+std::to_string(-q.left.value_or(0));
  return "Condiciones cotizadas; cruce aun no integrado";
 }
};
} // namespace vy::expedition
