// Included after original fixtures and literal205 Host with renamed renderer.
#include <chrono>
static std::vector<uint8_t> pixels206(){glFinish();int w,h;SDL_GL_GetDrawableSize(win82,&w,&h);std::vector<uint8_t>p(size_t(w)*h*4);glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,p.data());ck(glGetError()==GL_NO_ERROR,"206 GL0 readback");return p;}
int main(int argc,char**argv){SDL_GLContext gl=nullptr;try{
 ck(argc==2,"206 scratch argument");auto root=fs::absolute(argv[1]);ck(fs::create_directory(root),"206 fresh evidence");setenv("XDG_CONFIG_HOME",(root/"config").c_str(),1);setenv("XDG_DATA_HOME",(root/"data").c_str(),1);
 ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"206 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager206 exact background cache",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"206 window");gl=SDL_GL_CreateContext(win82);ck(gl,"206 GL14");SDL_GL_SetSwapInterval(0);
 expedition::JourneyAudio::Options sound;sound.enabled=false;int frames=0;
 for(int kind=0;kind<9;++kind){auto j=kind==0?J88::openInitialSurface(fixture164().save(true,1)):fixture182(kind-1);auto dir=root/("world"+std::to_string(kind));save182(dir,*j);auto raw=expedition::JourneyArchive::encode(*j),disk=disk88(dir/"journey.vyjourney");
 auto current=Scene82::resume(dir.string()),before=Scene82::resume(dir.string());auto*ns=current.get();auto*os=before.get();Host82 h(win82,std::move(current),sound,mixDefaults,kind%6);expedition::ReferenceHost206 ref(win82,std::move(before),sound,mixDefaults,kind%6);
 for(auto size:{std::pair{480,272},std::pair{800,450},std::pair{960,540}}){SDL_SetWindowSize(win82,size.first,size.second);SDL_PumpEvents();ns->resize(size.first,size.second);os->resize(size.first,size.second);
 for(bool pause:{false,true}){ns->pause(pause);os->pause(pause);for(int pass=0;pass<2;++pass){ref.draw();auto old=pixels206();h.draw();ck(old==pixels206(),"206 complete Host RGBA identical205 cold/hot/phases/resolutions");++frames;}}}
 ck(bytes82(h)==raw&&disk88(dir/"journey.vyjourney")==disk,"206 redraw caches never change model or disk");
 if(kind==0){auto stats=h.backgroundStats();ck(stats.mixBuilds>0&&stats.mixHits>0&&stats.skyBuilds>0&&stats.skyHits>0,"206 actual Host exercises private caches");SDL_SetWindowSize(win82,960,540);SDL_PumpEvents();ns->resize(960,540);os->resize(960,540);ns->pause(false);os->pause(false);draw82(h,root/"surface206.bmp");
 using Clock=std::chrono::steady_clock;std::array<double,5>a{},b{};auto measure=[&](auto&host){auto t=Clock::now();for(int n=0;n<30;++n){host.draw();glFinish();}return std::chrono::duration<double,std::milli>(Clock::now()-t).count()/30;};for(int k=0;k<5;++k){if(k%2){b[k]=measure(h);a[k]=measure(ref);}else{a[k]=measure(ref);b[k]=measure(h);}}std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());std::cout<<"CACHE206_FRAME_BENCH renderer="<<glGetString(GL_RENDERER)<<" samples=5 frames_per_sample=30 old205_ms="<<a[2]<<" new206_ms="<<b[2]<<" old_over_new="<<a[2]/b[2]<<" software_not_physical_FPS=1\n";
 }
 }
 SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();std::cout<<"CACHE206_SDL_PASS checks="<<checks<<" differential_frames="<<frames<<" GL_ERRORS=0\n";return 0;
 }catch(const std::exception&e){std::cerr<<"CACHE206_SDL_FAIL "<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
