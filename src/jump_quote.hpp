#pragma once
#include "galaxy.hpp"
#include "reactor.hpp"
//153 Shared PURE original1750 quote, not a reservation or drive authority.
namespace vy::stellar {
struct JumpQuote {std::optional<int>cost,left;int charge=0;std::string why;};
struct JumpReading {bool installed=false,navigate=false,cabin=false;int charge=0,evaOre=0,holdOre=0;};
inline JumpQuote jumpQuote(const galaxy::Star&from,const galaxy::Star*to,const JumpReading&r){
 auto cost=galaxy::fare(&from,to);int charge=r.installed?reactor::units(r.charge):0;auto left=cost?std::optional<int>{charge-*cost}:std::nullopt;
 std::string why=!to?"range":to->id==from.id?"here":to->i>=32?"closed":!cost?"range":!r.navigate||!r.cabin?"orbit":!r.installed?"core":*left<0?"short":"";
 return {cost,left,charge,why};
}
}
