#pragma once
#include "surface_restore.hpp"
#include "surface_runtime.hpp"
#include "weather.hpp"
#include "watch_pc.hpp"
#include "guardian_gate.hpp"
#include <memory>
#include <type_traits>

namespace vy::expedition {class SurfaceFlight;}

namespace vy::surface {
//102 Mechanical vegetation belongs to the surface, not to GL texture lifetime.
// A renderer may retain this shared view; it must not clear it on cache eviction.
struct Vegetation {
 std::vector<generation::Biome> nativeBiomes;
 bool sterile=false;
 std::vector<generation::Tree> nativeTrees;
 std::vector<bool> forestTrees;
 std::vector<generation::Plant> nativePlants;
 botany::Library treeLibrary; // derived, bounded CPU cache, not archive authority
};
// CPU-owned mutable Native surface. No SDL, IO, texture IDs, audio, pointer to
// another owner, transfer receipt, or borrowed liquid peer may be stored here.
// Fields remain explicit so existing App ordering/feedback does not change.
struct StateData {
 std::optional<grotto::Record>grotto; // v43 ledger; wrapper only, never replanned on load.
 std::optional<selene201::Record>selene;
 std::optional<notes200::Record>fieldNotes;
 bool beaconLogOpen=false; //199 ephemeral reading modal; archive closes it.
 std::optional<beacon198::Record>beacon;
 World world;ship::Passenger player;ship::Access access;
 PlanetIdentity activeIdentity;std::optional<catalog::Origin>catalogueOrigin;std::string planetName;
 feedback::Trail trail;std::vector<float>crust;
 prairie::Life prairieLife;sail::Flock sailLife;sail::Habitat sailHabitat;
 weather::Field weather;ecology::Tool floraTool;Rng floraRandom{1};
 std::optional<std::string>habitatName;
 std::optional<Inventory>habitatLocker;
 std::optional<habitat165::Visit>habitatVisit;
 std::optional<habitat164::Record>habitat;
 std::optional<int64_t>credits; // Initial authority, or private current Session projection.
 Inventory inventory;Inventory cargoHold{32};double surfaceShipX=0;
 water::Flow surfaceWater,surfaceLava;lava::Contact thermalContact;scorch::Marks thermalMarks;
 recovery::State rescue;recovery::Vital vital;combat::Field encounter;AimMemory padFireAim;
 std::optional<rooms::Record>rooms;
 uint64_t roomGeneration=0;int roomChest=-1; //159 ephemeral panel, never authority after reload.
 gate::State roomGate; //161 presentation only; guard.answer/drop remain durable.
 std::optional<watchroom::Runtime>roomRuntime;watchroom::pc::Memory roomAim;
 std::optional<ruins::Record>ruins;
 std::optional<vesper::Record>geodes;
 heat::Record heatVeins;std::optional<io::Record>ioliteVeins;
 std::optional<meadow::Record>meadowWatch;std::optional<probes::Record>probeField;book::Field fieldBook;
 double cameraX=0,cameraY=0,clock=0,played=0;drill::Run drillRun;
 std::string bornEdition; // 1.8.2 createdWith: sello con el que nació la partida (vacío ⇒ lo estampa save())
 bool reliefEnabled=false; //276 relieve de cueva: proyección en runtime de meta.relief (assemble); capture() sigue recibiendo el flag del owner, sin cambio de formato.
};
struct State:StateData {
 std::shared_ptr<Vegetation> vegetation=std::make_shared<Vegetation>();
 State()=default;
 // Simulation forks must NEVER share mutable flora or their derived caches.
 State(const State&o):StateData(o){if(!o.vegetation||o.surfaceWater.other||o.surfaceLava.other)throw std::runtime_error("Cannot fork borrowed or moved surface state");vegetation=std::make_shared<Vegetation>(*o.vegetation);}
 State(State&&)noexcept=default;
 State&operator=(State&&)noexcept=default;
 State&operator=(const State&o){if(this!=&o){State staged(o);swap(staged);}return *this;}
 void swap(State&o)noexcept{using std::swap;swap(static_cast<StateData&>(*this),static_cast<StateData&>(o));vegetation.swap(o.vegetation);}
private:
 friend class ::vy::expedition::SurfaceFlight;
 //109 This assembler accepts only already-restored values inside the owner chain.
 // Raw/untrusted data still goes through restore()/stage(), never this shortcut.
 static State assemble(const PlanetIdentity&identity,const std::string&name,World edited,const SaveMeta&meta,Habitat habitat,Systems systems,double width,double height){
  State s;s.grotto=meta.grotto;s.selene=meta.selene;s.fieldNotes=meta.fieldNotes;s.beacon=meta.beacon;s.activeIdentity=identity;s.catalogueOrigin=meta.origin;s.credits=meta.credits;s.habitat=meta.habitat;s.habitatVisit=meta.habitatVisit;s.habitatLocker=meta.habitatLocker;s.habitatName=meta.habitatName;s.planetName=name;
  s.world=std::move(edited);s.player=std::move(systems.passenger);s.access=std::move(systems.access);
  s.inventory=std::move(systems.inventory);s.cargoHold=std::move(systems.cargo);s.fieldBook=std::move(systems.book);
  s.surfaceShipX=systems.anchorX;s.trail=std::move(systems.trail);s.prairieLife=std::move(systems.prairie);s.sailLife=std::move(systems.sails);
  s.surfaceWater=std::move(systems.water);s.surfaceLava=std::move(systems.lava);s.heatVeins=std::move(systems.heat);
  s.rooms=std::move(systems.rooms);s.ruins=std::move(systems.ruins);s.geodes=std::move(systems.geodes);s.ioliteVeins=std::move(systems.iolite);s.meadowWatch=std::move(systems.meadow);s.probeField=std::move(systems.probes);
  s.rescue=std::move(systems.returns.first);s.vital=std::move(systems.returns.second);s.encounter=std::move(systems.combat);
  s.thermalContact=std::move(systems.contact);s.thermalMarks=std::move(systems.marks);
  s.crust=std::move(habitat.crust);s.floraRandom.a=habitat.random;
  s.vegetation->nativeBiomes=std::move(habitat.biomes);s.vegetation->sterile=habitat.sterile;
  s.vegetation->nativeTrees=std::move(habitat.trees);s.vegetation->nativePlants=std::move(habitat.plants);s.vegetation->forestTrees=std::move(habitat.forest);
  s.clock=meta.clock;s.played=meta.played;s.cameraX=meta.cameraX;s.cameraY=meta.cameraY;s.bornEdition=meta.bornEdition.value_or("");s.reliefEnabled=meta.relief.value_or(false);
  s.weather.reset(s.world,width,height);if(s.beacon)beacon198::resume(*s.beacon,s.weather);return s;
 }
public:
 static State stage(const generation::Planet&planet,World edited,const SaveMeta&meta,Habitat habitat,Systems systems,double width=480,double height=270){
  const auto identity=identify(planet);if(meta.origin)catalog::validateOrigin(*meta.origin,identity);
  return assemble(identity,planet.name,std::move(edited),meta,std::move(habitat),std::move(systems),width,height);
 }
 static State open(const std::string&raw,double width=480,double height=270){auto r=restore(raw);return stage(r.natural,std::move(r.world),r.meta,std::move(r.habitat),std::move(r.systems),width,height);}
 void replace(const std::string&raw,double width=480,double height=270){auto staged=open(raw,width,height);swap(staged);}
 Body body(){return {world,access,player,surfaceWater,surfaceLava,thermalContact,thermalMarks,rescue,vital,encounter,inventory,crust};}
 ToolView toolView(){auto&v=*vegetation;return {world,player,inventory,v.nativeTrees,v.nativePlants,v.forestTrees,v.treeLibrary,floraRandom,drillRun,floraTool,surfaceWater,surfaceLava,heatVeins,ioliteVeins,geodes?&*geodes:nullptr,ruins?&*ruins:nullptr,habitat?&*habitat:nullptr,beacon?&*beacon:nullptr,&crust,selene?&*selene:nullptr};}
 Ecosystem ecosystem(){auto&v=*vegetation;return {world,v.nativeBiomes,v.nativePlants,v.nativeTrees,prairieLife,sailLife,sailHabitat,v.treeLibrary,access,player,encounter};}
 int yield(int tile)const{if(tile==14&&ioliteVeins&&catalogueOrigin)return field::amountOfVein(catalog::originBody(*catalogueOrigin));return tileYield(tile,activeIdentity.options.type);}
 // Existing Native metadata only. Viewport defaults/weather and transient input
 // restart exactly as before App restore; this is NOT a complete Journey codec.
 // Capture is const: adjust a local access record, never move the live owner.
 SaveMeta capture(bool relief,uint64_t timestamp)const{
  const auto&v=*vegetation;SaveMeta m;m.grotto=grotto;m.selene=selene;m.fieldNotes=fieldNotes;if(beacon)m.beacon=beacon198::capture(*beacon,weather);m.habitatName=habitatName;m.habitatLocker=habitatLocker;m.habitatVisit=habitatVisit;m.habitat=habitat;m.credits=credits;m.identity=activeIdentity;m.origin=catalogueOrigin;m.inventory=inventory;m.cargoHold=cargoHold;
  m.flora=ecology::capture(v.nativeTrees,v.nativePlants,floraRandom.a);m.garden=cultivation::capture(v.nativeTrees);
  m.trail=trail.save();m.relief=relief;m.prairie=prairieLife;m.sails=sail::capture(sailLife,v.nativeTrees);m.book=fieldBook.capture(inventory,cargoHold);
  m.rooms=rooms;m.ruins=ruins;m.geodes=geodes;m.probes=probeField;m.meadow=meadowWatch;m.iolite=ioliteVeins;m.heat=heatVeins;m.water=surfaceWater;m.lava=surfaceLava;
  m.inLava=thermalContact.in;m.scorch=thermalMarks;m.combat=encounter;m.returns=std::make_pair(rescue,vital);m.surfaceShipX=surfaceShipX;
  auto a=access;a.y=ship::floor(world,a.x);m.access=ship::AccessState::capture(a,player);
  m.timestamp=timestamp;m.clock=clock;m.played=played;m.cameraX=cameraX;m.cameraY=cameraY;if(!bornEdition.empty())m.bornEdition=bornEdition;return m;
 }
 std::string save(bool relief,uint64_t timestamp)const{
  auto m=capture(relief,timestamp);int counts[5]{};for(int i=0;i<5;++i)counts[i]=inventory.count(bagItemIds[i]);
  auto bytes=serializePrototype(world,player,counts,&m);(void)parsePrototype(bytes);return bytes;
 }
};
static_assert(std::is_nothrow_move_constructible_v<StateData> && std::is_nothrow_move_assignable_v<StateData>,"Surface publication must not allocate");
} // namespace vy::surface
