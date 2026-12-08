#define VY120_NO_MAIN
#include "local120_tests.cpp"
#include "journey88_sdl_support.hpp"
using Light123=expedition::JourneyLightingGL;
static std::vector<uint8_t>read123(){glFinish();ck(glGetError()==GL_NO_ERROR,"123 GL0");int w,h;SDL_GL_GetDrawableSize(win82,&w,&h);std::vector<uint8_t>v(size_t(w)*h*4);glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,v.data());return v;}
static std::vector<uint8_t>pixels123(Host82&h){h.draw();return read123();}
static void clear123(){glViewport(0,0,960,540);glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,960,540,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();glDisable(GL_DEPTH_TEST);glDisable(GL_TEXTURE_2D);glDisable(GL_SCISSOR_TEST);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glClearColor(17/255.f,29/255.f,43/255.f,1);glClear(GL_COLOR_BUFFER_BIT);}
static void directLight123(){
 World w;w.seed=123;w.cols=w.rows=64;w.tiles.assign(4096,0);w.surface.assign(64,320);w.original=w.tiles;std::vector<float>crust(64,320);ship::Passenger e;e.x=650;e.y=280;e.facing=1;eva::Pose p;p.direction=1;
 ship::Flight ship;ship.x=360;ship.y=320;ship.phase="outside";ship.altitude=0;ship.gear=1;expedition::JourneyVisual::Camera camera{337,0,w.width()};auto layout=expedition::JourneyPanel::Layout::fit(960,540,0);
 std::array<GLuint,3>ids{};
 {Light123 light;clear123();light.draw(w,crust,e,p,ship,720,true,camera,layout,960,540,960,540);auto first=read123();auto stats=light.stats();ids=stats.textures;ck(stats.uploads==3&&stats.draws>=4,"123 native helmet/boots/two flood lights actually drawn");
  size_t changed=0,outside=0;for(int y=0;y<540;++y)for(int x=0;x<960;++x){size_t k=(size_t(539-y)*960+x)*4;bool same=first[k]==17&&first[k+1]==29&&first[k+2]==43;if(x<674&&y<445)changed+=!same;else outside+=!same;}ck(changed>50&&!outside,"123 raw GL lights clipped strictly to world, HUD and bars untouched");
  clear123();light.draw(w,crust,e,p,ship,720,true,camera,layout,960,540,960,540);ck(read123()==first&&light.stats().uploads==stats.uploads&&light.stats().rebuilds==stats.rebuilds,"123 redraw exact pixels with no new upload or aperture rebuild");
  for(int y=0;y<22;++y)w.tiles[y*64+42]=3;clear123();light.draw(w,crust,e,p,ship,720,true,camera,layout,960,540,960,540);read123();ck(light.stats().rebuilds>stats.rebuilds,"123 edited current terrain invalidates occlusion without pointer cache");
  std::fill(crust.begin(),crust.end(),200);auto draws=light.stats().draws;clear123();light.draw(w,crust,e,p,ship,0,true,camera,layout,960,540,960,540);read123();ck(light.stats().draws==draws+2,"123 daytime cave still draws native helmet and boots without night floods");
  draws=light.stats().draws;clear123();light.draw(w,crust,e,p,ship,0,false,camera,layout,960,540,960,540);read123();ck(light.stats().draws==draws,"123 disabled cave lamp draws no beams");
  GLint src=0,dst=0;glGetIntegerv(GL_BLEND_SRC,&src);glGetIntegerv(GL_BLEND_DST,&dst);ck(src==GL_SRC_ALPHA&&dst==GL_ONE_MINUS_SRC_ALPHA&&!glIsEnabled(GL_SCISSOR_TEST)&&!glIsEnabled(GL_TEXTURE_2D),"123 native screen blend and clip state restored");
 }
 for(auto id:ids)ck(id&&!glIsTexture(id),"123 light texture freed before context teardown");
}
static void host123(const fs::path&root,bool smoke){
 ck(fs::create_directory(root),"123 isolated own profile");setenv("XDG_DATA_HOME",(root/"data").c_str(),1);setenv("XDG_CONFIG_HOME",(root/"config").c_str(),1);auto state=surface::State::open(Fresh117{}.native());state.clock=720;auto j=J88::openInitialSurface(state.save(true,1));fs::create_directory(root/"slot");Repo118 repo((root/"slot").string());repo.save(*j,"");j.reset();expedition::JourneyAudio::Options sound;sound.enabled=false;
 std::string saved;std::array<GLuint,3>ids{};
 {Host82 host(win82,Scene82::resume((root/"slot").string()),sound,mixDefaults,2);host.pump();focus82(host,true);neutral82(host);frame82(host);auto stable=bytes82(host);auto first=pixels123(host);ck(bytes82(host)==stable&&pixels123(host)==first,"123 actual resumed host renders without any world/clock/archive mutation");
  if(!smoke){
   ck(host.lightingStats().uploads==3,"123 actual night surface uses native lighting, not isolated unused module");
   auto lamp=host.lampOn();tap82(host,SDL_SCANCODE_L);frame82(host);ck(host.lampOn()!=lamp,"123 actual keyboardL toggles helmet preference");
   key82(host,SDL_SCANCODE_L,true);frame82(host);auto held=host.lampOn();for(int n=0;n<5;++n)frame82(host);ck(host.lampOn()==held,"123 held L no repeats");focus82(host,false);frame82(host);focus82(host,true);frame82(host);ck(host.lampOn()==held,"123 focus boundary held lamp fenced");key82(host,SDL_SCANCODE_L,false);neutral82(host);frame82(host);
   auto tile=host.scene().controller().journey().surface().world().tiles;lamp=host.lampOn();mouse82(host,440,110,true);frame82(host);mouse82(host,440,110,false);frame82(host);neutral82(host);ck(host.lampOn()!=lamp&&host.scene().controller().journey().surface().world().tiles==tile,"123 mouse lamp gesture cannot drill through HUD");
   int ix=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,SDL_CONTROLLER_BUTTON_MAX,0);ck(ix>=0,"123 virtual mapped pad");auto*joy=SDL_JoystickOpen(ix);ck(joy,"123 pad handle");SDL_JoystickSetVirtualAxis(joy,4,-32768);SDL_JoystickSetVirtualAxis(joy,5,-32768);frame82(host);neutral82(host);frame82(host);lamp=host.lampOn();SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_LEFTSHOULDER,1);frame82(host);ck(host.lampOn()!=lamp,"123 actual mappedLB toggles same private lamp");SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_LEFTSHOULDER,0);frame82(host);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_LEFTSTICK,1);frame82(host);ck(host.lampOn()!=lamp,"123 original L3 book binding does not also toggle light");SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_LEFTSTICK,0);frame82(host);SDL_JoystickClose(joy);SDL_JoystickDetachVirtual(ix);frame82(host);neutral82(host);
   // Advance the CURRENT simulation, never fabricate storm timers in the renderer.
   for(int n=0;n<60;++n)frame82(host,.5);auto view=host.scene().controller().journey().surface();ck(view.weather().intensity>.02,"123 live owner weather reaches a real episode");stable=bytes82(host);pixels123(host);ck(bytes82(host)==stable,"123 rendering active weather does not step RNG or environment");
   for(auto size:{std::pair{640,480},std::pair{1200,700},std::pair{960,540}}){SDL_SetWindowSize(win82,size.first,size.second);SDL_Event ev{};ev.type=SDL_WINDOWEVENT;ev.window.windowID=SDL_GetWindowID(win82);ev.window.event=SDL_WINDOWEVENT_SIZE_CHANGED;ev.window.data1=size.first;ev.window.data2=size.second;push82(host,ev);stable=bytes82(host);pixels123(host);ck(bytes82(host)==stable,"123 resize/letterbox light projection remains advisory");}
   draw82(host,root/"night-weather123.bmp");
  }
  neutral82(host);tap82(host,SDL_SCANCODE_F5);neutral82(host);saved=bytes82(host);ck(disk88(root/"slot/journey.vyjourney")==saved,"123 smoke explicit F5 saves full actual owner");pixels123(host);ck(bytes82(host)==saved,"123 post-save draw leaves checkpoint exact");ids=host.lightingStats().textures;
 }
 for(auto id:ids)if(id)ck(!glIsTexture(id),"123 actual host releases native light textures before context");
 {Host82 resumed(win82,Scene82::resume((root/"slot").string()),sound,mixDefaults,2);auto before=bytes82(resumed);pixels123(resumed);ck(before==saved&&bytes82(resumed)==saved,"123 smoke loads exact full saved state in a new host");}
 if(!smoke){auto paid=orbital120();land93(*paid);auto token=repo.load().token;repo.save(*paid,token);paid.reset();Host82 host(win82,Scene82::resume((root/"slot").string()),sound,mixDefaults,2);auto before=bytes82(host);pixels123(host);ck(bytes82(host)==before,"123 paid Return ground uses same presentation without changing receipt/stock");}
}
#ifndef VY123_SDL_NO_MAIN
int main(int argc,char**argv){SDL_GLContext context=nullptr;try{ck(argc>=2,"123 scratch required");fs::path root=fs::absolute(argv[1]);bool smoke=argc>2;ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"123 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager123 environment tests",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"123 SDL window");context=SDL_GL_CreateContext(win82);ck(context,"123 actual GL14");if(!smoke)directLight123();host123(root,smoke);SDL_GL_DeleteContext(context);context=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();std::cout<<(smoke?"ENVIRONMENT123_SMOKE_PASS":"ENVIRONMENT123_SDL_PASS")<<" checks="<<checks<<" GL_ERRORS=0 CURRENT123_HOST_LOAD_F5_RELOAD=1\n";return 0;}catch(const std::exception&e){std::cerr<<"ENVIRONMENT123_SDL_FAIL "<<e.what()<<'\n';if(context)SDL_GL_DeleteContext(context);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
#endif
