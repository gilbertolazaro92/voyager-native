#define VY106_NO_MAIN
#include "../tests/return_service106_tests.cpp"
#include "../tests/journey88_sdl_support.hpp"
#include "../tests/return96_support.hpp"
static void select96(Host82&h,PK82 kind,Action82 action=Action82::ClosePanel){
 neutral82(h);auto target=button82(h,kind,action);ck(h.scene().panel().buttons[target].enabled,"96 actual SDL row enabled");
 if(!h.scene().panel().panelFocus)tap82(h,SDL_SCANCODE_TAB);
 for(int n=0;n<50&&h.scene().panel().selected!=target;++n){tap82(h,h.scene().panel().selected<target?SDL_SCANCODE_DOWN:SDL_SCANCODE_UP);frame82(h);}
 ck(h.scene().panel().selected==target,"96 keyboard navigates actual rows");
}
static void choose96(Host82&h,PK82 kind,Action82 action=Action82::ClosePanel){select96(h,kind,action);tap82(h,SDL_SCANCODE_RETURN);neutral82(h);}
int main(int argc,char**argv){SDL_GLContext gl=nullptr;try{
 auto evidence=fs::path(argc>1?argv[1]:"qa/return96-evidence");fs::create_directories(evidence);auto root=fs::absolute(fs::path("qa/return96-sdl-"+std::to_string(getpid())));fs::create_directory(root);
 SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"96 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager096 current returned systems",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"96 actual window");gl=SDL_GL_CreateContext(win82);ck(gl,"96 GL1.4 context");
 auto j=purchasedReturn96();put88(root/"journey.vyjourney",Ar88::encode(*j));
 auto h=std::make_unique<Host82>(win82,Scene82::resume(root.string()));h->pump();focus82(*h,true);neutral82(*h);
 ck(!h->scene().panel().buttons[button82(*h,PK82::Game,A89::SystemsOpen)].enabled,"96 transit systems button disabled");h.reset();
 land93(*j);auto history=j->returning().trajectory().retainedSurface();auto extra=unchangedNonService106(*j);put88(root/"journey.vyjourney",Ar88::encode(*j));j.reset();
 h=std::make_unique<Host82>(win82,Scene82::resume(root.string()));h->pump();focus82(*h,true);neutral82(*h);click82(*h,PK82::CargoOpen);neutral82(*h);
 ck(h->scene().panel().cargoOpen&&coreSlot89(h->scene().controller().journey())==0,"96 actual bought core appears in returned backpack");
 choose96(*h,PK82::Game,A89::CargoFavoriteEva);ck(!h->scene().panel().buttons[button82(*h,PK82::Game,A89::ReactorInstall)].enabled,"96 protected core disables real install row");
 choose96(*h,PK82::Game,A89::CargoFavoriteEva);select96(*h,PK82::Game,A89::ReactorInstall);key82(*h,SDL_SCANCODE_RETURN,true);frame82(*h);
 ck(reserve96(h->scene().controller().journey())==0&&coreSlot89(h->scene().controller().journey())<0,"96 real keyboard installation consumes one and gives zero reserve");
 auto frozen=bytes82(*h);for(int n=0;n<5;++n)frame82(*h);ck(bytes82(*h)==frozen,"96 held install confirmation cannot replay");key82(*h,SDL_SCANCODE_RETURN,false);neutral82(*h);
 draw82(*h,evidence/"return96-installed.bmp");choose96(*h,PK82::CargoClose);select96(*h,PK82::Game,A89::SystemsOpen);click82(*h,PK82::Game,A89::SystemsOpen);neutral82(*h);
 ck(h->scene().panel().modal=="systems"&&h->scene().panel().panelFocus&&!h->scene().panel().cargoOpen,"96 mouse opens actual returned systems modal");
 ck(!h->scene().panel().buttons[button82(*h,PK82::CargoOpen)].enabled,"96 systems excludes backpack view");
 frozen=bytes82(*h);for(int n=0;n<8;++n)frame82(*h);key82(*h,SDL_SCANCODE_SPACE,true);frame82(*h);key82(*h,SDL_SCANCODE_SPACE,false);frame82(*h);neutral82(*h);
 ck(bytes82(*h)==frozen&&h->scene().controller().journey().returning().trajectory().ship().phase=="landed","96 actual modal freezes clock/fuel and blocks Space ignition");
 auto mute=h->audioStats().muted;mouse82(*h,600,20,true);frame82(*h);mouse82(*h,600,20,false);frame82(*h);neutral82(*h);ck(h->audioStats().muted==mute&&bytes82(*h)==frozen,"96 systems cover prevents audio hotspot leak");
 int idx=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,SDL_CONTROLLER_BUTTON_MAX,0);ck(idx>=0,"96 virtual pad attached");auto*joy=SDL_JoystickOpen(idx);ck(joy,"96 virtual pad opened");SDL_JoystickSetVirtualAxis(joy,4,-32768);SDL_JoystickSetVirtualAxis(joy,5,-32768);frame82(*h);neutral82(*h);
 auto target=button82(*h,PK82::Game,A89::ReactorRecharge);for(int n=0;n<35&&h->scene().panel().selected!=target;++n){SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_DPAD_DOWN,1);frame82(*h);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_DPAD_DOWN,0);frame82(*h);}ck(h->scene().panel().selected==target,"96 pad navigates to actual recharge");
 SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_A,1);frame82(*h);ck(reserve96(h->scene().controller().journey())==60,"96 actual pad consumes free60 for reserve60");frozen=bytes82(*h);for(int n=0;n<6;++n)frame82(*h);ck(bytes82(*h)==frozen,"96 held pad cannot repeat recharge or ignite");SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_A,0);frame82(*h);neutral82(*h);
 auto p=h->scene().panel();
 #ifdef VY103_SURFACE_ASSERTIONS
 {const auto&journey=h->scene().controller().journey();auto s=journey.returning().surface();const auto&v=journey.returning().resources().state();
 ck(&journey.evaStock()==&s.evaStock()&&&journey.holdStock()==&s.holdStock(),"103 SDL reads current State bags, not old Native");
 ck(s.evaStock().slots==v.eva.slots&&s.holdStock().slots==v.cargo.slots,"103 SDL current receipt and State committed jointly");
 ck(p.health==s.vital().health&&p.shield==s.shield().value&&p.jetFuel==s.passenger().fuel,"103 SDL panel uses same adopted live vital view");
 ck(s.access().phase==journey.returning().trajectory().ship().phase&&s.passenger().x==journey.returning().trajectory().passenger().x,"103 SDL adopted access and passenger match decoded/landed physics");
 ck(s.world().tiles==journey.returning().trajectory().world().tiles,"103 SDL same retained edited terrain");
 auto before103=bytes82(*h);h->draw();ck(bytes82(*h)==before103&&glGetError()==GL_NO_ERROR,"103 SDL surface-backed render is pure");}
 #endif
 ck(p.reactorReserve&&p.reactorReserve->charge==60&&p.reactorReserve->segments[2]==20&&p.reactorReserve->segments[3]==0,"96 actual reading and segments reflect current changed owner");
 ck(!p.buttons[button82(*h,PK82::Game,A89::ReactorRecharge)].enabled,"96 protected remaining ore disables recharge");conserved96(h->scene().controller().journey());
 for(auto size:{std::pair{640,360},std::pair{1280,720},std::pair{960,540}}){SDL_SetWindowSize(win82,size.first,size.second);h->pump();h->draw();SDL_GL_SwapWindow(win82);h->pump();h->draw();ck(glGetError()==GL_NO_ERROR&&bytes82(*h)==frozen,"96 resize/draw no resource or clock mutation");}
 draw82(*h,evidence/"return96-charged.bmp");
 focus82(*h,false);key82(*h,SDL_SCANCODE_RETURN,true);frame82(*h);ck(bytes82(*h)==frozen,"96 unfocused systems commands fenced");key82(*h,SDL_SCANCODE_RETURN,false);focus82(*h,true);neutral82(*h);tap82(*h,SDL_SCANCODE_F5);neutral82(*h);
 auto saved=bytes82(*h);put88(evidence/"final.vyjourney",saved);ck(!h->scene().controller().view().dirty,"96 F5 joint save confirms changed reactor/ore");auto re=C88::resume(root.string());ck(Ar88::encode(re->journey())==saved&&reserve96(re->journey())==60&&re->journey().modal().empty(),"96 actual SDL save/resume exact current resources, no modal persistence");
 ck(unchangedNonService106(re->journey())==extra&&re->journey().returning().trajectory().retainedSurface()==history,"96 SDL preserves paid equipment/tool/history");
 tap82(*h,SDL_SCANCODE_TAB);neutral82(*h);ck(h->scene().panel().modal.empty(),"96 Tab closes actual returned card without context leak");
 SDL_JoystickClose(joy);SDL_JoystickDetachVirtual(idx);frame82(*h);neutral82(*h);if(h->scene().panel().panelFocus){tap82(*h,SDL_SCANCODE_TAB);neutral82(*h);}tap82(*h,SDL_SCANCODE_SPACE);neutral82(*h);
 ck(!h->scene().controller().journey().returning().cabinReady()&&!h->scene().panel().buttons[button82(*h,PK82::Game,A89::SystemsOpen)].enabled,"96 actual relaunch immediately disables returned reactor access");
 h.reset();re.reset();fs::remove_all(root);std::cout<<"JOURNEY96_SDL_GL_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" KEY_MOUSE_VIRTUAL_PAD=1\n";SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();return 0;
}catch(const std::exception&e){std::cerr<<"JOURNEY96_FAIL "<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();return 1;}}
