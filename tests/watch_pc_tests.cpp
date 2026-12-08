#include "../src/watch_pc.hpp"
#include "../src/tool_art.hpp"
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
  std::string path=std::string("reference/watch-pc-1.6.7/")+name+".jsonl.gz";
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
namespace wp=vy::watchroom::pc;
static std::array<double,2> pair(const J &j){return {num(j.values.at(0)),num(j.values.at(1))};}
static std::optional<std::array<double,2>> point(const J &j){return j.type==J::Null?std::nullopt:std::optional<std::array<double,2>>{pair(j)};}
static wp::Deck deck(const J &j){wp::Deck d;d.x=num(j.get(u"x"));d.time=num(j.get(u"time"));d.phase=num(j.get(u"phase"));d.walk=num(j.get(u"walk"));d.direction=int(num(j.get(u"direction")));return d;}
static wp::Viewport view(const J &j){return {num(j.get(u"rendererW")),num(j.get(u"rendererH")),num(j.get(u"worldW")),num(j.get(u"worldH"))};}
static wp::Controls controls(const J &j){wp::Controls c;auto mode=text(j.get(u"mode"));c.mode=mode=="pad"?vy::pc::Mode::Pad:mode=="mouse"?vy::pc::Mode::Mouse:vy::pc::Mode::Keys;c.stick=pair(j.get(u"stick"));c.pointer=point(j.get(u"pointer"));c.mouseDown=j.get(u"mouseDown").truth();c.modePressed=j.get(u"modePressed").truth();c.held=j.get(u"held").truth();c.visible=j.has(u"visible")?j.get(u"visible").truth():true;return c;}
static Frame frame(const J &j){return {num(j.get(u"sc")),num(j.get(u"view")),num(j.get(u"origin")),num(j.get(u"floor"))};}
static J aj(const std::optional<Aim> &a){if(!a)return {};auto j=object();put(j,"handX",json(a->handX));put(j,"handY",json(a->handY));put(j,"tipX",json(a->tipX));put(j,"tipY",json(a->tipY));put(j,"angle",json(a->angle));put(j,"direction",json(a->direction));return j;}
static J mj(const wp::Memory &m){if(!m.padAim)return {};auto j=array();j.values={json((*m.padAim)[0]),json((*m.padAim)[1])};return j;}
static J fj(const Frame &f){auto j=object();put(j,"sc",json(f.sc));put(j,"view",json(f.view));put(j,"origin",json(f.origin));put(j,"floor",json(f.floor));return j;}
int main(){try{
 long steps=0,hits=0,damage=0,hidden=0,toggles=0,pads=0,mouse=0,keys=0,retained=0;
 int sequences=rows("sequences",[&](const J&r){auto g=readGuard(r.get(u"initial").get(u"guard"));auto u=readTool(r.get(u"initial").get(u"tool"));auto p=readSuit(r.get(u"initial").get(u"suit"));auto bag=chests::loadBag(r.get(u"initial").get(u"bag"),16);auto room=readRoom(r.get(u"room"));std::optional<Runtime> z;wp::Memory memory;
 for(size_t i=0;i<r.get(u"steps").values.size();++i){auto base=where;where+=" step="+std::to_string(i);auto &a=r.get(u"steps").values[i];auto d=deck(a.get(u"deck"));auto c=controls(a.get(u"pcInput"));auto v=view(a.get(u"view"));
 if(a.get(u"freeSlot").type==J::Number)bag.slots[size_t(num(a.get(u"freeSlot")))]={};
 int hp=g.hp;double health=p.health,shield=p.shield;
 auto out=wp::step(&g,z,u,p,bag,d,memory,room,v,num(a.get(u"dt")),c);
 same(aj(out.aim),a.get(u"aim"));same(json(d.direction),a.get(u"direction"));same(mj(memory),a.get(u"padAim"));same(fj(out.frame),a.get(u"frame"));
 same(watchroom::json(g),a.get(u"guard"));same(tj(u),a.get(u"tool"));same(pj(p),a.get(u"suit"));same(chests::bagJson(bag),a.get(u"bag"));same(rz(z),a.get(u"runtime"));same(ej(out.events),a.get(u"events"));ck(bag.valid(),"valid bag");
 ++steps;hits+=g.hp<hp;damage+=p.health<health||p.shield<shield;hidden+=!c.visible;toggles+=c.modePressed;pads+=c.mode==vy::pc::Mode::Pad;mouse+=c.mode==vy::pc::Mode::Mouse;keys+=c.mode==vy::pc::Mode::Keys;retained+=memory.padAim&&c.stick[0]==0&&c.stick[1]==0;where=base;
 }});
 int sights=rows("sights",[&](const J&r){auto d=deck(r.get(u"deck"));auto v=view(r.get(u"view"));auto c=controls(r.get(u"controls"));auto g=readGuard(r.get(u"guard"));wp::Memory m{point(r.get(u"memory"))};Shape b{};b.x=num(r.get(u"shape").get(u"x"));b.y=num(r.get(u"shape").get(u"y"));auto aim=wp::sight(d,m,c,g,b,frame(r.get(u"frame")),v);same(aj(aim),r.get(u"result"));same(mj(m),r.get(u"padAim"));});
 int feet=rows("feet",[&](const J&r){auto g=newWatch("lab");g.hp=int(num(r.get(u"target").get(u"hp")));Shape b{};b.x=num(r.get(u"target").get(u"x"));b.y=num(r.get(u"target").get(u"y"));Frame f{1,1000,b.x+(r.get(u"visible").truth()?-500:1),100};auto a=wp::footAngle(num(r.get(u"raw")),int(num(r.get(u"face"))),0,0,b,g,f,1000);same(json(a),r.get(u"angle"));same(json(wp::barrelAngle(a)),r.get(u"barrel"));});
 where="native boundaries";
 // Endpoint-only adapter equals the raster/cache implementation, without calling it in production.
 for(double a:{-2.,-1.5707963267948966,-.05235987755982989,0.,.05235987755982989,1.5707963267948966,2.})for(int face:{-1,1})for(double heat:{0.,5.,8.}){std::array<double,2> hand{-10.5,-22.5};auto x=wp::muzzle(hand,face,a),y=tool::tip(tool::weapon(a,heat),hand,face);ck(std::abs(x[0]-y[0])<1e-12&&std::abs(x[1]-y[1])<1e-12,"muzzle equals tool sprite endpoint");}
 auto g=newWatch("lab");Tool u;u.fire=true;Suit p;Inventory bag;wp::Deck d;wp::Memory m{{std::array<double,2>{1,0}}};wp::Controls c;wp::Viewport v;Room room;std::optional<Runtime> z;
 for(int bad=0;bad<8;++bad){auto dc=d;auto mc=m;auto vc=v;auto cc=c;double dt=.1;if(bad==0)dt=NAN;if(bad==1)vc.rendererW=0;if(bad==2)cc.stick[0]=1.01;if(bad==3)dc.direction=0;if(bad==4)cc.pointer=std::array<double,2>{NAN,0};if(bad==5)vc.worldH=INFINITY;if(bad==6)dt=1.01;if(bad==7)u.cap=7;
 bool rejected=false;try{wp::step(&g,z,u,p,bag,dc,mc,room,vc,dt,cc);}catch(const std::exception&){rejected=true;}ck(rejected&&!z&&mc.padAim==m.padAim&&dc.direction==(bad==3?0:1),"invalid snapshot rejects before state/aim mutation");u.cap=8;}
 auto dc=d;auto mc=m;c.modePressed=true;c.visible=false;auto out=wp::step(&g,z,u,p,bag,dc,mc,room,v,.1,c);ck(!out.aim&&mc.padAim==m.padAim&&u.fire,"hidden step retains pad memory and ignores toggle");
 wp::step(nullptr,z,u,p,bag,dc,mc,room,v,NAN,c);ck(mc.padAim==m.padAim,"absent guard no-op even invalid dt");
 ck(sequences==72&&sights==12022&&feet==440&&hits>0&&damage>0&&hidden>0&&toggles>0&&pads>0&&mouse>0&&keys>0&&retained>0,"all PC and combat branches exercised");
 std::cout<<"WATCH_PC55_PASS sequences="<<sequences<<" steps="<<steps<<" sightCases="<<sights<<" footCases="<<feet<<" hitSteps="<<hits<<" suitDamageSteps="<<damage<<" hiddenSteps="<<hidden<<" toggleSteps="<<toggles<<" padSteps="<<pads<<" mouseSteps="<<mouse<<" keySteps="<<keys<<" retainedPadSteps="<<retained<<" checks="<<checks<<" maxError="<<maxError<<'\n';
 }catch(const std::exception&e){std::cerr<<"WATCH_PC55_FAIL "<<where<<": "<<e.what()<<'\n';return 1;}}
