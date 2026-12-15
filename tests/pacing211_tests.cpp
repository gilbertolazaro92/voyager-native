#include "presentation_timing.hpp"
#include "state.hpp"
#include <iostream>
#include <sstream>
#include <filesystem>
using namespace vy;namespace fs=std::filesystem;
static unsigned long checks211=0;
static void ck211(bool b,const char*m){++checks211;if(!b)throw std::runtime_error(m);}
template<class F>static void bad211(F f){bool bad=false;try{f();}catch(const std::exception&){bad=true;}ck211(bad,"invalid timing rejected");}
static std::string bytes211(const fs::path&p){std::ifstream in(p,std::ios::binary);return {std::istreambuf_iterator<char>(in),{}};}
static void policy211(const fs::path&root){
 ck211(Config{}.fps==30&&STEP==1./60,"unchanged default cap and step");int c=30;for(int n:{60,45,0,30}){c=nextFrameLimit(c);ck211(c==n,"compatible forward cycle");}for(int n:{0,45,60,30}){c=nextFrameLimit(c,-1);ck211(c==n,"reverse full cycle");}
 for(int n:{30,45,60,0}){ck211(validFrameLimit(n),"valid targets");ck211(frameSwapInterval(n)==((n==45||n==0)?0:1),"vsync request respects non-divisor/unlimited modes");Config cfg;cfg.fps=n;cfg.quality=4;cfg.zoom=137;cfg.resolution=2;cfg.seed=987;cfg.levels[2]=17;saveConfig(cfg,root/"settings.txt");auto after=loadConfig(root/"settings.txt");ck211(after.fps==n&&after.quality==4&&after.zoom==137&&after.resolution==2&&after.seed==987&&after.levels[2]==17,"full config roundtrip independent");ck211(bytes211(root/"settings.txt").find("fps "+std::to_string(n)+"\n")!=std::string::npos,"canonical fps value incl0");ck211(!frameLimitLabel(n).empty()&&!frameLimitLabel(n,false).empty(),"localized label");}
 for(const char*bad:{"-1","17","30.5","45.5","61","99999999"}){atomicWrite(root/"settings.txt",std::string("fps ")+bad+"\n");ck211(loadConfig(root/"settings.txt").fps==30,"unknown finite rate keeps legacy30 fallback");}
 for(const char*bad:{"nan","inf","junk"}){atomicWrite(root/"settings.txt",std::string("fps 45\nfps ")+bad+"\n");ck211(loadConfig(root/"settings.txt").fps==45,"invalid row cannot poison last valid value");}
 ck211(frameLimitLabel(0)=="SIN LIMITE"&&frameLimitLabel(0,false)=="UNLIMITED","zero is never displayed as0FPS");bad211([&]{nextFrameLimit(30,0);});bad211([&]{frameLimitLabel(12);});bad211([&]{frameSwapInterval(12);});
}
static void clocks211(const fs::path&oracle){
 static_assert(sizeof(PresentationPacer)<=32&&sizeof(PresentationTicks)<=16);
 PresentationPacer p;PresentationTicks ticks;std::ifstream in(oracle);double now,elapsed;int rate,due,updates;size_t rows=0;unsigned long total=0;
 while(in>>now>>elapsed>>rate>>updates>>due){auto got=ticks.take(elapsed);ck211(got==unsigned(updates),"fixed ticks match independent rational oracle");ck211(p.due(now,rate)==bool(due),"draw schedule matches independent rational oracle");if(due)p.drawn(now,rate);total+=got;++rows;ck211(ticks.remainder()>=0&&ticks.remainder()<STEP,"bounded carry");}
 ck211(rows==28800&&total>200,"complete rational timeline");
 for(int rate:{30,45,60,0}){PresentationPacer pacer;PresentationTicks clock;unsigned u=0,r=0;for(int n=0;n<7200;++n){u+=clock.take(1./7200);double time=n/7200.;if(pacer.due(time,rate)){++r;pacer.drawn(time,rate);}}ck211(u==60,"one second gives sixty fixed updates at every cap");ck211(r==unsigned(rate?rate:7200),"draw only cap counts on exact common cadence");}
 PresentationTicks stall;ck211(stall.take(10)==3&&stall.take(0)==0&&stall.remainder()<STEP,"stall cannot accumulate hidden catchup");stall.take(STEP/2);stall.reset();ck211(stall.take(STEP/2)==0,"reset drops pending substep");
 for(double dt:{-1.,double(NAN),double(INFINITY)})bad211([&]{ticks.take(dt);});
 for(double t:{-1.,double(NAN),double(INFINITY),1e13}){bad211([&]{p.due(t,30);});bad211([&]{p.drawn(t,30);});}bad211([&]{p.due(1,17);});
 p.drawn(100,30);ck211(p.due(99,30),"clock discontinuity resets presentation only");p.drawn(100,30);ck211(p.due(100,0),"unlimited applies immediately");p.drawn(100,0);ck211(p.due(100,45),"rate change starts fresh deadline");p.drawn(100,45);ck211(!p.due(100.001,45)&&p.due(100+1./45,45),"45 interval precise");
 std::cout<<"PACING211_CLOCKS_PASS oracle_rows="<<rows<<" fixed_step60=1 cap_stall_3=1\n";
}
int main(int argc,char**argv){try{ck211(argc==3,"args oracle scratch");fs::path root=argv[2];ck211(fs::create_directory(root),"fresh scratch");policy211(root);clocks211(argv[1]);std::cout<<"PACING211_CPU_PASS checks="<<checks211<<" bits="<<sizeof(void*)*8<<'\n';return 0;}catch(const std::exception&e){std::cerr<<"PACING211_CPU_FAIL "<<e.what()<<'\n';return 1;}}
