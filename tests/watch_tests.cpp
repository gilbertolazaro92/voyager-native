#include "../src/watch_runtime.hpp"
#include <iostream>
#include <sstream>
#include <functional>
#include <zlib.h>
using namespace vy;
using namespace vy::catalog;
static long checks=0;static double maxError=0;static std::string where;
static void ck(bool b,const std::string &s){++checks;if(!b)throw std::runtime_error(where+": "+s);}
static std::string text(const J &v){ck(v.type==J::String,"expected string");return web::narrow(v.string);}
static double num(const J &v){ck(v.type==J::Number,"expected number");return v.number;}
static void same(const J &a,const J &b,const std::string &path=""){
  ck(a.type==b.type,path+" type");
  if(a.type==J::Object){ck(a.keys.size()==b.keys.size(),path+" key count");for(size_t i=0;i<b.keys.size();++i){ck(a.has(b.keys[i]),path+" missing "+web::narrow(b.keys[i]));same(a.get(b.keys[i]),b.values[i],path+"/"+web::narrow(b.keys[i]));}}
  else if(a.type==J::Array){ck(a.values.size()==b.values.size(),path+" array length");for(size_t i=0;i<b.values.size();++i)same(a.values[i],b.values[i],path+"/"+std::to_string(i));}
  else if(a.type==J::String)ck(a.string==b.string,path+" text: "+web::narrow(a.string)+" != "+web::narrow(b.string));
  else if(a.type==J::Bool)ck(a.boolean==b.boolean,path+" bool");
  else if(a.type==J::Number){double d=std::abs(a.number-b.number);maxError=std::max(maxError,d);ck(std::isfinite(d)&&d<2e-8,path+" number "+std::to_string(a.number)+" != "+std::to_string(b.number));if(std::floor(b.number)==b.number)ck(a.number==b.number,path+" integer");}
}
static int rows(const char *name,const std::function<void(const J &)> &f){
  std::string path=std::string("reference/watch-1.6.7/")+name+".jsonl.gz";
  gzFile file=gzopen(path.c_str(),"rb");ck(file,"missing "+path);char buf[32768];std::string line;int count=0;
  while(gzgets(file,buf,sizeof buf)){
    line+=buf;if(line.back()!='\n')continue;
    where=std::string(name)+" "+std::to_string(count);f(web::Parser{line}.parse());line.clear();++count;
  }
  int err=0;gzerror(file,&err);ck(err==Z_OK||err==Z_STREAM_END,"gzip read");ck(line.empty(),"truncated row");gzclose(file);return count;
}
using namespace vy::watchroom;
static Guard readGuard(const J &j){Guard g;g.kind=text(j.get(u"kind"));g.hp=int(num(j.get(u"hp")));if(j.has(u"answer"))g.answer=text(j.get(u"answer"));if(j.has(u"pose"))g.pose=std::array<double,2>{num(j.get(u"pose").get(u"x")),num(j.get(u"pose").get(u"y"))};if(j.has(u"drop")){auto &d=j.get(u"drop");g.drop=Drop{num(d.get(u"x")),int(num(d.get(u"n"))),d.get(u"iron").truth(),d.get(u"copper").truth()};}return g;}
static Tool readTool(const J &j){Tool u;u.fire=j.get(u"fire").boolean;u.waitRelease=j.get(u"waitRelease").boolean;u.cap=int(num(j.get(u"cap")));u.heat=num(j.get(u"heat"));u.lock=num(j.get(u"lock"));u.delay=num(j.get(u"delay"));u.angle=num(j.get(u"angle"));u.flash=num(j.get(u"flash"));return u;}
static Suit readSuit(const J &j){return {num(j.get(u"health")),num(j.get(u"shield")),num(j.get(u"delay")),num(j.get(u"grace")),j.get(u"aboard").boolean};}
static Room readRoom(const J &j){Room r;r.width=num(j.get(u"width"));for(auto &a:j.get(u"items").values)r.items.push_back({text(a.values[0]),num(a.values[1])});return r;}
static J tj(const Tool &u){auto j=object();put(j,"fire",json(u.fire));put(j,"waitRelease",json(u.waitRelease));put(j,"cap",json(u.cap));put(j,"heat",json(u.heat));put(j,"lock",json(u.lock));put(j,"delay",json(u.delay));put(j,"angle",json(u.angle));put(j,"flash",json(u.flash));return j;}
static J pj(const Suit &p){auto j=object();put(j,"health",json(p.health));put(j,"shield",json(p.shield));put(j,"delay",json(p.delay));put(j,"grace",json(p.grace));put(j,"aboard",json(p.aboard));return j;}
static J rz(const std::optional<Runtime> &state){if(!state)return {};const auto &z=*state;auto j=object();put(j,"kind",json(z.kind));put(j,"mode",json(z.mode));put(j,"gathered",json(z.gathered));put(j,"t",json(z.t));put(j,"x",json(z.x));put(j,"facing",json(z.facing));put(j,"left",json(z.left));put(j,"mark",json(z.mark));put(j,"glow",json(z.glow));put(j,"stung",json(z.stung));put(j,"flash",json(z.flash));put(j,"receipt",json(z.receipt));put(j,"fall",json(z.fall));put(j,"hitSuit",json(z.hitSuit));J p,s,b;auto bolts=array();
 if(z.pulse){const auto &q=*z.pulse;p=object();put(p,"fromX",json(q.fromX));put(p,"fromY",json(q.fromY));put(p,"toX",json(q.toX));put(p,"toY",json(q.toY));put(p,"x",json(q.x));put(p,"y",json(q.y));put(p,"t",json(q.t));put(p,"span",json(q.span));}
 if(z.shot){s=object();put(s,"x",json(z.shot->x));put(s,"y",json(z.shot->y));put(s,"life",json(z.shot->life));}
 if(z.burst){b=object();put(b,"x",json(z.burst->x));put(b,"y",json(z.burst->y));put(b,"t",json(z.burst->t));}
 for(auto &q:z.bolts){auto a=object();put(a,"x",json(q.x));put(a,"y",json(q.y));put(a,"vx",json(q.vx));put(a,"vy",json(q.vy));put(a,"life",json(q.life));bolts.values.push_back(a);}put(j,"pulse",p);put(j,"shot",s);put(j,"burst",b);put(j,"bolts",bolts);return j;
}
static J ej(const Events &events){auto j=array();for(auto &e:events){auto a=object();put(a,"type",json(e.type));put(a,"id",json(e.id));put(a,"wave",json(e.wave));put(a,"channel",json(e.channel));put(a,"value",json(e.value));put(a,"duration",json(e.duration));put(a,"gain",json(e.gain));put(a,"pan",json(e.pan));put(a,"pitch",json(e.pitch));put(a,"dialogue",json(e.dialogue));j.values.push_back(a);}return j;}
static long steps=0,hits=0,suitDamage=0,bursts=0,receives=0,hidden=0,poseSteps=0,partialRemains=0;
static void replay(const J &r,Guard &g,std::optional<Runtime> &z,Tool &u,Suit &p,Inventory &bag,const Room &room){
 for(size_t i=0;i<r.get(u"steps").values.size();++i){const auto &a=r.get(u"steps").values[i];auto base=where;where+=" step="+std::to_string(i);Input in;in.visible=a.get(u"visible").boolean;in.modePressed=a.get(u"changed").boolean;in.held=a.get(u"held").boolean;const auto &aim=a.get(u"aim");if(aim.type!=J::Null)in.aim=Aim{num(aim.get(u"handX")),num(aim.get(u"handY")),num(aim.get(u"tipX")),num(aim.get(u"tipY")),num(aim.get(u"angle")),int(num(aim.get(u"direction")))};
  if(a.get(u"freeSlot").type==J::Number)bag.slots[size_t(num(a.get(u"freeSlot")))]={};
  const auto &f=a.get(u"frame");Frame fr{num(f.get(u"sc")),num(f.get(u"view")),num(f.get(u"origin")),num(f.get(u"floor"))};int hp=g.hp;double health=p.health,shield=p.shield;int total=bag.total(),drop=g.drop?g.drop->n+int(g.drop->iron)+int(g.drop->copper):0;
  auto events=stepWatch(&g,z,u,p,bag,num(a.get(u"x")),room,fr,num(a.get(u"h")),num(a.get(u"dt")),in);
  same(watchroom::json(g),a.get(u"guard"));same(tj(u),a.get(u"tool"));same(pj(p),a.get(u"suit"));same(chests::bagJson(bag),a.get(u"bag"));same(rz(z),a.get(u"runtime"));same(ej(events),a.get(u"events"));ck(bag.valid(),"valid inventory after gather");
  bool burst=false;for(auto &e:events){bursts+=e.id=="robotBurst";receives+=e.id=="receive";burst=burst||e.id=="robotBurst";}
  int after=g.drop?g.drop->n+int(g.drop->iron)+int(g.drop->copper):0;if(!burst)ck(total+drop==bag.total()+after,"gather conserves all uncollected material");++steps;hits+=g.hp<hp;suitDamage+=p.health<health||p.shield<shield;hidden+=!in.visible;poseSteps+=bool(g.pose);partialRemains+=g.drop&&bag.total()>total;where=base;
 }
}
int main(){try{
 int sequences=rows("sequences",[&](const J&r){auto g=readGuard(r.get(u"initial").get(u"guard"));auto u=readTool(r.get(u"initial").get(u"tool"));auto p=readSuit(r.get(u"initial").get(u"suit"));auto bag=chests::loadBag(r.get(u"initial").get(u"bag"),16);auto room=readRoom(r.get(u"room"));std::optional<Runtime> z;replay(r,g,z,u,p,bag,room);
  auto restored=newWatch(g.kind,json(g.hp),g.drop?dropJson(*g.drop):J{},g.pose?poseJson(*g.pose):J{},json(g.answer));same(watchroom::json(restored),r.get(u"restored"));});
 int breaks=rows("breaks",[&](const J&r){auto g=readGuard(r.get(u"initial").get(u"guard"));auto u=readTool(r.get(u"initial").get(u"tool"));auto p=readSuit(r.get(u"initial").get(u"suit"));auto bag=chests::loadBag(r.get(u"initial").get(u"bag"),16);auto room=readRoom(r.get(u"room"));std::optional<Runtime> z;auto &live=runtime(z,g.kind);auto b=watchShape(g,RuntimeView{live.t,live.x});Events events;breakWatch(g,live,b,events,true);breakWatch(g,live,b,events,true);same(watchroom::json(g),r.get(u"broken").get(u"guard"));same(rz(z),r.get(u"broken").get(u"runtime"));same(ej(events),r.get(u"broken").get(u"events"));ck(g.drop&&g.drop->n==definition(g.kind).scrap*3&&events.size()==1,"same-instant break does not duplicate triple scrap");replay(r,g,z,u,p,bag,room);});
 where="mechanical boundaries";
 Room room{340,{{"ground",34},{"box0",145},{"collar",300}}};ck(atThreshold(59,room)&&!atThreshold(59.0001,room)&&!atThreshold(145,room),"real doors only, inclusive25 threshold");
 Shape b{100,-22,16,14,0,0};ck(impact(100,-22,0,0,b)==0,"segment starts inside");ck(!std::isfinite(impact(0,-22,0,0,b)),"zero outside segment");ck(impact(0,-22,200,0,b)==.42,"first ellipse contact");ck(!std::isfinite(impact(0,-22,-200,0,b)),"room walls do not wrap");
 auto g=newWatch("lab");std::optional<Runtime> z;auto &first=runtime(z,"lab");first.t=3;ck(&runtime(z,"lab")==&first&&z->t==3,"same room runtime retained");runtime(z,"dome");ck(z->t==0&&z->x==194,"kind replacement clears room clock");Tool u;Suit p;Inventory bag;Input in;auto before=web::stringify(rz(z));auto validFrame=roomFrame(270,480,270,340,100);ck(stepWatch(nullptr,z,u,p,bag,100,room,validFrame,270,.1,in).empty()&&before==web::stringify(rz(z)),"absent guard has no effects");
 for(double dt:{double(NAN),double(INFINITY),-.01,1.01}){bool rejected=false;try{stepWatch(&g,z,u,p,bag,100,room,validFrame,270,dt,in);}catch(const std::exception&){rejected=true;}ck(rejected&&before==web::stringify(rz(z)),"invalid dt rejected before mutation");}
 u.fire=true;bool rejected=false;try{stepWatch(&g,z,u,p,bag,100,room,validFrame,270,.1,in);}catch(const std::exception&){rejected=true;}ck(rejected&&before==web::stringify(rz(z)),"missing armed aim rejected atomically");
 in.aim=Aim{0,0,0,0,0,0};rejected=false;try{stepWatch(&g,z,u,p,bag,100,room,validFrame,270,.1,in);}catch(const std::exception&){rejected=true;}ck(rejected&&before==web::stringify(rz(z)),"invalid aim direction rejected atomically");
 Suit shield;shield.shield=1;Events e;strikeSuit(shield,18,e);ck(shield.shield==0&&shield.health==83&&e.size()==1&&e[0].id=="shieldBreak","shield break cue takes priority");
 ck(sequences==72&&breaks==20&&hits>0&&suitDamage>0&&bursts>0&&receives>0&&hidden>0&&partialRemains>0,"all positive branches exercised");
 std::cout<<"WATCH54_PASS sequences="<<sequences<<" breakCases="<<breaks<<" steps="<<steps<<" hitSteps="<<hits<<" suitDamageSteps="<<suitDamage<<" bursts="<<bursts<<" receiveSteps="<<receives<<" hiddenSteps="<<hidden<<" poseSteps="<<poseSteps<<" partialRemains="<<partialRemains<<" checks="<<checks<<" maxError="<<maxError<<'\n';
 }catch(const std::exception&e){std::cerr<<"WATCH54_FAIL "<<where<<": "<<e.what()<<'\n';return 1;}}
