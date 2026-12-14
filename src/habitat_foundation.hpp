#pragma once
#include "surface_state.hpp"
#include "habitat_survey.hpp"
namespace vy::surface {
inline habitat163::Snapshot habitatSnapshot(const State&v){
 habitat163::Snapshot s{v.world};const auto&p=v.player;s.playerX=p.x;s.playerY=p.y;s.playerWidth=p.w;s.shipX=v.access.x;s.free=v.access.free();s.onGround=p.onGround;s.hab=bool(v.habitat);
 for(const auto&t:v.vegetation->nativeTrees)if(!t.cut)s.trees.push_back(t.x);
 for(const auto&t:v.vegetation->nativePlants)if(!t.cut)s.plants.push_back(t.x);
 if(v.encounter.post)s.post=v.encounter.post->base;
 if(v.beacon){auto&q=v.beacon->site;s.reserved.push_back({wrap(q.x+q.lead*TILE/2,v.world.width()),std::abs(q.lead)*TILE/2+TILE,true});}
 if(v.selene){auto&q=*v.selene;s.reserved.push_back({q.x,88,true});s.reserved.push_back({wrap(q.habX+80,v.world.width()),92,true});s.reserved.push_back({(q.tx+.5)*TILE,16,true});}
 if(v.ruins)for(const auto&r:v.ruins->sites)s.reserved.push_back({r.x,r.kind=="lab"?61.:40.});
 if(v.ioliteVeins)for(const auto&q:v.ioliteVeins->veins)if(v.world.at(q.tx,q.ty)==14)s.veins.push_back(q.x);
 return s;
}
// Called ONLY on an owner's private candidate. No current-stock setter or IO.
inline bool foundHabitat(State&s,int slot,double offset){
 if(!std::isfinite(offset)||std::abs(offset)>174||!s.catalogueOrigin||slot<0||size_t(slot)>=s.inventory.slots.size()||s.rescue.phase||s.vital.health<=0||s.roomChest>=0||s.roomGate.modal||(s.rooms&&s.rooms->inside)||s.habitat||!s.access.free())return false;
 const auto&a=s.inventory.slots[size_t(slot)];if(!a||a.id!=5||a.favorite)return false;
 auto p=habitat163::footprint(habitatSnapshot(s),s.player.x+offset);if(!p.why.empty())return false;
 habitat164::Record h{s.catalogueOrigin->systemSeed,s.catalogueOrigin->body,p.x,p.y,p.feet,p.door,0};habitat164::validate(h,s.catalogueOrigin,s.world.width(),s.world.height());
 // Allocate record before changing this candidate's stock; owner commits both.
 s.habitat=std::move(h);if(!s.inventory.removeAt(slot,5,1))throw std::runtime_error("Habitat kit changed inside candidate");return true;
}
inline ship::Reservations habitatReservations(const State&s){ship::Reservations r;if(s.habitat)r.habitation=s.habitat->x;if(s.beacon)r.beacon=ship::Beacon{s.beacon->site.x,double(s.beacon->site.lead)};return r;}
}
