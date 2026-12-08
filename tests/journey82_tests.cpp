#include "../src/journey_host.hpp"
#include "station75_support.hpp"
#include <filesystem>
namespace fs=std::filesystem;
using Host82=expedition::JourneyHost;
using Scene82=expedition::JourneyScene;
using Phase82=expedition::Journey::Phase;
using PK82=expedition::JourneyPanel::Kind;
using Action82=expedition::JourneyController::Action;
static SDL_Window*win82=nullptr;
static std::string bytes82(const Host82&h){return expedition::JourneyArchive::encode(h.scene().controller().journey());}
static void push82(Host82&h,SDL_Event e){ck(SDL_PushEvent(&e)==1,"SDL queue accepts event");h.pump();}
static void key82(Host82&h,SDL_Scancode sc,bool down){SDL_Event e{};e.type=down?SDL_KEYDOWN:SDL_KEYUP;e.key.windowID=SDL_GetWindowID(win82);e.key.keysym.scancode=sc;push82(h,e);}
static void focus82(Host82&h,bool value){SDL_Event e{};e.type=SDL_WINDOWEVENT;e.window.windowID=SDL_GetWindowID(win82);e.window.event=value?SDL_WINDOWEVENT_FOCUS_GAINED:SDL_WINDOWEVENT_FOCUS_LOST;push82(h,e);}
static void frame82(Host82&h,double dt=.025){h.pump();h.frame(dt,false);}
static void neutral82(Host82&h){for(int n=0;n<5&&h.scene().panel().releaseRequired;++n)frame82(h);ck(!h.scene().panel().releaseRequired,"SDL scene release completes on neutral");}
static void tap82(Host82&h,SDL_Scancode sc){neutral82(h);key82(h,sc,true);frame82(h);key82(h,sc,false);}
static void mouse82(Host82&h,int x,int y,bool down){SDL_Event e{};e.type=down?SDL_MOUSEBUTTONDOWN:SDL_MOUSEBUTTONUP;e.button.windowID=SDL_GetWindowID(win82);e.button.button=SDL_BUTTON_LEFT;e.button.x=x;e.button.y=y;push82(h,e);}
static size_t button82(const Host82&h,PK82 kind,Action82 action=Action82::ClosePanel,const std::string&id=""){
 auto p=h.scene().panel();for(size_t i=0;i<p.buttons.size();++i)if(p.buttons[i].kind==kind&&(kind!=PK82::Game||(p.buttons[i].action==action&&p.buttons[i].id==id)))return i;throw std::runtime_error("Missing test UI action");
}
static void click82(Host82&h,PK82 kind,Action82 action=Action82::ClosePanel,const std::string&id=""){
 neutral82(h);size_t index=button82(h,kind,action,id);auto p=h.scene().panel();ck(p.buttons[index].enabled,"UI action enabled");
 // All selected test actions fit first page. No bypass via activate/model getter.
 ck(index<p.layout.first+10&&index>=p.layout.first,"test row visible");auto r=expedition::JourneyPanel::Layout::row(index-p.layout.first);
 int x=int(p.layout.offsetX+(r.x+8)*p.layout.scale),y=int(p.layout.offsetY+(r.y+8)*p.layout.scale);mouse82(h,x,y,true);frame82(h);mouse82(h,x,y,false);
}
static void draw82(Host82&h,const fs::path&shot={}){
 h.draw();glFinish();ck(glGetError()==GL_NO_ERROR,"GL1.4 draw without error");
 int w=0,he=0;SDL_GL_GetDrawableSize(win82,&w,&he);std::vector<uint8_t>pixels(size_t(w)*he*4);glReadPixels(0,0,w,he,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
 size_t lit=0;for(size_t i=0;i<pixels.size();i+=4)lit+=pixels[i]>35||pixels[i+1]>35||pixels[i+2]>35;ck(lit>1000,"frame has actual model/panel pixels");
 if(!shot.empty()){auto*s=SDL_CreateRGBSurfaceWithFormat(0,w,he,32,SDL_PIXELFORMAT_RGBA32);ck(s,"screenshot surface");for(int y=0;y<he;++y)std::memcpy(static_cast<uint8_t*>(s->pixels)+y*s->pitch,pixels.data()+size_t(he-y-1)*w*4,size_t(w)*4);ck(SDL_SaveBMP(s,shot.c_str())==0,"save GL evidence screenshot");SDL_FreeSurface(s);}
 SDL_GL_SwapWindow(win82);
}
struct Deck82 {
 Host82&h;
 const yard::Session&session()const{return h.scene().controller().journey().station().session();}
 void close(){if(!session().yard().modal().empty())click82(h,PK82::Game,Action82::ClosePanel);}
 std::string step(double dt,double x,bool a,bool b){
  neutral82(h);key82(h,SDL_SCANCODE_LEFT,x<0);key82(h,SDL_SCANCODE_RIGHT,x>0);key82(h,SDL_SCANCODE_SPACE,a);key82(h,SDL_SCANCODE_E,b);
  bool first=true;while(dt>1e-9){double part=std::min(.05,dt);frame82(h,part);dt-=part;if(first){key82(h,SDL_SCANCODE_SPACE,false);key82(h,SDL_SCANCODE_E,false);first=false;}}
  key82(h,SDL_SCANCODE_LEFT,false);key82(h,SDL_SCANCODE_RIGHT,false);return {};
 }
};
int main(int argc,char**argv){SDL_GLContext gl=nullptr;int result=0;try{
 auto root=fs::path("qa")/("host82-temp-"+std::to_string(getpid()));ck(!fs::exists(root),"fresh own test root");fs::create_directories(root);
 auto evidence=fs::path(argc>1?argv[1]:"qa/host82-evidence");fs::create_directories(evidence);
 SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"SDL initialization");
 SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);
 win82=SDL_CreateWindow("Voyager082 QA",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"SDL window");gl=SDL_GL_CreateContext(win82);ck(gl,"GL1.4 context");
 std::cout<<"GL82 "<<glGetString(GL_VERSION)<<" / "<<glGetString(GL_RENDERER)<<'\n';
 const auto source=doorstep(native(25));int images=0;
 {
  auto dir=root/"flight";fs::create_directory(dir);Host82 h(win82,Scene82::create(dir.string(),source));h.pump();focus82(h,true);
  auto original=bytes82(h);h.frame(.025,true);ck(bytes82(h)==original,"real SDL level sampling rearms without tick");neutral82(h);
  draw82(h,evidence/"surface.bmp");++images;
  key82(h,SDL_SCANCODE_E,true);frame82(h);ck(h.scene().controller().journey().flight().ship().phase!="outside","SDL E boards actual ship");
  auto boarded=bytes82(h);focus82(h,false);frame82(h,.5);ck(bytes82(h)==boarded,"SDL focus loss freezes model");focus82(h,true);key82(h,SDL_SCANCODE_E,true);frame82(h);ck(bytes82(h)==boarded,"held key after focus gain cannot replay");key82(h,SDL_SCANCODE_E,false);neutral82(h);
  for(int n=0;n<800&&!h.scene().controller().journey().flight().ship().seated();++n)frame82(h,.025);
  ck(h.scene().controller().journey().flight().ship().seated(),"actual boarding animation completes");tap82(h,SDL_SCANCODE_SPACE);key82(h,SDL_SCANCODE_UP,true);
  for(int n=0;n<2500&&!h.scene().controller().journey().flight().ship().canNavigate();++n)frame82(h,.025);key82(h,SDL_SCANCODE_UP,false);
  ck(bool(h.scene().controller().journey().flight().orbit()),"SDL bindings reach linked physical orbit");draw82(h,evidence/"orbit.bmp");++images;
  auto p=h.scene().panel();auto reload=button82(h,PK82::Reload);auto r=expedition::JourneyPanel::Layout::row(reload);auto before=bytes82(h);mouse82(h,int(r.x+3),int(r.y+3),true);key82(h,SDL_SCANCODE_SPACE,true);frame82(h);
  mouse82(h,100,200,true);frame82(h);ck(bytes82(h)==before,"SDL disabled UI and drag cannot trigger simultaneous world primary");mouse82(h,100,200,false);key82(h,SDL_SCANCODE_SPACE,false);neutral82(h);
  tap82(h,SDL_SCANCODE_F5);ck(!h.scene().controller().view().dirty&&h.notice()=="Guardado confirmado","F5 checkpoint updates visible Outcome");
  auto system=catalog::makeSystem(h.scene().controller().journey().flight().orbit()->systemSeed);click82(h,PK82::Game,Action82::BeginTransit,system.yard->id);
  ck(h.scene().controller().view().phase==Phase82::Transit,"SDL mouse activates actual transit boundary");draw82(h,evidence/"transit.bmp");++images;
  neutral82(h);for(int n=0;n<80&&h.scene().controller().view().phase==Phase82::Transit;++n)frame82(h,.025);ck(h.scene().controller().view().phase==Phase82::Arrival,"SDL host reaches pending arrival");
  tap82(h,SDL_SCANCODE_F5);click82(h,PK82::Game,Action82::AcceptArrival);ck(h.scene().controller().view().phase==Phase82::Station,"SDL host persists arrival");
  Deck82 deck{h};capture(deck);enter(deck,"A-01");draw82(h,evidence/"station.bmp");++images;click82(h,PK82::Game,Action82::ExchangeOpen);click82(h,PK82::Game,Action82::Recycle,"scrap");
  ck(deck.session().yard().state().work.credits==64&&h.notice().find("64")!=std::string::npos,"actual station sale and visible amount through SDL/UI");tap82(h,SDL_SCANCODE_F5);
  auto earned=state(deck.session());click82(h,PK82::Reload);ck(state(h.scene().controller().journey().station().session())==earned,"reload preserves earned resources, revokes live modal");
  SDL_SetWindowSize(win82,1024,768);h.pump();auto pose=bytes82(h);neutral82(h);draw82(h,evidence/"letterbox.bmp");++images;ck(bytes82(h)==pose,"resize rearms without world mutation");
  // Unknown durability after reload is not a clean-close assertion. Closing uses
  // a neutral-gated, cancel-default decision separate from gameplay.
  h.requestQuit();ck(h.closing()&&!h.quitting(),"close requests confirmation when disk not confirmed");frame82(h);key82(h,SDL_SCANCODE_RETURN,true);frame82(h);key82(h,SDL_SCANCODE_RETURN,false);ck(!h.closing()&&!h.quitting(),"default close choice returns without losing state");
  neutral82(h);frame82(h);auto unsaved=bytes82(h);h.requestQuit();frame82(h);key82(h,SDL_SCANCODE_DOWN,true);frame82(h);key82(h,SDL_SCANCODE_DOWN,false);frame82(h);key82(h,SDL_SCANCODE_RETURN,true);frame82(h);key82(h,SDL_SCANCODE_RETURN,false);
  ck(h.quitting()&&bytes82(h)==unsaved,"explicit discard exits without deleting or replacing local/disk resources");
 }
 SDL_SetWindowSize(win82,960,540);
 {
  auto dir=root/"pad";fs::create_directory(dir);Host82 h(win82,Scene82::create(dir.string(),source));h.pump();focus82(h,true);neutral82(h);auto start=bytes82(h);
  int index=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,SDL_CONTROLLER_BUTTON_MAX,0);ck(index>=0,"attach real SDL virtual controller");auto*joy=SDL_JoystickOpen(index);ck(joy,"open virtual controller");
  SDL_JoystickSetVirtualAxis(joy,4,-32768);SDL_JoystickSetVirtualAxis(joy,5,-32768);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_X,1);frame82(h);frame82(h);
  ck(bytes82(h)==start&&h.scene().panel().releaseRequired,"held virtual X at hotplug cannot board");SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_X,0);neutral82(h);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_X,1);frame82(h);
  ck(h.scene().controller().journey().flight().ship().phase!="outside","real SDL controller mapping X dispatches context");SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_X,0);SDL_JoystickClose(joy);ck(SDL_JoystickDetachVirtual(index)==0,"detach virtual controller");frame82(h);ck(h.scene().panel().releaseRequired,"SDL disconnect revokes input");
 }
 {
  auto dir=root/"save-close";fs::create_directory(dir);Host82 h(win82,Scene82::create(dir.string(),source));h.pump();focus82(h,true);neutral82(h);frame82(h);auto pending=bytes82(h);h.requestQuit();frame82(h);key82(h,SDL_SCANCODE_UP,true);frame82(h);key82(h,SDL_SCANCODE_UP,false);frame82(h);key82(h,SDL_SCANCODE_RETURN,true);frame82(h);key82(h,SDL_SCANCODE_RETURN,false);
  ck(h.quitting()&&expedition::JourneyRepository(dir.string()).load().token==pending,"save-and-close persists same owner before exit");
 }
 {
  auto dir=root/"conflict-close";fs::create_directory(dir);Host82 h(win82,Scene82::create(dir.string(),source));h.pump();focus82(h,true);neutral82(h);frame82(h);auto local=bytes82(h);
  expedition::JourneyRepository repo(dir.string());auto foreign=repo.load();foreign.session->stepFlight(.07);auto winner=repo.save(*foreign.session,foreign.token);
  h.requestQuit();frame82(h);key82(h,SDL_SCANCODE_UP,true);frame82(h);key82(h,SDL_SCANCODE_UP,false);frame82(h);key82(h,SDL_SCANCODE_RETURN,true);frame82(h);
  ck(!h.quitting()&&h.closing()&&h.scene().controller().view().blocked&&bytes82(h)==local,"failed close-save keeps owner/dialog and does not exit");
  ck(repo.load().token==winner.token&&h.notice().find("ERROR")!=std::string::npos,"close conflict preserves foreign winner and shows error");
  frame82(h);ck(!h.quitting()&&bytes82(h)==local,"held confirm cannot replay failed close save");key82(h,SDL_SCANCODE_RETURN,false);frame82(h);key82(h,SDL_SCANCODE_RETURN,true);frame82(h);key82(h,SDL_SCANCODE_RETURN,false);
  ck(!h.closing()&&!h.quitting(),"failed save resets close choice to cancel");
  click82(h,PK82::AskDiscard);ck(h.scene().panel().confirming,"explicit recovery dialog opened");h.requestQuit();ck(!h.closing()&&h.scene().panel().confirming,"window close cannot stack another destructive dialog");click82(h,PK82::CancelDiscard);ck(bytes82(h)==local,"cancel after failed close never loses pending local state");
 }
 // CLI smoke is render-only on this independent explicit native profile.
 auto cli=evidence/"cli";fs::create_directory(cli);auto fixture=Scene82::create(cli.string(),source);(void)fixture;
 fs::remove_all(root);std::cout<<"JOURNEY82_SDL_GL_PASS checks="<<checks<<" images="<<images<<" pointerBits="<<sizeof(void*)*8<<" VIRTUAL_PAD=1 INJECTED_SDL_EVENTS=1 REAL_PHYSICAL_DEVICES_NOT_TESTED=1\n";
 }catch(const std::exception&e){std::cerr<<"JOURNEY82_FAIL "<<e.what()<<'\n';result=1;}
 if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return result;
}
