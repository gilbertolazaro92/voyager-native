#pragma once
//088 Exact read-only helper extraction from082; historical runner remains unchanged.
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
