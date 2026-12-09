#define main environment123_archival_main
#include "environment123_tests.cpp"
#undef main
#include "../src/journey_work_rig.hpp"
using Solar128=expedition::JourneySolarLight;
using Rig136=expedition::JourneyWorkRig;
struct Sound136 {int n=0;std::string cue="-";double gain=0,pan=0;void play(const char*c,double g,double p){++n;cue=c;gain=g;pan=p;}};
static void oracle136(){
 std::ifstream in("reference/rig137-136/steps.tsv");ck(bool(in),"136 original step corpus present");int id,k,last=-1,flags,live,reduce,gen,init,want,quiet,n;double clock,light,alt,ex,ey,sx,sy,dt,travel,pos,gain,pan;std::string phase,cue;Rig136 rig;size_t count=0,heard=0;
 while(in>>id>>k>>clock>>light>>phase>>alt>>flags>>ex>>ey>>sx>>sy>>dt>>live>>reduce>>gen>>init>>want>>quiet>>travel>>pos>>n>>cue>>gain>>pan){
  if(id!=last){rig.clear();last=id;}ship::Flight s;s.phase=phase;s.x=sx;s.y=sy;s.altitude=alt;s.inOrbit=flags&1;s.mooredWreck=flags&2;ship::Passenger e;e.x=ex;e.y=ey;Solar128::Visit visit;visit.inside=flags&4;visit.yard=flags&8;visit.air=flags&16;visit.transit=flags&32;visit.returning=flags&64;Sound136 sound;
  rig.step(s,e,1024,clock,light,gen,0,dt,live,sound,visit,reduce);
  if(rig.rig.initialized!=bool(init)||(init&&(rig.rig.want!=bool(want)||rig.rig.quiet!=bool(quiet)||std::abs(rig.rig.travel-travel)>=1e-13)))std::cerr<<"id="<<id<<" k="<<k<<" got="<<rig.rig.initialized<<","<<rig.rig.want<<","<<rig.rig.quiet<<","<<rig.rig.travel<<" want="<<init<<","<<want<<","<<quiet<<","<<travel<<'\n';
  ck(rig.rig.initialized==bool(init)&&(!init||(rig.rig.want==bool(want)&&rig.rig.quiet==bool(quiet)&&std::abs(rig.rig.travel-travel)<1e-13)),"136 initialized/want/quiet/travel exact unmodified original137");
  ck(std::abs(rig.position(s,clock,light,gen,0,visit)-pos)<1e-13,"136 rigPosition including interior fallback matches original");ck(sound.n==n&&sound.cue==cue&&std::abs(sound.gain-gain)<1e-13&&std::abs(sound.pan-pan)<1e-13,"136 servo identity/wrapped-distance gain/pan exact original137");++count;heard+=n;
 }ck(in.eof()&&count==1728&&heard>0,"136 consumes1728 sequential original steps with nonzero servos");
 std::ifstream mounts("reference/rig137-136/mounts.tsv");int dir;double t,tilt,engine;count=0;while(mounts>>t>>dir>>tilt>>engine){auto m=lighting::lampMount(360,320,dir,t,.6,tilt,engine,1.7);for(auto point:{m.pin,m.joint,m.eye})for(double coord:point){double expected;mounts>>expected;ck(std::abs(coord-expected)<1e-12,"136 moving pivot matches original lampMount");}++count;}ck(mounts.eof()&&count==84,"136 complete84 original moving mounts");
 // The newly consumed dimming threshold is the original hullLights expression.
 for(double t:{0.,.05,.12,.208,.5,1.}){ck(Rig136::amount(false,t)==0,"136 folding switches wash off immediately while fixture retracts");ck(std::abs(Rig136::amount(true,t)-clamp((t-.12)/.88,0.,1.))<1e-15,"136 original deployment wash threshold");}
 ship::Flight s;s.phase="outside";ship::Passenger e;Sound136 sound;rig.clear();rig.step(s,e,1024,720,1,1,0,.05,true,sound);ck(rig.rig.travel==1&&sound.n==0,"136 first nocturnal contact snaps silently");rig.step(s,e,1024,0,1,1,0,.05,true,sound);ck(rig.rig.travel==.87&&sound.n==1,"136 subsequent real target change retracts and plays");rig.fence();rig.step(s,e,1024,720,1,1,0,.05,true,sound);ck(sound.n==1&&rig.rig.travel==1,"136 explicit focus fence suppresses resume phantom");rig.step(s,e,1024,0,1,2,0,.05,true,sound);ck(sound.n==1&&rig.rig.travel==0,"136 reload generation snaps silently");rig.step(s,e,1024,720,1,2,1,.05,true,sound);ck(sound.n==1&&rig.rig.travel==1,"136 owner transition snaps without historical event");
 std::cout<<"RIG136_CPU_PASS checks="<<checks<<" ORIGINAL_STEPS1728_MOUNTS84=1\n";
}
int main(){try{oracle136();return 0;}catch(const std::exception&e){std::cerr<<"RIG136_CPU_FAIL "<<e.what()<<'\n';return 1;}}
