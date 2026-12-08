#define main environment123_regression
#include "environment123_tests.cpp"
#undef main
#include "../src/journey_solar_light.hpp"
using Solar128=JourneySolarLight;
static double light128(int i){static double v[]={NAN,INFINITY,-.1,0,.06,.65,.650000001,1,1.65};return v[i];}
static void oracle128(){
 std::ifstream cat("reference/solar137-128/catalogue.tsv");ck(bool(cat),"128 independent original137 solar catalogue present");uint32_t seed;std::string initial,id;double expected;size_t count=0;Solar128 cache;
 while(cat>>seed>>initial>>id>>expected){auto sys=catalog::makeSystem(seed,initial);auto*b=sys.find(id);ck(b,"128 original solar body identity");if(b->kind=="luna"&&b->parent)b=sys.find(*b->parent);ck(std::abs(Solar128::daylight(b,&sys.band)-expected)<1e-13,"128 parent solar distance exact original137");if(initial=="normal"){ck(std::abs(cache.resolve(seed,id)-expected)<1e-13,"128 live identity cache resolves same parent daylight");auto builds=cache.builds;ck(cache.resolve(seed,id)==cache.value&&builds==cache.builds,"128 redraw reuses lightweight value without regenerating catalogue");}++count;}
 ck(cat.eof()&&count==455,"128 complete independent solar catalogue consumed");
 std::ifstream rules("reference/solar137-128/rules.tsv");int li,mask,low,visit,outside,target;std::string phase;double altitude;count=0;
 while(rules>>li>>phase>>altitude>>mask>>low>>visit>>outside>>target){ship::Flight s;s.phase=phase;s.altitude=altitude;s.inOrbit=mask&1;s.mooredWreck=mask&2;s.padDeparture=mask&4;Solar128::Visit v;v.inside=mask&8;v.yard=mask&16;v.air=mask&32;v.transit=mask&64;v.planet=!(mask&256);double h=mask&128?0:12;
  ck(Solar128::low(light128(li))==bool(low),"128 threshold includes .65, rejects nonfinite");ck(Solar128::lowVisit(light128(li),s,v)==bool(visit),"128 original low visit excludes wreck/interior/station/air/travel");ck(Solar128::outsideHull(s,v)==bool(outside),"128 original outside hull");ck(Solar128::workTarget(light128(li),s,h,v)==bool(target),"128 original work lamps in maneuvers/lowlight daytime/altitude boundaries");++count;
 }ck(rules.eof()&&count==9180,"128 all9180 independent lighting rule cases consumed");
 auto w=world123();std::fill(w.tiles.begin(),w.tiles.end(),0);ship::Passenger e;e.x=160;e.y=200;e.h=24;ship::Flight s;s.phase="outside";std::vector<float>crust(64);std::ifstream areas("reference/solar137-128/areas.tsv");std::string area;double h;count=0;
 while(areas>>li>>h>>mask>>area){std::fill(crust.begin(),crust.end(),mask&1?100:320);std::fill(w.tiles.begin(),w.tiles.end(),mask&2?3:0);s.phase=mask&4?"seat":"outside";s.inOrbit=mask&8;Solar128::Visit v;v.yard=mask&16;v.transit=mask&32;v.returning=mask&64;auto got=Solar128::area(w,crust,e,s,h,light128(li),v);auto want=area=="cave"?Solar128::Area::Cave:area=="surfaceNight"?Solar128::Area::SurfaceNight:area=="lowLightSurface"?Solar128::Area::LowLightSurface:Solar128::Area::None;ck(got==want,"128 helmet cave/night/lowLightSurface priority and exclusion exact original");++count;
 }ck(areas.eof()&&count==6912,"128 complete independent geometry fixture consumed");
 std::ifstream exposures("reference/solar137-128/exposures.tsv");double f,blend,alpha;std::string mode,color;count=0;
 while(exposures>>f>>h>>blend>>mode>>alpha>>color){auto got=Solar128::exposure(f,h,1-blend);auto want=mode=="screen"?Solar128::Exposure::Mode::Screen:mode=="multiply"?Solar128::Exposure::Mode::Multiply:Solar128::Exposure::Mode::None;ck(got.mode==want&&std::abs(got.alpha-alpha)<1e-13,"128 original solar exposure operation/alpha including space fade");if(want!=Solar128::Exposure::Mode::None){auto rgb=startup::rgb(color.c_str());ck(got.color.r==rgb.r&&got.color.g==rgb.g&&got.color.b==rgb.b,"128 original default stellar tint and multiply blend");}++count;}
 ck(exposures.eof()&&count==108,"128 all108 original exposure commands consumed");
 Solar128::Visit v;v.returning=true;ck(!Solar128::lowVisit(.06,s,v),"128 transit returning exclusion explicit");s.mooredWreck=true;v={};ck(!Solar128::lowVisit(.06,s,v),"128 wreck does not gain lowlight work beams");ck(Solar128::daylight(nullptr,nullptr)==1,"128 unidentified historical terrain stays neutral, not world-seed guess");
}
int main(){try{test123();oracle128();std::cout<<"SOLAR128_CPU_PASS checks="<<checks<<" ORIGINAL137_DIFFERENTIAL_READONLY=1\n";return 0;}catch(const std::exception&e){std::cerr<<"SOLAR128_CPU_FAIL "<<e.what()<<'\n';return 1;}}
