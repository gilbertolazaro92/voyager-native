#include "journey88_sdl_support.hpp"
#include "return93_support.hpp"
using Visual95=expedition::JourneyVisual;
static std::vector<uint8_t>pixels95(Host82&h){h.draw();glFinish();ck(glGetError()==GL_NO_ERROR,"95 GL1.4 draw clean");int w=0,he=0;SDL_GL_GetDrawableSize(win82,&w,&he);std::vector<uint8_t>p(size_t(w)*he*4);glReadPixels(0,0,w,he,GL_RGBA,GL_UNSIGNED_BYTE,p.data());return p;}
static void stable95(Host82&h,const fs::path&shot={}){
 auto before=bytes82(h);auto state=h.scene().controller().view();auto a=pixels95(h),b=pixels95(h);ck(a==b,"95 repeated draw identical pixels without simulation tick");ck(bytes82(h)==before&&h.scene().controller().view().dirty==state.dirty,"95 drawing never changes resources/terrain/clock/record/dirty");if(!shot.empty())draw82(h,shot);
}
static void derived95(const expedition::SurfaceFlight&f){
 Visual95 v;v.flightImage(f);auto revision=v.vessel.revisions,body=v.cabin.revision;auto pixels=v.vessel.pixels.data;v.flightImage(f);ck(v.vessel.revisions==revision&&v.cabin.revision==body&&v.vessel.pixels.data==pixels,"95 derived pose cache stable");
 auto p=ship::flight_art::pose(f.world(),f.ship());ship::CabinCompositor other;auto expected=ship::flight_art::render(p,other);ck(expected.data==pixels,"95 integrated sprite consumes whole articulated renderer");
 auto&s=f.ship();ck(p.gear==s.gear&&p.left==s.leftPower&&p.right==s.rightPower&&p.tilt==s.tilt&&p.rcs==s.rcs&&p.altitude==s.altitude/MODEL_SCALE,"95 render uses actual physics fields, no cosmetic simulation");ck(p.cabin.lights==(s.aboard()&&s.gear>.05),"95 landing lights original gear gate");
}
int main(int argc,char**argv){SDL_GLContext gl=nullptr;try{
 auto evidence=fs::path(argc>1?argv[1]:"qa/art95-evidence");fs::create_directories(evidence);auto root=fs::absolute(fs::path("qa/art95-sdl-"+std::to_string(getpid())));fs::create_directory(root);
 SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"95 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);win82=SDL_CreateWindow(VY_BUILD_TITLE,0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"95 SDL window");gl=SDL_GL_CreateContext(win82);ck(gl,"95 actual GL1.4 context");
 auto start=root/"initial";fs::create_directory(start);auto h=std::make_unique<Host82>(win82,Scene82::create(start.string(),doorstep(native(29))));h->pump();focus82(*h,true);neutral82(*h);stable95(*h,evidence/"flight95-ground.bmp");derived95(h->scene().controller().journey().flight());
 tap82(*h,SDL_SCANCODE_E);for(int n=0;n<200&&!h->scene().controller().journey().flight().ship().seated();++n)frame82(*h);ck(h->scene().controller().journey().flight().ship().seated(),"95 keyboard boarding actual ready");
 neutral82(*h);mouse82(*h,340,230,true);frame82(*h);mouse82(*h,340,230,false);ck(h->scene().controller().journey().flight().ship().phase=="ignition","95 mouse primary starts physical ignition");stable95(*h);
 for(int n=0;n<180;++n){auto&s=h->scene().controller().journey().flight().ship();if(s.phase=="lift"&&s.gear<.8&&s.gear>.2)break;frame82(*h);}auto&s=h->scene().controller().journey().flight().ship();ck(s.phase=="lift"&&s.gear>.2&&s.gear<.8,"95 partial gear from physical lift");stable95(*h,evidence/"flight95-gear.bmp");derived95(h->scene().controller().journey().flight());
 for(int n=0;n<180&&h->scene().controller().journey().flight().ship().phase!="flight";++n)frame82(*h);key82(*h,SDL_SCANCODE_D,true);key82(*h,SDL_SCANCODE_W,true);for(int n=0;n<25;++n)frame82(*h);key82(*h,SDL_SCANCODE_D,false);key82(*h,SDL_SCANCODE_W,false);
 auto&f=h->scene().controller().journey().flight();ck(f.ship().gear==0&&f.ship().tilt<0&&f.ship().rcs>0,"95 actual keyboard flight retracts gear and drives tilt/RCS");stable95(*h,evidence/"flight95-drift.bmp");derived95(f);
 tap82(*h,SDL_SCANCODE_ESCAPE);auto paused=bytes82(*h);for(int n=0;n<4;++n){frame82(*h);stable95(*h);}ck(bytes82(*h)==paused,"95 paused flight redraw does not consume fuel or advance exhaust");tap82(*h,SDL_SCANCODE_ESCAPE);neutral82(*h);
 focus82(*h,false);auto frozen=bytes82(*h);frame82(*h);stable95(*h);ck(bytes82(*h)==frozen,"95 unfocused flight model frozen while drawing");focus82(*h,true);neutral82(*h);
 // Actual virtual-controller sampling: no new bindings, same presentation consumer.
 int idx=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,SDL_CONTROLLER_BUTTON_MAX,0);ck(idx>=0,"95 virtual pad attached");auto*joy=SDL_JoystickOpen(idx);ck(joy,"95 virtual pad open");SDL_JoystickSetVirtualAxis(joy,4,-32768);SDL_JoystickSetVirtualAxis(joy,5,-32768);frame82(*h);neutral82(*h);SDL_JoystickSetVirtualAxis(joy,0,-26000);for(int n=0;n<40;++n)frame82(*h);SDL_JoystickSetVirtualAxis(joy,0,0);auto&pf=h->scene().controller().journey().flight();ck(pf.ship().vx<0&&pf.ship().rcs<0,"95 pad opposite drift represented from actual physics");stable95(*h);SDL_JoystickClose(joy);SDL_JoystickDetachVirtual(idx);frame82(*h);neutral82(*h);
 // Resize only, keeping owner bytes stable. No full manager/economy regression.
 for(auto size:std::vector<std::pair<int,int>>{{320,180},{1024,768},{1280,540},{960,540}}){auto before=bytes82(*h);SDL_SetWindowSize(win82,size.first,size.second);h->pump();stable95(*h);ck(bytes82(*h)==before,"95 rotated sprite letterbox resize preserves owner");}
 h.reset();
 auto returned=load93();returned->stepFlight(1);returned->stepFlight(1);auto bytes=Ar93::encode(*returned);auto paid=nonstock93(*returned);auto stocks=totals93(*returned);auto dir=root/"return";fs::create_directory(dir);put93(dir/"journey.vyjourney",bytes);returned.reset();
 h=std::make_unique<Host82>(win82,Scene82::resume(dir.string()));h->pump();focus82(*h,true);neutral82(*h);stable95(*h,evidence/"flight95-orbit.bmp");derived95(h->scene().controller().journey().returning().trajectory());
 tap82(*h,SDL_SCANCODE_SPACE);bool compressed=false;std::string last;for(int n=0;n<4000;++n){const auto&j=h->scene().controller().journey();const auto&s=j.returning().trajectory().ship();if(s.phase!=last){stable95(*h);last=s.phase;}
 if(s.phase=="touchdown"&&s.compression>.5&&!compressed){stable95(*h,evidence/"flight95-touchdown.bmp");compressed=true;}if(j.returning().cargoReady())break;frame82(*h);}
 const auto&j=h->scene().controller().journey();ck(j.returning().cargoReady()&&compressed,"95 actual return landing includes compression then stable cabin");ck(totals93(j)==stocks&&nonstock93(j)==paid,"95 full rendered return preserves paid current resources/tool");stable95(*h);derived95(j.returning().trajectory());h.reset();
 // Reuse the same renderer in the real ordinary-yard D0 berth, no new economy tests.
 auto docking=Ar93::decode(bytes);docking->beginTransit("S0");docking->stepTransit(1);docking->stepTransit(1);ck(docking->acceptArrival(),"95 real repeat arrival for D0 visual consumer");
 auto dockDir=root/"dock";fs::create_directory(dockDir);put93(dockDir/"journey.vyjourney",Ar93::encode(*docking));docking.reset();
 h=std::make_unique<Host82>(win82,Scene82::resume(dockDir.string()));h->pump();focus82(*h,true);neutral82(*h);tap82(*h,SDL_SCANCODE_SPACE);
 for(int n=0;n<180&&h->scene().controller().journey().station().session().yard().visit().stage!="berth";++n)frame82(*h);
 ck(h->scene().controller().journey().station().session().yard().visit().stage=="berth","95 actual D0 captured berth");stable95(*h,evidence/"flight95-dock.bmp");
 {auto&v=h->scene().controller().journey().station().session().yard().visit();Visual95 visual;visual.dockImage(v);auto rev=visual.vessel.revisions;auto pixels=visual.vessel.pixels.data;visual.dockImage(v);ck(visual.vessel.revisions==rev&&pixels==visual.vessel.pixels.data,"95 D0 renderer reuses full articulated pose cache");}
 tap82(*h,SDL_SCANCODE_E);for(int n=0;n<100&&h->scene().controller().journey().station().session().yard().visit().stage!="walk";++n)frame82(*h);
 ck(h->scene().controller().journey().station().session().yard().visit().walk(),"95 existing D0 disembark reaches actual deck");stable95(*h,evidence/"flight95-dock-ramp.bmp");h.reset();
 fs::remove_all(root);SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();std::cout<<"JOURNEY95_SDL_GL_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" KEY_MOUSE_VIRTUAL_PAD=1 NO_MUTATION_RENDER=1\n";return 0;
}catch(const std::exception&e){std::cerr<<"JOURNEY95_FAIL "<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();return 1;}}
