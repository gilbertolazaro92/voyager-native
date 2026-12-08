#pragma once
#include "reactor89_support.hpp"
#include "return93_support.hpp"
// Every resource is obtained through the real purchase/departure chain. No
// injected current core, cabin pose, station receipt or Native stock revival.
static std::unique_ptr<J88> purchasedReturn96(){
 auto j=purchase89();Adapter88 a{*j};release(a);ck(j->acceptDeparture(),"96 physically released purchased core");
 ck(j->beginReturn(),"96 current held resources become return owner");return j;
}
static std::string unchanged96(const J88&j){auto q=web::Parser{nonstock93(j)}.parse();catalog::put(q,"core",catalog::J{});return web::stringify(q);}
static int reserve96(const J88&j){return j.returning().resources().state().core.charge;}
static void conserved96(const J88&j){ck(j.evaStock().count(2)+j.holdStock().count(2)+reserve96(j)==131,"96 current ore plus reserve conserved including protected and hold");}
static void round96(const J88&j){auto b=Ar88::encode(j);auto re=Ar88::decode(b);ck(Ar88::encode(*re)==b&&re->modal().empty(),"96 exact Journey2 current resources roundtrip, ephemeral card closed");}
