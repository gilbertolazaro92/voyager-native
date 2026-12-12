#define VY167_SDL_ENTRY name167_sdl_entry170
#include "name167_sdl_tests.cpp"
#undef VY167_SDL_ENTRY
#include "../src/journey_manager.hpp"
static void pixels170(const fs::path&root){
 using expedition::JourneyText;
 for(auto size:std::vector<std::pair<int,int>>{{480,272},{640,360},{640,480},{800,450},{960,540},{1024,600}}){
  SDL_SetWindowSize(win82,size.first,size.second);SDL_PumpEvents();SDL_GL_SwapWindow(win82);int dw,dh;SDL_GL_GetDrawableSize(win82,&dw,&dh);auto layout=expedition::JourneyPanel::Layout::fit(size.first,size.second,0);
  glViewport(0,0,dw,dh);glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,size.first,size.second,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();glDisable(GL_BLEND);glDisable(GL_TEXTURE_2D);glClearColor(0,0,0,1);glClear(GL_COLOR_BUFFER_BIT);
  JourneyText t(layout.scale,layout.offsetX,layout.offsetY,size.first,size.second,dw,dh);
  auto paint=[&](double x,double y,double w,double h){glVertex2d(layout.offsetX+x*layout.scale,layout.offsetY+y*layout.scale);glVertex2d(layout.offsetX+(x+w)*layout.scale,layout.offsetY+y*layout.scale);glVertex2d(layout.offsetX+(x+w)*layout.scale,layout.offsetY+(y+h)*layout.scale);glVertex2d(layout.offsetX+x*layout.scale,layout.offsetY+(y+h)*layout.scale);};
  glColor3ub(255,255,255);glBegin(GL_QUADS);t.draw({'A'},18,12,{0,0,960,540},paint);glEnd();glFinish();std::vector<unsigned char>data(size_t(dw)*dh*3);glPixelStorei(GL_PACK_ALIGNMENT,1);glReadPixels(0,0,dw,dh,GL_RGB,GL_UNSIGNED_BYTE,data.data());
  auto white=[&](int x,int y){return data[(size_t(dh-y-1)*dw+x)*3]>200;};
  if(t.compact()){
   const char*expected="010101111101101";int x=int(std::round(t.ox+18*t.sx)),y=int(std::round(t.oy+12*t.sy));
   bool match=true;for(int r=0;r<5;++r)for(int c=0;c<3;++c)match=match&&(white(x+c,y+r)==(expected[r*3+c]=='1'));
   if(!match){std::cerr<<"PIXEL170 size="<<size.first<<"x"<<size.second<<" drawable="<<dw<<"x"<<dh<<" origin="<<x<<","<<y<<" rows=";for(int r=0;r<5;++r){for(int c=0;c<3;++c)std::cerr<<white(x+c,y+r);std::cerr<<"/";}std::cerr<<'\n';}
   ck(match,"170 physical GL bitmap exactly matches independent3x5A; no lost rows");
  }else{int count=0;for(auto n:data)count+=n>200;ck(count>0,"170 original font still renders");}
  ck(glGetError()==GL_NO_ERROR,"170 compact/original GL14 clean");
 }
}
static void manager170(const fs::path&root){
 SDL_SetWindowSize(win82,640,360);SDL_PumpEvents();expedition::JourneyAudio::Options audio;audio.enabled=false;
 expedition::JourneyManager m(win82,root.string(),root,audio);
 auto event=[&](Uint32 type,SDL_Scancode key){SDL_Event e{};e.type=type;e.key.windowID=SDL_GetWindowID(win82);e.key.keysym.scancode=key;m.event(e);};
 SDL_Event focus{};focus.type=SDL_WINDOWEVENT;focus.window.windowID=SDL_GetWindowID(win82);focus.window.event=SDL_WINDOWEVENT_FOCUS_GAINED;m.event(focus);m.frame(.025,false);m.frame(.025,false);
 auto snap=[&](const char*name){m.draw();glFinish();ck(glGetError()==GL_NO_ERROR,"170 manager renderer GL0");int w,h;SDL_GL_GetDrawableSize(win82,&w,&h);std::vector<unsigned char>b(size_t(w)*h*3);glPixelStorei(GL_PACK_ALIGNMENT,1);glReadPixels(0,0,w,h,GL_RGB,GL_UNSIGNED_BYTE,b.data());std::ofstream f(root.parent_path()/name,std::ios::binary);f<<"P6\n"<<w<<' '<<h<<"\n255\n";for(int y=h-1;y>=0;--y)f.write((char*)b.data()+y*w*3,w*3);};
 auto tap=[&](SDL_Scancode key){m.frame(.025,false);event(SDL_KEYDOWN,key);m.frame(.025,false);event(SDL_KEYUP,key);m.frame(.025,false);m.frame(.025,false);};
 snap("170-manager640.ppm");auto slots=m.slots();snap("170-manager640-pure.ppm");ck(m.page()==expedition::JourneyManager::Page::Slots&&!m.playing(),"170 manager draw does not activate/change page");
 tap(SDL_SCANCODE_F8);ck(m.page()==expedition::JourneyManager::Page::NewSetup&&m.selected()==2,"170 manager safe cancel default unaffected by compact labels");snap("170-manager-setup640.ppm");
 tap(SDL_SCANCODE_RETURN);ck(m.page()==expedition::JourneyManager::Page::Slots&&!m.playing(),"170 Enter cancels without creating slot");
 // A real mouse click on the existing logical NEW button, no resized targets.
 auto layout=expedition::JourneyPanel::Layout::fit(640,360,0);SDL_Event click{};click.type=SDL_MOUSEBUTTONDOWN;click.button.windowID=SDL_GetWindowID(win82);click.button.button=SDL_BUTTON_LEFT;click.button.x=int(layout.offsetX+370*layout.scale);click.button.y=int(layout.offsetY+110*layout.scale);m.event(click);m.frame(.025,false);click.type=SDL_MOUSEBUTTONUP;m.event(click);m.frame(.025,false);m.frame(.025,false);ck(m.page()==expedition::JourneyManager::Page::NewSetup,"170 manager physical mouse matches unchanged compact button");tap(SDL_SCANCODE_ESCAPE);ck(m.page()==expedition::JourneyManager::Page::Slots,"170 manager escape returns");
 for(const auto&slot:m.slots())ck(slot.status==expedition::JourneySlots::Status::Empty,"170 compact manager never publishes a save by drawing/cancel");
}
int main(int argc,char**argv){SDL_GLContext gl=nullptr;try{
 ck(argc>=2,"170 scratch required");auto root=fs::absolute(argv[1]);ck(fs::create_directory(root),"170 fresh scratch");bool smoke=argc>2;
 if(!smoke&&sizeof(void*)==8){auto old=(root/"regression167").string();char*args[]={argv[0],old.data()};ck(name167_sdl_entry170(2,args)==0,"170 unchanged whole167 SDL entry");}
 ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER|SDL_INIT_AUDIO)==0,"170 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager170 texto",0,0,640,360,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"170 window");gl=SDL_GL_CreateContext(win82);ck(gl,"170 GL14");pixels170(root);
 manager170(root/"manager");SDL_SetWindowSize(win82,640,360);SDL_PumpEvents();
 // Literal167 consumer scenario at640: physical mouse/virtual pad, focus fences,
 // accented name editor, draft isolation/F5/commit/reload, single environmental stock.
 host167(root/"name170",smoke);
 SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();std::cout<<(smoke?"TEXT170_SMOKE_CASES_PASS":"TEXT170_SDL_CASES_PASS")<<" checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" GL_ERRORS=0\n";return 0;
 }catch(const std::exception&e){alloc103::track=false;alloc103::fail=-1;std::cerr<<"TEXT170_SDL_FAIL "<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
