#define main window169_application_entry
#include "../src/main.cpp"
#undef main
#include <iostream>
int main(int argc,char**argv){SDL_Window*win=nullptr;SDL_GLContext gl=nullptr;try{
 if(argc!=2)throw std::runtime_error("scratch required");std::filesystem::path out=argv[1];std::filesystem::create_directories(out);
 if(SDL_Init(SDL_INIT_VIDEO))throw std::runtime_error(SDL_GetError());SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);
 win=SDL_CreateWindow("Viewport169",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);if(!win)throw std::runtime_error(SDL_GetError());gl=SDL_GL_CreateContext(win);if(!gl)throw std::runtime_error(SDL_GetError());SDL_GL_SetSwapInterval(0);
 int checks=0;auto ck=[&](bool b,const char*m){++checks;if(!b)throw std::runtime_error(m);};
 {
  App app;app.win=win;auto&p=app.ink;
  auto pixel=[&](int x,int y){std::array<unsigned char,3>v{};glReadPixels(x,y,1,1,GL_RGB,GL_UNSIGNED_BYTE,v.data());return v;};
  auto red=[&](int x,int y){auto v=pixel(x,y);return v[0]>240&&v[1]<80;};
  for(auto size:std::vector<std::pair<int,int>>{{960,540},{1024,600},{1024,568},{1366,768},{800,600},{600,800},{641,361},{320,200}}){
   SDL_SetWindowSize(win,size.first,size.second);SDL_PumpEvents();int dw,dh;SDL_GL_GetDrawableSize(win,&dw,&dh);ck(dw==size.first&&dh==size.second,"drawable matches resize");
   std::string before;
   for(auto raster:internalResolutions){
    p.requestedWidth=raster.w;p.requestedHeight=raster.h;p.begin(win);
    int ew,eh;if((int64_t)dw*270<=(int64_t)dh*480){ew=dw;eh=dw*270/480;}else{eh=dh;ew=dh*480/270;}
    ck(p.viewW==ew&&p.viewH==eh,"maximum fractional viewport used by actual Painter");ck(p.viewX==(dw-ew)/2&&p.viewY==(dh-eh)/2,"viewport centered");
    double fit=std::min({1.,double(dw)/raster.w,double(dh)/raster.h});ck(p.internalWidth==int(std::floor(raster.w*fit))&&p.internalHeight==int(std::floor(raster.h*fit)),"internal raster unchanged by presentation scaling");
    glDisable(GL_TEXTURE_2D);glDisable(GL_BLEND);glColor3f(1,.2f,.3f);glBegin(GL_QUADS);glVertex2i(0,0);glVertex2i(480,0);glVertex2i(480,270);glVertex2i(0,270);glEnd();p.present(win);glPixelStorei(GL_PACK_ALIGNMENT,1);
    ck(red(p.viewX,p.viewY)&&red(p.viewX+p.viewW-1,p.viewY+p.viewH-1),"render reaches both viewport corners, not old960x540");
    if(p.viewY>0)ck(!red(dw/2,0)&&!red(dw/2,dh-1),"aspect bars only above/below");if(p.viewX>0)ck(!red(0,dh/2)&&!red(dw-1,dh/2),"aspect bars only left/right");
    auto q=app.packPoint(p.viewX+p.viewW/2,p.viewY+p.viewH/2);ck(std::abs(q.x-240)<1&&std::abs(q.y-135)<1,"inventory pointer inverse uses current viewport");
    q=app.packPoint(p.viewX-1,p.viewY+p.viewH/2);ck(q.x<0,"bar/outside pointer is not in game");
    std::string geometry=app.packGeometry();if(before.empty())before=geometry;else ck(before==geometry,"resolution selection never changes input viewport");
    if(raster.w==480&&(dw==1024||dw==1366)){
      std::vector<unsigned char>buf(dw*dh*3);glReadPixels(0,0,dw,dh,GL_RGB,GL_UNSIGNED_BYTE,buf.data());std::ofstream f(out/(std::to_string(dw)+"x"+std::to_string(dh)+".ppm"),std::ios::binary);f<<"P6\n"<<dw<<' '<<dh<<"\n255\n";for(int y=dh-1;y>=0;--y)f.write((char*)buf.data()+y*dw*3,dw*3);
    }
    ck(glGetError()==GL_NO_ERROR,"GL1.4 no errors");SDL_GL_SwapWindow(win);
   }
  }
  p.destroyFrame();
 }
 SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win);win=nullptr;SDL_Quit();std::cout<<"WINDOW169_SDL_CASES_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" GL_ERRORS=0\n";return 0;
 }catch(const std::exception&e){std::cerr<<"WINDOW169_SDL_FAIL "<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win)SDL_DestroyWindow(win);SDL_Quit();return 1;}}
