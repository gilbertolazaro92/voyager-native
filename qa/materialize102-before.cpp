#ifndef VY97_EVIDENCE_PREFIX
#define VY97_EVIDENCE_PREFIX "qa/regression102-"
#endif
#include "mining102-before-adapted.cpp"
#include "ecology_fixture.hpp"
#include "cultivation_fixture.hpp"
#include "../qa/thermal102-adapted.cpp"
#define VY97_APP_ALREADY_INCLUDED
#define VY97_COMBINED
#include "surface97_app_tests.cpp"
int regression102(int argc,char**argv){
 for(auto test:{mining102_regression_entry,ecology102_regression_entry,cultivation102_regression_entry}){int result=test();if(result)return result;}
 int i=0;for(auto test:{water102_regression_entry,frost102_regression_entry,lava102_regression_entry,scorch102_regression_entry,recovery102_regression_entry}){
  const char*names[]={"water","frost","lava","scorch","recovery"};auto output=std::filesystem::path(argc>1?argv[1]:"qa/surface102-app")/(std::string(names[i++])+"-fixture.vyn");std::string name=output.string();char flag[]="--fixture";char*args[]={argv[0],flag,name.data(),nullptr};int result=test(3,args);if(result)return result;
 }
 return surface97_app::run(argc,argv);
}

int base102(int argc,char**argv){int result=regression102(argc,argv);if(result)return result;try{
 int checks=0;auto ck=[&](bool b,const char*s){++checks;if(!b)throw std::runtime_error(s);};
 ck(SDL_Init(SDL_INIT_VIDEO)==0,"102 extra SDL");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);
 auto win=SDL_CreateWindow("102 materialization integration",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);ck(win,"102 window");auto gl=SDL_GL_CreateContext(win);ck(gl,"102 GL");
 {App a;a.win=win;a.ink.init("assets");a.front.init("assets",true);
 for(const char*type:{"normal","garden","desert","barren","scorched","frozen","regolith"}){
  a.config.planetType=type;a.config.catalogStart=false;a.newGame();a.front.nav.page=startup::Page::Game;a.front.nav.visible=true;
#ifdef VY102_OWNER_ASSERTIONS
  ck(&a.world==&a.ground.world&&&a.inventory==&a.ground.inventory&&&a.surfaceWater==&a.ground.surfaceWater,"102 App host aliases one CPU state");
  ck(a.art.vegetation_==a.ground.vegetation,"102 renderer shares actual owner flora not duplicated mechanical vectors");
  auto detached=a.ground;ck(detached.vegetation!=a.ground.vegetation,"102 App owner deep fork");
#endif
  a.syncBag();auto m=a.snapshot();m.timestamp=1800000000000ll;m.thumb.clear();auto raw=serializePrototype(a.world,a.player,a.bag,&m);auto version=parsePrototype(raw).version;
  a.restoreRecord(parsePrototype(raw));a.syncBag();auto back=a.snapshot();back.timestamp=m.timestamp;back.thumb.clear();ck(serializePrototype(a.world,a.player,a.bag,&back)==raw,"102 all seven newGame paths+hydrate+snapshot exact");
  // Validation must reject before allocating/publishing any new scene resources.
  auto before=a.world.tiles;auto oldName=a.planetName;auto rec=parsePrototype(raw);rec.meta.inventory->slots.resize(8);bool rejected=false;try{a.restoreRecord(rec);}catch(const std::exception&){rejected=true;}
  ck(rejected&&a.world.tiles==before&&a.planetName==oldName,"102 invalid loaded pack leaves active App world and scene unchanged");
  a.render(-1);a.ink.present(win);ck(glGetError()==GL_NO_ERROR,"102 materialized App draw after rejected replace");
 }
#ifdef VY102_OWNER_ASSERTIONS
 auto held=a.ground.vegetation;auto oldTrees=held->nativeTrees.size();a.art.destroy(a.ink);
 ck(held->nativeTrees.size()==oldTrees&&a.ground.vegetation==held,"102 renderer teardown cannot clear surface vegetation");
#endif
 a.front.destroy(a.ink);a.art.destroy(a.ink);a.floraTool.destroy();a.lightArt.destroy(a.ink);a.reliefArt.destroy(a.ink);a.ink.destroyFrame();glDeleteTextures(1,&a.ink.tex);}
 SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();std::cout<<"MATERIALIZE102_APP_EXTRA_PASS checks="<<checks<<" SEVEN_PLANET_TYPES=1 STAGED_REJECT=1 GL_ERRORS=0\n";return 0;
}catch(const std::exception&e){std::cerr<<"MATERIALIZE102_APP_FAIL "<<e.what()<<'\n';return 1;}}

#include "../qa/combat102-adapted.cpp"
int main(int argc,char**argv){int result=base102(argc,argv);if(result)return result;
 auto dir=std::filesystem::absolute(argc>1?argv[1]:"qa/encounter102-app");auto file=(dir/"combat-fixture.vyn").string();char flag[]="--fixture";char*args[]={argv[0],flag,file.data(),nullptr};result=combat102_regression_entry(3,args);if(result)return result;
 try{int checks=0;auto ck=[&](bool b,const char*s){++checks;if(!b)throw std::runtime_error(s);};
 ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"102 ecological App SDL");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);auto win=SDL_CreateWindow("102 ecosystem consumer",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);ck(win,"102 ecosystem window");auto gl=SDL_GL_CreateContext(win);ck(gl,"102 ecosystem GL");
 {App a;a.win=win;a.ink.init("assets");a.front.init("assets",true);a.config.seed=27;a.config.planetType="garden";a.newGame();a.front.nav.page=startup::Page::Game;a.front.nav.visible=true;a.blockGameInput=false;
 ck(a.prairieLife.groups.size()==1&&a.sailLife.pairs.size()==1,"102 actual natural garden27 has living herd+bird pair");auto site=a.prairieLife.groups.front().site;a.player.putOnSurface(a.world,site.x+115);a.cameraX=site.x-240;a.cameraY=site.y-182;
 auto snapshot=[&](){a.syncBag();auto m=a.snapshot();m.timestamp=1800000000000ll;m.thumb.clear();return serializePrototype(a.world,a.player,a.bag,&m);};
 auto save=[&](int n){auto raw=snapshot();auto out=dir/("ecology102-"+std::to_string(n)+".vyn");std::ofstream(out,std::ios::binary)<<raw;ck(parsePrototype(raw).version==24,"102 ecological run remains same complete Native24");return raw;};
 auto fauna=[&](){std::ostringstream o;prairie::write(o,a.prairieLife);sail::write(o,a.sailLife);return o.str();};auto first=fauna();
 for(int n=0;n<960;++n){
  a.weather.kind=n%240<120?weather::Rain:weather::Dust;a.weather.active=n%80<40;a.weather.intensity=(n%11)/10.;a.weather.t=0;a.weather.next=2;
  if(n==240||n==480){auto before=snapshot();if(n==240)a.paused=true;else a.bookUI.open=true;for(int z=0;z<6;++z)a.stepGame(.1,false,false);ck(snapshot()==before,"102 pause and modal freeze whole ecological/encounter/surface state");a.paused=false;a.bookUI.open=false;}
  a.stepGame(.02,false,false);
  if(n%240==0){auto raw=save(n);a.restoreRecord(parsePrototype(raw));a.blockGameInput=false;ck(snapshot()==raw,"102 ecology+combat dynamic state exact durable reload");a.render(-1);a.ink.present(win);ck(glGetError()==GL_NO_ERROR,"102 actual ecological App render no GL errors");}
 }
 ck(fauna()!=first,"102 ecological comparison not dormant, herd/birds actually evolve");save(960);a.render(-1);a.ink.present(win);a.ink.capture(win,(dir/"ecology102-live.bmp").string());
#ifdef VY102_OWNER_ASSERTIONS
 auto held=a.ground.vegetation;auto oldTrees=held->nativeTrees.size();a.art.destroy(a.ink);
 ck(held->nativeTrees.size()==oldTrees&&a.ground.vegetation==held,"102 renderer teardown cannot clear surface vegetation");
#endif
 a.front.destroy(a.ink);a.art.destroy(a.ink);a.floraTool.destroy();a.lightArt.destroy(a.ink);a.reliefArt.destroy(a.ink);a.ink.destroyFrame();glDeleteTextures(1,&a.ink.tex);}
 SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();std::cout<<"ENCOUNTER102_ECOLOGY_APP_PASS checks="<<checks<<" NATURAL_GARDEN27_960TICKS=1 MODAL_RELOAD=1 GL_ERRORS=0\n";return 0;
 }catch(const std::exception&e){std::cerr<<"ENCOUNTER102_APP_FAIL "<<e.what()<<'\n';return 1;}}
