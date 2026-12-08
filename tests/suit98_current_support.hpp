#pragma once
#include "reactor89_support.hpp"
#include "return93_support.hpp"
#include "../src/journey_panel.hpp"
// Fixture starts with explicit Native stock, then earns/spends via actual rooms.
// Profile always derived from CURRENT work; no maximum setters or injected credits.
static std::unique_ptr<J88>paidSuit98(){
 auto j=initial89();ck(j->capabilities().shots()==8,"98 initial station suit base");Adapter88 a{*j};capture(a);enter(a,"A-01");ck(j->exchange(true)&&j->recycle("scrap")==20,"98 earn20CR through real recycle");a.close();enter(a,"B-01");
 for(auto id:workshop::BRANCHES)ck(j->upgrade(id).empty(),"98 six paid workshop ranks");
 auto c=j->capabilities();ck(c.maxHealth()==120&&c.maxShield()==120&&c.maxJet()==120&&c.walkFactor()==1.1&&c.flightFactor()==1.1&&c.shots()==10,"98 derived current six-module suit");
 ck(j->station().session().yard().state().work.credits==2&&j->station().session().tool()->cap()==10,"98 paid18CR and same current charger");
 a.close();return j;
}
static std::unique_ptr<J88>returnedSuit98(){auto j=paidSuit98();Adapter88 a{*j};release(a);ck(j->acceptDeparture()&&j->beginReturn(),"98 actual paid suit departure and return owner");land93(*j);return j;}
