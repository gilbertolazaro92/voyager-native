#include "../src/journey_station_art.hpp"
#include "station75_support.hpp"
#include <filesystem>
using namespace vy;
namespace Art138=expedition::station138;
int main(){try{
 std::ifstream f("reference/station137-138/hull.tsv");ck(bool(f),"138 original geometry/sky corpus");std::string line;int rows=0;
 while(std::getline(f,line)){std::istringstream s(line);catalog::Station d;uint32_t hg,sg;s>>d.seed;for(auto&v:d.hull)s>>v;s>>hg>>sg;ck(bool(s),"138 valid original hull row");auto h=Art138::hull(d);auto sky=Art138::sky(d);if(h.geometryHash!=hg||Art138::hash(sky)!=sg)std::cerr<<"row "<<rows<<" geometry="<<h.geometryHash<<"/"<<hg<<" sky="<<Art138::hash(sky)<<"/"<<sg<<"\n";ck(h.geometryHash==hg,"138 entire S0 hull geometry exact original pixels excluding installed font");ck(Art138::hash(sky)==sg,"138 entire sky exact original RGBA, stars/clamping included");ck(h.image.w==280&&h.image.h==150&&sky.w==674&&sky.h==445,"138 bounded rasters");++rows;
 if(d.seed==41&&d.hull[0]==12){std::ifstream b("reference/station137-138/sky.bin",std::ios::binary);std::vector<uint8_t>original{std::istreambuf_iterator<char>(b),{}};ck(original==sky.data,"138 sample compares all1200k sky bytes not only hashes");}
 }ck(rows==20,"138 complete hull variants");
 std::ifstream p("reference/station137-138/poses.tsv");ck(bool(p),"138 original pose corpus");rows=0;
 while(std::getline(p,line)){std::istringstream s(line);double w,h,u;std::string stage;s>>w>>h>>stage>>u;auto at=Art138::poseAt(w,h,u);yard::Visit v(41);v.stage=stage;auto a=Art138::attitude(v,u);auto d=Art138::deckApproach(350,u);std::vector<double>out={at.k,at.x,at.top,at.px,at.py,at.endX,at.endY,a.tilt,a.gear,a.compression,a.rcs,a.engine,double(a.cabin.lights),d.x,d.y,d.scale};for(auto n:out){double expected=0;s>>expected;ck(bool(s)&&std::abs(n-expected)<1e-10,"138 original pose/attitude/approach field matches");}++rows;
 }ck(rows==108,"138 full pose cases");
 yard::Visit v(41);auto snap=web::stringify(v.snapshot());auto d=v.def();for(int i=0;i<4;++i){auto h=Art138::hull(d);auto sky=Art138::sky(d);Art138::attitude(v,0);Art138::overlay(v);}ck(web::stringify(v.snapshot())==snap,"138 all derived art leaves Visit snapshot exact");
 for(auto stage:{"hold","capture","release","berth","walk","exit","board"}){v.stage=stage;v.timer=0;ck(Art138::overlay(v)==(Art138::air(v)?(v.stage=="release"?1:0):1),"138 stage-derived overlay boundaries");}bad([&]{Art138::sky(d,1025,445);});bad([&]{Art138::sky(d,674,0);});
 std::cout<<"STATION138_CPU_PASS checks="<<checks<<" ORIGINAL137_HULL_SKY_POSES_READONLY=1\n";return 0;
 }catch(const std::exception&e){std::cerr<<"STATION138_CPU_FAIL "<<e.what()<<"\n";return 1;}}
