#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
// Test-only App snapshots. Stocks are explicit fixtures, not a new source of gameplay goods.
int main(){try{
 auto root=std::filesystem::path("qa")/("handoff72-fixture-temp-"+std::to_string(getpid()));std::filesystem::create_directories(root);setenv("XDG_DATA_HOME",root.c_str(),1);setenv("XDG_CONFIG_HOME",root.c_str(),1);
 if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER))throw std::runtime_error(SDL_GetError());
 SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);auto win=SDL_CreateWindow("Handoff072 real native fixtures",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);auto gl=SDL_GL_CreateContext(win);if(!gl)throw std::runtime_error(SDL_GetError());int cases=0;
 std::filesystem::create_directories("reference/handoff-native-072");
 {App a;a.win=win;a.ink.init("assets");a.front.init("assets",true);
  auto save=[&](int version){
   a.inventory=Inventory(16);a.inventory.add(3,64);a.inventory.add(13,1);a.inventory.add(4,50);a.inventory.add(6,16);a.inventory.add(7,16);a.inventory.slots[8]={4,64,true};a.cargoHold=Inventory(32);a.cargoHold.add(4,64);a.syncBag();
   a.encounter.unit.fire=true;a.encounter.unit.heat=8;a.encounter.unit.lock=1.75;a.encounter.unit.delay=.12;a.encounter.shield.value=23;a.encounter.shield.delay=4;a.vital.health=17;
   int edits=0;for(int y=a.world.rows-35;y<a.world.rows-10&&edits<3;++y)for(int x=8;x<a.world.cols-8&&edits<3;++x){auto k=size_t(y*a.world.cols+x);if(a.world.tiles[k]&&a.world.tiles[k]!=9){a.world.tiles[k]=0;++edits;}}
   if(edits!=3)throw std::runtime_error("Need real excavation fixture");
   a.art.haveHorizon=false;a.art.updateHorizon(a.cameraX,a.cameraY,0);auto meta=a.snapshot();meta.timestamp=1800000000000ll;auto raw=serializePrototype(a.world,a.player,a.bag,&meta);auto r=parsePrototype(raw);if(r.version!=version||r.broken.size()<3)throw std::runtime_error("Wrong native fixture version/edits");
   auto p=planetForRecord(r);Player e;e.spawn(p.world);int bag[5]{};SaveMeta restored;applyPrototype(r,p.world,e,bag,&restored);if(p.world.tiles!=a.world.tiles)throw std::runtime_error("Exact excavated terrain must restore");std::ofstream out("reference/handoff-native-072/native"+std::to_string(version)+".vyn",std::ios::binary);out<<raw;if(!out)throw std::runtime_error("Fixture write failed");if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Fixture GL error");++cases;
  };
  a.config.seed=11;a.config.catalogStart=false;a.newGame();save(24);
  a.config.catalogStart=true;a.newGame();save(25);
  a.config.catalogBody="P0";a.newGame();save(26);
  a.config.catalogIolite=true;a.newGame();save(27);
  bool found=false;for(uint32_t seed=0;seed<128&&!found;++seed)for(auto&id:catalog::originChoices(seed))if(!id.empty()&&meadow::available(catalog::selectedOrigin(seed,id))){a.config.seed=seed;a.config.catalogBody=id;a.config.catalogWatch=true;a.newGame();found=true;break;}if(!found)throw std::runtime_error("Missing actual native28 fixture");save(28);
  a.config.seed=0;a.config.catalogBody="P0";a.config.catalogProbe=true;a.config.catalogWatch=false;a.newGame();save(29);
  a.front.destroy(a.ink);a.art.destroy(a.ink);a.floraTool.destroy();a.lightArt.destroy(a.ink);a.reliefArt.destroy(a.ink);
 }
 SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();std::filesystem::remove_all(root);std::cout<<"HANDOFF72_APP_FIXTURES_PASS nativeVersions="<<cases<<" exactExcavations=1 GL_ERROR=0 NO_YARD_SCENE_CLAIM=1\n";
}catch(const std::exception&e){std::cerr<<"HANDOFF72_APP_FIXTURES_FAIL "<<e.what()<<'\n';return 1;}}
