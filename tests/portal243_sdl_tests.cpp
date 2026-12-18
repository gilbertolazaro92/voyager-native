// Ronda-243: contratos SDL/GL del ExpeditionPortal 1.8.1 (portal.js/portal_art.js).
// Ciclo completo sobre el App real: menu -> enterGame -> iris de entrada sobre el
// mundo vivo -> portal completa -> pausa -> F10 (TITLE/AUTO) -> autosave -> iris de
// salida -> titulo. Cada frame bajo GL 1.4 limpio. Imprime PORTAL243_SDL_PASS.
#ifndef PORTAL243_COMBINED
#define main portal243_wrapped_app
#include "../src/main.cpp"
#undef main
#endif
#include "journey88_sdl_support.hpp"
#include <chrono>
static void key243(App&a,SDL_Keycode key){SDL_Event e{};e.type=SDL_KEYDOWN;e.key.windowID=SDL_GetWindowID(a.win);e.key.keysym.sym=key;a.event(e);e.type=SDL_KEYUP;a.event(e);}
// Runs render+present until the portal completes (bounded); returns frames drawn.
static int frames243(App&a,int maxFrames){int n=0;while(a.front.portalActive()&&n<maxFrames){a.render(-1);a.ink.present(a.win);glFinish();ck(glGetError()==GL_NO_ERROR,"243 portal frame GL14 clean");SDL_Delay(16);++n;}return n;}
int main(int argc,char**argv){SDL_GLContext gl=nullptr;try{ck(argc>=2,"243 scratch");auto out=fs::absolute(argv[1]);ck(fs::create_directory(out),"243 exclusive root");auto profile=out/"profile";fs::create_directory(profile);setenv("XDG_DATA_HOME",(profile/"data").c_str(),1);setenv("XDG_CONFIG_HOME",(profile/"config").c_str(),1);ck(std::string(build::version)=="0.245.0","243 identity");SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"243 SDL");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager portal243",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"243 App window");gl=SDL_GL_CreateContext(win82);ck(gl,"243 GL14");SDL_GL_SetSwapInterval(0);
 {App a;a.win=win82;a.ink.init("assets");a.front.init("assets",false);a.config=surface::FreshOrigin{41,"P2"}.config();
  // Menu -> partida: la ruta real que dispara el portal de entrada (1.8.1 enterExpedition).
  a.front.nav.page=startup::Page::Play;a.front.nav.visible=true;
  a.front.enterGame(a,false);
  ck(a.front.nav.page==startup::Page::Game,"243 entry commits the game immediately (1.8.1 cross commits before the iris)");
  ck(a.front.portalActive()&&a.front.portal.inward,"243 entry opens the iris portal inward");
  ck(a.front.portal.reduced==false,"243 full-motion portal by default (reducedTitle off)");
  ck(a.blockGameInput,"243 entry fences gameplay input behind the cover");
  ck(a.front.sessionActive,"243 entry session committed");
  a.render(-1);a.ink.present(a.win);glFinish();ck(glGetError()==GL_NO_ERROR,"243 first portal frame GL14 clean");
  ck(a.front.portalActive(),"243 portal survives its first frame");
  SDL_Delay(16);
  if(a.front.portalActive())a.ink.capture(a.win,(out/"portal-entry.bmp").string());
  int frames=frames243(a,400);
  std::cout<<"PORTAL243_SDL_INWARD_FRAMES frames="<<frames<<"\n";
  ck(frames>=8,"243 entry portal lives across frames (dt acotado a .1 ⇒ >=10 worst case)");
  ck(!a.front.portalActive(),"243 entry portal completes");
  ck(a.front.nav.page==startup::Page::Game,"243 entry portal lands in the game, not the menu");
  a.render(-1);a.ink.present(a.win);glFinish();ck(glGetError()==GL_NO_ERROR,"243 post-portal HUD frame GL14 clean");
  // F10 / pausa TITLE-AUTO: autosave y luego iris de salida hacia el titulo (1.8.1 leaveExpedition).
  a.paused=false;a.blockGameInput=false;
  SDL_Event f10{};f10.type=SDL_KEYDOWN;f10.key.keysym.sym=SDLK_F10;f10.key.windowID=SDL_GetWindowID(a.win);a.event(f10);
  ck(a.front.portalActive()&&!a.front.portal.inward,"243 F10 starts the outbound iris after the autosave");
  ck(a.front.nav.page==startup::Page::Game,"243 outbound portal keeps the world rendering behind the cover");
  frames=frames243(a,400);
  std::cout<<"PORTAL243_SDL_OUTWARD_FRAMES frames="<<frames<<"\n";
  ck(frames>=8,"243 exit portal lives across frames (dt acotado a .1 ⇒ >=10 worst case)");
  ck(!a.front.portalActive(),"243 exit portal completes");
  ck(a.front.nav.page==startup::Page::Title,"243 exit portal lands on the title (leaveExpedition)");
  a.front.refreshSaves();
  ck(a.front.saves.slots[3].valid,"243 exit autosaved the session into the auto slot");
  a.render(-1);a.ink.present(a.win);glFinish();ck(glGetError()==GL_NO_ERROR,"243 title frame after portal GL14 clean");
  a.front.destroy(a.ink);a.art.destroy(a.ink);a.reliefArt.destroy(a.ink);a.lightArt.destroy(a.ink);a.floraTool.destroy();a.ink.destroyFrame();glDeleteTextures(1,&a.ink.tex);}
 SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();
 std::cout<<"PORTAL243_SDL_PASS checks="<<checks<<"\n";return 0;}catch(const std::exception&e){std::cerr<<"PORTAL243_SDL_FAIL checks="<<checks<<" "<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
