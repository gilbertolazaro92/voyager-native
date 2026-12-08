#define VY106_NO_MAIN
#include "return_service106_tests.cpp"
#include "journey88_sdl_support.hpp"
int main(int argc,char**argv){SDL_GLContext gl=nullptr;try{
 auto evidence=fs::absolute(fs::path(argc>1?argv[1]:"qa/service106-sdl"));fs::create_directories(evidence);auto root=evidence/"profile";fs::create_directory(root);
 ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"106 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager106 actual returned suit service",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);ck(win82,"106 window");gl=SDL_GL_CreateContext(win82);ck(gl,"106 GL1.4");
 auto j=Ar88::decode(fixture106(base106(true),1,99,7.5,1.25));land93(*j);put88(root/"journey.vyjourney",Ar88::encode(*j));
 auto h=std::make_unique<Host82>(win82,Scene82::resume(root.string()));h->pump();focus82(*h,true);neutral82(*h);
 auto delay=[&]{return h->scene().controller().journey().returning().resources().state().shieldRechargeDelay;};auto old=delay();for(int n=0;n<5;++n)frame82(*h);ck(delay()<old,"106 actual SDL neutral flight ticks service current suit");
 auto panel=h->scene().panel();ck(panel.shield&&*panel.shield==h->scene().controller().journey().returning().surface().shield().value,"106 real HUD reads evolved current shield");draw82(*h,evidence/"service106-live.bmp");
 focus82(*h,false);old=delay();for(int n=0;n<5;++n)frame82(*h);ck(delay()==old,"106 focus loss freezes suit with physical owner");focus82(*h,true);neutral82(*h);
 click82(*h,PK82::Game,Action82::SystemsOpen);neutral82(*h);ck(h->scene().panel().modal=="systems","106 existing mouse systems modal");old=delay();for(int n=0;n<5;++n)frame82(*h);ck(delay()==old,"106 actual card freezes maintenance, not merely UI numbers");
 int ix=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,SDL_CONTROLLER_BUTTON_MAX,0);ck(ix>=0,"106 virtual PCpad");auto joy=SDL_JoystickOpen(ix);ck(joy,"106 pad opened");SDL_JoystickSetVirtualAxis(joy,4,-32768);SDL_JoystickSetVirtualAxis(joy,5,-32768);frame82(*h);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_A,1);frame82(*h);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_A,0);frame82(*h);ck(delay()==old,"106 mapped pad cannot service world through open modal");
 tap82(*h,SDL_SCANCODE_TAB);neutral82(*h);ck(h->scene().panel().modal.empty(),"106 Tab closes systems with existing binding");if(h->scene().panel().panelFocus){tap82(*h,SDL_SCANCODE_TAB);neutral82(*h);}old=delay();frame82(*h);ck(delay()<old,"106 keyboard closes modal and only current dt resumes");
 // Save while unfocused so extra neutral frames cannot change the persisted owner.
 tap82(*h,SDL_SCANCODE_F5);focus82(*h,false);auto disk=disk88(root/"journey.vyjourney");auto re=C88::resume(root.string());ck(Ar88::encode(re->journey())==disk,"106 SDL F5 stores complete updated current suit/physics");sync106(re->journey());
 draw82(*h,evidence/"service106-saved.bmp");h.reset();SDL_JoystickClose(joy);SDL_JoystickDetachVirtual(ix);fs::remove_all(root);SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();
 std::cout<<"RETURN_SERVICE106_SDL_PASS checks="<<checks<<" GL_ERRORS=0 KEY_MOUSE_VIRTUAL_PAD=1\n";return 0;
}catch(const std::exception&e){std::cerr<<"RETURN_SERVICE106_SDL_FAIL "<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
