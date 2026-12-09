#pragma once
#include "journey_music.hpp"
namespace vy::expedition::music134 {
constexpr int Rate=22050,TableSize=1024;
constexpr double Tau=6.2831853071795864769;
// Built once BEFORE opening SDL device. Mip tables bound harmonics below Nyquist;
// no allocation, filesystem, locks or unbounded catch-up in audio callback.
struct Tables {
 std::array<std::array<std::array<float,TableSize>,8>,3>wave{};
 Tables(){for(int band=0;band<8;++band)for(int x=0;x<TableSize;++x){double p=Tau*x/TableSize,saw=0,triangle=0;for(int n=1;n<=(1<<band);++n){double s=std::sin(p*n);saw+=s/n;if(n&1)triangle+=((n%4==1)?1:-1)*s/(n*n);}wave[0][band][x]=float(std::sin(p));wave[1][band][x]=float(triangle*8/(Tau*Tau/4));wave[2][band][x]=float(saw*2/(Tau/2));}}
 double at(int type,int band,double phase)const{double p=phase*TableSize;int i=int(p);double f=p-i;return wave[type][band][i%TableSize]*(1-f)+wave[type][band][(i+1)%TableSize]*f;}
};
inline const Tables&tables(){static const Tables t;return t;}
struct Filter {
 double b0=1,b1=0,b2=0,a1=0,a2=0,z1=0,z2=0;
 void lowpass(double hz,double q){double w=Tau*hz/Rate,c=std::cos(w),a=std::sin(w)/(2*q),norm=1/(1+a);b0=(1-c)*.5*norm;b1=(1-c)*norm;b2=b0;a1=-2*c*norm;a2=(1-a)*norm;}
 double sample(double x){double y=b0*x+z1;z1=b1*x-a1*y+z2;z2=b2*x-a2*y;return y;}
};
struct Voice {
 bool used=false;int lane=0,type0=0,type1=0,band0=0,band1=0,oscillators=2;uint64_t serial=0;
 Instrument instrument=Pad;int age=0,delay=0,end=0,sweepEnd=0;double phase0=0,phase1=0,hz0=0,hz1=0,sweepRatio=1,attack=0,sustain=0,release=0,hold=0,decay=1,envelopeValue=.0001;Filter filter;
 static int band(double hz){int b=0;double cap=Rate*.48/std::max(1.,hz);while(b<7&&(1<<(b+1))<=cap)++b;return b;}
 void start(int slot,uint64_t id,Note n){
  *this=Voice{};used=true;lane=slot;serial=id;instrument=n.instrument;delay=int(std::round(.012*Rate));end=int(std::ceil((n.duration+.08)*Rate));hz0=n.frequency;hz1=hz0;
  auto detune=[](double hz,double cents){return hz*std::pow(2.,cents/1200.);};
  switch(n.instrument){
   case Flute:type1=1;hz1=detune(hz0*2,-4);filter.lowpass(2100,.5);attack=.055;sustain=n.amplitude*.54;release=n.duration*.74;break;
   case Strings:type0=type1=2;hz1=detune(hz0,5);hz0=detune(hz0,-5);filter.lowpass(1180,.7);attack=.16;sustain=n.amplitude*.23;release=n.duration*.95;break;
   case Marimba:hz1=detune(hz0*3.01,-2);attack=.008;sustain=n.amplitude*.68;release=std::max(.16,n.duration*.62);break;
   case Percussion:type0=1;oscillators=1;hz0*=1.35;sweepEnd=int(std::round(std::min(.2,n.duration*.55)*Rate));sweepRatio=std::pow(std::max(38.,n.frequency*.48)/hz0,1./std::max(1,sweepEnd));end=int(std::ceil(std::min(.34,n.duration+.06)*Rate));attack=.004;sustain=n.amplitude*.6;release=std::min(.28,n.duration*.72);break;
   case CrystalTone:hz1=detune(hz0*2.76,3);attack=.01;sustain=n.amplitude*.4;release=std::max(.28,n.duration*1.1);break;
   case Drip:oscillators=1;hz0*=1.12;sweepEnd=int(std::round(.13*Rate));sweepRatio=std::pow(std::max(90.,n.frequency*.68)/hz0,1./sweepEnd);attack=.004;sustain=n.amplitude*.35;release=std::max(.22,n.duration*.82);break;
   case Pad:type0=2;type1=1;hz1=detune(hz0*1.005,7);hz0=detune(hz0,-7);filter.lowpass(760,.55);attack=.25;sustain=n.amplitude*.16;release=n.duration*.9;break;
  }
  band0=band(hz0);band1=band(hz1);hold=std::max(.015,release*.35);decay=std::pow(.0001/sustain,1./std::max(1.,(release-hold)*Rate));
 }
 double sample(){
  if(!used)return 0;if(delay>0){--delay;return 0;}if(age>=end){used=false;return 0;}
  const auto&t=tables();double v=t.at(type0,band0,phase0);if(oscillators==2)v+=t.at(type1,band1,phase1);
  phase0+=hz0/Rate;phase0-=std::floor(phase0);phase1+=hz1/Rate;phase1-=std::floor(phase1);if(age<sweepEnd)hz0*=sweepRatio;
  double time=double(age)/Rate;if(time<=attack)envelopeValue=.0001+(sustain-.0001)*time/attack;else if(time<=attack+hold)envelopeValue=sustain;else if(time<attack+release)envelopeValue*=decay;else envelopeValue=.0001;
  ++age;return filter.sample(v)*envelopeValue;
 }
};
struct Mixer {
 Sequencer sequencer;std::array<Voice,48> voices{};double now=0,lease=0;bool leased=false;uint64_t started=0,dropped=0;double peak=0;
 void clear(){sequencer.clear();for(auto&v:voices)v.used=false;lease=0;leased=false;peak=0;}
 void select(Theme theme,uint32_t seed){sequencer.select(theme,seed,now);lease=.18;leased=theme!=None;}
 void play(int slot,uint64_t serial,Note note){for(auto&v:voices)if(!v.used){v.start(slot,serial,note);++started;return;}++dropped;}
 double sample(){constexpr double dt=1./Rate;
  if(leased){lease=std::max(0.,lease-dt);if(lease<=0){sequencer.stop(now);leased=false;}}
  sequencer.tick(now,[&](int slot,uint64_t serial,Note note){play(slot,serial,note);});
  double out=0;for(auto&v:voices)if(v.used){const auto&l=sequencer.lanes[v.lane];if(!l.used||l.serial!=v.serial){v.used=false;continue;}out+=v.sample()*l.gain;}
  now+=dt;peak=std::max(peak,std::abs(out));return out;
 }
};
} // namespace vy::expedition::music134
