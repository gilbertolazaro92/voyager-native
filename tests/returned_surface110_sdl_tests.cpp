#define main legacy106sdl110
#include "return_service106_sdl_tests.cpp"
#undef main
int main(int argc,char**argv){
 if(int code=legacy106sdl110(argc,argv))return code;
 SDL_GLContext gl=nullptr;SDL_Joystick*joy=nullptr;int ix=-1;
 try{
  auto q=fs::absolute(fs::path(argc>1?argv[1]:"qa/surface110-sdl"));auto root=q/"profile110";ck(fs::create_directory(root),"110 separate fresh SDL model profile");
  auto j=load93();land93(*j);ck(j->surfaceContext(),"110 SDL fixture real model ramp");surface::TickInput i;i.dt=.05;for(int n=0;n<100&&!j->returning().surface().access().free();++n)j->stepSurface(i);ck(j->returning().surface().access().free(),"110 SDL fixture complete actual disembark");auto bytes=Ar88::encode(*j);put88(root/"journey.vyjourney",bytes);
  ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"110 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager110 model/UI boundary",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);ck(win82,"110 SDL window");gl=SDL_GL_CreateContext(win82);ck(gl,"110 GL1.4 context");
  auto h=std::make_unique<Host82>(win82,Scene82::resume(root.string()));h->pump();focus82(*h,true);neutral82(*h);
  auto unchanged=[&]{ck(Ar88::encode(h->scene().controller().journey())==bytes,"110 unsupported UI input never partially advances ground/environment/resources");};
  for(int n=0;n<3;++n)frame82(*h);unchanged();tap82(*h,SDL_SCANCODE_D);tap82(*h,SDL_SCANCODE_W);tap82(*h,SDL_SCANCODE_SPACE);tap82(*h,SDL_SCANCODE_C);neutral82(*h);unchanged();
  // Existing real mouse checkpoint remains available without a hidden EVA step.
  click82(*h,PK82::Checkpoint);neutral82(*h);unchanged();
  ix=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,SDL_CONTROLLER_BUTTON_MAX,0);ck(ix>=0,"110 virtual PC gamepad");joy=SDL_JoystickOpen(ix);ck(joy,"110 virtual pad open");SDL_JoystickSetVirtualAxis(joy,0,24000);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_A,1);frame82(*h);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_A,0);SDL_JoystickSetVirtualAxis(joy,0,0);neutral82(*h);unchanged();
  focus82(*h,false);frame82(*h);unchanged();focus82(*h,true);neutral82(*h);tap82(*h,SDL_SCANCODE_F5);focus82(*h,false);unchanged();ck(disk88(root/"journey.vyjourney")==bytes,"110 real SDL F5 preserves complete model environment archive even when controller remains fenced");draw82(*h,q/"surface110-fenced.bmp");
  h.reset();SDL_JoystickClose(joy);joy=nullptr;SDL_JoystickDetachVirtual(ix);ix=-1;fs::remove_all(root);SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();std::cout<<"RETURNED_SURFACE110_SDL_PASS checks="<<checks<<" GL_ERRORS=0 KEY_MOUSE_VIRTUAL_PAD_FOCUS_F5=1 EVA_GAMEPLAY_ENABLED=0\n";return 0;
 }catch(const std::exception&e){std::cerr<<"RETURNED_SURFACE110_SDL_FAIL "<<e.what()<<'\n';if(joy)SDL_JoystickClose(joy);if(ix>=0)SDL_JoystickDetachVirtual(ix);if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}
}
