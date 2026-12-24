#pragma once
#include "state.hpp"
#include <array>

//099 Complete existing Native load staging, not a new codec or a resource import.
// Natural recipe and edited world are deliberately distinct: derive anchored
// vegetation from the former, apply the saved ledger/garden against the latter.
namespace vy::surface {
struct Habitat {
 std::vector<generation::Tree>trees;
 std::vector<generation::Plant>plants;
 std::vector<bool>forest;
 std::vector<generation::Biome>biomes;
 std::vector<float>crust;
 bool sterile=false;
 double anchorX=0;
 uint32_t random=0;
 static Habitat build(const generation::Planet&natural,const World&edited,const SaveMeta&meta){
  if(edited.seed!=natural.world.seed||edited.cols!=natural.world.cols||edited.rows!=natural.world.rows||edited.original!=natural.world.original)
   throw std::runtime_error("Surface habitat recipe mismatch");
  Habitat out;out.trees=natural.trees;out.plants=natural.plants;out.biomes=natural.biomes;out.sterile=natural.sterile;out.crust=natural.world.surface;
  out.anchorX=meta.surfaceShipX?*meta.surfaceShipX:ship::berth(edited,natural.trees,edited.spawnX+6*TILE);
  if(!ship::validX(out.anchorX,edited))throw std::runtime_error("Invalid retained surface anchor");
  out.random=edited.seed^0x25ec0109u;
  if(meta.flora){ecology::validate(*meta.flora,natural);ecology::install(*meta.flora,out.trees,out.plants);out.random=meta.flora->random;}
  if(meta.garden)cultivation::install(*meta.garden,edited,natural,out.trees);
  out.forest.reserve(out.trees.size());for(const auto&t:out.trees)out.forest.push_back(out.biomes.at(wrapi(int(t.x/TILE),edited.cols))==generation::Template);
  return out;
 }
};
//100 Complete CPU materialization lifted from the real App installation path.
// Value-only (no pointers to World, SDL, audio, clock tick, or resource import).
// In SurfaceFlight these are HISTORICAL Native systems, never current Return stock.
struct Systems {
 Inventory inventory;Inventory cargo{32};book::Field book;
 double anchorX=0;ship::Passenger passenger;ship::Access access;
 feedback::Trail trail;prairie::Life prairie;sail::Flock sails;
 water::Flow water,lava;heat::Record heat;
 std::optional<rooms::Record>rooms;
 std::optional<ruins::Record>ruins;
 std::optional<vesper::Record>geodes;
 std::optional<probes::Record>probes;std::optional<meadow::Record>meadow;std::optional<io::Record>iolite;
 std::pair<recovery::State,recovery::Vital>returns;
 combat::Field combat;lava::Contact contact;scorch::Marks marks;
 Systems()=default;
 Systems(const generation::Planet&planet,World&next,const Player&eva,const int*items,const SaveMeta&meta,const Habitat&habitat){
    inventory = meta.inventory.value_or(Inventory{});
    if (!meta.inventory)
      for (int i = 0; i < 5; ++i)
        if (inventory.add(bagItemIds[i], items[i]) != items[i])
          throw std::runtime_error("Old counters exceed backpack capacity; start a new game");
    if (!inventory.valid() || inventory.slots.size() != 16)
      throw std::runtime_error("Invalid EVA backpack");
    cargo = meta.cargoHold.value_or(Inventory(32));
    if (!cargo.valid() || cargo.slots.size() != 32)
      throw std::runtime_error("Invalid cargo hold");
    book.bind(meta.book.value_or(book::Record{}),inventory,cargo);
    anchorX = meta.surfaceShipX ? *meta.surfaceShipX
                                         : ship::berth(next, planet.trees, next.spawnX + 6 * TILE);
    if (!ship::validX(anchorX, next))
      throw std::runtime_error("Invalid surface Alondra");
    
    static_cast<Player &>(passenger) = eva;
    passenger.fallStartY = eva.y;
    
    access.x = anchorX;
    access.y = ship::floor(next, anchorX);
    if (meta.access) {
      ship::validateAccessPlacement(*meta.access, next, eva, anchorX);
      passenger = meta.access->passenger(eva);
      access = meta.access->access;
    }
    if(habitat.anchorX!=anchorX)throw std::runtime_error("Restored habitat anchor mismatch");
    
    if(meta.trail)trail.load(next,*meta.trail);
    
    if(meta.prairie)prairie=*meta.prairie;
    sails=meta.sails.value_or(sail::Flock{});
    water=meta.water.value_or(water::Flow(next,false));if(water.other)throw std::runtime_error("Borrowed water peer in stored surface");water.validate(next);water.frost.validate(water,next,planet);water.frost.sync(water,next);
    lava=meta.lava.value_or(water::Flow(next,false));if(lava.other)throw std::runtime_error("Borrowed lava peer in stored surface");lava.lava=true;water::validateLiquids(next,water,lava);
    heat=meta.heat.value_or(heat::Record{});
    rooms=meta.rooms;ruins=meta.ruins;
    probes=meta.probes;
    meadow=meta.meadow;
    iolite=meta.iolite;geodes=meta.geodes;
    if(geodes){if(!meta.origin||!iolite)throw std::runtime_error("Unowned geode field");vesper::validate(*geodes,planet,*meta.origin,anchorX,heat,*iolite);}
    if(iolite){if(!meta.origin)throw std::runtime_error("Unowned iolite field");io::validate(*iolite,planet,*meta.origin,anchorX,heat);}
    if(probes){if(meadow||!meta.origin||!iolite||!meta.combat)throw std::runtime_error("Unowned probe field");probes::validate(*probes,planet,*meta.origin,anchorX,heat,*iolite);probes::checkField(*probes,planet,*meta.origin,anchorX,*meta.combat);}
    if(meadow){if(!meta.origin||!iolite)throw std::runtime_error("Unowned meadow watch");meadow::validate(*meadow,planet,*meta.origin,anchorX,heat,*iolite);}
    returns=meta.returns.value_or(std::make_pair(recovery::State{},recovery::Vital{}));returns.first.validate(next.width(),next.height());returns.second.validate();recovery::requirePair(returns.first,returns.second,&inventory);
    combat=meta.combat.value_or(combat::Field{});combat.validate(next,returns.first.enabled,meta.origin&&meta.origin->recipe==2?41:8);
    if(combat.patrolEnabled){auto roster=meta.origin?catalog::surfaceRoster(planet,anchorX,*meta.origin):combat::createRoster(planet.world,(planet.options.type=="scorched"||planet.options.type=="frozen")?2:0,ship::foot(planet.world,anchorX),combat::place(planet,ship::foot(planet.world,anchorX)));if(probes)roster=probes::roster(planet,*meta.origin,anchorX);if(meadow)meadow::append(roster,*meadow);if(roster.size()!=combat.robots.size())throw std::runtime_error("Patrol roster mismatch");for(size_t i=0;i<roster.size();++i){auto&a=roster[i];auto&b=combat.robots[i];if(a.id!=b.id||a.wheel!=b.wheel||a.cave!=b.cave||a.base!=b.base||a.floor!=b.floor||a.phase!=b.phase||a.y0!=b.y0)throw std::runtime_error("Patrol site mismatch");}}
    if(combat.enabled){auto expected=probes?probes::place(planet,*meta.origin,anchorX):meta.origin?std::optional<combat::Post>{}:combat::place(planet,ship::foot(next,anchorX));if(bool(expected)!=bool(combat.post)||(expected&&(expected->base!=combat.post->base||expected->phase!=combat.post->phase)))throw std::runtime_error("Probe placement mismatch");}
    contact.in=meta.inLava;marks=meta.scorch.value_or(scorch::Marks{});
    // Legacy scorch fallback is staged BEFORE any App/GL owner publication.
    if(!meta.scorch&&contact.in&&!access.aboard()){
      auto m=water::sampleLiquids(next,water,lava,passenger);if(m.hot){auto pose=scorch::pose(passenger,m,0);auto rig=eva::plates(pose,.8*passenger.evaScale);scorch::step(marks,lava,passenger,0,&rig);}
    }
 }
};
struct Restored {
 int version;
 generation::Planet natural;
 World world;
 Player player;
 std::array<int,5>items{};
 SaveMeta meta;
 Habitat habitat;
 Systems systems;
 explicit Restored(const SaveRecord&record):version(record.version),natural(planetForRecord(record)),world(natural.world){
  player.spawn(world);applyPrototype(record,world,player,items.data(),&meta);
  habitat=Habitat::build(natural,world,meta);
  systems=Systems(natural,world,player,items.data(),meta,habitat);
 }
};
inline Restored restore(const SaveRecord&record){return Restored(record);}
inline Restored restore(const std::string&bytes){return restore(parsePrototype(bytes));}
} // namespace vy::surface
