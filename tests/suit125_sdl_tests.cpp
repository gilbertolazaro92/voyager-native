#define VY120_NO_MAIN
#include "local120_tests.cpp"
#include "journey88_sdl_support.hpp"
#define main application125_unused_entry
#include "../src/main.cpp"
#undef main
#include "suit125_fixture.hpp"
using Suit125=expedition::JourneySuitArt;
static std::vector<uint8_t>read125(){glFinish();ck(glGetError()==GL_NO_ERROR,"125 GL0 before read");int w,h;SDL_GL_GetDrawableSize(win82,&w,&h);std::vector<uint8_t>v(size_t(w)*h*4);glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,v.data());ck(glGetError()==GL_NO_ERROR,"125 GL0 after read");return v;}
static std::vector<uint8_t>pixels125(Host82&host){host.draw();return read125();}
static void clear125(){glViewport(0,0,960,540);glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,960,540,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();glDisable(GL_DEPTH_TEST);glDisable(GL_DITHER);glDisable(GL_TEXTURE_2D);glDisable(GL_SCISSOR_TEST);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glClearColor(17/255.f,29/255.f,43/255.f,1);glClear(GL_COLOR_BUFFER_BIT);}
static void differential125(){
 Scene125 s;int effects=0;
 for(int dir:{-1,1})for(double scale:{.616,.8,1.})for(int mode=0;mode<4;++mode){
  eva::Pose pose;pose.time=2.31;pose.phase=3.2;pose.direction=dir;pose.lamp=1;pose.walk=mode==1;pose.tool=.3;pose.swim=mode==2;pose.stroke=.7;pose.crouch=mode==3;
  Player a;a.x=(mode==0?8:30)*16+8;a.y=638;double x=337.3,y=300.6,cx=a.x-x,cy=a.y-y;scorch::Marks marks;marks.p.fill(mode==0?.9:scorch::SOOT);scorch::View view{s.w,s.water,s.lava,a,mode!=0,false};
  auto body=Suit125::body(pose,marks,x,y,scale,&s.water,&s.lava,cx,cy);auto expected=eva::scaled(pose,scale);SceneArt::wetTint(expected,&s.water,body.left,body.top,cx,cy,1,&s.lava);scorch::paint(expected,pose,marks,x-body.left,y-body.top,scale);
  ck(body.image.data==expected.data,"125 body pixels equal unchanged SceneArt wetTint plus native paint at all scales/poses/facings");
  auto frame=tool::get(pose.tool,pose.time);auto hand=Suit125::hand(frame,pose,x,y,scale,&s.water,&s.lava,cx,cy);auto grip=eva::grip(pose,x,y,scale);auto handExpected=frame.image;SceneArt::wetTint(handExpected,&s.water,jr(grip[0])-dir*24,jr(grip[1])-26,cx,cy,dir,&s.lava);ck(hand.data==handExpected.data,"125 mirrored tool exact SceneArt wetTint, soot never paints tool");
  SceneArt art;Painter painter;clear125();art.drawEva(pose,x,y,painter,scale,&s.water,cx,cy,&s.lava,&marks,&view);painter.end();auto native=read125();
  clear125();expedition::JourneyVisual::Sprite sprite;sprite.set(body.image);auto rect=[](double x,double y,double w,double h,uint32_t c){glColor4ub(c>>24,(c>>16)&255,(c>>8)&255,c&255);glVertex2d(x,y);glVertex2d(x+w,y);glVertex2d(x+w,y+h);glVertex2d(x,y+h);};glBegin(GL_QUADS);sprite.draw(rect,body.left,body.top,1);Suit125::flames(view,pose,x,y,scale,[&](int x,int y,int w,int h,const char*c,double a){rect(x,y,w,h,expedition::JourneyEnvironment::rgba(startup::rgb(c),a));++effects;});glEnd();auto projected=read125();ck(projected==native,"125 GL span body+flames pixel exact unchanged native textured SceneArt drawEva");
  auto id=art.evaTexture;art.destroy(painter);ck(id&&!glIsTexture(id),"125 comparison native texture released");
 }
 ck(effects>100,"125 actual GL differential exercises flame layers");
}
static void host125(const fs::path&root,bool smoke){
 ck(fs::create_directory(root),"125 isolated profile");setenv("XDG_DATA_HOME",(root/"data").c_str(),1);setenv("XDG_CONFIG_HOME",(root/"config").c_str(),1);
 auto state=surface::State::open(Fresh117{}.native());state.clock=720;state.thermalMarks.p.fill(scorch::SOOT);state.thermalContact.in=true;
 int row=int(std::floor(state.player.y/16))-1,col=wrapi(int(state.player.x/16),state.world.cols),key=row*state.world.cols+col;ck(row>=0&&!state.world.tiles[key],"125 fixture lava is existing air at actual EVA feet, no terrain rewrite");state.surfaceWater.put(key,0);state.surfaceLava.put(key,8);state.surfaceLava.lava=state.surfaceLava.enabled=true;
 auto hot=J88::openInitialSurface(state.save(true,1));auto cleanState=state;cleanState.thermalMarks={};auto clean=J88::openInitialSurface(cleanState.save(true,1));
 fs::create_directory(root/"hot");fs::create_directory(root/"clean");Repo118 repo((root/"hot").string()),dry((root/"clean").string());repo.save(*hot,"");dry.save(*clean,"");hot.reset();clean.reset();expedition::JourneyAudio::Options sound;sound.enabled=false;std::string saved;
 std::vector<uint8_t>burnt;
 {Host82 host(win82,Scene82::resume((root/"hot").string()),sound,mixDefaults,2);auto before=bytes82(host);burnt=pixels125(host);auto stats=host.suitStats();ck(stats.revisions==1&&stats.flames>0,"125 actual host consumes current scorch memory and contact roots");ck(pixels125(host)==burnt&&bytes82(host)==before&&host.suitStats().revisions==stats.revisions,"125 repeated real host draw byte exact with no stale derived sprite/revision");
  if(!smoke){
   key82(host,SDL_SCANCODE_L,true);frame82(host);key82(host,SDL_SCANCODE_L,false);neutral82(host);focus82(host,false);auto stable=bytes82(host);pixels125(host);ck(bytes82(host)==stable,"125 unfocused burn presentation cannot advance owner");focus82(host,true);neutral82(host);
   for(auto size:{std::pair{640,480},std::pair{1200,700},std::pair{960,540}}){SDL_SetWindowSize(win82,size.first,size.second);SDL_Event ev{};ev.type=SDL_WINDOWEVENT;ev.window.windowID=SDL_GetWindowID(win82);ev.window.event=SDL_WINDOWEVENT_SIZE_CHANGED;ev.window.data1=size.first;ev.window.data2=size.second;push82(host,ev);auto stable=bytes82(host);pixels125(host);ck(bytes82(host)==stable,"125 suit/tool/flames letterbox redraw remains read-only");}
  }
  focus82(host,true);neutral82(host);tap82(host,SDL_SCANCODE_F5);neutral82(host);saved=bytes82(host);ck(disk88(root/"hot/journey.vyjourney")==saved,"125 smoke full F5 current surface saved");pixels125(host);ck(bytes82(host)==saved,"125 post-save burn rendering cannot change checkpoint");draw82(host,root/"suit125.bmp");
 }
 {Host82 host(win82,Scene82::resume((root/"hot").string()),sound,mixDefaults,2);ck(bytes82(host)==saved,"125 smoke new host resumes full exact F5 checkpoint");pixels125(host);ck(bytes82(host)==saved,"125 resumed burn sprite presentation preserves current world/stock/marks");}
 {Host82 host(win82,Scene82::resume((root/"clean").string()),sound,mixDefaults,2);auto before=bytes82(host);auto image=pixels125(host);ck(image!=burnt&&bytes82(host)==before,"125 actual soot changes body pixels versus otherwise identical clean owner without changing either save");}
 if(!smoke){auto paid=orbital120();land93(*paid);ck(paid->surfaceContext(),"125 paid Return opens actual ramp");ground110(*paid);auto token=repo.load().token;repo.save(*paid,token);Host82 host(win82,Scene82::resume((root/"hot").string()),sound,mixDefaults,2);auto stable=bytes82(host);pixels125(host);ck(bytes82(host)==stable&&host.suitStats().revisions==1,"125 paid Return actual EVA uses same suit adapter without changing receipt/current stocks");}
}
int main(int argc,char**argv){SDL_GLContext context=nullptr;try{ck(argc>=2,"125 scratch required");fs::path root=fs::absolute(argv[1]);bool smoke=argc>2;ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"125 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager125 suit effects",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"125 window");context=SDL_GL_CreateContext(win82);ck(context,"125 GL14 context");if(!smoke)differential125();host125(root,smoke);SDL_GL_DeleteContext(context);context=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();std::cout<<(smoke?"SUIT125_SMOKE_PASS":"SUIT125_SDL_PASS")<<" checks="<<checks<<" GL_ERRORS=0 LOAD_F5_RELOAD=1\n";return 0;}catch(const std::exception&e){std::cerr<<"SUIT125_SDL_FAIL "<<e.what()<<'\n';if(context)SDL_GL_DeleteContext(context);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
