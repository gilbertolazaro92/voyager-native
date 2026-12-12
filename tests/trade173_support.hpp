#pragma once
#include "station88_support.hpp"
#include "../src/journey_trade.hpp"
static std::string source173(bool full=false,bool poor=false){
 auto r=parsePrototype(doorstep(native(29)));auto p=planetForRecord(r);Player e;e.spawn(p.world);SaveMeta m;int bag[5]{};applyPrototype(r,p.world,e,bag,&m);m.inventory=Inventory{};m.cargoHold=Inventory{32};
 if(full){m.credits=100;for(auto&q:m.inventory->slots)q={7,64,true};m.inventory->slots[0]={4,50,false};}
 else if(!poor){auto&v=m.inventory->slots;v[0]={3,40,false};v[1]={13,12,false};v[2]={13,9,true};v[3]={12,12,false};v[4]={12,9,true};v[5]={4,50,false};v[6]={4,15,true};v[7]={2,17,false};v[8]={2,11,true};v[9]={14,5,false};v[10]={items::VESPERITA,8,false};}
 m.cargoHold->slots[31]={13,64,false};for(int i=0;i<5;++i)bag[i]=m.inventory->count(bagItemIds[i]);return serializePrototype(p.world,e,bag,&m);
}
static auto station173(bool full=false,bool poor=false){auto j=J88::open(source173(full,poor));ck(j->context(),"173 fixture boards real ship");for(int n=0;n<1000&&!j->flight().ship().seated();++n)j->stepFlight(.025);ck(j->primary(),"173 fixture ignition");for(int n=0;n<2000&&!j->flight().orbit();++n)j->stepFlight(.025,0,-1);ck(bool(j->flight().orbit()),"173 fixture real orbit");auto system=catalog::makeSystem(j->flight().orbit()->systemSeed);j->beginTransit(system.yard->id);j->stepTransit(1);j->stepTransit(1);ck(j->acceptArrival(),"173 actual ordinary S0 arrival");Adapter88 a{*j};capture(a);enter(a,"A-01");return j;}
