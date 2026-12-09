#define VY123_SDL_NO_MAIN
#include "environment123_sdl_tests.cpp"
using Solar128=expedition::JourneySolarLight;
static void exposure128(){
 auto layout=expedition::JourneyPanel::Layout::fit(960,540,0);
 for(double factor:{.06,.65,1.,1.65})for(double clock:{0.,720.})for(double space:{0.,.5,1.}){
  clear123();auto before=read123();Light123::solar(factor,clock,space,layout,960,540,960,540);auto after=read123();auto ex=Solar128::exposure(factor,expedition::JourneyEnvironment::hour(clock),space);
  for(int y=0;y<540;y+=9)for(int x=0;x<960;x+=9){size_t at=(size_t(539-y)*960+x)*4;for(int c=0;c<3;++c){double want=before[at+c];
   if(x<674&&y<445&&ex.mode!=Solar128::Exposure::Mode::None){int color=c==0?ex.color.r:c==1?ex.color.g:ex.color.b;double k=color/255.;want=ex.mode==Solar128::Exposure::Mode::Screen?255*(k*ex.alpha+(want/255.)*(1-k*ex.alpha)):want*(1-ex.alpha+k*ex.alpha);}
   ck(std::abs(int(after[at+c])-int(std::round(want)))<=1,"128 fixed GL screen/multiply matches original blend command within one quantization level; HUD untouched");
  }}
  GLint source=0,dest=0;glGetIntegerv(GL_BLEND_SRC,&source);glGetIntegerv(GL_BLEND_DST,&dest);ck(source==GL_SRC_ALPHA&&dest==GL_ONE_MINUS_SRC_ALPHA&&!glIsEnabled(GL_SCISSOR_TEST)&&!glIsEnabled(GL_TEXTURE_2D),"128 solar GL state fully restored");
 }
 // Full lowlight renderer: current terrain, native ray masks, no night clock required.
 World w;w.seed=1;w.cols=w.rows=64;w.tiles.assign(4096,0);w.original=w.tiles;w.surface.assign(64,320);std::vector<float>crust(64,320);ship::Passenger e;e.x=650;e.y=280;e.facing=1;ship::Flight s;s.x=360;s.y=320;s.phase="outside";eva::Pose p;expedition::JourneyVisual::Camera camera{337,0,w.width()};
 Light123 light;clear123();light.draw(w,crust,e,p,s,0,true,camera,layout,960,540,960,540,1);read123();ck(light.stats().draws==0,"128 normal midday unchanged, no artificial lamps");
 clear123();light.draw(w,crust,e,p,s,0,true,camera,layout,960,540,960,540,.06);auto low=read123();auto stats=light.stats();ck(stats.uploads==3&&stats.draws>=4,"128 dark outer planet at midday deploys both work floods and helmet/boots");
 clear123();light.draw(w,crust,e,p,s,0,false,camera,layout,960,540,960,540,.06);auto off=read123();ck(low!=off&&light.stats().draws==stats.draws+2,"128 lamp preference only affects helmet, work floods remain independent");
 s.altitude=900;s.phase="flight";clear123();auto old=light.stats().draws;light.draw(w,crust,e,p,s,0,false,camera,layout,960,540,960,540,.06);read123();ck(light.stats().draws==old+2,"128 original lowlight work floods remain at high altitude");
 s.inOrbit=true;clear123();old=light.stats().draws;light.draw(w,crust,e,p,s,0,true,camera,layout,960,540,960,540,.06);read123();ck(light.stats().draws==old,"128 no surface beams in orbit");
}
static void actual128(const fs::path&root,bool smoke){
 ck(fs::create_directory(root),"128 exclusive host profile");setenv("XDG_DATA_HOME",(root/"data").c_str(),1);setenv("XDG_CONFIG_HOME",(root/"config").c_str(),1);auto native=Fresh117{41,"P3"}.native();auto j=J88::openInitialSurface(native);fs::create_directory(root/"slot");Repo118 repo((root/"slot").string());repo.save(*j,"");j.reset();expedition::JourneyAudio::Options sound;sound.enabled=false;std::string saved;
 {Host82 h(win82,Scene82::resume((root/"slot").string()),sound,mixDefaults,2);h.pump();focus82(h,true);neutral82(h);frame82(h);auto bytes=bytes82(h);auto disk=disk88(root/"slot/journey.vyjourney");auto image=pixels123(h);
  ck(std::abs(h.solarDaylight()-.06)<1e-13&&h.solarBuilds()==1,"128 actual full cold planet derives daylight from catalogue origin, not world seed");ck(h.lightingStats().uploads==3,"128 actual current owner at midday uses lowlight helmet and work lights");
  ck(bytes82(h)==bytes&&pixels123(h)==image&&disk88(root/"slot/journey.vyjourney")==disk&&h.solarBuilds()==1,"128 redraw byte/pixel/disk exact, no simulation/catalogue/cache churn");
  if(!smoke){auto lamp=h.lampOn();tap82(h,SDL_SCANCODE_L);frame82(h);ck(h.lampOn()!=lamp,"128 lowlight helmet keyboard preference functional");tap82(h,SDL_SCANCODE_L);frame82(h);ck(h.lampOn()==lamp,"128 lowlight helmet toggles back safely");
   for(auto size:{std::pair{640,480},std::pair{1200,700},std::pair{960,540}}){SDL_SetWindowSize(win82,size.first,size.second);SDL_Event ev{};ev.type=SDL_WINDOWEVENT;ev.window.windowID=SDL_GetWindowID(win82);ev.window.event=SDL_WINDOWEVENT_SIZE_CHANGED;ev.window.data1=size.first;ev.window.data2=size.second;push82(h,ev);bytes=bytes82(h);pixels123(h);ck(bytes82(h)==bytes&&h.solarBuilds()==1,"128 lowlight letterbox render remains readonly and cache stable");}
   draw82(h,root/"cold-midday128.bmp");
  }
  neutral82(h);tap82(h,SDL_SCANCODE_F5);neutral82(h);saved=bytes82(h);ck(disk88(root/"slot/journey.vyjourney")==saved,"128 lowlight F5 saves exact full current state");
 }
 {Host82 h(win82,Scene82::resume((root/"slot").string()),sound,mixDefaults,2);pixels123(h);ck(bytes82(h)==saved&&std::abs(h.solarDaylight()-.06)<1e-13,"128 new host reloads full bytes and recovers lowlight without servo/resource drift");}
}
#ifndef VY128_SDL_NO_MAIN
int main(int argc,char**argv){SDL_GLContext context=nullptr;try{ck(argc>=2,"128 isolated scratch required");fs::path root=fs::absolute(argv[1]);bool smoke=argc>2;ck(std::string(build::version)=="0.128.0"&&std::string(build::base)=="1.7.37","128 actual source identity partial137");ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"128 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager128 solar1.7.37",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"128 real SDL window");context=SDL_GL_CreateContext(win82);ck(context,"128 actual GL14 context");if(!smoke){exposure128();directLight123();}ck(fs::create_directory(root),"128 exclusive test parent");actual128(root/"cold",smoke);host123(root/"regression123",smoke);SDL_GL_DeleteContext(context);context=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();std::cout<<(smoke?"SOLAR128_SMOKE_PASS":"SOLAR128_SDL_PASS")<<" checks="<<checks<<" GL_ERRORS=0 LOW_LIGHT_MIDDAY_ACTUAL_HOST_LOAD_F5_RELOAD=1\n";return 0;}catch(const std::exception&e){std::cerr<<"SOLAR128_SDL_FAIL "<<e.what()<<'\n';if(context)SDL_GL_DeleteContext(context);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
#endif
