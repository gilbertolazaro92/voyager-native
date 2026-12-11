#pragma once
// Included after Journey: fixed-operation staging, no raw resources/pose imports.
namespace vy::expedition {
inline std::string Journey::jumpReason(const std::string&id)const{
 if(bodyLeg_||phase()!=Phase::Return||!return_->arrived()||return_->outbound()||!modal().empty())return "paid-return-orbit";
 const auto&o=return_->trajectory().retainedMeta().origin;if(!o||!o->stellar)return "explicit-stellar-origin";
 auto from=catalog::originStar(o->systemSeed,*o->stellar);auto a=galaxy::makeGalaxy(o->stellar->galaxySeed);auto to=a.find(id);
 const auto&s=return_->trajectory().ship();auto core=return_->resources().state().core;
 stellar::JumpReading r;r.installed=core.installed;r.charge=core.charge;r.navigate=bool(orbit());r.cabin=reactor::inCabin({s.aboard(),false,false,s.phase});
 auto q=stellar::jumpQuote(from,to,r);if(!q.why.empty())return q.why;
 if(crossed_&&galaxySeed_!=o->stellar->galaxySeed)return "galaxy-mismatch";
 if(return_->surface_->rescue.phase||s.hatch>.001||s.ramp>.001||s.pilot<.999)return "sealed-cabin";
 auto origin=catalog::originBody(*o);if(origin.danger||origin.fortress.value_or(false))return "hostile-origin-not-integrated";
 auto sys=catalog::originSystem(to->seed,catalog::StellarOrigin{o->stellar->galaxySeed,to->i});auto dest=sys.find(sys.start);
 if(!dest||dest->danger||dest->fortress.value_or(false))return "hostile-arrival-not-integrated";
 auto old=away_.find(to->i);bool known=old!=away_.end()&&old->second.count(dest->id);
 if(!known&&galacticWorlds()>=MAX_GALACTIC_WORLDS)return "galactic-world-limit";
 if(old!=away_.end()&&old->second.size()-size_t(known)>MAX_PARKED)return "visited-world-limit";
 return "";
}
inline bool Journey::jump(const std::string&id){
 auto why=jumpReason(id);if(!why.empty())throw std::runtime_error("Salto: "+why);
 const auto origin=*return_->trajectory().retainedMeta().origin;const auto from=*origin.stellar;
 auto a=galaxy::makeGalaxy(from.galaxySeed);auto target=*a.find(id);auto cost=*galaxy::fare(&a.stars[size_t(from.star)],&target);
 catalog::StellarOrigin stellar{from.galaxySeed,target.i};auto system=catalog::originSystem(target.seed,stellar);
 auto distant=away_;Worlds worlds;auto at=distant.find(target.i);if(at!=distant.end()){worlds=at->second;distant.erase(at);}
 auto seen=worlds.find(system.start);auto raw=seen==worlds.end()?surface::FreshOrigin{target.seed,system.start,stellar,true,true}.native():seen->second;
 if(seen!=worlds.end())validateParked(raw,target.seed,system.start,stellar);
 auto physical=SurfaceFlight::open(raw);physical->ground_=physical->materialize();
 auto&to=*physical->ground_;const auto&old=*return_->surface_;
 to.credits=old.credits?old.credits:to.credits;to.inventory=old.inventory;to.cargoHold=old.cargoHold;to.fieldBook=old.fieldBook;
 to.fieldBook.bind(old.fieldBook.capture(old.inventory,old.cargoHold),to.inventory,to.cargoHold);
 auto frame=std::make_unique<SurfaceFlight::Frame>();auto&s=frame->ship;s=ship::Flight(to.access);s.x=to.surfaceShipX;s.y=ship::floor(to.world,s.x)-ship::SPACE_ALT;s.targetY=s.y;
 s.phase="flight";s.ramp=s.hatch=0;s.pilot=1;s.gear=0;s.fuel=return_->trajectory().ship().fuel;s.altitudeAt(to.world);
 frame->eva=return_->trajectory().passenger();frame->eva.x=s.x;frame->eva.y=s.y-24*MODEL_SCALE;frame->eva.vx=frame->eva.vy=frame->eva.power=0;frame->eva.onGround=false;
 SurfaceFlight::syncGround(to,*frame);SurfaceFlight::validate(*frame);physical->origin_=std::make_unique<SurfaceFlight::Frame>(*frame);physical->live_.swap(frame);
 // History never imports the bags just carried above. Only one paid receipt.
 auto clean=SurfaceFlight::open(raw);clean->ground_=clean->materialize();auto history=SurfaceFlight::open(parkedNative(*clean));history->live_=std::make_unique<SurfaceFlight::Frame>(*physical->live_);
 const auto anchor=return_->departure_->retainedSurfaceHistory().retainedMeta().origin->stellar;
 auto held=anchor==std::optional<catalog::StellarOrigin>{stellar}?StationArchive::stageNaturalHeld(*return_->departure_,*history):StationArchive::stageHeld(*return_->departure_);
 auto paid=std::unique_ptr<ReturnFlight>(new ReturnFlight(std::move(held),std::move(history)));
 paid->debitCrossing(cost);paid->surface_=std::move(physical->ground_);ReturnFlight::current(*paid->surface_,*paid->departure_,*paid->trajectory_);paid->syncPhysical();paid->surfaceActive_=true;paid->elapsed_=ReturnFlight::DURATION;
 recovery::requirePair(paid->surface_->rescue,paid->surface_->vital,&paid->surface_->inventory,paid->capabilities());
 auto source=return_->frozenEnvironment();source->ground_=source->materialize();auto inert=parkedNative(*source);validateParked(inert,origin.systemSeed,origin.body,origin.stellar);
 auto parked=parked_;parked[origin.body]=std::move(inert);distant[from.star]=std::move(parked);worlds.erase(system.start);
 // Every allocation, validation and debit belongs to candidates above. The
 // repository stages/encodes this WHOLE arrival before rename, then swaps owner.
 return_.swap(paid);parked_.swap(worlds);away_.swap(distant);galaxySeed_=from.galaxySeed;crossed_=true;return true;
}
}
