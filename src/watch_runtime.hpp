#pragma once
#include "vestige_chests.hpp"
// watch_room mechanical core. Aim/PC sampling, rendering, audio playback and scene IO are adapters.
namespace vy::watchroom {
inline constexpr double EPS=1e-7,DROP_TIME=.36,TARGET_Y=-22,PULSE_SPEED=420;
inline int sign(double x){return (x>0)-(x<0);}
struct Tool {
 bool fire=false,waitRelease=true;
 int cap=8;
 double heat=0,lock=0,delay=0,angle=0,flash=0;
 void interrupt(){waitRelease=true;flash=0;}
 void toggle(){fire=!fire;interrupt();}
 bool step(double dt,bool held){
  flash=std::max(0.,flash-dt);delay=std::max(0.,delay-dt);
  if(lock>0){lock=std::max(0.,lock-dt);if(lock>1e-8)return false;lock=0;heat=0;}
  if(!held||!fire){heat=std::max(0.,heat-dt*3.2);return false;}
  if(waitRelease||delay>1e-8)return false;
  flash=.065;delay=.18;heat=std::min(double(cap),heat+1);
  if(heat>=cap-1e-8){heat=cap;lock=2;}return true;
 }
};
// Caller supplies an already validated ScrewUnit-compatible state/cap (8..64).
struct Pulse {double fromX=0,fromY=0,toX=0,toY=0,x=0,y=0,t=0,span=0;};
struct Bolt {double x=0,y=0,vx=0,vy=0,life=0;};
struct Shot {double x=0,y=0,life=0;};
struct Burst {double x=0,y=0,t=0;};
struct Runtime {
 std::string kind,mode="scan",gathered;
 double t=0,x=0,left=0,mark=0,glow=0,stung=0,flash=0,receipt=0,fall=0;
 int facing=-1;bool hitSuit=false;
 std::optional<Pulse> pulse;std::optional<Shot> shot;std::optional<Burst> burst;
 std::vector<Bolt> bolts;
};
inline Runtime &runtime(std::optional<Runtime> &a,const std::string &kind){
 if(!a||a->kind!=kind){Runtime z;z.kind=kind;z.x=definition(kind).mount;a=std::move(z);}return *a;
}
struct Room {double width=340;std::vector<std::pair<std::string,double>> items;};
struct Suit {double health=100,shield=100,delay=0,grace=0;bool aboard=false;};
struct Aim {double handX=0,handY=0,tipX=0,tipY=0,angle=0;int direction=1;};
struct Input {bool visible=true,modePressed=false,held=false;std::optional<Aim> aim;};
struct Event {
 std::string type,id,wave,channel;
 double value=0,duration=0,gain=0,pan=0,pitch=1;
 bool dialogue=false;
};
using Events=std::vector<Event>;
inline void tone(Events &events,double hz,double seconds,double gain){Event e;e.type="tone";e.value=hz;e.duration=seconds;e.wave="triangle";e.gain=gain;e.channel="world";events.push_back(e);}
inline void play(Events &events,const char *id,double level,double pan=0,double pitch=1,bool dialogue=false){Event e;e.type="play";e.id=id;e.value=level;e.pan=pan;e.pitch=pitch;e.dialogue=dialogue;events.push_back(e);}
inline void strikeSuit(Suit &p,double n,Events &events){
 double sh=p.shield,hp=p.health;
 if(n>0&&!p.aboard&&p.grace<=0){p.delay=4;double absorb=std::min(p.shield,n);p.shield-=absorb;p.health=std::max(0.,p.health-(n-absorb));}
 const char *cue=sh>0&&p.shield<=0?"shieldBreak":p.health<hp?"suitHit":p.shield<sh?"shieldHit":nullptr;
 if(cue)play(events,cue,std::string(cue)=="shieldHit"?.86:1);
}
inline void cancelAim(Runtime &z){if(z.mode=="wind"){z.mode="scan";z.left=0;}z.pulse.reset();z.stung=z.flash=0;z.hitSuit=false;}
inline double impact(double x,double y,double dx,double dy,const Shape &b){
 double X=(x-b.x)/b.rx,Y=(y-b.y)/b.ry,U=dx/b.rx,V=dy/b.ry,A=U*U+V*V,B=X*U+Y*V,C=X*X+Y*Y-1;
 if(C<=0)return 0;
 double D=B*B-A*C;
 if(A<1e-11||B>=0||D<0)return INFINITY;
 double t=(-B-std::sqrt(D))/A;return t>=0&&t<=1?t:INFINITY;
}
inline bool atThreshold(double x,const Room &room){for(const auto &a:room.items)if((a.first=="ground"||a.first=="collar"||a.first=="loom"||a.first=="spool")&&std::abs(x-a.second)<=25)return true;return false;}
inline bool inSight(double x,const Shape &b,const Guard &g,const Frame &fr,double h){
 double radius=definition(g.kind).rail?204:224;
 return b.x>=fr.origin+8&&b.x<fr.origin+fr.view-8&&b.y+fr.floor>=2&&b.y+fr.floor<h/fr.sc-2&&std::hypot(x-b.x,TARGET_Y-b.y)<=radius;
}
inline void firePulse(Runtime &z,const Shape &b,const Definition &d){
 int side=sign(z.mark-b.x);if(!side)side=z.facing;
 double fromX=b.x+side*(d.rail?12:5),fromY=b.y+2;
 z.pulse=Pulse{fromX,fromY,z.mark,TARGET_Y,fromX,fromY,0,std::max(.1,std::hypot(z.mark-fromX,TARGET_Y-fromY)/PULSE_SPEED)};
 z.flash=.1;z.mode="rest";z.left=d.rest;
}
inline void advancePulse(double playerX,Suit &p,Runtime &z,const Definition &d,double dt,Events &events){
 if(!z.pulse)return;
 auto &q=*z.pulse;q.t+=dt;double k=std::min(1.,q.t/q.span);q.x=q.fromX+(q.toX-q.fromX)*k;q.y=q.fromY+(q.toY-q.fromY)*k;
 if(q.t+EPS<q.span)return;
 z.hitSuit=std::abs(playerX-q.toX)<=d.radius;z.stung=.19;z.pulse.reset();if(z.hitSuit)strikeSuit(p,d.hit,events);
}
inline void attack(double playerX,Suit &p,Runtime &z,Guard &g,Shape b,const Room &room,const Frame &fr,double h,double dt,Events &events){
 const auto &d=definition(g.kind);bool clear=!atThreshold(playerX,room);
 if(z.mode=="rest"){z.left=std::max(0.,z.left-dt);if(z.left<EPS){z.left=0;z.mode="scan";}}
 if(g.pose&&clear){auto &q=*g.pose;double target=d.rail?clamp(playerX,double(d.mount-d.slide),double(d.mount+d.slide)):clamp(playerX+sign(b.x-playerX)*29,34.,room.width-40);q[1]+=clamp((d.rail?d.y:-16)-q[1],-48*dt,48*dt);double speed=d.rail?d.slew:45;q[0]+=clamp(target-q[0],-speed*dt,speed*dt);b.x=z.x=q[0];b.y=q[1];}
 else if(!g.pose&&d.slide&&z.mode!="wind"){bool follow=clear&&std::abs(playerX-b.x)<=204;double dest=follow?clamp(playerX,double(d.mount-d.slide),double(d.mount+d.slide)):d.mount+d.slide*std::sin(z.t*1.45);z.x+=clamp(dest-z.x,-d.slew*dt,d.slew*dt);b.x=z.x;}
 if(!clear||!inSight(playerX,b,g,fr,h)){cancelAim(z);return;}
 advancePulse(playerX,p,z,d,dt,events);int direction=sign((z.mode=="wind"?z.mark:playerX)-b.x);if(direction)z.facing=direction;
 if(z.mode=="scan"){z.mode="wind";z.left=d.wind;z.mark=playerX;z.stung=0;z.hitSuit=false;tone(events,d.rail?702:483,.095,.12);}
 else if(z.mode=="wind"){z.left-=dt;if(z.left<=EPS){firePulse(z,b,d);tone(events,d.rail?281:171,.082,.16);}}
}
inline void breakWatch(Guard &g,Runtime &z,const Shape &b,Events &events,bool dialogue=false){
 if(z.burst&&z.burst->t==0)return;
 g.hp=0;z.burst=Burst{b.x,b.y,0};g.drop=Drop{roundJS(b.x)+22,definition(g.kind).scrap*(dialogue?3:1),true,true};z.fall=DROP_TIME;z.bolts.clear();z.pulse.reset();z.mode="off";play(events,"robotBurst",.82,0,1,dialogue);
}
inline void gatherParts(double playerX,const Suit &p,Guard &g,Runtime &z,Inventory &bag,double dt,const std::array<std::string,3> &names,Events &events){
 if(!g.drop)return;
 z.fall=std::max(0.,z.fall-dt);if(z.fall>0||p.health<=0||std::abs(playerX-g.drop->x)>13)return;
 auto &d=*g.drop;std::array<int,3> got{};got[0]=bag.add(chests::itemId("scrap"),d.n,true);d.n-=got[0];if(d.iron){got[1]=bag.add(chests::itemId("iron"),1,true);if(got[1])d.iron=false;}if(d.copper){got[2]=bag.add(chests::itemId("copper"),1,true);if(got[2])d.copper=false;}
 if(!got[0]&&!got[1]&&!got[2])return;
 if(!d.n&&!d.iron&&!d.copper)g.drop.reset();
 z.gathered.clear();for(size_t i=0;i<3;++i)if(got[i]){if(!z.gathered.empty())z.gathered+="  ";z.gathered+="+"+std::to_string(got[i])+" "+names[i];}z.receipt=1.45;play(events,"receive",.65);
}
// This boundary deliberately omits sight(): input.aim is a current, validated hand/tip/direction.
// All events are data, no playback; no outdoor projectiles or cylindrical room wrap.
inline Events stepWatch(Guard *g,std::optional<Runtime> &state,Tool &u,Suit &p,Inventory &bag,double playerX,const Room &room,const Frame &fr,double h,double dt,const Input &input,const std::array<std::string,3> &names={"scrapName","ironName","copperName"}){
 if(!g)return {};
 if(!std::isfinite(dt)||dt<0||dt>1)throw std::runtime_error("Interior step requires finite dt in [0,1]");
 if(input.visible&&(u.fire!=input.modePressed)&&!input.aim)throw std::runtime_error("Armed interior step requires current aim");
 if(!std::isfinite(playerX)||!std::isfinite(room.width)||room.width<80||!std::isfinite(fr.sc)||fr.sc<=0||!std::isfinite(fr.view)||fr.view<=0||!std::isfinite(fr.origin)||!std::isfinite(fr.floor)||!std::isfinite(h)||h<=0)throw std::runtime_error("Invalid interior frame");
 if(u.cap<8||u.cap>64||!std::isfinite(u.heat)||u.heat<0||u.heat>u.cap||!std::isfinite(u.lock)||u.lock<0||u.lock>2||!std::isfinite(u.delay)||u.delay<0||u.delay>.18||!std::isfinite(u.angle)||!std::isfinite(u.flash)||u.flash<0||!bag.valid())throw std::runtime_error("Invalid interior mechanical state");
 if(input.aim){const auto &a=*input.aim;if(!std::isfinite(a.handX)||!std::isfinite(a.handY)||!std::isfinite(a.tipX)||!std::isfinite(a.tipY)||!std::isfinite(a.angle)||(a.direction!=1&&a.direction!=-1))throw std::runtime_error("Invalid explicit interior aim");}
 auto &z=runtime(state,g->kind);Events events;
 if(!input.visible){cancelAim(z);z.bolts.clear();u.interrupt();return events;}
 if(z.burst)z.burst->t+=dt;
 z.t+=dt;z.glow=std::max(0.,z.glow-dt);z.receipt=std::max(0.,z.receipt-dt);z.stung=std::max(0.,z.stung-dt);z.flash=std::max(0.,z.flash-dt);
 if(z.shot){z.shot->life-=dt;if(z.shot->life<=0)z.shot.reset();}
 Shape b=watchShape(*g,RuntimeView{z.t,z.x});bool wasHot=u.lock>0;
 if(input.modePressed){u.toggle();play(events,"toolReady",.55);}
 if(!input.held)u.waitRelease=false;
 if(u.fire&&input.aim)u.angle=input.aim->angle;
 if(u.step(dt,u.fire&&input.held&&!input.modePressed&&!u.waitRelease)&&u.fire&&input.aim){auto a=*input.aim;Bolt born{a.tipX,a.tipY,345*a.direction*std::cos(u.angle),345*std::sin(u.angle),1.3};if(g->hp&&impact(a.handX,a.handY,a.tipX-a.handX,a.tipY-a.handY,b)<=1){born.x=a.handX;born.y=a.handY;}z.bolts.push_back(born);tone(events,318,.046,.14);}
 if(wasHot&&!u.lock)play(events,"toolReady",.66);
 for(size_t i=z.bolts.size();i-->0;){auto &q=z.bolts[i];double dx=q.vx*dt,dy=q.vy*dt,k=g->hp?impact(q.x,q.y,dx,dy,b):INFINITY;
  if(k<=1){g->hp=std::max(0,g->hp-3);z.glow=.13;z.shot=Shot{q.x+k*dx,q.y+k*dy,.18};z.bolts.erase(z.bolts.begin()+i);if(g->hp){if(!g->pose){g->pose=std::array<double,2>{b.x,b.y};play(events,"pursuitServo",.52);}play(events,"wall",.62);}if(!g->hp){breakWatch(*g,z,b,events);z.mode="off";z.stung=0;break;}continue;}
  q.x+=dx;q.y+=dy;q.life-=dt;if(q.x<6||q.x>room.width-6||q.y>0||q.y< -120||q.life<=0)z.bolts.erase(z.bolts.begin()+i);
 }
 if(!g->hp){if(g->drop)z.x=g->drop->x-22;gatherParts(playerX,p,*g,z,bag,dt,names,events);cancelAim(z);z.mode="off";return events;}
 attack(playerX,p,z,*g,b,room,fr,h,dt,events);return events;
}
}
