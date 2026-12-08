// Same runner compiles against frozen pre097 App or the integrated current App.
// Output is a BEFORE/AFTER INTEGRATION reference, not an original-JS oracle.
#ifndef VY97_APP_HEADER
#define VY97_APP_HEADER "../src/main.cpp"
#endif
#ifndef VY97_APP_ALREADY_INCLUDED
#define main voyager_application_entry97
#include VY97_APP_HEADER
#undef main
#endif
#include <fstream>
#include <iomanip>
namespace surface97_app {
static int checks=0;
static void check(bool ok,const char*why){++checks;if(!ok)throw std::runtime_error(why);}
static std::string bytes(const std::filesystem::path&p){std::ifstream f(p,std::ios::binary);check(bool(f),"97 native fixture exists");return {std::istreambuf_iterator<char>(f),{}};}
int run(int argc,char**argv){try{
 auto dir=std::filesystem::absolute(argc>1?argv[1]:"qa/surface97-app");std::filesystem::create_directories(dir);auto root=dir/"profile";std::filesystem::create_directories(root);setenv("XDG_DATA_HOME",root.c_str(),1);setenv("XDG_CONFIG_HOME",root.c_str(),1);
 check(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"97 real App SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);auto win=SDL_CreateWindow("Surface097 integration",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);check(win,"97 real App window");auto gl=SDL_GL_CreateContext(win);check(gl,"97 actual GL1.4");
 std::ostringstream trace;trace<<std::setprecision(17);
 {App a;a.win=win;a.ink.init("assets");a.front.init("assets",true);a.front.nav.visible=true;
 auto active=[&](){a.front.change(startup::Page::Game);a.front.nav.visible=true;a.help=a.settings=a.paused=false;a.packUI.close();a.bookUI.close();a.returnUI={};a.blockGameInput=false;};
 auto raw=[&](){a.syncBag();a.drillRun.reset();a.floraTool.reset();auto m=a.snapshot();m.timestamp=1800000000000ll;m.thumb.clear();return serializePrototype(a.world,a.player,a.bag,&m);};
 auto dump=[&](const std::string&name,int version){auto s=raw();check(parsePrototype(s).version==version,"97 existing Native version preserved");std::ofstream f(dir/(name+".vyn"),std::ios::binary);f<<s;check(bool(f),"97 integration snapshot written");trace<<name<<','<<a.player.x<<','<<a.player.y<<','<<a.player.fuel<<','<<a.player.phase<<','<<a.player.t<<','<<a.access.clock<<','<<a.access.elapsed<<','<<a.vital.health<<','<<a.encounter.shield.value<<','<<a.floraRandom.a<<','<<a.inventory.total()<<','<<a.rescue.phase<<','<<a.rescue.rows.size()<<'\n';return s;};
 for(int version=24;version<=29;++version){a.restoreRecord(parsePrototype(bytes("reference/handoff-native-072/native"+std::to_string(version)+".vyn")));active();check(a.access.free(),"97 fixtures use free physical surface");
  dump("v"+std::to_string(version)+"-start",version);
  for(int n=0;n<90;++n)a.stepGame(STEP,n==10,true);
  dump("v"+std::to_string(version)+"-stride",version);
  // Edit only a naturally generated mineable block; never save a fabricated map.
  int tx=-1,ty=-1;for(int y=20;y<a.world.rows-8&&tx<0;++y)for(int x=8;x<a.world.cols-8;++x)if(a.world.at(x,y)==3){tx=x;ty=y;break;}check(tx>=0,"97 natural mineable tile");
  auto passenger=a.player;a.player.x=(tx+.5)*TILE;a.player.y=(ty+3)*TILE+14;a.player.onGround=true;a.player.facing=-1;int old=a.inventory.count(7);a.drillRun.reset();a.floraTool.reset();
  for(int n=0;n<100&&a.world.at(tx,ty)==3;++n)a.updateTool(STEP,true,true,(tx+.5)*TILE,(ty+.5)*TILE,0);
  check(a.world.at(tx,ty)==0&&a.inventory.count(7)==old+1,"97 actual App natural upper excavation");a.player=passenger;a.updateTool(0,false,false,0,0,0);
  auto saved=dump("v"+std::to_string(version)+"-excavated",version);a.restoreRecord(parsePrototype(saved));active();check(raw()==saved,"97 exact excavation/resource/anchor continuation after restore");
 }
 // Full normal tick seals current stock, then the same recovery phase API that
 // App uses restores the base suit, without putting the sealed stock back.
 a.restoreRecord(parsePrototype(bytes("reference/handoff-native-072/native29.vyn")));active();a.inventory.add(7,4);a.vital.health=0;a.stepGame(STEP,false,false);check(a.rescue.phase==1&&!a.inventory.used(),"97 actual normal tick seals fatal suit load");dump("v29-lost",29);
 for(int n=0;n<3;++n)a.stepRescue(.5);check(a.rescue.phase==2&&a.vital.health==100,"97 phase1 restores body at actual safe shore");dump("v29-sync",29);a.stepRescue(.7);check(!a.rescue.phase&&a.vital.grace==3&&!a.inventory.used(),"97 phase2 grace, no sealed load revival");dump("v29-ready",29);
 a.render(-1);a.ink.present(win);check(glGetError()==GL_NO_ERROR,"97 actual App draws extracted runtime state");a.ink.capture(win,(dir/"surface97-ready.bmp").string());
 a.front.destroy(a.ink);a.art.destroy(a.ink);a.floraTool.destroy();a.lightArt.destroy(a.ink);a.reliefArt.destroy(a.ink);a.ink.destroyFrame();glDeleteTextures(1,&a.ink.tex);
 }
 std::ofstream(dir/"trace.txt")<<trace.str();SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();std::filesystem::remove_all(root);
 std::cout<<"SURFACE97_APP_PASS checks="<<checks<<" snapshots=21 NATIVE24to29=1 GL_ERRORS=0\n";return 0;
}catch(const std::exception&e){std::cerr<<"SURFACE97_APP_FAIL "<<e.what()<<'\n';return 1;}}
} // namespace surface97_app
#ifndef VY97_COMBINED
int main(int argc,char**argv){return surface97_app::run(argc,argv);}
#endif
