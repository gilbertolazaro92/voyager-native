#include "../src/journey_music_synth.hpp"
#include "../src/journey_music_theme.hpp"
#include <cstdlib>
#include <new>
#include <iostream>
static bool watch134=false;static size_t alloc134=0;
void*operator new(std::size_t n){if(watch134)++alloc134;if(void*p=std::malloc(n?n:1))return p;throw std::bad_alloc();}
void operator delete(void*p)noexcept{std::free(p);}void operator delete(void*p,std::size_t)noexcept{std::free(p);}
using namespace vy;using namespace vy::expedition;using namespace vy::expedition::music134;
static size_t checks134=0;static void check134(bool b,const char*m){++checks134;if(!b)throw std::runtime_error(m);}
static Theme theme134(std::string s){for(int i=0;i<=Cave;++i)if(s==names[i])return Theme(i);return None;}
static Instrument instrument134(std::string s){static const char*n[]={"flute","strings","marimba","percussion","crystal","drip","pad"};for(int i=0;i<7;++i)if(s==n[i])return Instrument(i);throw std::runtime_error("unknown instrument");}
static World world134(uint32_t seed,int mask){World w;w.seed=seed;w.cols=64;w.rows=96;w.tiles.resize(64*96);w.original=w.tiles;w.surface.assign(64,mask==3?640:192);for(int y=0;y<96;++y)for(int x=0;x<64;++x)w.tiles[y*64+x]=mask==1?3:mask==2&&(x+y)%3==0?3:0;return w;}
static void differential134(){
 std::ifstream file("reference/music137-134/notes.tsv");check134(bool(file),"134 original note oracle present");size_t total=0;int caseId=0;
 for(uint32_t seed:{0u,1u,41u,4294967295u})for(int theme=0;theme<=Cave;++theme){Lane l;l.theme=Theme(theme);l.seed=seed;char text[64];key(text,seed,l.theme);l.rng=Rng(seedOf(text));l.nextDrip=2.8+l.rng.next()*3.5;
  for(int k=0;k<48;++k){double now=.08+k*.72;int step=l.step;l.beat(now,[&](Note n){int id,expectedStep;double time,f,d,a;std::string i;check134(bool(file>>id>>expectedStep>>time>>i>>f>>d>>a),"134 complete oracle note row");check134(id==caseId&&expectedStep==step&&std::abs(time-now)<1e-12&&instrument134(i)==n.instrument,"134 exact original seed/theme/bar/RNG order/instrument");check134(std::abs(n.frequency-f)<1e-10&&n.duration==d&&n.amplitude==a,"134 original pitch duration amplitude and cave drips");++total;});}++caseId;
 }
 std::string extra;check134(total==1792&&!(file>>extra),"134 all1792 original notes consumed, no extras");
 std::ifstream gains("reference/music137-134/gains.tsv");Sequencer q;double now,expected;std::string theme,current;uint32_t seed;int count;size_t rows=0;
 while(gains>>now>>theme>>seed>>current>>count>>expected){q.tick(now,[](int,uint64_t,Note){});q.select(theme134(theme),seed,now);int used=0;double sum=0;for(auto&l:q.lanes)if(l.used){++used;sum+=l.volume(now);}check134(used==count&&std::abs(sum-expected)<1e-12,"134 real original class interrupted3s ramps/stop.18/retirement");check134((q.current<0?None:q.lanes[q.current].theme)==theme134(current),"134 original current theme during retirement");++rows;}check134(rows==9&&gains.eof(),"134 all gain traces consumed");
 std::ifstream natural("reference/music137-134/natural.tsv");int x,y,want;rows=0;std::vector<float>crust(64,192);
 while(natural>>seed>>x>>y>>want){auto w=world134(seed,0);check134(naturalCaveAt(w,crust,x,y)==bool(want),"134 unmodified original naturalCaveAt noise/depth/wrap/bedrock");++rows;}check134(rows==2352&&natural.eof(),"134 all natural cave oracle cases");
 std::ifstream themes("reference/music137-134/themes.tsv");int mask,gate;double px,py;std::string selected;rows=0;
 std::vector<generation::Biome>biomes;for(int c=0;c<64;++c)biomes.push_back(generation::Biome((c/7)%10));
 while(themes>>seed>>mask>>px>>py>>gate>>selected){auto w=world134(seed,mask);ship::Passenger e;e.x=px;e.y=py;e.h=49.6;Theme got=gate&12?None:themeAt(w,crust,biomes,e,!(gate&1),gate&2);check134(got==theme134(selected),"134 verbatim soundscape/lampArea/biomeBlendAt surface/cave/dug shaft/closed/orbit/yard/interior");++rows;}check134(rows==3840&&themes.eof(),"134 all original theme cases");
}
static void synth134(){
 (void)tables();for(int i=0;i<7;++i){Voice v;v.start(0,1,{Instrument(i),220,.48,.32});double energy=0,peak=0;for(int k=0;k<2*Rate;++k){double n=v.sample();check134(std::isfinite(n)&&std::abs(n)<1,"134 native instrument finite bounded PCM");energy+=n*n;peak=std::max(peak,std::abs(n));}check134(energy>.001&&peak>.002&&!v.used,"134 all seven real synthesized timbres release to silence");}
 Mixer m;m.select(Prairie,41);double energy=0;size_t before=alloc134;watch134=true;for(int k=0;k<4*Rate;++k){if(k%(Rate/10)==0)m.select(Prairie,41);double n=m.sample();if(!std::isfinite(n)||std::abs(n)>1)throw std::runtime_error("134 bounded sequenced PCM");energy+=n*n;}watch134=false;check134(alloc134==before,"134 scheduling/voice sampling/table access no heap allocations");check134(energy>.01&&m.started>0&&m.sequencer.serial==1&&m.peak>0,"134 real sequenced audio with single lane on repeated sync");
 before=alloc134;watch134=true;for(int k=0;k<Rate;++k){if(k%2205==0)m.select(Theme((k/2205)%11),uint32_t(k));m.sample();}watch134=false;check134(alloc134==before,"134 changing themes/crossfades/voice retirement also zero allocation");
 for(int k=0;k<Rate;++k)m.sample();check134(m.sequencer.current<0,"134 host stall lease expires independently of world frames");for(int k=0;k<Rate;++k)check134(m.sample()==0,"134 retired lease tail reaches exact silence");
 m.select(Cave,0);for(int k=0;k<Rate/8;++k)m.sample();auto starts=m.started;m.clear();for(int k=0;k<Rate/4;++k)check134(m.sample()==0,"134 mute/focus/generation clear drops tails immediately");check134(m.started==starts,"134 clear never replays or reschedules old notes");
 auto droppedLanes=m.sequencer.droppedLanes;for(int k=0;k<20;++k)m.select(Theme(k%11),uint32_t(k));check134(m.sequencer.droppedLanes==droppedLanes+16,"134 rapid transitions bounded to four lanes, oldest audit-only discard");int slot=m.sequencer.current;auto id=m.sequencer.lanes[slot].serial;for(int i=0;i<49;++i)m.play(slot,id,{Pad,220,.5,.3});check134(m.dropped==1,"134 bounded48voice pool refuses49 without allocating");m.clear();m.select(Theme(999),0);check134(m.sequencer.current<0,"134 invalid theme stops without indexing profile");
 auto w=world134(1,0);std::vector<float>crust(64,192);std::vector<generation::Biome>b(64,generation::Prairie);ship::Passenger e;e.x=1;e.y=192;check134(themeAt(w,crust,b,e,true,false)==Prairie,"134 valid surface starts music");e.x=NAN;check134(themeAt(w,crust,b,e,true,false)==None,"134 nonfinite actor ignored");e.x=1;e.y=1e12;check134(themeAt(w,crust,b,e,true,false)==None,"134 out of range actor ignored before integer conversion");
}
int main(){try{differential134();synth134();std::cout<<"MUSIC134_CPU_PASS checks="<<checks134<<" NOTES1792_THEMES3840_NATURAL2352_GAIN9 ZERO_CALLBACK_ALLOC=1\n";return 0;}catch(const std::exception&e){watch134=false;std::cerr<<"MUSIC134_CPU_FAIL checks="<<checks134<<" "<<e.what()<<'\n';return 1;}}
