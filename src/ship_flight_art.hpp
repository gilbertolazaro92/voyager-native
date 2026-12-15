#pragma once
#include "ship_flight.hpp"
#include "ship_cabin.hpp"
//095 Original1.6.11 alondra_model articulated default-livery presentation.
// Pure reads: no simulation, resource publication, RNG, IO or GL calls.
namespace vy::ship::flight_art {
struct Pose {
 double time=0,gear=1,compression=0,engine=0,left=0,right=0,altitude=0,vx=0,rcs=0,tilt=0,ramp=0;
 double legL=0,legR=0,anchorL=0,anchorR=0;
 bool deck=false;Deck points{};CabinPose cabin;
};
inline Pose pose(const World&w,const Flight&s){
 Pose p;p.time=s.clock;p.gear=s.gear;p.compression=s.compression;p.engine=s.engine();p.left=s.leftPower;p.right=s.rightPower;p.altitude=s.altitude/MODEL_SCALE;p.vx=s.vx;p.rcs=s.rcs;p.tilt=s.tilt;p.ramp=s.ramp;p.deck=s.ramp>0;p.points=ship::deck(w,s.x,s.y);p.cabin=accessCabinPose(s);p.cabin.lights=s.aboard()&&s.gear>.05;
 double f=smooth(1-s.altitude/24),g=floor(w,s.x),l=f*std::max(0.,(skid(w,s.x,-1)-g)/MODEL_SCALE),r=f*std::max(0.,(skid(w,s.x,1)-g)/MODEL_SCALE);
 p.legL=std::min(16.,l);p.legR=std::min(16.,r);p.anchorL=std::max(0.,l-16);p.anchorR=std::max(0.,r-16);return p;
}
inline void validate(const Pose&p){
 for(double n:{p.time,p.gear,p.compression,p.engine,p.left,p.right,p.altitude,p.vx,p.rcs,p.tilt,p.ramp,p.legL,p.legR,p.anchorL,p.anchorR,p.cabin.time,p.cabin.hatch,p.cabin.pilot})if(!std::isfinite(n)||std::abs(n)>1e12)throw std::runtime_error("Invalid flight art pose");
 if(std::abs(p.compression)>4||std::abs(p.vx)>1e6||p.altitude>1e6||p.anchorL>1e6||p.anchorR>1e6||p.time<0||p.gear<0||p.gear>1||p.engine<0||p.engine>1||p.left<0||p.left>1||p.right<0||p.right>1||p.altitude<0||std::abs(p.rcs)>1||std::abs(p.tilt)>.2||p.ramp<0||p.ramp>1||p.legL<0||p.legL>16||p.legR<0||p.legR>16||p.anchorL<0||p.anchorR<0)throw std::runtime_error("Out of range flight art pose");
 if(p.deck)for(auto&q:p.points)for(double n:q)if(!std::isfinite(n)||std::abs(n)>1e6)throw std::runtime_error("Invalid flight art deck");
}
inline void bay(Ink&c,int side,double g,double comp){
 double x=side<0?-23:59,y=(side<0?-24:-31)+comp;
 P(c,{{x-13,y},{x-9,y-3},{x+10,y-3},{x+14,y},{x+9,y+4},{x-10,y+4}},K.ink);
 double split=jr(g*6);
 P(c,{{x-12,y},{x-7,y-2},{x-split,y-2},{x-split-1,y+2},{x-9,y+2}},K.mid);
 P(c,{{x+split,y-2},{x+10,y-2},{x+12,y},{x+8,y+2},{x+split,y+2}},K.steel);
 R(c,x-8,y-2,4,1,K.sun);R(c,x+6,y,3,1,K.flame);
}
inline void leg(Ink&c,int side,double gear,double compression,bool far,double extra=0){
 if(gear<.085)return;
 double rev=side<0?-1:1,g=smooth(gear),base=(side<0?-23:59)+(far?6:0),z=far?-4:0;
 Point hip{base,(side<0?-23.:-29.)+compression+z},knee{base+rev*mix(-9,10,g),mix(-30,-14,g)+compression*.55+z+g*extra*.3},foot{base+rev*mix(-22,25,g),mix(-31,-1,g)+z+g*extra};
 Point anchor{base-rev*11,-27+compression+z},piston{mix(knee[0],foot[0],.45),mix(knee[1],foot[1],.45)};
 bar(c,anchor,piston,2.1,K.ink);bar(c,anchor,piston,1,far?K.steel:K.sun);bar(c,hip,knee,3.7,K.ink);bar(c,hip,knee,2.3,far?K.steel:K.mid);bar(c,knee,foot,2.8,K.dark);bar(c,knee,foot,1.45,far?K.mid:K.ivory);bar(c,knee,{mix(knee[0],foot[0],.52),mix(knee[1],foot[1],.52)},2.1,far?K.steel:K.copper);joint(c,hip[0],hip[1],3);joint(c,knee[0],knee[1],2);
 double x=foot[0],y=foot[1];P(c,{{x-9,y-1},{x-3,y-3},{x+3,y-3},{x+10,y-1},{x+9,y+1},{x-9,y+1}},K.ink);L(c,x-6,y-1,x+6,y-1,far?K.mid:K.sun);R(c,x-2,y-3,4,2,K.steel);
}
inline void nozzle(Ink&c,double x,double y,double p,double /*time*/,bool near){
 P(c,{{x-9,y-9},{x+8,y-9},{x+7,y-4},{x+11,y+2},{x+9,y+5},{x-10,y+5},{x-12,y+2},{x-7,y-4}},K.ink);
 P(c,{{x-6,y-7},{x+5,y-7},{x+5,y-3},{x+9,y+1},{x-9,y+1},{x-5,y-4}},K.steel);
 for(int i=0;i<4;++i)L(c,x-5+i*3,y-4,x-7+i*4,y+1,near?K.mid:K.dark);
 R(c,x-9,y+2,18,2,p>.15?"#89959d":K.dark);
 if(p>.02){R(c,x-8,y+3,16,1,p>.35?"#a7e9d5":"#ce997f");R(c,x-4,y+3,8,1,p>.72?"#fff9e0":"#a7e9d5");}
 double d=jr(p*3);L(c,x-8,y-5,x-10-d,y+1,K.mid,2);L(c,x+7,y-5,x+8+d,y+1,K.dark,2);
}
inline void alphaPoly(Ink&c,std::initializer_list<Point>pts,const char*col,double alpha){
 // Original sets globalAlpha only for this impact plume.
 struct Restore {double&v;double old;~Restore(){v=old;}}restore{c.canvas.alpha,c.canvas.alpha};
 c.canvas.alpha=alpha;P(c,pts,col);
}
inline void exhaust(Ink&c,double x,double y,double p,double t,double limit,double vx,double offset){
 if(p<.035)return;
 double v=t*27+offset,f=std::sin(v)*.55+.45*std::sin(v*1.81),half=3+p*4.8,raw=5+38*p+(3+p*3)*f,len=std::min(std::max(2.,raw),std::max(3.,limit-y+1)),dx=-vx*.043+std::sin(v*.49)*1.2;
 P(c,{{x-half-2,y},{x+half+2,y},{x+half+2,y+4},{x+half*.65+dx,y+len*.61},{x+dx+1,y+len*.9},{x+dx-2,y+len},{x-half*.63+dx,y+len*.55},{x-half-2,y+5}},"#557aa3");
 P(c,{{x-half,y},{x+half,y},{x+half*.75,y+len*.38},{x+dx+1,y+len*.82},{x+dx-2,y+len*.91},{x-half*.8,y+len*.42}},"#69cdd1");
 P(c,{{x-half+1,y},{x+half-1,y},{x+half*.4,y+len*.38},{x+dx*.3,y+len*.66},{x-half*.45,y+len*.35}},"#c2f6e0");
 R(c,x-half+2,y,std::max(2,int(2*half-4)),2,"#fff6d7");
 if(p>.22){double scroll=std::fmod(t*3.2+offset,1.);for(int i=0;i<2;++i){double u=std::fmod(scroll*.46+i*.43+.12,1.),wide=std::max(1.,half*(1-u)*.67),yy=y+u*len,xx=x+u*dx;P(c,{{xx-wide,yy},{xx,yy-2},{xx+wide,yy},{xx,yy+2.1}},i?"#9be2db":"#d2f4df");}}
 if(p>.31){L(c,x-half*.35,y+len*.52,x+half*.3,y+len*.54,"#a7e8dd");if(raw>len+1)alphaPoly(c,{{x-4,y+len-4},{x+4,y+len-4},{x+13,y+len},{x+7,y+len+1},{x-15,y+len+1}},"#a6d4d4",.5*p);}
}
inline void lateral(Ink&c,double lateral,double t){
 if(std::abs(lateral)<=.06)return;
 bool rear=lateral>0;double ax=rear?-102:102,ay=rear?-52:-43,dir=rear?-1:1,l=5+13*std::abs(lateral)+2.8*std::sin(t*30);
 P(c,{{ax,ay-2},{ax+dir*l,ay-1},{ax+dir*(l-3),ay+1},{ax,ay+3}},"#70b6cb");L(c,ax,ay,ax+dir*l*.55,ay,"#d2f2dc",2);
}
// Nearest-neighbour rotation about original local(0,-53). No GPU texture/shader/FBO.
// tilt==0: el raster se mueve, no se copia (antes return por valor copiaba 320x320).
struct ArtStats{uint64_t renders=0,rotations=0,tiltZeroMoves=0;};
inline Raster rotate(Raster&&input,double tilt,double x,double y){
 if(!tilt)return std::move(input);Raster out(input.w,input.h);double co=std::cos(tilt),si=std::sin(tilt),pivotX=x,pivotY=y-53;
 for(int yy=0;yy<out.h;++yy)for(int xx=0;xx<out.w;++xx){double dx=xx+.5-pivotX,dy=yy+.5-pivotY,sx=pivotX+co*dx+si*dy,sy=pivotY-si*dx+co*dy;
  if(sx<0||sy<0||sx>=input.w||sy>=input.h)continue;int ix=int(std::floor(sx)),iy=int(std::floor(sy));auto a=(size_t(iy)*input.w+ix)*4,b=(size_t(yy)*out.w+xx)*4;std::copy_n(input.data.data()+a,4,out.data.data()+b);
 }return out;
}
inline Raster render(const Pose&o,CabinCompositor&cabin,ArtStats*stats=nullptr){
 validate(o);constexpr int W=320,H=320;constexpr double X=140,Y=128;
 int bodyY=jr(o.compression*4)+(o.engine>.74?jr(.57*std::sin(o.time*29)):0);
 Ink frame(258,177,126,119);leg(frame,-1,o.gear,bodyY,true,o.legL);leg(frame,1,o.gear,bodyY,true,o.legR);
 frame.y+=bodyY;exhaust(frame,-76,-17,o.left,o.time,o.altitude-bodyY,o.vx,2.4);exhaust(frame,35,-15,o.right,o.time,o.altitude-bodyY,o.vx,5.7);lateral(frame,o.rcs,o.time);
 // Cabin stage excludes its fixed gear1 bays; dynamic bays are drawn after translation restore.
 frame.canvas.image(cabin.get(o.cabin,false),0,bodyY);
 nozzle(frame,-76,-22,o.left,o.time,false);nozzle(frame,35,-20,o.right,o.time,true);
 for(int j=0;j<3;++j)R(frame,20+j*4,-31,3,1,o.engine>(j+1)*.22?"#a7e9d5":K.steel);
 frame.y-=bodyY;bay(frame,-1,o.gear,bodyY);bay(frame,1,o.gear,bodyY);
 Ink c(W,H,X,Y);c.canvas.image(frame.canvas.r,X-126,Y-119);
 for(auto a:{std::array<double,3>{-48,o.legL,o.anchorL},std::array<double,3>{84,o.legR,o.anchorR}}){double cx=a[0],extra=a[1],cable=a[2];if(cable>1&&o.gear>.95){double low=extra+cable;R(c,cx,extra,1,std::ceil(cable),K.steel);R(c,cx-2,extra,5,2,K.dark);R(c,cx-4,low-2,9,2,K.ink);R(c,cx-2,low-3,5,2,K.copper);}}
 leg(c,-1,o.gear,bodyY,false,o.legL);leg(c,1,o.gear,bodyY,false,o.legR);c.y+=bodyY;articulatedRamp(c,o.ramp,o.deck?&o.points:nullptr);
 auto result=rotate(std::move(c.canvas.r),o.tilt,X,Y);
 if(stats){++stats->renders;if(o.tilt)++stats->rotations;else++stats->tiltZeroMoves;}
 return result;
}
} // namespace vy::ship::flight_art
