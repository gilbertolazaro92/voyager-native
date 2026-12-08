#ifndef VY97_EVIDENCE_PREFIX
#define VY97_EVIDENCE_PREFIX "qa/regression100-"
#endif
#include "../qa/mining100-adapted.cpp"
#include "ecology_fixture.hpp"
#include "cultivation_fixture.hpp"
#include "../qa/thermal100-adapted.cpp"
#define VY97_APP_ALREADY_INCLUDED
#define VY97_COMBINED
#include "surface97_app_tests.cpp"
int regression100(int argc,char**argv){
 for(auto test:{mining100_regression_entry,ecology100_regression_entry,cultivation100_regression_entry}){int result=test();if(result)return result;}
 int i=0;for(auto test:{water100_regression_entry,frost100_regression_entry,lava100_regression_entry,scorch100_regression_entry,recovery100_regression_entry}){
  const char*names[]={"water","frost","lava","scorch","recovery"};auto output=std::filesystem::path(argc>1?argv[1]:"qa/surface100-app")/(std::string(names[i++])+"-fixture.vyn");std::string name=output.string();char flag[]="--fixture";char*args[]={argv[0],flag,name.data(),nullptr};int result=test(3,args);if(result)return result;
 }
 return surface97_app::run(argc,argv);
}

int main(int argc,char**argv){int result=regression100(argc,argv);if(result)return result;try{
 int checks=0;auto ck=[&](bool b,const char*s){++checks;if(!b)throw std::runtime_error(s);};
 ck(SDL_Init(SDL_INIT_VIDEO)==0,"100 extra SDL");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);
 auto win=SDL_CreateWindow("100 materialization integration",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);ck(win,"100 window");auto gl=SDL_GL_CreateContext(win);ck(gl,"100 GL");
 {App a;a.win=win;a.ink.init("assets");a.front.init("assets",true);
 for(const char*type:{"normal","garden","desert","barren","scorched","frozen","regolith"}){
  a.config.planetType=type;a.config.catalogStart=false;a.newGame();a.front.nav.page=startup::Page::Game;a.front.nav.visible=true;
  a.syncBag();auto m=a.snapshot();m.timestamp=1800000000000ll;m.thumb.clear();auto raw=serializePrototype(a.world,a.player,a.bag,&m);auto version=parsePrototype(raw).version;
  a.restoreRecord(parsePrototype(raw));a.syncBag();auto back=a.snapshot();back.timestamp=m.timestamp;back.thumb.clear();ck(serializePrototype(a.world,a.player,a.bag,&back)==raw,"100 all seven newGame paths+hydrate+snapshot exact");
  // Validation must reject before allocating/publishing any new scene resources.
  auto before=a.world.tiles;auto oldName=a.planetName;auto rec=parsePrototype(raw);rec.meta.inventory->slots.resize(8);bool rejected=false;try{a.restoreRecord(rec);}catch(const std::exception&){rejected=true;}
  ck(rejected&&a.world.tiles==before&&a.planetName==oldName,"100 invalid loaded pack leaves active App world and scene unchanged");
  a.render(-1);a.ink.present(win);ck(glGetError()==GL_NO_ERROR,"100 materialized App draw after rejected replace");
 }
 a.front.destroy(a.ink);a.art.destroy(a.ink);a.floraTool.destroy();a.lightArt.destroy(a.ink);a.reliefArt.destroy(a.ink);a.ink.destroyFrame();glDeleteTextures(1,&a.ink.tex);}
 SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();std::cout<<"MATERIALIZE100_APP_EXTRA_PASS checks="<<checks<<" SEVEN_PLANET_TYPES=1 STAGED_REJECT=1 GL_ERRORS=0\n";return 0;
}catch(const std::exception&e){std::cerr<<"MATERIALIZE100_APP_FAIL "<<e.what()<<'\n';return 1;}}
