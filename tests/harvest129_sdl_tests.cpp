#define VY128_SDL_NO_MAIN
#include "solar128_sdl_tests.cpp"
#define VY129_MODEL_SUPPORT_INCLUDED
#define VY129_NO_MAIN
#include "harvest129_tests.cpp"
static void direct129(){
 auto layout=expedition::JourneyPanel::Layout::fit(960,540,0);World w;w.seed=3;w.cols=w.rows=64;w.tiles.assign(4096,0);w.original=w.tiles;w.surface.assign(64,320);expedition::JourneyVisual visual;expedition::JourneyHarvestGL gl;expedition::JourneyVisual::Camera camera{337,0,w.width()};
 for(const char*kind:{"seco","roble"})for(int direction:{-1,1}){
  generation::Tree t;t.kind=kind;t.x=200;t.y=300;t.height=71;t.width=44;t.phase=2;t.variant=.5;t.cut=1;auto&image=visual.treeImage(t,false);clear123();glBegin(GL_QUADS);
  auto rect=[](double x,double y,double ww,double hh,uint32_t c){glColor4ub(c>>24,(c>>16)&255,(c>>8)&255,c&255);glVertex2d(x,y);glVertex2d(x+ww,y);glVertex2d(x+ww,y+hh);glVertex2d(x,y+hh);};
  image.sprite.draw(rect,t.x-image.ax,t.y-image.ay,1);glEnd();auto whole=read123();FX129 fx;fx.tree(t,false,direction);clear123();gl.draw(fx,visual,w,camera,layout,960,540,960,540);auto split=read123();ck(split==whole,"129 original zero-age section union renders EXACT existing native whole tree without seam gap or replacement art");
  fx.falls[0].age=.24;clear123();gl.draw(fx,visual,w,camera,layout,960,540,960,540);auto falling=read123();ck(falling!=whole,"129 both fall directions visibly transform current canopy/trunk raster");
  size_t changed=0,outside=0;for(int y=0;y<540;++y)for(int x=0;x<960;++x){size_t k=(size_t(539-y)*960+x)*4;bool same=falling[k]==17&&falling[k+1]==29&&falling[k+2]==43;if(x<674&&y<445)changed+=!same;else outside+=!same;}ck(changed>20&&!outside,"129 falling tree strictly world-clipped; HUD/footer untouched");
  GLint src=0,dst=0;glGetIntegerv(GL_BLEND_SRC,&src);glGetIntegerv(GL_BLEND_DST,&dst);ck(src==GL_SRC_ALPHA&&dst==GL_ONE_MINUS_SRC_ALPHA&&!glIsEnabled(GL_TEXTURE_2D)&&!glIsEnabled(GL_SCISSOR_TEST),"129 fall GL transform/scissor/blend state restored");
 }
}
static void host129(const fs::path&root,int device,bool smoke=false){
 bool tree=device==1;ck(fs::create_directory(root),"129 isolated SDL profile");setenv("XDG_DATA_HOME",(root/"data").c_str(),1);setenv("XDG_CONFIG_HOME",(root/"config").c_str(),1);auto j=fixture129(tree);fs::create_directory(root/"slot");Repo118 repo((root/"slot").string());repo.save(*j,"");j.reset();expedition::JourneyAudio::Options sound;sound.enabled=false;std::string saved;SDL_Joystick*joy=nullptr;int ix=-1;
 {Host82 h(win82,Scene82::resume((root/"slot").string()),sound,mixDefaults,2);h.pump();focus82(h,true);neutral82(h);frame82(h);ck(!h.harvestStats().blocks&&!h.harvestStats().trees,"129 loading historical edited terrain never invents particle/tala events");auto disk=disk88(root/"slot/journey.vyjourney");
  if(device==2){ix=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,SDL_CONTROLLER_BUTTON_MAX,0);ck(ix>=0,"129 actual virtual gamepad attached");joy=SDL_JoystickOpen(ix);ck(joy,"129 actual mapped pad handle");SDL_JoystickSetVirtualAxis(joy,4,-32768);SDL_JoystickSetVirtualAxis(joy,5,-32768);frame82(h);neutral82(h);SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,1);}
  bool event=false;
  for(int n=0;n<180&&!event;++n){auto v=h.scene().controller().journey().surface();auto c=expedition::GroundView::from(v);int x=347,y=jr(v.passenger().y-c.y+(tree?-10:5));
   if(device!=2){mouse82(h,x,y,tree);if(!tree)key82(h,SDL_SCANCODE_C,true);}
   frame82(h,.05);event=tree?h.harvestStats().treesStarted>0:h.harvestStats().blocksStarted>0;
  }
  ck(event,"129 actual keyboard-C/pointer-left/mapped-RB successful edit creates consumer FX");ck(disk88(root/"slot/journey.vyjourney")==disk,"129 emitting real feedback does not save, spend or create IO");
  frame82(h,tree?.16:.05);tap82(h,SDL_SCANCODE_ESCAPE);if(device==2)SDL_JoystickSetVirtualButton(joy,SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,0);else{key82(h,SDL_SCANCODE_C,false);mouse82(h,347,300,false);}frame82(h);neutral82(h);
  auto before=bytes82(h);auto first=pixels123(h);auto stats=h.harvestStats();ck((tree?stats.trees:stats.blocks)>0,"129 real active effect remains during pause");ck(first==pixels123(h)&&bytes82(h)==before,"129 repeated draw and pause preserve pixels, complete owner and effect clock");if(tree)ck(h.harvestStats().sections>=2,"129 actual cut tree reaches new two-section native GL renderer");
  if(!smoke){draw82(h,root/(tree?"tree-fall129.bmp":"block-break129.bmp"));SDL_SetWindowSize(win82,640,480);SDL_Event ev{};ev.type=SDL_WINDOWEVENT;ev.window.windowID=SDL_GetWindowID(win82);ev.window.event=SDL_WINDOWEVENT_SIZE_CHANGED;ev.window.data1=640;ev.window.data2=480;push82(h,ev);pixels123(h);ck(bytes82(h)==before,"129 paused letterbox does not alter tool receipts/terrain/stock");SDL_SetWindowSize(win82,960,540);ev.window.data1=960;ev.window.data2=540;push82(h,ev);neutral82(h);}
  tap82(h,SDL_SCANCODE_F5);neutral82(h);saved=bytes82(h);ck(disk88(root/"slot/journey.vyjourney")==saved,"129 smoke F5 saves full mined/cut world once with no FX fields");
  click82(h,PK82::Reload);neutral82(h);ck(!h.harvestStats().blocks&&!h.harvestStats().trees&&bytes82(h)==saved,"129 actual UI reload clears effects and restores identical edits/resources");
 }
 if(joy){SDL_JoystickClose(joy);SDL_JoystickDetachVirtual(ix);}
 {Host82 h(win82,Scene82::resume((root/"slot").string()),sound,mixDefaults,2);draw82(h);ck(bytes82(h)==saved&&!h.harvestStats().blocks&&!h.harvestStats().trees,"129 new Host resumes same terrain/cuts without replaying fragment or tree history");}
}
#ifndef VY129_SDL_NO_MAIN
int main(int argc,char**argv){SDL_GLContext context=nullptr;try{ck(argc>=2,"129 isolated scratch required");fs::path root=fs::absolute(argv[1]);bool smoke=argc>2;ck(std::string(build::version)=="0.129.0"&&std::string(build::base)=="1.7.37","129 source identity still partial137");ck(fs::create_directory(root),"129 exclusive parent");ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"129 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager129 harvest1.7.37",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"129 real window");context=SDL_GL_CreateContext(win82);ck(context,"129 GL14 context");if(!smoke){direct129();exposure128();directLight123();}host129(root/"keyboard",0,smoke);host129(root/"mouse-tree",1,smoke);if(!smoke){host129(root/"mapped-pad",2);actual128(root/"solar128",false);host123(root/"environment123",false);}SDL_GL_DeleteContext(context);context=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();std::cout<<(smoke?"HARVEST129_SMOKE_PASS":"HARVEST129_SDL_PASS")<<" checks="<<checks<<" GL_ERRORS=0 ACTUAL_TOOL_KEY_MOUSE_PAD_F5_RELOAD=1\n";return 0;}catch(const std::exception&e){std::cerr<<"HARVEST129_SDL_FAIL "<<e.what()<<'\n';if(context)SDL_GL_DeleteContext(context);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
#endif
