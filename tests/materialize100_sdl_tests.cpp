#include "journey88_sdl_support.hpp"
#include "station88_support.hpp"
static std::string preview100(int version){
 auto stage=surface::restore(native(version));auto&m=stage.meta;std::optional<int>cell;
 if(m.lava&&!m.lava->cells.empty())cell=m.lava->cells.begin()->first;else if(m.water&&!m.water->cells.empty())cell=m.water->cells.begin()->first;
 if(cell){ship::Passenger p;p.putOnSurface(stage.world,(*cell%stage.world.cols+.5)*TILE);stage.player=p;m.access=ship::AccessState::capture(m.access->access,p);}
 return serializePrototype(stage.world,stage.player,stage.items.data(),&m);
}
int main(int argc,char**argv){SDL_GLContext gl=nullptr;try{
 auto evidence=fs::path(argc>1?argv[1]:"qa/restore100-evidence");fs::create_directories(evidence);auto root=fs::absolute(fs::path("qa/restore100-sdl-"+std::to_string(getpid())));fs::create_directory(root);
 SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"100 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager0100 retained environment",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"100 real window");gl=SDL_GL_CreateContext(win82);ck(gl,"100 GL1.4");
 for(int version:{24,25,28,29}){
  auto raw=preview100(version);auto j=expedition::Journey::open(raw);auto source=j->flight().retainedSurface();ck(j->flight().retainedSystems().water.cells==j->flight().retainedMeta().water->cells,"100 actual Journey consumes shared dynamic water field");put88(root/"journey.vyjourney",Ar88::encode(*j));j.reset();auto h=std::make_unique<Host82>(win82,Scene82::resume(root.string()));h->pump();focus82(*h,true);neutral82(*h);tap82(*h,SDL_SCANCODE_ESCAPE);neutral82(*h);ck(h->scene().controller().view().paused,"100 keyboard pauses retained environment");auto frozen=bytes82(*h);
  draw82(*h,evidence/("restore100-native"+std::to_string(version)+".bmp"));ck(bytes82(*h)==frozen,"100 actual environmental rendering no clock/resource mutation");
  for(auto size:{std::pair{640,360},std::pair{1280,720},std::pair{960,540}}){SDL_SetWindowSize(win82,size.first,size.second);h->pump();h->draw();SDL_GL_SwapWindow(win82);h->pump();h->draw();ck(glGetError()==GL_NO_ERROR&&bytes82(*h)==frozen,"100 resize/repaint leaves complete owner bytes exact");}
  auto muted=h->audioStats().muted;mouse82(*h,600,20,true);frame82(*h);mouse82(*h,600,20,false);frame82(*h);neutral82(*h);ck(h->audioStats().muted!=muted&&bytes82(*h)==frozen,"100 mouse audio overlay cannot mutate environment");
  focus82(*h,false);key82(*h,SDL_SCANCODE_SPACE,true);frame82(*h);key82(*h,SDL_SCANCODE_SPACE,false);ck(bytes82(*h)==frozen,"100 focus loss fences simulation while cached habitat persists");focus82(*h,true);neutral82(*h);tap82(*h,SDL_SCANCODE_F5);neutral82(*h);auto resumed=C88::resume(root.string());ck(Ar88::encode(resumed->journey())==frozen&&resumed->journey().flight().retainedSurface()==source,"100 actual F5/resume exact native history and currentframe");
  h.reset();
 }
 auto j=expedition::Journey::open(preview100(28));put88(root/"journey.vyjourney",Ar88::encode(*j));auto h=std::make_unique<Host82>(win82,Scene82::resume(root.string()));h->pump();focus82(*h,true);neutral82(*h);tap82(*h,SDL_SCANCODE_ESCAPE);neutral82(*h);auto frozen=bytes82(*h);
 int idx=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,SDL_CONTROLLER_BUTTON_MAX,0);ck(idx>=0,"100 virtual pad attached");auto joy=SDL_JoystickOpen(idx);ck(joy,"100 pad open");SDL_JoystickSetVirtualAxis(joy,4,-32768);SDL_JoystickSetVirtualAxis(joy,5,-32768);frame82(*h);neutral82(*h);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_DPAD_DOWN,1);frame82(*h);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_DPAD_DOWN,0);frame82(*h);neutral82(*h);draw82(*h,evidence/"restore100-pad-garden.bmp");ck(bytes82(*h)==frozen,"100 sampled pad/navigation and environment draw advisory only");SDL_JoystickClose(joy);SDL_JoystickDetachVirtual(idx);h.reset();fs::remove_all(root);
 std::cout<<"RESTORE100_SDL_GL_PASS checks="<<checks<<" KEY_MOUSE_VIRTUAL_PAD=1 NATIVE24_25_28_29=1 GL_ERRORS=0\n";SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();return 0;
}catch(const std::exception&e){std::cerr<<"RESTORE100_SDL_FAIL "<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
