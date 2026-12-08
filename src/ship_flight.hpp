#pragma once
#include "ship_access.hpp"
//073 Ship1.6.11 physical flight integrated with existing dry ground access.
// No public arrive/restore-to-orbit privilege; transient FX/render are not simulated here.
namespace vy::ship {
inline constexpr double SPACE_ALT=1150,SPACE_FADE=260;
struct Flight:Access {
 double vx=0,vy=0,gear=1,leftPower=0,rightPower=0,compression=0,rcs=0,tilt=0,targetY=0,fromH=0,descT=1,flareH=9*MODEL_SCALE,brakeGear=0,trips=0,altitude=0,spaceBlend=0;
 bool inOrbit=false,emergency=false,padDeparture=false;
 static double unit(double x){return clamp(x,0.,1.);}
 static double approach(double a,double b,double rate,double dt){return a+(b-a)*(1-std::exp(-rate*dt));}
 static bool ground(const std::string&m){return accessPhase(m)||m=="ignition"||m=="touchdown";}
 static double duration(const std::string&m){return m=="ignition"?1.62:m=="lift"?2.64:m=="braking"?.89:m=="flare"?.86:m=="touchdown"?1.08:1;}
 explicit Flight(const Access&a={}):Access(a),targetY(a.y){}
 double engine()const{return (leftPower+rightPower)/2;}
 bool canNavigate()const{return !mooredWreck&&phase=="flight"&&inOrbit&&fuel>0&&!emergency;}
 void altitudeAt(const World&w){altitude=std::max(0.,floor(w,x)-y);if(altitude>80)padDeparture=false;spaceBlend=unit((altitude-(SPACE_ALT-SPACE_FADE))/SPACE_FADE);if(altitude>=SPACE_ALT)inOrbit=true;else if(altitude<SPACE_ALT-SPACE_FADE)inOrbit=false;}
 void enter(const std::string&m){padDeparture=m=="flight"&&phase=="lift";Access::enter(m);}
 bool launch(){if(!seated()||!aboard()||altitude>.05||hatch>.001||ramp>.001||pilot<.999||fuel<8)return false;emergency=false;enter("ignition");return true;}
 void braking(){brakeGear=gear;enter("braking");}
 bool land(){if(phase!="flight")return false;braking();return true;}
 bool exit(){if(!seated()||altitude>.05||engine()>.01||gear<.999)return false;enter("opening");return true;}
 bool context(const World&w,Passenger&p){if(free())return board(w,p);if(phase=="approach")return cancel();return exit();}
 bool primary(){return seated()?launch():land();}
 void drift(const World&w,double dx){int steps=std::max(1,int(std::ceil(std::abs(dx)/4)));for(int i=0;i<steps;++i){double next=wrap(x+dx/steps,w.width());if(y>floor(w,next)-1){vx=0;break;}x=next;}}
 void forceLanding(){if(emergency)return;emergency=true;leftPower=rightPower=rcs=0;if(phase=="ignition"||(phase=="lift"&&altitude<.05)){gear=1;compression=0;enter("touchdown");}else if(phase=="lift"||phase=="flight")braking();}
 int clearSide(const World&w,const Reservations&r)const{for(double d=1;d<=w.width()/2;d+=8){if(!blocked(w,x+d,164,r))return 1;if(!blocked(w,x-d,164,r))return -1;}return 1;}
 void step(const World&w,Passenger&p,double dt,double axisX=0,double axisY=0,const Reservations&r={}){
  if(!std::isfinite(dt)||dt<=0||dt>1||!std::isfinite(axisX)||!std::isfinite(axisY)||std::abs(axisX)>1||std::abs(axisY)>1)throw std::runtime_error("Invalid physical flight input");
  altitudeAt(w);
  if(accessPhase(phase)){Access::step(w,p,dt);altitudeAt(w);return;}
  if(phase!="ignition"&&phase!="lift"&&phase!="flight"&&phase!="braking"&&phase!="descent"&&phase!="flare"&&phase!="touchdown")throw std::runtime_error("Invalid physical flight phase");
  clock+=dt;p.t+=dt;
  if(fuel<=0&&(phase=="ignition"||phase=="lift"||phase=="flight"||phase=="braking"||phase=="descent"||phase=="flare"))forceLanding();
  elapsed+=dt;const auto m=phase;double u=unit(elapsed/(m=="descent"?descT:duration(m))),oldY=y;
  if(ground(m))y=floor(w,x);
  if(m=="ignition"){
   leftPower=.92*smooth((u-.09)/.91);rightPower=.91*smooth((u-.25)/.75);compression=.42*std::sin(u*3.141592653589793);
   if(u>=1){compression=0;enter("lift");}
  }else if(m=="lift"){
   y=floor(w,x)-83*MODEL_SCALE*smooth(u);gear=1-smooth((u-.26)/.53);leftPower=unit(.92+.08*std::sin(3.141592653589793*u*2)-.54*smooth((u-.53)/.47));rightPower=leftPower*(.977+.023*std::cos(clock*8));
   if(u>=1){gear=vy=0;targetY=y;enter("flight");}
  }else if(m=="flight"){
   double high=smooth((altitude-90)/480),maxV=mix(54,190,high),oldVx=vx;
   if(std::abs(axisX)>.16||axisY>.16)padDeparture=false;
   double req=axisX*mix(104,172,high),acc=axisX?77:61;vx+=clamp(req-vx,-acc*dt,acc*dt);drift(w,vx*dt);
   double ax=(vx-oldVx)/dt;rcs=approach(rcs,clamp(ax/76,-1.,1.),8,dt);tilt=approach(tilt,clamp(-ax*.00105-vx*.00021,-.109,.109),3.2,dt);
   double support=floor(w,x)-(blocked(w,x,164,r)?72:0);targetY=std::min(support-23*MODEL_SCALE,targetY+axisY*maxV*dt);
   double limit=mix(70,255,high),ay=clamp((targetY+.3*std::sin(clock*1.6)-y)*4.2-vy*3.15,-limit,limit);vy=clamp(vy+ay*dt,-maxV*1.2,maxV*1.2);y=std::min(support-2,y+vy*dt);
   double power=clamp((52-ay)/141,.1,.96);leftPower=unit(power+tilt*.53);rightPower=unit(power-tilt*.53);
   if(axisY>.32&&support-y<26*MODEL_SCALE)land();
  }else if(m=="braking"){
   if(blocked(w,x,164,r)){int side=clearSide(w,r);y=std::min(y,floor(w,x)-74);vx=0;drift(w,side*110*dt);}else drift(w,vx*dt);
   vx=approach(vx,0,5.8,dt);vy=approach(vy,0,5.5,dt);y=std::min(floor(w,x),y+vy*dt);tilt=approach(tilt,0,5.8,dt);rcs=approach(rcs,-(vx>0?1:vx<0?-1:0)*unit(std::abs(vx)/50),7,dt);
   gear=mix(brakeGear,std::max(brakeGear,.48),smooth(u));leftPower=rightPower=.4;
   if(u>=1&&!blocked(w,x,164,r)){vx=vy=tilt=rcs=0;fromH=std::max(0.,floor(w,x)-y);flareH=std::min(fromH,9*MODEL_SCALE);brakeGear=gear;descT=1.65+fromH/mix(92*MODEL_SCALE,182,smooth((fromH-100)/570));enter("descent");}
  }else if(m=="descent"){
   y=floor(w,x)-mix(fromH,flareH,smooth(u));gear=mix(brakeGear,1,smooth(u/.54));leftPower=.26+.24*smooth((u-.6)/.4);rightPower=leftPower*.99;if(u>=1){gear=1;enter("flare");}
  }else if(m=="flare"){
   y=floor(w,x)-flareH*(1-smooth(u));leftPower=.45+.14*std::sin(3.141592653589793*u);rightPower=leftPower*.97;if(u>=1){++trips;enter("touchdown");}
  }else if(m=="touchdown"){
   compression=.98*std::sin(3.141592653589793*unit(elapsed/.5))+.26*std::sin(3.141592653589793*unit((elapsed-.51)/.38));leftPower=.44*(1-smooth(u/.6));rightPower=.44*(1-smooth((u-.06)/.64));if(u>=1){leftPower=rightPower=compression=0;emergency=false;enter("landed");}
  }
  if((m=="lift"||m=="descent"||m=="flare")&&phase!="flight")vy=(y-oldY)/dt;
  if(ground(phase))vy=0;
  altitudeAt(w);
  if(emergency)leftPower=rightPower=rcs=0;
  else if(engine()>0){fuel=std::max(0.,fuel-dt*(6.5*engine()+std::abs(rcs)*.7));if(fuel<=0)forceLanding();else if(phase=="flight"&&altitude>700&&!axisX&&!axisY)fuel=std::min(100.,fuel+2.4*dt);}
  else if(free()||seated())fuel=std::min(100.,fuel+20*dt);
  if(aboard()){p.x=x;p.y=y-24*MODEL_SCALE;p.vx=p.vy=p.power=0;p.fallStartY=p.y;}
 }
};
} // namespace vy::ship
