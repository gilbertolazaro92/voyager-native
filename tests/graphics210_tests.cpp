#include "journey_graphics.hpp"
#include "journey_environment.hpp"
#include "journey_terrain.hpp"
#include "reference-background210.hpp"
#include "reference-terrain210.hpp"
#include "reference-weather210.hpp"
#include <iostream>
#include <new>
#include <cstdlib>
namespace heap210 {bool forbid=false;size_t count=0;}
void*operator new(size_t n){if(heap210::forbid){++heap210::count;throw std::bad_alloc();}if(auto*p=std::malloc(n?n:1))return p;throw std::bad_alloc();}
void operator delete(void*p)noexcept{std::free(p);}void operator delete(void*p,size_t)noexcept{std::free(p);}
void*operator new[](size_t n){return ::operator new(n);}void operator delete[](void*p)noexcept{::operator delete(p);}void operator delete[](void*p,size_t)noexcept{::operator delete(p);}
void*operator new(size_t n,const std::nothrow_t&)noexcept{try{return ::operator new(n);}catch(...){return nullptr;}}
void operator delete(void*p,const std::nothrow_t&)noexcept{::operator delete(p);}
void*operator new[](size_t n,const std::nothrow_t&)noexcept{try{return ::operator new[](n);}catch(...){return nullptr;}}
void operator delete[](void*p,const std::nothrow_t&)noexcept{::operator delete[](p);}
using namespace vy;using namespace vy::expedition;namespace fs=std::filesystem;
static size_t checks=0;static void ck(bool b,const char*m){++checks;if(!b)throw std::runtime_error(m);}template<class F>static void bad(F f){bool hit=false;try{f();}catch(const std::exception&){hit=true;}ck(hit,"invalid rejected");}
using Rows=std::vector<std::array<double,5>>;
static bool same(const Quality&a,const Quality&b){return a.id==b.id&&a.originalScale==b.originalScale&&a.stars==b.stars&&a.maxParticles==b.maxParticles&&a.clouds==b.clouds&&a.ridges==b.ridges&&a.variants==b.variants&&a.particles==b.particles&&a.glow==b.glow&&a.blend==b.blend&&a.sunHalo==b.sunHalo&&a.wind==b.wind;}
static void profiles(const fs::path&root){JourneyGraphics g;ck(!g.custom(),"inherit default");
 for(int p=0;p<6;++p){const auto&a=g.get(p);ck(same(a.quality,qualities[p])&&a.canopyWind&&a.lavaGlow&&a.horizonBlend,"209 native defaults exact incl special always on");auto n=g.builds();for(int k=0;k<100;++k)g.get(p);ck(g.builds()==n,"cached profile hit");}
 // Every cold/change/hit is fixed-storage and usable while all allocations fail.
 heap210::forbid=true;for(int p=0;p<6;++p)for(size_t i=0;i<9;++i){g.adjust(i,1,p);g.get(p);g.get(p);g.reset();g.get(p);}heap210::forbid=false;ck(heap210::count==0,"profile uses no heap cold/hot/changed");
 const int maxima[]={3,3,150,220,3,1,1,1,1};
 for(size_t i=0;i<9;++i){g.reset();g.set(i,maxima[i]);ck(g.custom(),"override explicit");for(size_t j=0;j<9;++j)ck(g.value(j)==(i==j?maxima[i]:-1),"independent stored options");for(int n=0;n<240;++n)g.adjust(i,1,2);ck(g.value(i)<=maxima[i],"upper clamp");for(int n=0;n<240;++n)g.adjust(i,-1,2);ck(g.value(i)>=(i==4?1:0),"lower clamp");bad([&]{g.set(i,maxima[i]+1);});bad([&]{g.set(i,-2);});g.set(i,-1);}
 bad([&]{g.set(9,0);});bad([&]{g.adjust(9,1,2);});bad([&]{g.get(-1);});bad([&]{g.get(6);});auto q=qualities[1];q.variants=0;bad([&]{renderQuality(1,&q);});q=qualities[1];q.particles=NAN;bad([&]{renderQuality(1,&q);});
 auto path=root/"graphics-effects.txt";g.set(0,0);g.set(4,3);g.set(6,0);g.save(path);auto loaded=JourneyGraphics::load(path);for(size_t i=0;i<9;++i)ck(g.value(i)==loaded.value(i),"preferences round trip");
 std::ifstream in(path);std::string before{std::istreambuf_iterator<char>(in),{}};auto tmp=fs::path(path.string()+".tmp."+std::to_string(long(getpid())));fs::create_directory(tmp);bad([&]{g.save(path);});std::ifstream again(path);ck(std::string{std::istreambuf_iterator<char>(again),{}}==before,"IO failure keeps old file");
 auto malformed=root/"malformed.txt";{std::ofstream out(malformed);out<<"VOYAGER_GRAPHICS_EFFECTS 1\nclouds 2\nclouds 1.5\nstars inf\nvariants 0\nweatherParticles 221\nwind -2\nlavaGlow 1 garbage\nhorizonBlend 0\nunknown 42\n";}loaded=JourneyGraphics::load(malformed);ck(loaded.value(0)==2&&loaded.value(8)==0,"valid rows survive bad rows");for(size_t i=1;i<8;++i)ck(loaded.value(i)==-1,"malformed not adopted");
 for(auto text:std::vector<std::string>{"BAD\nclouds 0\n","VOYAGER_GRAPHICS_EFFECTS 2\nclouds 0\n",std::string(9000,'x')}){std::ofstream out(malformed);out<<text;out.close();ck(!JourneyGraphics::load(malformed).custom(),"header/size bounded");}ck(!JourneyGraphics::load(root/"absent").custom(),"missing safe");
}
template<class B>static Rows background210(B&bg,const World&w,const std::vector<generation::Biome>&b,int p,double time,double x,double space){Rows r;bg.draw(w,b,time,x,x-337,200,space,p,[&](double x,double y,double ww,double hh,uint32_t c){r.push_back({x,y,ww,hh,double(c)});});return r;}
static Rows customBackground(JourneyBackground&bg,const World&w,const std::vector<generation::Biome>&b,int p,const Quality&q,double time=330,double space=0,bool blend=true){Rows r;bg.draw(w,b,time,256,-81,200,space,p,[&](double x,double y,double ww,double hh,uint32_t c){r.push_back({x,y,ww,hh,double(c)});},nullptr,0,1,nullptr,&q,blend);return r;}
template<class T>static Raster terrain210(T&t,const World&w,const std::vector<float>&crust,const std::vector<generation::Biome>&b,int p){Raster r(674,445);t.draw(w,crust,b,-50,200,p,[&](int,uint64_t,const Raster&img,int sx,int sy,int ww,int hh,int dx,int dy){for(int y=0;y<hh;++y)std::copy_n(img.data.data()+(size_t(sy+y)*img.w+sx)*4,ww*4,r.data.data()+(size_t(dy+y)*674+dx)*4);});return r;}
static void consumers(){World w;w.seed=210;w.cols=64;w.rows=80;w.surface.assign(64,500);std::vector<generation::Biome>b(64,generation::Template);JourneyBackground bg;ReferenceBackground210 old;int frames=0;
 for(int kind=0;kind<3;++kind){for(size_t i=0;i<b.size();++i)b[i]=generation::Biome(kind?int(i%(kind==1?2:10)):0);
 for(int p=0;p<6;++p)for(double time:{0.,330.,720.})for(double space:{0.,.5,1.})for(double x:{-1.25,1023.75}){auto expected=background210(old,w,b,p,time,x,space);ck(background210(bg,w,b,p,time,x,space)==expected,"default background literal209 exact");ck(background210(bg,w,b,p,time,x,space)==expected,"hot background literal209 exact");++frames;}}
 auto q=qualities[5];auto all=customBackground(bg,w,b,5,q);for(int option:{0,1,2,5}){q=qualities[5];if(option==0)q.clouds=0;if(option==1)q.ridges=0;if(option==2)q.stars=0;if(option==5)q.sunHalo=false;double time=option==5?0:330;double space=option==2?1:0;ck(customBackground(bg,w,b,5,q,time,space)!=customBackground(bg,w,b,5,qualities[5],time,space),"independent background option actually changes commands");}
 // Explicit blend switch and restoration must invalidate the final panorama.
 bool changed=false;for(size_t i=0;i<b.size();++i)b[i]=i<16?generation::Template:generation::Desert;
 all=customBackground(bg,w,b,5,qualities[5]);auto flat=customBackground(bg,w,b,5,qualities[5],330,0,false);changed=all!=flat;ck(changed,"blend consumer changes transition");ck(customBackground(bg,w,b,5,qualities[5])==all,"blend cache restored exactly");
 weather::Field meteo;referenceweather210::Field prior;meteo.reset(w,674,445);prior.reset(w,674,445);for(size_t i=0;i<160;++i){auto&a=meteo.particles[i];auto&b=prior.particles[i];a.live=b.live=true;a.x=b.x=100+i;a.y=b.y=250+i/4;a.size=b.size=1;a.height=b.height=4;}
 for(int kind=0;kind<6;++kind)for(int count:{0,24,80,220})for(double intensity:{.01,.5,1.}){meteo.kind=weather::Kind(kind);prior.kind=referenceweather210::Kind(kind);meteo.intensity=prior.intensity=intensity;meteo.count=prior.count=count;Rows a,c;auto sink=[&](Rows&r){return [&](double x,double y,double ww,double hh,RGB col,double alpha){r.push_back({x,y,ww,hh,double(JourneyEnvironment::rgba(col,alpha))});};};
 meteo.draw(w,{0,0,0},-50,200,sink(a));prior.draw(w,{0,0,0},-50,200,sink(c));ck(a==c,"weather default exact literal209 including count0 fallback");
 auto frozen=meteo;Rows veil;meteo.draw(w,{0,0,0},-50,200,sink(veil),0);ck(veil.size()<=a.size()&&(intensity<.02||!veil.empty()),"particle zero preserves veil");ck(meteo.random.a==frozen.random.a&&meteo.count==frozen.count&&meteo.intensity==frozen.intensity,"weather draw does not mutate model");}
 b.assign(64,generation::Template);meteo.intensity=1;meteo.count=80;meteo.kind=weather::Rain;Rows normal,off;auto emit=[&](Rows&r){return [&](double x,double y,double ww,double hh,uint32_t c){r.push_back({x,y,ww,hh,double(c)});};};JourneyEnvironment::climate(w,b,meteo,0,-50,200,5,emit(normal));q=qualities[5];q.maxParticles=0;JourneyEnvironment::climate(w,b,meteo,0,-50,200,5,emit(off),&q);ck(!off.empty()&&off.size()<normal.size(),"environment zero really skips particles not veil");
 w.tiles.assign(size_t(w.cols)*w.rows,0);for(int y=31;y<w.rows;++y)for(int x=0;x<w.cols;++x)w.tiles[size_t(y)*w.cols+x]=y<34?1:2;w.original=w.tiles;std::vector<float>crust(64,496);JourneyTerrain t;ReferenceTerrain210 ot;std::vector<uint8_t>last;
 for(int p=0;p<6;++p){auto expected=terrain210(ot,w,crust,b,p).data;auto got=terrain210(t,w,crust,b,p).data;ck(got==expected,"terrain defaults literal209 exact");ck(terrain210(t,w,crust,b,p).data==expected,"terrain hot exact");}
 auto baseline=terrain210(t,w,crust,b,0).data;auto stats=t.stats();q=qualities[0];q.variants=3;Raster custom(674,445);t.draw(w,crust,b,-50,200,0,[&](int,uint64_t,const Raster&img,int sx,int sy,int ww,int hh,int dx,int dy){for(int y=0;y<hh;++y)std::copy_n(img.data.data()+(size_t(sy+y)*img.w+sx)*4,ww*4,custom.data.data()+(size_t(dy+y)*674+dx)*4);},&q);ck(custom.data==terrain210(ot,w,crust,b,3).data&&custom.data!=baseline,"variant override really bakes exact requested detail");ck(t.stats().invalidations>stats.invalidations,"variant override invalidates pages");ck(terrain210(t,w,crust,b,0).data==baseline&&w.tiles==w.original,"override restoration exact no terrain mutation");
 std::cout<<"GRAPHICS210_CONSUMERS_PASS background_frames="<<frames*2<<" weather_cases=72 terrain_frames=12\n";
}
int main(int argc,char**argv){try{ck(argc==2,"scratch required");fs::path root=argv[1];ck(fs::create_directory(root),"fresh scratch");profiles(root);consumers();std::cout<<"GRAPHICS210_CPU_PASS checks="<<checks<<" bits="<<sizeof(void*)*8<<'\n';return 0;}catch(const std::exception&e){heap210::forbid=false;std::cerr<<"GRAPHICS210_CPU_FAIL "<<e.what()<<'\n';return 1;}}
