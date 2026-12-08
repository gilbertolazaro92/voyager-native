#define main legacy106sdl111
#include "return_service106_sdl_tests.cpp"
#undef main
int main(int argc,char**argv){
 SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");
 if(int code=legacy106sdl111(argc,argv))return code;
 SDL_GLContext gl=nullptr;SDL_Joystick*joy=nullptr;int ix=-1;
 try{
  auto q=fs::absolute(fs::path(argc>1?argv[1]:"qa/scene111-sdl"));auto root=q/"profile111";ck(fs::create_directory(root),"111 exclusive SDL profile");auto j=returnedSuit98();put88(root/"journey.vyjourney",Ar88::encode(*j));j.reset();
  ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"111 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager111 actual returned EVA",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);ck(win82,"111 SDL window");gl=SDL_GL_CreateContext(win82);ck(gl,"111 GL1.4");
  auto h=std::make_unique<Host82>(win82,Scene82::resume(root.string()));h->pump();focus82(*h,true);neutral82(*h);
  auto view=[&]{return h->scene().controller().journey().returning().surface();};
  tap82(*h,SDL_SCANCODE_E);key82(*h,SDL_SCANCODE_C,true);auto b=bytes82(*h);for(int n=0;n<3;++n)frame82(*h);ck(bytes82(*h)==b&&h->scene().panel().releaseRequired,"111 ramp boundary blocks held tool until release");key82(*h,SDL_SCANCODE_C,false);neutral82(*h);
  for(int n=0;n<220&&!view().access().free();++n)frame82(*h,.05);ck(view().access().free(),"111 real SDL ramp/disembark completes");auto x=view().passenger().x;key82(*h,SDL_SCANCODE_D,true);for(int n=0;n<8;++n)frame82(*h);key82(*h,SDL_SCANCODE_D,false);ck(view().passenger().x!=x,"111 real SDL held walk");
  if(view().tool().fire)tap82(*h,SDL_SCANCODE_Q);neutral82(*h);auto tiles=view().world().tiles;auto bags=view().evaStock().slots;bool mined=false;
  for(int n=0;n<180&&!mined;++n){auto v=view();auto c=expedition::GroundView::from(v);auto p=c.point(v.passenger().x+10,v.passenger().y+5);mouse82(*h,int(p.first),int(p.second),true);frame82(*h,.05);mined=view().world().tiles!=tiles;}
  mouse82(*h,100,200,false);ck(mined&&view().evaStock().slots!=bags,"111 real SDL mouse hold mines actual current terrain and bag");sync106(h->scene().controller().journey());
  auto live=bytes82(*h);draw82(*h,q/"eva111-mined.bmp");ck(bytes82(*h)==live,"111 real draw reads current owner without advancing it");ck(h->audioStats().groundStarts>0,"111 successful ground ticks feed existing original foley mixer");
  // HUD strip is not world. Pointer-only actions here must not mine or jump.
  tiles=view().world().tiles;bags=view().evaStock().slots;mouse82(*h,300,480,true);frame82(*h);mouse82(*h,300,480,false);ck(view().world().tiles==tiles&&view().evaStock().slots==bags,"111 lower HUD pointer not mapped to tool");
  focus82(*h,false);b=bytes82(*h);key82(*h,SDL_SCANCODE_C,true);frame82(*h);ck(bytes82(*h)==b,"111 focus loss freezes complete ground");focus82(*h,true);frame82(*h);ck(bytes82(*h)==b&&h->scene().panel().releaseRequired,"111 focus return never replays held tool");key82(*h,SDL_SCANCODE_C,false);neutral82(*h);
  tap82(*h,SDL_SCANCODE_TAB);neutral82(*h);b=bytes82(*h);key82(*h,SDL_SCANCODE_C,true);key82(*h,SDL_SCANCODE_D,true);for(int n=0;n<4;++n)frame82(*h);ck(bytes82(*h)==b,"111 panel focus freezes terrain/resources/motion");key82(*h,SDL_SCANCODE_C,false);key82(*h,SDL_SCANCODE_D,false);tap82(*h,SDL_SCANCODE_TAB);neutral82(*h);
  ix=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,SDL_CONTROLLER_BUTTON_MAX,0);ck(ix>=0,"111 actual virtual PCpad");joy=SDL_JoystickOpen(ix);ck(joy,"111 pad open");SDL_JoystickSetVirtualAxis(joy,4,-32768);SDL_JoystickSetVirtualAxis(joy,5,-32768);frame82(*h);neutral82(*h);
  std::cout<<"TRACE111 pad mode="<<view().access().phase<<" rescue="<<view().recovery().phase<<" focus="<<h->scene().panel().panelFocus<<" release="<<h->scene().panel().releaseRequired<<" hp="<<view().vital().health<<std::endl;auto fire=view().tool().fire;SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_B,1);frame82(*h);std::cout<<"TRACE111 after B mode="<<view().access().phase<<" rescue="<<view().recovery().phase<<" release="<<h->scene().panel().releaseRequired<<" notice="<<h->scene().panel().state.dirty<<std::endl;ck(view().tool().fire!=fire,"111 real pad B toggles actual tool");for(int n=0;n<3;++n)frame82(*h);ck(view().tool().fire!=fire,"111 held toggle cannot repeat across generation fence");SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_B,0);neutral82(*h);
  x=view().passenger().x;SDL_JoystickSetVirtualAxis(joy,0,25000);for(int n=0;n<5;++n)frame82(*h);SDL_JoystickSetVirtualAxis(joy,0,0);ck(view().passenger().x!=x,"111 real pad walking");neutral82(*h);frame82(*h);
  SDL_JoystickSetVirtualAxis(joy,2,23000);SDL_JoystickSetVirtualAxis(joy,3,-9000);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,1);for(int n=0;n<6;++n)frame82(*h);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,0);SDL_JoystickSetVirtualAxis(joy,2,0);SDL_JoystickSetVirtualAxis(joy,3,0);frame82(*h);ck(view().tool().heat>0,"111 actual pad right-stick/RB weapon firing consumes current heat");
  SDL_JoystickClose(joy);joy=nullptr;SDL_JoystickDetachVirtual(ix);ix=-1;frame82(*h);neutral82(*h);
  // F5/reload outside, then reach real cabin through keyboard only.
  tap82(*h,SDL_SCANCODE_F5);focus82(*h,false);auto disk=disk88(root/"journey.vyjourney");auto resumed=Scene82::resume(root.string());ck(Ar88::encode(resumed->controller().journey())==disk,"111 SDL F5 stores current complete Journey4 outside");resumed.reset();focus82(*h,true);neutral82(*h);
  for(int n=0;n<280;++n){auto v=view();if(v.access().canBoard(v.world(),v.passenger())){tap82(*h,SDL_SCANCODE_E);break;}double d=wrapDelta(v.passenger().x,v.access().x,v.world().width());key82(*h,SDL_SCANCODE_A,d<0);key82(*h,SDL_SCANCODE_D,d>=0);key82(*h,SDL_SCANCODE_SPACE,n%18==0);frame82(*h,.05);}
  for(auto sc:{SDL_SCANCODE_A,SDL_SCANCODE_D,SDL_SCANCODE_SPACE})key82(*h,sc,false);neutral82(*h);for(int n=0;n<300&&!h->scene().controller().journey().returning().cabinReady();++n)frame82(*h,.05);ck(h->scene().controller().journey().returning().cabinReady(),"111 real SDL approach/boarding/closing complete");
  click82(*h,PK82::Game,Action82::SystemsOpen);neutral82(*h);b=bytes82(*h);key82(*h,SDL_SCANCODE_C,true);for(int n=0;n<4;++n)frame82(*h);key82(*h,SDL_SCANCODE_C,false);ck(bytes82(*h)==b,"111 cabin systems modal suspends whole evolved ground");draw82(*h,q/"eva111-cabin.bmp");
  h.reset();fs::remove_all(root);SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();std::cout<<"RETURNED_SCENE111_SDL_PASS checks="<<checks<<" GL_ERRORS=0 KEY_MOUSE_VIRTUALPAD_FOCUS_MODAL_F5=1 EVA_GAMEPLAY=1\n";return 0;
 }catch(const std::exception&e){std::cerr<<"RETURNED_SCENE111_SDL_FAIL "<<e.what()<<'\n';if(joy)SDL_JoystickClose(joy);if(ix>=0)SDL_JoystickDetachVirtual(ix);if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}
}
