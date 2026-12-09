#include "../src/journey_soundscape.hpp"
#include "../src/journey_archive.hpp"
#include "../src/surface_new_game.hpp"
#include "../src/foley_audio.hpp"
#include <zlib.h>
#include <iostream>
#include <cstring>
using namespace vy;using namespace vy::expedition;
static long checks=0;static void ck(bool b,const char*m){++checks;if(!b)throw std::runtime_error(m);}
static void eq(double a,double b,const char*m){ck(std::isfinite(a)&&std::isfinite(b)&&std::abs(a-b)<2e-7,m);}
static std::vector<uint8_t> unbase64(const std::string&s){std::string keys="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";std::vector<uint8_t>out;uint32_t v=0;int bits=0;for(char c:s){if(c=='=')break;auto p=keys.find(c);ck(p!=std::string::npos,"150 base64 valid");v=(v<<6)|uint32_t(p);bits+=6;if(bits>=8){bits-=8;out.push_back(uint8_t(v>>bits));}}return out;}
static void calls150(const JourneySoundscape::Commands&b,const web::Json&v){if(b.size!=v.values.size())std::cerr<<"commands="<<b.size<<" expected="<<v.values.size()<<"\n";ck(b.size==v.values.size(),"150 original cue count");size_t n=0;for(auto&x:v.values){const auto&a=b.items[n++];ck(a.id==web::narrow(x.values[0].string),"150 original cue");eq(a.gain,x.values[1].number,"150 original gain");eq(a.pan,x.values[2].number,"150 original pan");eq(a.pitch,x.values[3].number,"150 original pitch");}}
static void oracle150(){
 auto f=gzopen("reference/soundscape1750-150/oracle.jsonl.gz","rb");ck(f,"150 original1750 corpus");char buf[8192];std::string line;int rows=0,pcms=0;size_t samples=0;double error=0;sound::Field field;sound::Wildlife wildlife;
 World w;w.cols=128;w.rows=64;w.surface.assign(128,640);prairie::Life life;sail::Flock flock;
 while(gzgets(f,buf,sizeof buf)){line+=buf;if(line.back()!='\n')continue;auto j=web::Parser{line}.parse();line.clear();auto type=web::narrow(j.get(u"type").string);if(rows%600==0)std::cout<<"oracle row "<<rows<<" "<<type<<std::endl;auto n=[&](const char16_t*k){return j.get(k).number;};auto b=[&](const char16_t*k){return j.get(k).boolean;};
  if(type=="pcm"){auto raw=unbase64(web::narrow(j.get(u"pcm").string));int id=foley::index(web::narrow(j.get(u"id").string));ck(id>=0,"150 real cue in native bank");auto&p=foley::bank()[size_t(id)].pcm;ck(p.size()==size_t(n(u"samples"))&&raw.size()==p.size()*4,"150 original sample count");for(size_t k=0;k<p.size();++k){float expected;std::memcpy(&expected,&raw[k*4],4);double d=std::abs(double(p[k])-expected);error=std::max(error,d);ck(std::isfinite(p[k])&&d<2e-6,"150 unmodified original1750 PCM");}samples+=p.size();++pcms;
  }else if(type=="boot")ck(sound::bootCue(int(n(u"tile")))==web::narrow(j.get(u"id").string),"150 original all16tile boot mapping");
  else if(type=="field"){
   if(b(u"reset"))field.reset(uint32_t(n(u"seed")));ship::Flight s;s.phase=b(u"aboard")?"ready":"outside";s.x=1000;s.y=640+n(u"depth");s.altitude=n(u"altitude");ship::Passenger e;e.x=1000;e.y=s.y;e.h=48;weather::Field c;c.active=b(u"active");c.t=n(u"t");c.next=n(u"next");c.wind=n(u"wind");c.intensity=n(u"amount");c.kind=weather::Kind(int(n(u"k")));auto a=JourneySoundscape::exposure(w,s,e,c,b(u"moon"));eq(a.sky,n(u"sky"),"150 actual outdoors cover/cabin altitude/moon");eq(a.front,n(u"front"),"150 actual weather front");JourneySoundscape::Commands cmd;field.step(.05,a.sky,a.wind,a.front,a.amount,a.kind,cmd);if(cmd.size!=j.get(u"calls").values.size())std::cerr<<"field row "<<rows<<" sky="<<a.sky<<" drop="<<field.nextDrop<<"\n";calls150(cmd,j.get(u"calls"));ck(int(cmd.stop)==int(n(u"stops")),"150 original stop old precipitation on kit/sky change");
  }else{
   ck(type=="wildlife","150 known oracle row");if(b(u"reset"))wildlife.reset();life.groups.resize(4);flock.pairs.resize(4);auto&groups=j.get(u"groups").values;for(size_t g=0;g<4;++g){auto&v=groups[g];auto&group=life.groups[g];group.site.tx=flock.pairs[g].site.tx=int(v.get(u"site").get(u"tx").number);group.active=v.get(u"active").boolean;for(size_t k=0;k<3;++k){auto&a=group.herd[k];auto&r=v.get(u"herd").values[k];a.gait=r.get(u"gait").number;a.x=r.get(u"x").number;a.y=r.get(u"y").number;a.walk=r.get(u"walk").number;a.hidden=r.get(u"hidden").boolean;a.young=r.get(u"young").boolean;}for(size_t k=0;k<2;++k){auto&a=flock.pairs[g].birds[k];auto&r=v.get(u"birds").values[k];a.mode=web::narrow(r.get(u"mode").string);a.x=r.get(u"x").number;a.y=r.get(u"y").number;}}
   JourneySoundscape::Commands cmd;wildlife.step(w,life,flock,b(u"free"),true,{b(u"aboard")?n(u"sx"):n(u"px"),b(u"aboard")?n(u"sy"):n(u"py"),b(u"aboard")?0.:48.},cmd);calls150(cmd,j.get(u"calls"));
  }++rows;
 }gzclose(f);ck(line.empty()&&rows==4245&&pcms==29,"150 full original1750 trace/PCM consumed");std::cout<<"ORIGINAL1750 rows="<<rows<<" pcm="<<pcms<<" samples="<<samples<<" maxError="<<error<<'\n';
}
static void owner150(){
 auto state=surface::State::open(surface::FreshOrigin{41,"P2"}.native());state.access.phase="outside";state.player.putOnSurface(state.world,ship::foot(state.world,state.access.x));
 auto j=Journey::openInitialSurface(state.save(true,1));auto twin=JourneyArchive::decode(JourneyArchive::encode(*j));JourneySoundscape a;JourneyController::Result::GroundFeedback g;g.tick=true;g.generation=1;
 auto observe=[&]{auto before=JourneyArchive::encode(*j);auto out=a.observe(*j,1,&g,.05,true);ck(JourneyArchive::encode(*j)==before,"150 observer never mutates complete world/resources/RNG/archive");return out;};
 for(int k=0;k<150;++k){surface::TickInput i;i.dt=.05;i.width=674;i.height=445;i.aim.view={0,0,674,445};i.thrust=k<20?1:0;j->stepSurface(i);twin->stepSurface(i);++g.sequence;auto first=observe();ck(a.steps==uint64_t(k+1),"150 accepted clock observed once");auto duplicate=observe();ck(!duplicate.size&&a.steps==uint64_t(k+1),"150 duplicate accepted receipt cannot repeat ambient/jet/boot");ck(JourneyArchive::encode(*j)==JourneyArchive::encode(*twin),"150 sound on/off same actual owner resources RNG fauna climate terrain");auto before=a.steps;auto inert=a.observe(*j,1,&g,.05,false);ck(!inert.size&&a.steps==before,"150 redraw/rejected/UI action not acoustic time");ck(first.size<=32,"150 command memory bounded");}
 a.reset();++g.sequence;auto primed=observe();ck(!primed.size,"150 reset does not replay wind/precip history");auto bytes=JourneyArchive::encode(*j);auto restored=JourneyArchive::decode(bytes);ck(JourneyArchive::encode(*restored)==bytes,"150 audio requires no archive field");
 // Mixer callback is fixed storage, respects family gates and expires an absent
 // producer lease; it never invents gameplay or a map source for the EVA jet.
 foley::Mixer mixer;mixer.open=true;mixer.target.fill(1);mixer.levels.fill(1);mixer.driveJet(.8,false);ck(mixer.command&&mixer.lease>0,"150 real mixer jet producer lease");double peak=0;for(int k=0;k<7000;++k){double l=0,r=0;mixer.sample(l,r,foley::RATE);ck(std::isfinite(l)&&std::isfinite(r),"150 fixed callback finite");peak=std::max(peak,std::abs(l)+std::abs(r));}ck(peak>0&&mixer.lease<=0&&!mixer.command&&mixer.grains>0,"150 PCM jet audible then lease expires without game step");mixer.target[4]=0;mixer.driveJet(1,false);ck(!mixer.command&&mixer.power==0,"150 jet family0 cannot start producer");
}
#ifndef VY150_NO_MAIN
int main(){try{oracle150();owner150();std::cout<<"SOUNDSCAPE150_CPU_CASES_PASS checks="<<checks<<"\n";return 0;}catch(const std::exception&e){std::cerr<<"SOUNDSCAPE150_CPU_FAIL "<<e.what()<<'\n';return 1;}}
#endif
