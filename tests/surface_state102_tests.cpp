#include "../qa/materialize102-regression.cpp"
#include "../src/surface_state.hpp"
static SaveMeta priorCapture102(const surface::State&s,bool relief,uint64_t stamp){
 // Independent lexical assignment list from pre102 App::snapshot, no GL thumbnail.
 SaveMeta m;m.identity=s.activeIdentity;m.origin=s.catalogueOrigin;m.inventory=s.inventory;
 const auto&v=*s.vegetation;m.flora=ecology::capture(v.nativeTrees,v.nativePlants,s.floraRandom.a);m.garden=cultivation::capture(v.nativeTrees);
 m.trail=s.trail.save();m.relief=relief;m.prairie=s.prairieLife;m.sails=sail::capture(s.sailLife,v.nativeTrees);m.book=s.fieldBook.capture(s.inventory,s.cargoHold);
 m.probes=s.probeField;m.meadow=s.meadowWatch;m.iolite=s.ioliteVeins;m.heat=s.heatVeins;m.water=s.surfaceWater;m.lava=s.surfaceLava;m.inLava=s.thermalContact.in;m.scorch=s.thermalMarks;m.combat=s.encounter;m.returns=std::make_pair(s.rescue,s.vital);m.cargoHold=s.cargoHold;m.surfaceShipX=s.surfaceShipX;
 auto a=s.access;a.y=ship::floor(s.world,a.x);m.access=ship::AccessState::capture(a,s.player);m.timestamp=stamp;m.clock=s.clock;m.played=s.played;m.cameraX=s.cameraX;m.cameraY=s.cameraY;return m;
}
static std::string priorSave102(const surface::State&s,bool relief,uint64_t stamp){auto m=priorCapture102(s,relief,stamp);int bag[5]{};for(int i=0;i<5;++i)bag[i]=s.inventory.count(bagItemIds[i]);return serializePrototype(s.world,s.player,bag,&m);}
static void owner102(int v){
 auto raw=native(v);auto s=surface::State::open(raw);auto record=parsePrototype(raw);auto m=surface::restore(record);
 ck(s.world.tiles==m.world.tiles&&s.world.original==m.world.original&&s.world.iceCaps==m.world.iceCaps,"102 mutable owner retains complete edited terrain");
 ck(s.vegetation->nativeTrees.size()==m.habitat.trees.size()&&s.vegetation->nativePlants.size()==m.habitat.plants.size()&&s.surfaceShipX==m.habitat.anchorX,"102 vegetation and procedural anchor owned jointly");
 ck(&s.body().bag==&s.inventory&&&s.toolView().bag==&s.inventory&&&s.ecosystem().prairie==&s.prairieLife,"102 kernels borrow this same resource/environment owner");
 const uint64_t stamp=1700000000123ULL;auto bytes=s.save(true,stamp);ck(bytes==priorSave102(s,true,stamp),"102 shared capture byte exact preApp metadata assignments");
 auto re=surface::State::open(bytes);ck(re.save(true,stamp)==bytes,"102 Native24to29 loaded/captured through actual mutable owner");
 auto flora=s.vegetation;double y=s.access.y;s.access.y-=.125;auto capture=s.capture(true,stamp);ck(s.access.y==y-.125&&capture.access->access.y==ship::floor(s.world,s.access.x),"102 const capture fixes local access only");s.access.y=y;
 auto copy=s;ck(copy.vegetation!=s.vegetation,"102 state copy deep-owns vegetation");copy.inventory.add(1,1);ck(s.save(true,stamp)==bytes,"102 copy resource mutation cannot change original");
 if(!copy.vegetation->nativeTrees.empty()){copy.vegetation->nativeTrees[0].cut=!copy.vegetation->nativeTrees[0].cut;ck(s.save(true,stamp)==bytes,"102 copied flora mutation cannot alias original");}
 for(auto*f:{&copy.surfaceWater,&copy.surfaceLava})for(int k:f->active.order)ck(f->active.index.at(k)!=f->active.order.end()&&*f->active.index.at(k)==k,"102 copied liquid queue owns its iterators");
 auto moved=std::move(copy);ck(moved.vegetation!=s.vegetation,"102 move retains detached flora");
 for(double width:{0.,-1.,4097.,std::numeric_limits<double>::quiet_NaN()}){bad([&]{s.replace(bytes,width,270);});ck(s.save(true,stamp)==bytes&&s.vegetation==flora,"102 failed CPU/viewport staging preserves all live owner and renderer view");}
 auto broken=bytes;broken[0]^=1;bad([&]{s.replace(broken);});ck(s.save(true,stamp)==bytes&&s.vegetation==flora,"102 corrupt reload cannot alter valid owner");
 s.surfaceWater.other=&s.surfaceLava;bad([&]{surface::State rejected(s);});s.surfaceWater.other=nullptr;ck(s.save(true,stamp)==bytes,"102 borrowed flow peer cannot escape via snapshot copy");
 auto oldView=s.vegetation;s.replace(bytes);ck(s.vegetation!=oldView&&s.save(true,stamp)==bytes,"102 replacement publishes independent state; old render view stays valid");
 auto original=s.save(true,stamp);auto fork=s;
 for(int n=0;n<120;++n){surface::service(fork.body(),.025);surface::move(fork.body(),.025,0,false,0,0);surface::thermal(fork.body(),.025,0);surface::encounters(fork.body(),.025,{fork.player.x-240,fork.player.y-180,480,270});surface::finishVitals(fork.body(),.025);surface::grow(fork.vegetation->nativeTrees,.025);surface::wildlife(fork.ecosystem(),{.025,480,270,false,false,0,20});}
 ck(s.save(true,stamp)==original,"102 mutable fork entire kernel trajectory cannot leak to source");
 auto forkBytes=fork.save(true,stamp);auto resumed=surface::State::open(forkBytes);ck(resumed.save(true,stamp)==forkBytes,"102 simulated terrain/ecology/liquid/combat state joint Native roundtrip");
}
int main(){try{
 ck(materialize_regression102()==0,"102 complete immediate materialization regression");for(int v=24;v<=29;++v)owner102(v);
 std::cout<<"SURFACE_STATE102_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" ACTUAL_APP_CPU_OWNER=1 NO_JOURNEY_FREE_EVA=1 NO_NEW_FORMAT=1\n";return 0;
}catch(const std::exception&e){std::cerr<<"SURFACE_STATE102_FAIL "<<e.what()<<'\n';return 1;}}
