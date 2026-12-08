#pragma once
// Test-only lexical reference from frozen pre100App; not a JS oracle/new simulator.
// SHA256 before100/src/main.cpp: 293687a5f6d3a4179a89297a548f4365a6b13ae8c9e1f00175a945ebdd8113c9
static surface::Systems priorApp100(const generation::Planet&planet,World next,Player eva,const int*items,const SaveMeta&meta){
 std::optional<surface::Habitat>restoredHabitat;
    Inventory nextInventory = meta.inventory.value_or(Inventory{});
    if (!meta.inventory)
      for (int i = 0; i < 5; ++i)
        if (nextInventory.add(bagItemIds[i], items[i]) != items[i])
          throw std::runtime_error("Old counters exceed backpack capacity; start a new game");
    if (!nextInventory.valid() || nextInventory.slots.size() != 16)
      throw std::runtime_error("Invalid EVA backpack");
    Inventory nextCargo = meta.cargoHold.value_or(Inventory(32));
    if (!nextCargo.valid() || nextCargo.slots.size() != 32)
      throw std::runtime_error("Invalid cargo hold");
    book::Field nextBook; nextBook.bind(meta.book.value_or(book::Record{}),nextInventory,nextCargo);
    double nextShipX = meta.surfaceShipX ? *meta.surfaceShipX
                                         : ship::berth(next, planet.trees, next.spawnX + 6 * TILE);
    if (!ship::validX(nextShipX, next))
      throw std::runtime_error("Invalid surface Alondra");
    ship::Passenger nextPassenger;
    static_cast<Player &>(nextPassenger) = eva;
    nextPassenger.fallStartY = eva.y;
    ship::Access nextAccess;
    nextAccess.x = nextShipX;
    nextAccess.y = ship::floor(next, nextShipX);
    if (meta.access) {
      ship::validateAccessPlacement(*meta.access, next, eva, nextShipX);
      nextPassenger = meta.access->passenger(eva);
      nextAccess = meta.access->access;
    }
    //099 CPU ecology is fully staged before GL creation/publication. Both the
    // App and SurfaceFlight use the same restored cuts/garden/natural anchor.
    auto habitat=restoredHabitat?std::move(*restoredHabitat):surface::Habitat::build(planet,next,meta);
    if(habitat.anchorX!=nextShipX)throw std::runtime_error("Restored habitat anchor mismatch");
    uint32_t nextFloraRandom = habitat.random;
    feedback::Trail nextTrail;
    if(meta.trail)nextTrail.load(next,*meta.trail);
    prairie::Life nextPrairie;
    if(meta.prairie)nextPrairie=*meta.prairie;
    sail::Flock nextSails=meta.sails.value_or(sail::Flock{});
    auto nextWater=meta.water.value_or(water::Flow(next,false));nextWater.validate(next);nextWater.frost.validate(nextWater,next,planet);nextWater.frost.sync(nextWater,next);
    auto nextLava=meta.lava.value_or(water::Flow(next,false));nextLava.lava=true;water::validateLiquids(next,nextWater,nextLava);
    auto nextHeat=meta.heat.value_or(heat::Record{});
    auto nextProbes=meta.probes;
    auto nextMeadow=meta.meadow;
    auto nextIolite=meta.iolite;
    if(nextIolite){if(!meta.origin)throw std::runtime_error("Unowned iolite field");io::validate(*nextIolite,planet,*meta.origin,nextShipX,nextHeat);}
    if(nextProbes){if(nextMeadow||!meta.origin||!nextIolite||!meta.combat)throw std::runtime_error("Unowned probe field");probes::validate(*nextProbes,planet,*meta.origin,nextShipX,nextHeat,*nextIolite);probes::checkField(*nextProbes,planet,*meta.origin,nextShipX,*meta.combat);}
    if(nextMeadow){if(!meta.origin||!nextIolite)throw std::runtime_error("Unowned meadow watch");meadow::validate(*nextMeadow,planet,*meta.origin,nextShipX,nextHeat,*nextIolite);}
    auto nextReturns=meta.returns.value_or(std::make_pair(recovery::State{},recovery::Vital{}));nextReturns.first.validate(next.width(),next.height());nextReturns.second.validate();recovery::requirePair(nextReturns.first,nextReturns.second,&nextInventory);
    auto nextCombat=meta.combat.value_or(combat::Field{});nextCombat.validate(next,nextReturns.first.enabled,meta.origin&&meta.origin->recipe==2?40:8);
    if(nextCombat.patrolEnabled){auto roster=meta.origin?catalog::surfaceRoster(planet,nextShipX,*meta.origin):combat::createRoster(planet.world,(planet.options.type=="scorched"||planet.options.type=="frozen")?2:0,ship::foot(planet.world,nextShipX),combat::place(planet,ship::foot(planet.world,nextShipX)));if(nextProbes)roster=probes::roster(planet,*meta.origin,nextShipX);if(nextMeadow)meadow::append(roster,*nextMeadow);if(roster.size()!=nextCombat.robots.size())throw std::runtime_error("Patrol roster mismatch");for(size_t i=0;i<roster.size();++i){auto&a=roster[i];auto&b=nextCombat.robots[i];if(a.id!=b.id||a.wheel!=b.wheel||a.cave!=b.cave||a.base!=b.base||a.floor!=b.floor||a.phase!=b.phase||a.y0!=b.y0)throw std::runtime_error("Patrol site mismatch");}}
    if(nextCombat.enabled){auto expected=nextProbes?probes::place(planet,*meta.origin,nextShipX):meta.origin?std::optional<combat::Post>{}:combat::place(planet,ship::foot(next,nextShipX));if(bool(expected)!=bool(nextCombat.post)||(expected&&(expected->base!=nextCombat.post->base||expected->phase!=nextCombat.post->phase)))throw std::runtime_error("Probe placement mismatch");}
 surface::Systems out;
 out.inventory=std::move(nextInventory);
 out.cargo=std::move(nextCargo);
 out.book=std::move(nextBook);
 out.anchorX=std::move(nextShipX);
 out.passenger=std::move(nextPassenger);
 out.access=std::move(nextAccess);
 out.trail=std::move(nextTrail);
 out.prairie=std::move(nextPrairie);
 out.sails=std::move(nextSails);
 out.water=std::move(nextWater);
 out.lava=std::move(nextLava);
 out.heat=std::move(nextHeat);
 out.probes=std::move(nextProbes);
 out.meadow=std::move(nextMeadow);
 out.iolite=std::move(nextIolite);
 out.returns=std::move(nextReturns);
 out.combat=std::move(nextCombat);
 out.contact.in=meta.inLava;out.marks=meta.scorch.value_or(scorch::Marks{});
 if(!meta.scorch&&out.contact.in&&!out.access.aboard()){
  auto m=water::sampleLiquids(next,out.water,out.lava,out.passenger);if(m.hot){auto pose=scorch::pose(out.passenger,m,0);auto rig=eva::plates(pose,.8*out.passenger.evaScale);scorch::step(out.marks,out.lava,out.passenger,0,&rig);}
 }
 return out;
}
