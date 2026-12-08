#pragma once
#include "watch_runtime.hpp"
#include "eva_art.hpp"
#include "pc_controls.hpp"
// PC-only watch_room.sight + foot_aim, with a CPU adapter to stepWatch054.
// No rasterization, SDL sampling, GL, touch input, App scene binding or save IO.
namespace vy::watchroom::pc {
inline constexpr double PI=3.141592653589793,DEG=PI/180;
struct Deck {
 double x=0,time=0,phase=0,walk=0;
 int direction=1;
 bool site=true,orbital=false,lamp=false;
};
struct Viewport {double rendererW=480,rendererH=270,worldW=480,worldH=270;};
struct Controls {
 vy::pc::Mode mode=vy::pc::Mode::Keys;
 std::array<double,2> stick{};
 std::optional<std::array<double,2>> pointer;
 bool mouseDown=false,modePressed=false,held=false,visible=true;
};
struct Memory {std::optional<std::array<double,2>> padAim;};
inline eva::Pose deckPose(const Deck &d,bool fire){eva::Pose p;p.time=d.time;p.phase=d.phase;p.walk=d.walk;p.direction=d.direction;p.lamp=d.site||d.orbital?int(d.lamp):-1;p.tool=fire?0:-1;return p;}
inline double footAngle(double raw,int face,double x,double y,const Shape &b,const Guard &g,const Frame &fr,double h){
 if(g.hp<=0)return raw;
 double dx=b.x-x,forward=face*dx,dy=b.y-y,d=dx*dx+dy*dy;
 if(!(forward>0&&d>0&&d<=208*208))return raw;
 double gap=std::atan2(dy,forward)-raw,error=std::abs(gap);
 if(error>=12*DEG||b.x<fr.origin||b.x>=fr.origin+fr.view||b.y+fr.floor<0||(b.y+fr.floor)*fr.sc>=h)return raw;
 double edge=std::min(1.,(12*DEG-error)/(4*DEG));
 return raw+sign(gap)*std::min(6*DEG,error*.78)*edge;
}
inline double barrelAngle(double raw){return (2*roundJS(raw*90/PI)*PI)/180;}
// JS Math.hypot scaled compensated sum: std::hypot may differ by one ulp at .22.
inline double stickLength(double x,double y){
 double high=std::max(std::abs(x),std::abs(y));if(high==0)return 0;
 double sum=0,correction=0;
 for(double a:{x,y}){double n=std::abs(a)/high,q=n*n-correction,next=sum+q;correction=(next-sum)-q;sum=next;}
 return std::sqrt(sum)*high;
}
// Same transformed endpoint as tool.js, but no sprite/cache construction in an aim query.
inline std::array<double,2> muzzle(const std::array<double,2> &hand,int face,double angle){
 double deg=2*roundJS(clamp(angle*180/PI,-90.,90.)/2),a=deg*PI/180,cs=std::cos(a),sn=std::sin(a);
 double x=24+cs*14-sn*(-2),y=26+sn*14+cs*(-2);
 return {roundJS(hand[0])+face*(x-24),roundJS(hand[1])+y-26};
}
inline void validate(const Deck &d,const Viewport &v,const Controls &c,const Memory &m){
 if(!std::isfinite(d.x)||!std::isfinite(d.time)||!std::isfinite(d.phase)||!std::isfinite(d.walk)||(d.direction!=1&&d.direction!=-1)||!std::isfinite(v.rendererW)||v.rendererW<=0||!std::isfinite(v.rendererH)||v.rendererH<=0||!std::isfinite(v.worldW)||v.worldW<=0||!std::isfinite(v.worldH)||v.worldH<=0)throw std::runtime_error("Invalid PC interior view/deck");
 auto axes=[](const std::array<double,2> &a){return std::isfinite(a[0])&&std::isfinite(a[1])&&std::abs(a[0])<=1&&std::abs(a[1])<=1;};
 if(!axes(c.stick)||(m.padAim&&!axes(*m.padAim))||(c.pointer&&(!std::isfinite((*c.pointer)[0])||!std::isfinite((*c.pointer)[1]))))throw std::runtime_error("Invalid PC aim snapshot");
 if(c.mode!=vy::pc::Mode::Keys&&c.mode!=vy::pc::Mode::Mouse&&c.mode!=vy::pc::Mode::Pad)throw std::runtime_error("Only PC aim modes are supported");
}
inline Aim sight(Deck &d,Memory &m,const Controls &c,const Guard &g,const Shape &b,const Frame &fr,const Viewport &v){
 validate(d,v,c,m);
 if(!std::isfinite(fr.sc)||fr.sc<=0||!std::isfinite(fr.view)||fr.view<=0||!std::isfinite(fr.origin)||!std::isfinite(fr.floor)||!std::isfinite(b.x)||!std::isfinite(b.y))throw std::runtime_error("Invalid PC aim geometry");
 bool pad=c.mode==vy::pc::Mode::Pad;double dx=d.direction,dy=0;
 if(pad){if(stickLength(c.stick[0],c.stick[1])>.22)m.padAim=c.stick;if(m.padAim){dx=(*m.padAim)[0];dy=(*m.padAim)[1];}}else m.padAim.reset();
 bool pointer=!pad&&c.pointer&&(c.mouseDown||c.mode==vy::pc::Mode::Mouse);
 bool assist=!pad&&!pointer&&!m.padAim&&sign(b.x-d.x)==d.direction;
 std::optional<double> tx=pointer?std::optional<double>{((*c.pointer)[0]*v.worldW)/v.rendererW/fr.sc+fr.origin}:assist?std::optional<double>{b.x}:std::nullopt;
 double ty=pointer?((*c.pointer)[1]*v.worldH)/v.rendererH/fr.sc-fr.floor:assist?b.y:0;
 if(tx)dx=*tx-d.x;
 if(std::abs(dx)>.01)d.direction=sign(dx);
 auto hand=eva::grip(deckPose(d,true),roundJS(d.x),0,.74);
 if(tx){dx=std::max(0.,(*tx-hand[0])*d.direction);dy=ty-hand[1];}
 double raw=std::atan2(dy,std::abs(dx));
 if(pad&&g.hp>0)raw=footAngle(raw,d.direction,hand[0],hand[1],b,g,fr,v.worldH);
 double angle=barrelAngle(raw);auto tip=muzzle(hand,d.direction,angle);
 return {hand[0],hand[1],tip[0],tip[1],angle,d.direction};
}
struct Step {Events events;std::optional<Aim> aim;Frame frame;};
// Caller owns current Controls from PC sampling and the room/guard relation. No hidden time advance.
inline Step step(Guard *g,std::optional<Runtime> &state,Tool &u,Suit &p,Inventory &bag,Deck &deck,Memory &memory,const Room &room,const Viewport &view,double dt,const Controls &controls,const std::array<std::string,3> &names={"scrapName","ironName","copperName"}){
 if(!g)return {};
 validate(deck,view,controls,memory);
 if(!std::isfinite(dt)||dt<0||dt>1||!std::isfinite(room.width)||room.width<80)throw std::runtime_error("Invalid PC interior step");
 Step out;out.frame=roomFrame(view.rendererH,view.worldW,view.worldH,room.width,deck.x);Deck nextDeck=deck;Memory nextMemory=memory;
 if(controls.visible){
  if(controls.modePressed)nextMemory.padAim.reset();
  if(u.fire!=controls.modePressed){double t=0,x=definition(g->kind).mount;if(state&&state->kind==g->kind){t=state->t;x=state->x;}
   auto b=watchShape(*g,RuntimeView{t+dt,x});out.aim=sight(nextDeck,nextMemory,controls,*g,b,out.frame,view);
  }
 }
 out.events=stepWatch(g,state,u,p,bag,deck.x,room,out.frame,view.worldH,dt,Input{controls.visible,controls.modePressed,controls.held,out.aim},names);
 deck=nextDeck;memory=nextMemory;return out;
}
}
