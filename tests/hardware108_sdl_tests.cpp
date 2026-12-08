#include "../src/hardware_report.hpp"
#include "../src/web_json.hpp"
#include <iostream>
#include <fstream>
#include <unistd.h>
using namespace vy;
int n108=0;static void ck108(bool b){++n108;if(!b)throw std::runtime_error("hardware SDL check "+std::to_string(n108));}
template<class F>static void bad108(F f){bool hit=false;try{f();}catch(const std::exception&){hit=true;}ck108(hit);}
int main(){SDL_Window*w=nullptr;SDL_GLContext gl=nullptr;std::filesystem::path root;
 try{
  root=std::filesystem::absolute("qa/hardware108-destination-"+std::to_string(getpid()));std::filesystem::create_directory(root);
  auto fresh=root/"fresh.json";hardware::Report::destination(fresh);ck108(!std::filesystem::exists(fresh));std::ofstream(root/"sentinel")<<"keep";
  bad108([&]{hardware::Report::destination(root/"sentinel");});bad108([&]{hardware::Report::destination(root);});bad108([&]{hardware::Report::destination(root/"absent/new");});bad108([&]{hardware::Report::destination("");});
  std::filesystem::create_symlink(root/"not-there",root/"link");bad108([&]{hardware::Report::destination(root/"link");});std::ifstream in(root/"sentinel");std::string keep;in>>keep;ck108(keep=="keep");
  ck108(SDL_Init(SDL_INIT_VIDEO)==0);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);w=SDL_CreateWindow("108 isolated hardware QA",0,0,640,360,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck108(w);gl=SDL_GL_CreateContext(w);ck108(gl);SDL_GL_SetSwapInterval(0);
  hardware::Report r(w,"unit_sdl","deterministic_frame_budget");
  auto j=web::Parser{r.json(w,480,270,0)}.parse();ck108(j.get(u"pointer_bits").number==32);ck108(j.get(u"format").is("VoyagerHardwareReport"));ck108(j.get(u"port_version").is("0.108.0"));ck108(j.get(u"guide_version").is("1.6.14"));ck108(j.get(u"gl").get(u"max_texture_size").number>=1024);ck108(j.get(u"timings").get(u"measured_fps").type==web::Json::Null);
  r.metrics.warmup=0;
  for(int n=0;n<3;n++){double start=r.elapsed();glClearColor(0,0,0,1);glClear(GL_COLOR_BUFFER_BIT);double end=r.elapsed();SDL_GL_SwapWindow(w);r.frame(0,end-start,r.elapsed()-end);}
  ck108(r.metrics.totalFrames==3&&r.metrics.frame.count==3);ck108(glGetError()==GL_NO_ERROR);SDL_SetWindowSize(w,800,450);SDL_PumpEvents();j=web::Parser{r.json(w,480,270,0)}.parse();ck108(j.get(u"viewport").get(u"initial_window").values[0].number==640);ck108(j.get(u"viewport").get(u"final_window").values[0].number==800);
  SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(w);w=nullptr;SDL_Quit();std::filesystem::remove_all(root);std::cout<<"HARDWARE108_SDL_PASS checks="<<n108<<" pointerBits="<<sizeof(void*)*8<<" GL_ERRORS=0\n";return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(w)SDL_DestroyWindow(w);SDL_Quit();if(!root.empty())std::filesystem::remove_all(root);return 1;}}
