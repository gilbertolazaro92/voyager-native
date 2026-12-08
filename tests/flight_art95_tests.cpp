#include "../src/ship_flight_art.hpp"
#include "../src/web_json.hpp"
#include <fstream>
#include <iostream>
using namespace vy;
namespace A95=ship::flight_art;
static int checks=0;
static void ck95(bool b,const std::string&s){++checks;if(!b)throw std::runtime_error(s);}
static double n95(const web::Json&j,const char*k){return j.get(web::u16(k)).number;}
static bool b95(const web::Json&j,const char*k){return j.get(web::u16(k)).boolean;}
static A95::Pose pose95(const web::Json&j){
 A95::Pose p;p.time=n95(j,"time");p.gear=n95(j,"gear");p.compression=n95(j,"compression");p.engine=n95(j,"engine");p.left=n95(j,"leftPower");p.right=n95(j,"rightPower");p.altitude=n95(j,"altitude");p.vx=n95(j,"vx");p.rcs=n95(j,"rcs");p.tilt=n95(j,"tilt");p.ramp=n95(j,"ramp");p.legL=n95(j,"legL");p.legR=n95(j,"legR");p.anchorL=n95(j,"anchorL");p.anchorR=n95(j,"anchorR");p.cabin={p.time,n95(j,"hatch"),n95(j,"pilot"),b95(j,"inDoor"),b95(j,"leaving"),b95(j,"lights")};p.deck=true;
 auto&d=j.get(u"deck").values;ck95(d.size()==13,"independent original deck13");for(int i=0;i<13;++i)for(int k=0;k<2;++k)p.points[i][k]=d[i].values[k].number;return p;
}
int main(){try{
 auto gz=gzopen("reference/flight-art-095/rgba.gz","rb");ck95(gz,"95 original oracle exists");
 std::ifstream cases("reference/flight-art-095/cases.jsonl");ck95(bool(cases),"95 original cases exist");std::string line;int count=0,stages=0,full=0,rotated=0,maxStage=0,maxFull=0;double maxMean=0,maxCoverage=0;ship::CabinCompositor cabin;
 while(std::getline(cases,line)){
  web::Parser parser{line};auto j=parser.parse();auto&kind16=j.get(u"kind").string;std::string kind(kind16.begin(),kind16.end());Raster got;double tilt=0;
  if(kind=="full"){auto p=pose95(j.get(u"pose"));tilt=p.tilt;got=A95::render(p,cabin);++full;rotated+=tilt!=0;}
  else{auto&args=j.get(u"args").values;auto n=[&](size_t i){return args.at(i).number;};auto b=[&](size_t i){return args.at(i).boolean;};ship::Ink c(320,320,140,128);
   if(kind=="bay")A95::bay(c,int(n(0)),n(1),n(2));else if(kind=="leg")A95::leg(c,int(n(0)),n(1),n(2),b(3),n(5));else if(kind=="nozzle")A95::nozzle(c,n(0),n(1),n(2),n(3),b(4));else if(kind=="exhaust")A95::exhaust(c,n(0),n(1),n(2),n(3),n(4),n(5),n(6));else if(kind=="lateral")A95::lateral(c,n(0),n(1));else ck95(false,"95 unknown oracle stage");got=std::move(c.canvas.r);++stages;
  }
  std::vector<uint8_t>want(got.data.size());ck95(gzread(gz,want.data(),unsigned(want.size()))==int(want.size()),"95 original complete raster read");int compositeMax=0;uint64_t error=0,coverage=0;
  for(size_t i=0;i<want.size();i+=4){int da=got.data[i+3],sa=want[i+3];coverage+=(da>127)!=(sa>127);for(int bg:{0,255})for(int k=0;k<3;++k){int a=jr((got.data[i+k]*da+bg*(255-da))/255.),b=jr((want[i+k]*sa+bg*(255-sa))/255.),d=std::abs(a-b);compositeMax=std::max(compositeMax,d);error+=d;}}
  double mean=double(error)/(320*320*6),cv=double(coverage)/(320*320);bool okay;
  if(kind!="full"){maxStage=std::max(maxStage,compositeMax);okay=compositeMax<=3;}
  else if(!tilt){maxFull=std::max(maxFull,compositeMax);okay=compositeMax<=12;}
  else{maxMean=std::max(maxMean,mean);maxCoverage=std::max(maxCoverage,cv);okay=mean<=1.0&&cv<=.02;}
  if(!okay){std::ofstream a("qa/art95-fail-native.rgba",std::ios::binary),b("qa/art95-fail-original.rgba",std::ios::binary);a.write((char*)got.data.data(),got.data.size());b.write((char*)want.data(),want.size());std::cerr<<"95 ART CASE "<<count<<" kind="<<kind<<" max="<<compositeMax<<" mean="<<mean<<" coverage="<<cv<<'\n';}
  ck95(okay,"95 original raster acceptance");++count;
 }
 uint8_t end;ck95(gzread(gz,&end,1)==0&&gzclose(gz)==Z_OK,"95 no omitted or surplus original raster");ck95(count==275&&stages==186&&full==89&&rotated==42,"95 complete independent corpus coverage");
 // Zero-power gearbox, cache signature and strict pose bounds do not need a saved game.
 A95::Pose p;p.cabin.hatch=0;auto same=A95::render(p,cabin);auto revision=cabin.revision;auto repeat=A95::render(p,cabin);ck95(same.data==repeat.data&&cabin.revision==revision,"95 repeated pose deterministic and cabin cache stable");auto base=cabin.get(p.cabin);auto normal=base.data;auto noBays=cabin.get(p.cabin,false).data;ck95(normal!=noBays&&cabin.get(p.cabin).data==normal,"95 optional bays cache invalidates both directions, default unchanged");
 for(double bad:{-1.,1.000001,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()}){p.gear=bad;bool reject=false;try{A95::render(p,cabin);}catch(...){reject=true;}ck95(reject,"95 invalid pose rejected before rendering");}p.gear=1;p.vx=1e12;bool reject=false;try{A95::render(p,cabin);}catch(...){reject=true;}ck95(reject,"95 unbounded pixel geometry rejected before integer conversion");
 std::cout<<"FLIGHT_ART95_CPU_PASS checks="<<checks<<" cases="<<count<<" stages="<<stages<<" full="<<full<<" rotated="<<rotated<<" stageCompositeMax="<<maxStage<<" unrotatedCompositeMax="<<maxFull<<" rotatedMeanMax="<<maxMean<<" rotatedCoverageMax="<<maxCoverage<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;
}catch(const std::exception&e){std::cerr<<"FLIGHT_ART95_FAIL "<<e.what()<<'\n';return 1;}}
