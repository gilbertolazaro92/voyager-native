#ifndef VY131_MODEL_SUPPORT_INCLUDED
#define VY130_NO_MAIN
#include "material130_tests.cpp"
#endif
#include "../src/journey_sky.hpp"
using Sky131=expedition::JourneySky;
static void oracle131(){
 std::ifstream r("reference/sky137-131/radii.tsv");std::string dist,type;double want;size_t rows=0;catalog::Band band{0,0,100,200};
 while(r>>dist>>type>>want){catalog::Celestial b;b.dist=std::stod(dist);ck(std::abs(Sky131::radius(&b,&band,type)-want)<1e-12,"131 original angular radius/class clamps/fallback");++rows;}ck(rows==21,"131 every radius row");
 std::ifstream cases("reference/sky137-131/sun-cases.tsv"),commands("reference/sky137-131/sun-commands.tsv");int id,halo;double d,hour;size_t n,total=0;
 while(cases>>id>>d>>hour>>halo>>n){catalog::Celestial b;b.dist=d;std::vector<std::array<double,8>>q;Sky131::sun(Sky131::radius(&b,&band),{255,219,143},-31,950,hour,halo,[&](double x,double y,double w,double h,RGB c,double a){q.push_back({x,y,w,h,double(c.r),double(c.g),double(c.b),a});});ck(q.size()==n,"131 original sun night/horizon gating and exact command count");
  for(size_t k=0;k<n;++k){int ci;double x,y,w,hh,a;std::string c;commands>>ci>>x>>y>>w>>hh>>a>>c;auto rgb=startup::rgb(c.c_str());ck(ci==id&&q[k][0]==x&&q[k][1]==y&&q[k][2]==w&&q[k][3]==hh&&q[k][4]==rgb.r&&q[k][5]==rgb.g&&q[k][6]==rgb.b&&q[k][7]==a,"131 original sun disk rows/colors/halos/altitude exact");++total;}
 }ck(total==404,"131 all original sun commands consumed");
 std::ifstream poses("reference/sky137-131/poses.tsv");std::string ang,speed;double time;int has;rows=0;while(poses>>ang>>speed>>hour>>time>>has){catalog::Celestial m;m.ang=std::stod(ang);m.speed=std::stod(speed);auto p=Sky131::moonPose(m,hour,time);ck(bool(p)==bool(has),"131 real lunar horizon predicate and nonfinite fallback");if(has){double x,y;poses>>x>>y;ck(p->first==x&&p->second==y,"131 original local lunar orbit rate/time/wrapped day position");}++rows;}ck(rows==150,"131 complete lunar pose oracle");
 std::ifstream c("reference/sky137-131/contexts.tsv");uint32_t seed;std::string body,parent,moons;rows=0;Sky131 sky;
 while(c>>seed>>body>>want>>parent>>moons){sky.resolve(seed,body);std::string got;for(auto&m:sky.moons){if(!got.empty())got+=',';got+=m.id;}ck(sky.known&&std::abs(Sky131::radius(sky.solar?&*sky.solar:nullptr,&sky.band)-want)<1e-12&&(sky.parent?sky.parent->id:"-")==parent&&(got.empty()?"-":got)==moons,"131 actual catalogue parent distance and moon identity/order matches original137");auto builds=sky.resolves;sky.resolve(seed,body);ck(sky.resolves==builds,"131 metadata read cache keyed by retained system seed/body, never world seed/pointer");++rows;}ck(rows==26,"131 complete original system contexts");
 std::ifstream images("reference/sky137-131/rasters.tsv");int rings;double tilt;std::string kind;rows=0;
 while(images>>id>>kind>>rings>>tilt){catalog::Celestial b;b.kind=kind;b.seed=41;b.tint="#abc0df";b.rings=bool(rings);b.ringTilt=tilt;auto image=Sky131::raster(b);std::ifstream raw("reference/sky137-131/raster-"+std::to_string(id)+".rgba",std::ios::binary);std::vector<uint8_t>expected((std::istreambuf_iterator<char>(raw)),{});ck(expected.size()==141*141*4&&image.data==expected,"131 original celestial141x141 EXACT RGBA incl lunar craters/planet bands/rings/dither/shadow");++rows;}ck(rows==8,"131 eight complete original rasters");
 std::ifstream p("reference/sky137-131/parents.tsv");double cx,x,y,w,hh;rows=0;while(p>>seed>>cx>>x>>y>>w>>hh){catalog::Celestial b;b.r=17;auto q=Sky131::parentPose(b,seed,4096,cx,950);int size=std::max(3,jr(q[2]*141/33));ck(jr(q[0]-size/2.)==x&&jr(q[1]-size/2.)==y&&size==w&&size==hh,"131 original parent longitude/terrainseed/altitude/radius placement");++rows;}ck(rows==9,"131 all parent placement cases");
 World world;world.seed=41;world.cols=world.rows=64;world.tiles.assign(4096,0);world.surface.assign(64,100);auto unchanged=world.tiles;sky.resolve(0,"P0");size_t rects=0;sky.draw(world,0,0,0,720,1,true,[&](double,double,double,double,uint32_t){++rects;});ck(!rects&&!sky.parent&&sky.moons.empty(),"131 planet without moons has NO fictitious night moon");
 sky.resolve(0,"P1L0");sky.draw(world,0,0,0,720,1,true,[&](double,double,double,double,uint32_t){++rects;});ck(rects&&sky.parents>0&&world.tiles==unchanged,"131 real lunar parent uses current world const, no edits");
 catalog::Celestial b;b.kind="luna";b.tint="#abc0df";for(int k=0;k<30;++k){b.seed=k;sky.body(b,100,100,4,1,[](double,double,double,double,uint32_t){});}ck(sky.images.size()==24,"131 celestial raster cache bounded24");auto builds=sky.builds;sky.body(b,100,100,4,1,[](double,double,double,double,uint32_t){});ck(sky.builds==builds,"131 repeated size/identity stable raster cache");
}
#ifndef VY131_NO_MAIN
int main(){try{oracle131();std::cout<<"SKY131_CPU_PASS checks="<<checks<<" ORIGINAL137_REAL_CELESTIAL_PIXELS_READONLY=1\n";return 0;}catch(const std::exception&e){std::cerr<<"SKY131_CPU_FAIL "<<e.what()<<'\n';return 1;}}
#endif
