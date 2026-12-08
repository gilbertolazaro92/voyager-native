//121 The actual120 natural-travel PC host regression and the shared App consumer.
#define VY120_NO_MAIN
#include "local120_tests.cpp"
#include "journey88_sdl_support.hpp"
#include "background121_travel.hpp"
#define main application121_unused_entry
#include "../src/main.cpp"
#undef main
static std::vector<uint8_t> pixels121(Host82&host){host.draw();glFinish();ck(glGetError()==GL_NO_ERROR,"121 actual host draw GL1.4 zero errors");int w=0,h=0;SDL_GL_GetDrawableSize(win82,&w,&h);std::vector<uint8_t>v(size_t(w)*h*4);glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,v.data());ck(glGetError()==GL_NO_ERROR,"121 read real framebuffer");return v;}
static void cleanupApp121(App&a){a.front.destroy(a.ink);if(a.gameInitialized)a.art.destroy(a.ink);a.floraTool.destroy();a.reliefArt.destroy(a.ink);a.lightArt.destroy(a.ink);a.ink.destroyFrame();glDeleteTextures(1,&a.ink.tex);}
int main(int argc,char**argv){int previous=regression120(argc,argv);if(previous)return previous;SDL_GLContext context=nullptr;try{
 auto evidence=fs::absolute(argc>1?argv[1]:"qa/background121-sdl");auto root=evidence/"profile121";ck(fs::create_directory(root),"121 own SDL profile");setenv("XDG_DATA_HOME",(root/"data").c_str(),1);setenv("XDG_CONFIG_HOME",(root/"config").c_str(),1);auto fresh=J88::openInitialSurface(Fresh117{}.native());fs::create_directory(root/"journey");Repo118 repo((root/"journey").string());repo.save(*fresh,"");fresh.reset();
 ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"121 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager121 shared live backgrounds",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"121 actual host window");context=SDL_GL_CreateContext(win82);ck(context,"121 actual GL14");expedition::JourneyAudio::Options sound;sound.enabled=false;
 std::vector<uint8_t>low,high;
 for(int quality:{0,3}){
  Host82 h(win82,Scene82::resume((root/"journey").string()),sound,mixDefaults,quality);h.pump();focus82(h,true);neutral82(h);auto before=bytes82(h);auto pixels=pixels121(h);auto stats=h.backgroundStats();ck(stats.bands>0&&stats.bands<=6,"121 live surface actually consumes native horizon cache");
  ck(pixels121(h)==pixels&&bytes82(h)==before,"121 redraw framebuffer identical and full archive bytes unchanged");auto again=h.backgroundStats();ck(stats.frameBuilds==again.frameBuilds&&stats.panoramaRevisions==again.panoramaRevisions,"121 real GL redraw reuses exact same derived frame");
  std::set<uint32_t>colors;for(int y=190;y<440;++y)for(int x=0;x<674;++x){size_t k=(size_t(540-y-1)*960+x)*4;colors.insert(uint32_t(pixels[k])<<16|uint32_t(pixels[k+1])<<8|pixels[k+2]);}ck(colors.size()>30,"121 world viewport has actual multicolor native scenery not flat fallback");
  if(quality==0)low=pixels;else high=pixels;draw82(h,evidence/(quality==0?"121-ground-low.bmp":"121-ground-high.bmp"));
  for(int n=0;n<12;++n){int w=n%2?960:640,he=n%2?540:480;SDL_SetWindowSize(win82,w,he);SDL_Event ev{};ev.type=SDL_WINDOWEVENT;ev.window.windowID=SDL_GetWindowID(win82);ev.window.event=SDL_WINDOWEVENT_SIZE_CHANGED;ev.window.data1=w;ev.window.data2=he;push82(h,ev);pixels121(h);ck(bytes82(h)==before,"121 resizing presentation never modifies active world or clock");}
  if(quality==3){focus82(h,false);key82(h,SDL_SCANCODE_C,true);frame82(h);ck(bytes82(h)==before,"121 unfocused held tool remains fenced after rich drawing");key82(h,SDL_SCANCODE_C,false);focus82(h,true);neutral82(h);tap82(h,SDL_SCANCODE_D);neutral82(h);tap82(h,SDL_SCANCODE_F5);neutral82(h);auto stable=bytes82(h);ck(disk88(root/"journey/journey.vyjourney")==stable,"121 existing PC explicit checkpoint saves same actual owner");draw82(h,evidence/"121-ground-saved.bmp");ck(bytes82(h)==stable,"121 screenshot does not dirty checkpoint");}
 }
 ck(low!=high,"121 real GL background respects existing quality levels");
 // Paid current owner reaches actual ground; same host rendering, no stock or pose override.
 auto paid=orbital120();land93(*paid);auto token=repo.load().token;repo.save(*paid,token);paid.reset();
 {Host82 h(win82,Scene82::resume((root/"journey").string()),sound,mixDefaults,2);h.pump();focus82(h,true);neutral82(h);auto before=bytes82(h);draw82(h,evidence/"121-paid-ground.bmp");ck(bytes82(h)==before&&h.backgroundStats().bands>0,"121 paid Return landed current environment renders without receipt mutation");}
 // Shared native command extraction also remains exercised by the real old App scene.
 {App a;a.win=win82;a.ink.init("assets");a.front.init("assets",true);a.config.seed=27;a.config.planetType="garden";a.newGame();a.front.change(startup::Page::Game);a.front.nav.visible=true;a.blockGameInput=false;
  for(int q=0;q<6;++q)for(double time:{0.,360.,720.}){a.config.quality=q;a.clock=time;auto before=a.ground.save(true,1);a.render(-1);a.ink.present(win82);glFinish();ck(glGetError()==GL_NO_ERROR,"121 existing App native sky sun clouds terrain GL0 all quality/daytime");ck(a.ground.save(true,1)==before,"121 extracted background leaves App model unchanged");}
  a.ink.capture(win82,(evidence/"121-app-shared-background.bmp").string());cleanupApp121(a);
 }
 SDL_GL_DeleteContext(context);context=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();fs::remove_all(root);std::cout<<"BACKGROUND121_SDL_PASS checks="<<checks<<" GL_ERRORS=0 LIVE_INITIAL_PAID_GROUND_NATIVE_SKY_SUN_CLOUDS_HORIZON_QUALITY_READONLY_RESIZE_PC_APP=1\n";return 0;
 }catch(const std::exception&e){std::cerr<<"BACKGROUND121_SDL_FAIL "<<e.what()<<'\n';if(context)SDL_GL_DeleteContext(context);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
