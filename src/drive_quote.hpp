#pragma once
#include "reactor.hpp"
#include "galaxy.hpp"
// jump_drive.jumpQuote1.6.11 prerequisite boundary ONLY. No engageDrive/arrival/payment.
namespace vy::drive {
inline constexpr int OPEN_STARS=32;
struct Quote {std::optional<int> cost,left;int charge=0;std::string why;};
inline Quote jumpQuote(const galaxy::Star*home,const galaxy::Star*star,bool canNavigate,const reactor::Cabin&cabin,const reactor::Record&core){
 auto cost=galaxy::fare(home,star);auto r=reactor::record(reactor::json(core));std::optional<int> left=cost?std::optional<int>{r.charge-*cost}:std::nullopt;
 std::string why=!star||!home?"range":star->id==home->id?"here":star->i>=OPEN_STARS?"closed":!cost?"range":!canNavigate||!reactor::inCabin(cabin)?"orbit":!r.installed?"core":*left<0?"short":"";
 return {cost,left,r.charge,why};
}
} // namespace vy::drive
