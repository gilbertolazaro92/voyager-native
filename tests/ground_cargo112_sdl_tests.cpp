#define VY112_NO_MAIN
#include "ground_cargo112_tests.cpp"
#include "journey88_sdl_support.hpp"
static void choose112(Host82&h,PK82 kind,Action82 action=Action82::ClosePanel){
 neutral82(h);if(!h.scene().panel().panelFocus){tap82(h,SDL_SCANCODE_TAB);neutral82(h);}
 auto target=button82(h,kind,action);
 for(int n=0;n<40&&h.scene().panel().selected!=target;++n){tap82(h,SDL_SCANCODE_DOWN);frame82(h);neutral82(h);}
 ck(h.scene().panel().selected==target&&h.scene().panel().buttons[target].enabled,"112 keyboard selects actual enabled command");
 tap82(h,SDL_SCANCODE_RETURN);neutral82(h);
}
int main(int argc,char**argv){SDL_GLContext gl=nullptr;SDL_Joystick*joy=nullptr;int ix=-1;try{
 auto evidence=fs::absolute(fs::path(argc>1?argv[1]:"qa/ground112-sdl"));fs::create_directories(evidence);auto root=evidence/"profile112";ck(fs::create_directory(root),"112 exclusive SDL profile");
 auto j=sealed112();approach112(*j);auto ready=Ar88::encode(*j);auto bag=j->returning().surface().recovery().rows[0].load;j.reset();put88(root/"journey.vyjourney",ready);
 ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"112 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager112 current ground load",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);ck(win82,"112 SDL window");gl=SDL_GL_CreateContext(win82);ck(gl,"112 real GL1.4");
 auto h=std::make_unique<Host82>(win82,Scene82::resume(root.string()));h->pump();focus82(*h,true);neutral82(*h);
 auto view=[&]{return h->scene().controller().journey().returning().surface();};
 ck(!h->scene().panel().recoveryDetail.empty(),"112 actual HUD tracking text");auto bytes=bytes82(*h);draw82(*h,evidence/"load112-ready.bmp");ck(bytes82(*h)==bytes,"112 markers/render no simulation or inventory mutation");
 // Mouse opens exterior bag, actual row clicks and favorites; no tick underneath.
 click82(*h,PK82::CargoOpen);neutral82(*h);ck(h->scene().panel().cargoOpen,"112 SDL outside backpack opens");auto time=view().clock();auto tiles=view().world().tiles;
 key82(*h,SDL_SCANCODE_D,true);for(int n=0;n<5;++n)frame82(*h);key82(*h,SDL_SCANCODE_D,false);ck(view().clock()==time&&view().world().tiles==tiles,"112 open bag freezes whole environmental tick");draw82(*h,evidence/"load112-bag.bmp");
 click82(*h,PK82::CargoClose);neutral82(*h);
 auto starts=h->audioStats().groundStarts;
 choose112(*h,PK82::Game,Action82::RecoveryCollect);ck(view().recovery().rows.empty()&&view().evaStock().slots==bag,"112 actual keyboard collects exactly sealed layout");ck(h->audioStats().groundStarts>starts,"112 collection dispatches original returnLatch audio");
 auto stock=view().evaStock().slots;focus82(*h,false);key82(*h,SDL_SCANCODE_RETURN,true);frame82(*h);ck(view().evaStock().slots==stock,"112 focus blocks queued held collect replay");key82(*h,SDL_SCANCODE_RETURN,false);focus82(*h,true);neutral82(*h);
 tap82(*h,SDL_SCANCODE_F5);focus82(*h,false);auto disk=disk88(root/"journey.vyjourney");ck(Ar88::encode(C88::resume(root.string())->journey())==disk,"112 SDL F5 collected current state canonical resume");h.reset();
 // A fresh test profile from that SAME genuine ready save for mapped controller.
 put88(root/"journey.vyjourney",ready);h=std::make_unique<Host82>(win82,Scene82::resume(root.string()));h->pump();focus82(*h,true);neutral82(*h);
 ix=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,SDL_CONTROLLER_BUTTON_MAX,0);ck(ix>=0,"112 virtual standard PC controller");joy=SDL_JoystickOpen(ix);ck(joy,"112 open pad");SDL_JoystickSetVirtualAxis(joy,4,-32768);SDL_JoystickSetVirtualAxis(joy,5,-32768);frame82(*h);neutral82(*h);
 auto padTap=[&](int button){SDL_JoystickSetVirtualButton(joy,button,1);frame82(*h);SDL_JoystickSetVirtualButton(joy,button,0);frame82(*h);neutral82(*h);};
 padTap(SDL_CONTROLLER_BUTTON_BACK);ck(h->scene().panel().panelFocus,"112 pad Back opens panel");auto target=button82(*h,PK82::Game,Action82::RecoveryCollect);
 for(int n=0;n<40&&h->scene().panel().selected!=target;++n)padTap(SDL_CONTROLLER_BUTTON_DPAD_DOWN);
 ck(h->scene().panel().selected==target&&h->scene().panel().buttons[target].enabled,"112 pad navigates tracking/collect");padTap(SDL_CONTROLLER_BUTTON_A);
 ck(view().recovery().rows.empty()&&view().evaStock().slots==bag,"112 mapped pad A collects actual current stock");draw82(*h,evidence/"load112-collected.bmp");current110(h->scene().controller().journey());
 h.reset();SDL_JoystickClose(joy);joy=nullptr;SDL_JoystickDetachVirtual(ix);ix=-1;fs::remove_all(root);SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();std::cout<<"GROUND_CARGO112_SDL_PASS checks="<<checks<<" GL_ERRORS=0 MOUSE_KEY_VIRTUALPAD_COLLECT_F5=1\n";return 0;
 }catch(const std::exception&e){std::cerr<<"GROUND_CARGO112_SDL_FAIL "<<e.what()<<'\n';if(joy)SDL_JoystickClose(joy);if(ix>=0)SDL_JoystickDetachVirtual(ix);if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
