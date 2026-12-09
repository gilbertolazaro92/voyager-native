#pragma once
#include "core.hpp"
#include <array>
namespace vy::expedition::music134 {
// Private presentation state: independent of simulation RNG and saved clocks.
enum Theme:int {None=-1,Template,Desert,Tundra,Volcanic,Crystal,Barren,Prairie,HotWaste,IceWaste,Regolith,Cave};
enum Instrument:int {Flute,Strings,Marimba,Percussion,CrystalTone,Drip,Pad};
inline constexpr const char* names[]={"TEMPLATE","DESERT","TUNDRA","VOLCANIC","CRYSTAL","BARREN","PRAIRIE","HOT_WASTE","ICE_WASTE","REGOLITH","CAVE"};
struct Profile {bool styleB;std::array<Instrument,3> instruments;int count;double root,density;};
inline constexpr Profile profiles[]={
 {false,{Marimba,Flute,Strings},3,164.81,.7},{true,{Pad,CrystalTone},2,123.47,.46},
 {true,{Pad,CrystalTone},2,110,.4},{false,{Strings,Percussion},2,103.83,.56},
 {true,{CrystalTone,Pad},2,155.56,.68},{true,{Pad,CrystalTone},2,82.41,.25},
 {false,{Strings,Flute,Marimba},3,146.83,.78},{false,{Strings,Percussion},2,110,.54},
 {true,{Pad,CrystalTone},2,130.81,.48},{false,{Strings,Percussion},2,98,.38},
 {true,{Pad,CrystalTone},2,65.41,.27}};
inline uint32_t seedOf(const char*s){uint32_t n=2166136261u;for(;*s;++s)n=(n^uint8_t(*s))*16777619u;return n;}
// Decimal formatting without strings/locale/allocation, also safe in callback.
inline void key(char*out,uint32_t seed,Theme t,int bar=-1){char digits[16];int n=0;do{digits[n++]=char('0'+seed%10);seed/=10;}while(seed);int k=0;while(n)out[k++]=digits[--n];out[k++]=':';for(const char*p=names[int(t)];*p;++p)out[k++]=*p;if(bar>=0){out[k++]=':';n=0;unsigned v=unsigned(bar);do{digits[n++]=char('0'+v%10);v/=10;}while(v);while(n)out[k++]=digits[--n];}out[k]=0;}
struct Note {Instrument instrument=Pad;double frequency=0,duration=0,amplitude=0;};
struct Lane {
 bool used=false,retiring=false;Theme theme=None;uint32_t seed=0;Rng rng{1};int step=0,bar=0;
 uint64_t serial=0;double nextBeat=0,nextDrip=0,gain=0,from=0,to=0,fadeAt=0,fadeSeconds=0,retireAt=0;
 double volume(double now)const{double t=fadeSeconds>0?std::clamp((now-fadeAt)/fadeSeconds,0.,1.):1;return from+(to-from)*t;}
 void fade(double now,double target,double seconds){from=volume(now);to=target;fadeAt=now;fadeSeconds=seconds;}
 template<class Sink>void beat(double now,Sink&&emit){
  static constexpr int scale[]={0,2,3,5,7,10,12,14,15,17,19},caveScale[]={0,1,3,5,6,8,10,12,13,15,17};
  const int*s=theme==Cave?caveScale:scale;const auto&p=profiles[int(theme)];
  int degree=s[(step*2+int(std::floor(rng.next()*4)))%11];double octave=step%8==0?.5:1;
  Instrument main=p.instruments[(step+(rng.next()<.28?1:0))%p.count];double melodic=p.root*std::pow(2.,degree/12.)*octave;
  auto tone=[&](double f,Instrument i,double d,double a){emit(Note{i,f,d,a});};
  if(theme==Cave){
   if(step%4==0)tone(p.root*.5,Pad,1.05,.2);
   if(step%2==1&&rng.next()<p.density)tone(melodic,main,.92,.22);
   if(now>=nextDrip){tone(440+rng.next()*180,Drip,.4,.16);nextDrip=now+4.8+rng.next()*5.8;}
  }else{
   if(step%4==0)tone(p.root*.5,p.styleB?Pad:Strings,.76,.24);
   if(rng.next()<p.density)tone(melodic,main,step%8==7?.62:.48,.32);
   if(step%4==2&&rng.next()<p.density*.68){Instrument color=Percussion;for(int j=0;j<p.count;++j)if(p.instruments[j]==CrystalTone)color=CrystalTone;for(int j=0;j<p.count;++j)if(p.instruments[j]==Marimba)color=Marimba;tone(p.root*std::pow(2.,s[(degree+4)%11]/12.),color,.32,.19);}
  }
  step=(step+1)%8;if(!step){char text[64];key(text,seed,theme,bar);rng=Rng(seedOf(text));bar=(bar==2147483647?0:bar+1);}
 }
};
struct Sequencer {
 std::array<Lane,4> lanes{};int current=-1;uint64_t serial=0,notes=0,droppedLanes=0;
 void clear(){for(auto&l:lanes)l=Lane{};current=-1;}
 void stop(double now,double seconds=.18){for(auto&l:lanes)if(l.used&&!l.retiring){l.fade(now,0,seconds);l.retiring=true;l.retireAt=now+seconds+.08;}current=-1;}
 void select(Theme theme,uint32_t seed,double now){
  if(theme<Template||theme>Cave){stop(now);return;}
  if(current>=0&&lanes[current].seed==seed&&lanes[current].theme==theme)return;
  if(current>=0){auto&old=lanes[current];old.fade(now,0,3);old.retiring=true;old.retireAt=now+3.08;}
  int slot=-1;for(int i=0;i<4;++i)if(!lanes[i].used){slot=i;break;}
  if(slot<0){slot=0;for(int i=1;i<4;++i)if(lanes[i].serial<lanes[slot].serial)slot=i;++droppedLanes;}
  auto&l=lanes[slot];l=Lane{};l.used=true;l.theme=theme;l.seed=seed;l.serial=++serial;l.fadeAt=now;l.fadeSeconds=3;l.to=.16;
  char text[64];key(text,seed,theme);l.rng=Rng(seedOf(text));l.nextBeat=now+.08;l.nextDrip=now+2.8+l.rng.next()*3.5;current=slot;
 }
 template<class Sink>void tick(double now,Sink&&sink){
  for(size_t i=0;i<lanes.size();++i){auto&l=lanes[i];if(!l.used)continue;if(l.retiring&&now>=l.retireAt){l.used=false;continue;}
   l.gain=l.volume(now);if(l.retiring||int(i)!=current)continue;
   if(now+1e-10>=l.nextBeat){l.nextBeat=now+.72;l.beat(now,[&](Note n){++notes;sink(int(i),l.serial,n);});}
  }
 }
};
} // namespace vy::expedition::music134
