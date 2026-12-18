#pragma once
#include "surface_state.hpp"
#include "beacon_surface.hpp"
#include "catalog_surface_game.hpp"
#include "grotto_field.hpp"
//117 Shared CPU recipe lifted verbatim from App::newGame116. Fresh games ONLY;
// no loader, legacy activation, runtime tick or restored terrain enters here.
namespace vy::surface {
struct FreshGame {generation::Planet natural;World world;Player player;std::array<int,5>items{};SaveMeta meta;};
inline FreshGame prepareFresh(const Config&config,const std::optional<catalog::Origin>&explicitOrigin={},bool exteriors=false){
  generation::Options options;
  options.seed = config.seed;
  if(!validPlanetType(config.planetType))throw std::runtime_error("Invalid planet recipe");
  options.type=config.planetType;
  if(config.planetExtra!=0&&config.planetExtra!=96&&config.planetExtra!=192&&config.planetExtra!=320)throw std::runtime_error("Invalid horizon");
  options.baseWidth=256;options.width=256+config.planetExtra;
  auto origin=explicitOrigin?explicitOrigin:config.catalogStart?std::optional<catalog::Origin>{catalog::selectedOrigin(config.seed,config.catalogBody)}:std::nullopt;
  generation::Planet planet=origin?catalog::originPlanet(*origin):generation::Planet(options);
  options=planet.options;
  if (!origin && options.seed == 12345 && options.type=="normal" && !config.planetExtra)
    generation::verifyInitialWorld(planet.world);
  Player eva;
  eva.spawn(planet.world);
  int items[5]{};
  SaveMeta meta;
  meta.origin=origin;
  meta.heat=heat::Record{};
  World next=planet.world;
  if(options.type=="scorched"){
    meta.heat->enabled=true;
    double berth=ship::berth(planet.world,planet.trees,planet.world.spawnX+6*TILE);
    meta.heat->veins=heat::survey(next,planet.heights,berth,planet.options.baseWidth);
  }
  if(origin&&origin->recipe==2&&config.catalogIolite){
    double landing=ship::berth(planet.world,planet.trees,planet.world.spawnX+6*TILE);
    meta.iolite=io::generate(planet,*origin,landing,*meta.heat);io::install(next,*meta.iolite);
  }
  if(meta.iolite&&origin){double berth=ship::berth(planet.world,planet.trees,planet.world.spawnX+6*TILE);meta.geodes=vesper::generate(planet,*origin,berth,*meta.heat,*meta.iolite);vesper::install(next,*meta.geodes);}
  meta.relief=true;
  meta.prairie=prairie::Life{};
  meta.prairie->reset(planet,ship::berth(planet.world,planet.trees,planet.world.spawnX+6*TILE));
  meta.sails=sail::Flock{};meta.sails->reset(planet,*meta.prairie);
  double landing=ship::berth(planet.world,planet.trees,planet.world.spawnX+6*TILE);
  std::vector<std::pair<double,double>> zones{{next.spawnX,14},{landing,14}};
  for(const auto &g:meta.prairie->groups)zones.push_back({g.site.x,9});
  meta.water=options.type=="garden"?water::pools(planet,zones,landing,ship::foot(next,landing)):water::Flow(next,false);
  if(options.type=="garden"||options.type=="frozen"){
    meta.water=water::pools(planet,zones,landing,ship::foot(next,landing),false,true,options.type=="garden"?meta.water:std::nullopt);
    meta.water->frost.attach(*meta.water,planet,false);
  }
  // First expanded visit only, after the real pools/frost. Historical empty life stays empty.
  if(!origin && config.planetExtra && options.type=="garden" && meta.prairie->groups.empty()){
    std::set<int> wet;for(const auto &[k,c]:meta.water->cells){(void)c;wet.insert(k%next.cols);}
    meta.prairie->settle(planet,landing,ship::foot(next,landing),wet);
    meta.sails->reset(planet,*meta.prairie);
  }
  meta.lava=water::Flow(next,false);meta.lava->lava=true;
  if(options.type=="scorched"){
    for(const auto&v:meta.heat->veins)zones.push_back({(v.tx+.5)*TILE,2});
    // Existing native hot gameplay recipe; not expedition fieldLayout or interior generation.
    meta.lava=water::pools(planet,zones,landing,ship::foot(next,landing),false,false,std::nullopt,true);
  }
  meta.scorch=scorch::Marks{};
  recovery::State rs;rs.enabled=true;recovery::Vital vs;vs.enabled=true;vs.fall=eva.y;meta.returns=std::make_pair(rs,vs);
  meta.combat=combat::Field{};meta.combat->enabled=true;meta.combat->post=origin?std::optional<combat::Post>{}:combat::place(planet,ship::foot(next,landing));meta.combat->patrolEnabled=true;meta.combat->robots=origin?catalog::surfaceRoster(planet,landing,*origin):combat::createRoster(next,(planet.options.type=="scorched"||planet.options.type=="frozen")?2:0,ship::foot(next,landing),meta.combat->post);
  if(origin&&meta.iolite&&config.catalogWatch&&meadow::available(*origin)){meta.meadow=meadow::generate(planet,*origin,landing,*meta.heat,*meta.iolite);meadow::append(meta.combat->robots,*meta.meadow);}
  if(origin&&meta.iolite&&config.catalogProbe&&probes::available(*origin)){meta.probes=probes::generate(planet,*origin,landing,*meta.heat,*meta.iolite);meta.combat->post=probes::place(planet,*origin,landing);meta.combat->robots=probes::roster(planet,*origin,landing);}
  if(exteriors){if(!origin||!meta.geodes||!meta.iolite)throw std::runtime_error("Missing exterior origin/geology");meta.ruins=ruins::generate(planet,*origin,landing,*meta.heat,*meta.iolite,*meta.geodes,origin->stellar&&origin->stellar->star==0?2:1);ruins::install(next,*meta.ruins);}
  if(exteriors)meta.beacon=beacon198::generate(planet,next,*origin,landing,*meta.heat,*meta.iolite,*meta.geodes,*meta.ruins,*meta.water);
  if(exteriors)meta.fieldNotes=notes200::generate(next,*origin,*meta.ruins,meta.beacon,ship::foot(next,landing));
  if(exteriors&&selene201::eligible(*origin)){meta.selene=selene201::canonical(planet,*origin);selene201::install(next,*meta.selene);}
  // 1.8.1 visitGrotto: una sola vez por cuerpo nativo, tras el agua restaurada y
  // antes de serializar. El labio built queda escrito en `next` (STONE); el
  // registro viaja en meta.grotto (wrapper v43) y jamas se replantea en carga.
  if(options.type=="garden"||options.type=="frozen"||options.type=="scorched"){
    grotto::Env gEnv(planet,next);
    gEnv.crust=planet.world.surface;
    gEnv.spawnX=next.spawnX;gEnv.shipX=landing;gEnv.doorFoot=ship::foot(next,landing);
    if(meta.water)gEnv.water=&*meta.water;
    std::vector<double> veins;
    if(meta.heat)for(const auto&v:meta.heat->veins)veins.push_back((v.tx+.5)*TILE);
    if(meta.iolite)for(const auto&v:meta.iolite->veins)veins.push_back((v.tx+.5)*TILE);
    if(!veins.empty())gEnv.veins=&veins;
    if(meta.ruins){std::vector<double> rx,rd,rc;for(const auto&site:meta.ruins->sites){rx.push_back(site.x);rd.push_back(site.doorX);if(site.clueX)rc.push_back(*site.clueX);}if(!rx.empty())gEnv.ruinsX=&rx;if(!rd.empty())gEnv.ruinsDoor=&rd;if(!rc.empty())gEnv.ruinsClue=&rc;}
    std::vector<double> fauna;for(const auto&g:meta.prairie->groups)fauna.push_back(g.site.x);if(!fauna.empty())gEnv.faunaX=&fauna;
    std::vector<double> robots;for(const auto&r:meta.combat->robots)if(!r.cave)robots.push_back(r.base);if(!robots.empty())gEnv.robotsX=&robots;
    double habX=0,postBase=0,siteX=0,siteHab=0;
    if(meta.habitat){habX=meta.habitat->x;gEnv.habX=&habX;}
    if(meta.combat&&meta.combat->post){postBase=meta.combat->post->base;gEnv.postBase=&postBase;}
    if(meta.selene){siteX=meta.selene->x;gEnv.siteX=&siteX;siteHab=meta.selene->habX;gEnv.siteHab=&siteHab;}
    std::array<double,2> beaconKeep{};bool hasBeacon=false;
    if(meta.beacon){beaconKeep={meta.beacon->site.x,double(meta.beacon->site.lead)};hasBeacon=true;}
    if(hasBeacon)gEnv.beaconKeep=&beaconKeep;
    auto planned=grotto::plan(gEnv);
    if(planned.createdWater){if(meta.water)throw std::runtime_error("Grotto water without native water peer");meta.water=std::move(*planned.createdWater);}
    if(planned.record)meta.grotto=std::move(*planned.record);
  }
  return {std::move(planet),std::move(next),eva,{},std::move(meta)};
}
// All existing systems are materialized before capture, just as App installation.
// A deterministic timestamp makes retries inspectable; not a stock/identity token.
inline std::string freshNative(const Config&config,const std::optional<catalog::Origin>&origin={},bool exteriors=false){
 auto p=prepareFresh(config,origin,exteriors);auto h=Habitat::build(p.natural,p.world,p.meta);
 auto s=Systems(p.natural,p.world,p.player,p.items.data(),p.meta,h);
 auto state=State::stage(p.natural,std::move(p.world),p.meta,std::move(h),std::move(s));
 return state.save(true,1);
}
struct FreshOrigin {
 uint32_t seed=12345;std::string body;std::optional<catalog::StellarOrigin>stellar;bool horizons=false,exteriors=false;
 catalog::Origin origin()const{auto o=catalog::selectedOrigin(seed,body,stellar);return horizons?catalog::firstVisit(o):o;}
 Config config()const{Config c;c.seed=seed;c.catalogStart=true;c.catalogBody=body;c.catalogIolite=c.catalogWatch=c.catalogProbe=true;(void)catalog::selectedOrigin(seed,body,stellar);return c;}
 std::string native()const{return freshNative(config(),origin(),exteriors);}
 std::string summary()const{auto o=origin();auto b=catalog::originBody(o);return (stellar?"GAL "+std::to_string(stellar->galaxySeed)+" / G"+std::to_string(stellar->star)+" / ":std::string())+"SISTEMA "+std::to_string(seed)+" / "+b.id+" / "+b.name+" / "+b.kind+" / "+b.type+" / RIESGO "+std::to_string(b.danger)+" / ANCHO "+std::to_string(o.surfaceWidth.value_or(b.width))+(o.surfaceWidth?" (primera visita)":"");}
};
} // namespace vy::surface
