#include "journey88_sdl_support.hpp"
#include <sys/stat.h>
static std::string disk91(const fs::path&p){std::ifstream f(p,std::ios::binary);ck(bool(f),"91 SDL file exists");return {std::istreambuf_iterator<char>(f),{}};}
static void put91(const fs::path&p,const std::string&s){std::ofstream f(p,std::ios::binary);f<<s;ck(bool(f),"91 SDL fixture write");}
static ino_t inode91(const fs::path&p){struct stat st{};ck(stat(p.c_str(),&st)==0,"91 stat");return st.st_ino;}
static void dirty91(Host82&h){neutral82(h);frame82(h);ck(h.scene().controller().view().dirty,"91 SDL live tick dirty");}
int main(int argc,char**argv){SDL_GLContext gl=nullptr;try{
 auto evidence=fs::path(argc>1?argv[1]:"qa/autosave91-evidence");fs::create_directories(evidence);
 auto root=fs::absolute(fs::path("qa/autosave91-sdl-"+std::to_string(getpid())));ck(fs::create_directory(root),"91 unique SDL root");auto file=root/"journey.vyjourney";
 auto initial=expedition::JourneyArchive::encode(*expedition::Journey::open(doorstep(native(29))));put91(file,initial);
 SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"91 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);
 win82=SDL_CreateWindow("Voyager091 autoguardado",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"91 SDL window");gl=SDL_GL_CreateContext(win82);ck(gl,"91 GL1.4");
 expedition::JourneyAudio::Options audio;audio.enabled=false;
 auto h=std::make_unique<Host82>(win82,Scene82::resume(root.string()),audio);h->pump();focus82(*h,true);dirty91(*h);
 auto old=inode91(file);auto live=bytes82(*h);draw82(*h);draw82(*h);ck(inode91(file)==old&&bytes82(*h)==live,"91 redraw has no autosave or model side effects");
 tap82(*h,SDL_SCANCODE_ESCAPE);ck(h->scene().controller().view().paused&&!h->scene().controller().view().dirty,"91 keyboard pause autosaves without waiting30seconds");ck(inode91(file)!=old&&disk91(file)==bytes82(*h)&&h->notice()=="Autoguardado confirmado","91 pause saves current record and displays confirmation");
 old=inode91(file);for(int n=0;n<40;++n)frame82(*h,1);ck(inode91(file)==old,"91 paused frames do not rewrite file");
 tap82(*h,SDL_SCANCODE_ESCAPE);dirty91(*h);old=inode91(file);focus82(*h,false);ck(inode91(file)==old,"91 event handler does not write from SDL pump");frame82(*h);ck(!h->scene().controller().view().dirty&&inode91(file)!=old,"91 host frame saves after real focus loss");old=inode91(file);for(int n=0;n<35;++n)frame82(*h,1);ck(inode91(file)==old,"91 unfocused frames do not write again");
 focus82(*h,true);dirty91(*h);SDL_Event minimize{};minimize.type=SDL_WINDOWEVENT;minimize.window.windowID=SDL_GetWindowID(win82);minimize.window.event=SDL_WINDOWEVENT_MINIMIZED;push82(*h,minimize);frame82(*h);ck(!h->scene().controller().view().dirty,"91 minimize autosaves");
 focus82(*h,true);dirty91(*h);old=inode91(file);key82(*h,SDL_SCANCODE_RIGHT,true);
 for(int n=0;n<130;++n)frame82(*h,.25);ck(inode91(file)==old,"91 held keyboard defers periodic IO");key82(*h,SDL_SCANCODE_RIGHT,false);frame82(*h,.25);ck(inode91(file)==old,"91 halfsecond neutral not completed");frame82(*h,.25);ck(inode91(file)!=old&&!h->scene().controller().view().dirty,"91 pending interval saves after neutral window");
 // Real SDL virtual Start mapping, including hotplug/release fences.
 int index=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,SDL_CONTROLLER_BUTTON_MAX,0);ck(index>=0,"91 attach virtual pad");auto*joy=SDL_JoystickOpen(index);ck(joy,"91 open pad");
 SDL_JoystickSetVirtualAxis(joy,4,-32768);SDL_JoystickSetVirtualAxis(joy,5,-32768);frame82(*h);dirty91(*h);
 SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_START,1);frame82(*h);ck(h->scene().controller().view().paused&&!h->scene().controller().view().dirty,"91 pad Start pause autosaves");
 SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_START,0);neutral82(*h);frame82(*h);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_START,1);frame82(*h);ck(!h->scene().controller().view().paused,"91 pad Start resumes after release");SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_START,0);frame82(*h);SDL_JoystickClose(joy);ck(SDL_JoystickDetachVirtual(index)==0,"91 detach pad");frame82(*h);
 // The mouse pause row exercises the same post-scene pause edge as Escape.
 dirty91(*h);click82(*h,PK82::Pause);ck(h->scene().controller().view().paused&&!h->scene().controller().view().dirty,"91 mouse pause integrated");mouse82(*h,0,0,false);tap82(*h,SDL_SCANCODE_ESCAPE);dirty91(*h);
 auto before=disk91(file);put91(file,"corrupt");tap82(*h,SDL_SCANCODE_ESCAPE);ck(h->scene().controller().view().blocked&&h->scene().controller().view().dirty&&disk91(file)=="corrupt","91 automatic failure blocks gameplay without reload/overwrite");ck(h->notice().rfind("Autoguardado detenido:",0)==0,"91 visible actionable autosave error");
 focus82(*h,false);frame82(*h);focus82(*h,true);for(int n=0;n<40;++n)frame82(*h,1);ck(disk91(file)=="corrupt"&&h->scene().controller().view().blocked,"91 no automatic retry on repeated events");
 put91(file,before);tap82(*h,SDL_SCANCODE_F5);ck(!h->scene().controller().view().dirty&&!h->scene().controller().view().blocked&&h->scene().controller().view().durability==expedition::JourneyController::Durability::Confirmed,"91 manual F5 confirms and unblocks");
 tap82(*h,SDL_SCANCODE_ESCAPE);dirty91(*h);tap82(*h,SDL_SCANCODE_ESCAPE);ck(!h->scene().controller().view().dirty&&h->notice()=="Autoguardado confirmado","91 manual confirmed save rearms subsequent automatic save");
 draw82(*h,evidence/"autosave91-confirmed.bmp");
 tap82(*h,SDL_SCANCODE_ESCAPE);dirty91(*h);auto unsaved=bytes82(*h);old=inode91(file);h->requestQuit();ck(h->closing(),"91 dirty close still asks explicit save/discard");for(int n=0;n<35;++n)frame82(*h,1);ck(inode91(file)==old&&bytes82(*h)==unsaved,"91 autosave never overrides close discard decision");
 key82(*h,SDL_SCANCODE_DOWN,true);frame82(*h);key82(*h,SDL_SCANCODE_DOWN,false);frame82(*h);key82(*h,SDL_SCANCODE_RETURN,true);frame82(*h);
 ck(h->quitting()&&inode91(file)==old,"91 explicit discard closes without implicit automatic write");
 h.reset();SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();fs::remove_all(root);
 std::cout<<"JOURNEY91_SDL_GL_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
