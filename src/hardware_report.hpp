#pragma once
#include "hardware_metrics.hpp"
#include "build_identity.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <chrono>
#include <filesystem>
#include <sys/resource.h>

namespace vy::hardware {
// Opt-in diagnostics only. Does not own gameplay, settings or saved resources.
// File publication is performed by the caller's existing exclusive export path.
class Report {
 using Clock=std::chrono::steady_clock;
 Clock::time_point begin_=Clock::now();double previous_=0;
 std::string scene_,mode_,vendor_,renderer_,version_,driver_;
 int maxTexture_=0,windowW_=0,windowH_=0,drawableW_=0,drawableH_=0,swapInterval_=0;
 static std::string glText(GLenum id){auto p=glGetString(id);return p?std::string(reinterpret_cast<const char*>(p)).substr(0,512):"unavailable";}
public:
 Metrics metrics;
 static void destination(const std::filesystem::path&p){
  if(p.empty()||p.filename().empty()||p.filename()=="."||p.filename()=="..")throw std::runtime_error("Hardware report needs a NEW filename");
  std::error_code ec;auto status=std::filesystem::symlink_status(p,ec);
  if(std::filesystem::exists(status)||(!ec?false:ec!=std::errc::no_such_file_or_directory))throw std::runtime_error("Hardware report destination exists or cannot be inspected");
  auto parent=p.parent_path();if(parent.empty())parent=".";
  if(!std::filesystem::is_directory(parent))throw std::runtime_error("Hardware report parent must exist");
 }
 Report(SDL_Window*w,std::string scene,std::string mode):scene_(std::move(scene)),mode_(std::move(mode)){
  vendor_=glText(GL_VENDOR);renderer_=glText(GL_RENDERER);version_=glText(GL_VERSION);auto d=SDL_GetCurrentVideoDriver();driver_=d?d:"unavailable";
  glGetIntegerv(GL_MAX_TEXTURE_SIZE,&maxTexture_);SDL_GetWindowSize(w,&windowW_,&windowH_);SDL_GL_GetDrawableSize(w,&drawableW_,&drawableH_);swapInterval_=SDL_GL_GetSwapInterval();
 }
 double elapsed()const{return std::chrono::duration<double>(Clock::now()-begin_).count();}
 void frame(double updateSeconds,double drawSeconds,double swapSeconds){double end=elapsed();metrics.sample(previous_,end,updateSeconds,drawSeconds,swapSeconds);previous_=end;}
 std::string json(SDL_Window*w,int internalW=0,int internalH=0,int quality=-1)const{
  int ww=0,wh=0,dw=0,dh=0;SDL_GetWindowSize(w,&ww,&wh);SDL_GL_GetDrawableSize(w,&dw,&dh);
  rusage usage{};bool haveMemory=getrusage(RUSAGE_SELF,&usage)==0;
  SDL_version sdl{};SDL_GetVersion(&sdl);std::string sdlVersion=std::to_string(sdl.major)+"."+std::to_string(sdl.minor)+"."+std::to_string(sdl.patch);
  std::ostringstream o;o.imbue(std::locale::classic());o<<std::setprecision(12);
  o<<"{\"format\":\"VoyagerHardwareReport\",\"schema\":1,\"port_version\":"<<quote(build::version)<<",\"guide_version\":"<<quote(build::base)
   <<",\"pointer_bits\":"<<sizeof(void*)*8<<",\"scene\":"<<quote(scene_)<<",\"mode\":"<<quote(mode_)
   <<",\"gl\":{\"vendor\":"<<quote(vendor_)<<",\"renderer\":"<<quote(renderer_)<<",\"version\":"<<quote(version_)<<",\"max_texture_size\":"<<maxTexture_<<",\"errors_observed\":0}"
   <<",\"sdl\":{\"version\":"<<quote(sdlVersion)<<",\"video_driver\":"<<quote(driver_)<<",\"swap_interval\":"<<swapInterval_<<"}"
   <<",\"viewport\":{\"initial_window\":["<<windowW_<<','<<windowH_<<"],\"initial_drawable\":["<<drawableW_<<','<<drawableH_<<"],\"final_window\":["<<ww<<','<<wh<<"],\"final_drawable\":["<<dw<<','<<dh<<"],\"internal\":["<<internalW<<','<<internalH<<"],\"quality_index\":"<<quality<<"}"
   <<",\"memory\":{\"process_peak_rss_kib\":";if(haveMemory)o<<usage.ru_maxrss;else o<<"null";
  o<<",\"system_ram_mib\":"<<SDL_GetSystemRAM()<<",\"cpu_count\":"<<SDL_GetCPUCount()<<",\"sse2\":"<<(SDL_HasSSE2()?"true":"false")<<"}"
   <<",\"timings\":"<<metrics.json(mode_=="deterministic_frame_budget")
   <<",\"limits\":\"Opt-in host observation, no GPU timer or glFinish. Draw is CPU submission; swap can wait for driver/vsync. One-second warmup; histogram percentiles are upper bounds. Render-only Journey probes do not advance or benchmark gameplay. No hostname, paths, saves or controller identifiers included. No claim of target hardware from software GL.\"}\n";
  return o.str();
 }
};
} // namespace vy::hardware
