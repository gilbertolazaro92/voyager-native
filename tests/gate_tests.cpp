#include "../src/guardian_gate.hpp"
#include "../src/watch_pc.hpp"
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
  std::string path=std::string("reference/gate-1.6.7/")+name+".jsonl.gz";
  gzFile file=gzopen(path.c_str(),"rb");ck(file,"missing "+path);char buf[32768];std::string line;int count=0;
  while(gzgets(file,buf,sizeof buf)){
    line+=buf;if(line.back()!='\n')continue;
    where=std::string(name)+" "+std::to_string(count);f(web::Parser{line}.parse());line.clear();++count;
  }
  int err=0;gzerror(file,&err);ck(err==Z_OK||err==Z_STREAM_END,"gzip read");ck(line.empty(),"truncated row");gzclose(file);return count;
}
using namespace vy::watchroom;
static Guard readGuard(const J &j){Guard g;g.kind=text(j.get(u"kind"));g.hp=int(num(j.get(u"hp")));if(j.has(u"answer"))g.answer=text(j.get(u"answer"));if(j.has(u"pose"))g.pose=std::array<double,2>{num(j.get(u"pose").get(u"x")),num(j.get(u"pose").get(u"y"))};if(j.has(u"drop")){auto &d=j.get(u"drop");g.drop=vy::watchroom::Drop{num(d.get(u"x")),int(num(d.get(u"n"))),d.get(u"iron").truth(),d.get(u"copper").truth()};}return g;}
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
namespace gate=vy::gate;
namespace wp=vy::watchroom::pc;
static J codesJson(const gate::Codes &c){auto j=object(),a=array();for(auto &s:c.labels)a.values.push_back(json(s));put(j,"labels",a);put(j,"right",json(c.right));return j;}
static J modalJson(const gate::State &s){if(!s.modal)return {};auto &d=*s.modal;auto j=object();put(j,"age",json(d.age));put(j,"focus",json(d.focus));put(j,"armed",json(d.armed));put(j,"hold",json(d.hold));put(j,"soft",json(d.soft));put(j,"result",json(d.result));put(j,"model",json(d.model));auto codes=codesJson(d.codes);put(j,"labels",codes.get(u"labels"));put(j,"right",codes.get(u"right"));return j;}
static J effectsJson(const gate::Effects &e){auto events=e.audio;if(e.requireRelease){Event a;a.type="requireRelease";events.push_back(a);}return ej(events);}
static gate::Inside readInside(const J &j){gate::Inside a;if(j.has(u"site"))a.site=text(j.get(u"site"));if(j.has(u"orbital"))a.orbital=text(j.get(u"orbital"));if(j.has(u"room"))a.room=text(j.get(u"room"));if(j.has(u"moor"))a.moor=text(j.get(u"moor"));if(j.has(u"x"))a.x=num(j.get(u"x"));return a;}
static gate::Flags readFlags(const J &j){gate::Flags f;f.otherModal=j.get(u"otherModal").truth();f.paused=j.get(u"paused").truth();f.invOpen=j.get(u"invOpen").truth();f.returning=j.get(u"returning").truth();f.travel=j.get(u"travel").truth();f.mapOpen=j.get(u"mapOpen").truth();f.worldVisible=j.get(u"worldVisible").truth();auto m=text(j.get(u"motion"));f.motion=m=="reduce"?gate::Motion::Reduce:m=="full"?gate::Motion::Full:gate::Motion::Auto;f.systemReduced=j.get(u"systemReduced").truth();return f;}
static gate::Input readInput(const J &j){gate::Input c;c.lost=j.get(u"lost").truth();c.menu=j.get(u"menu").truth();c.back=j.get(u"back").truth();c.confirm=j.get(u"confirm").truth();c.keyHeld=j.get(u"keyHeld").truth();c.padSouthHeld=j.get(u"padSouthHeld").truth();c.padWestHeld=j.get(u"padWestHeld").truth();c.mouseDown=j.get(u"mouseDown").truth();c.hit=j.get(u"hit").string;auto n=text(j.get(u"nav"));c.nav=n=="left"?gate::Nav::Left:n=="right"?gate::Nav::Right:n=="up"?gate::Nav::Up:n=="down"?gate::Nav::Down:gate::Nav::None;for(size_t i=0;i<4;++i)c.arrows[i]=j.get(u"arrows").values.at(i).truth();for(size_t i=0;i<3;++i)c.digits[i]=j.get(u"digits").values.at(i).truth();return c;}
struct Fixture {
 std::optional<gate::Inside> inside{gate::Inside{}};
 std::vector<chests::Resident> ruins{chests::Resident{}};
 Tool tool;gate::State state;gate::Wreck wreck;std::string kind;
 Fixture(const std::string &k):kind(k){inside->site="site";inside->room=kind;inside->x=100;ruins[0].site.id="site";ruins[0].site.kind=kind;ruins[0].guard=newWatch(kind);tool.fire=true;tool.heat=2;tool.flash=.05;tool.delay=.12;tool.waitRelease=false;wreck.id="wreck";if(kind=="loom"||kind=="spool"){inside->site.clear();inside->orbital="wreck";wreck.guards[kind]=ruins[0].guard;}else{ruins[0].site.tx=12;ruins[0].site.ty=21;for(int i=0;i<2;++i){chests::Chest b;b.key="box"+std::to_string(i);b.cr=1;ruins[0].chests.push_back(b);}}}
 Guard &guard(){return kind=="loom"||kind=="spool"?wreck.guards.at(kind):ruins[0].guard;}
 gate::Context context(){return {inside,ruins,tool,state,&wreck};}
};
static J snapshot(Fixture &f,const Suit &p,const Inventory &bag){auto j=object();put(j,"modal",modalJson(f.state));put(j,"consoleHeld",json(f.state.consoleHeld));auto *g=gate::guardOf(f.inside,f.ruins,&f.wreck);put(j,"guard",g?watchroom::json(*g):J{});put(j,"tool",tj(f.tool));put(j,"runtime",f.inside?rz(f.inside->watch):J{});put(j,"bag",chests::bagJson(bag));put(j,"suit",pj(p));return j;}
int main(){try{
 long accepted=0,rejected=0,cleared=0,denied=0,closed=0,releases=0,holds=0,hidden=0,gather=0,damage=0,combat=0,gateSteps=0;
 int codes=rows("codes",[&](const J&r){auto c=gate::gateCodes(uint32_t(num(r.get(u"seed"))),r.get(u"id").string);same(codesJson(c),r.get(u"result"));ck(c.labels[0]!=c.labels[1]&&c.labels[1]!=c.labels[2]&&c.labels[0]!=c.labels[2],"distinct labels");});
 int resolve=rows("resolve",[&](const J&r){std::optional<gate::Inside> inside;if(r.get(u"inside").type!=J::Null)inside=readInside(r.get(u"inside"));std::vector<chests::Resident> ruins;for(auto &q:r.get(u"ruins").values){chests::Resident a;a.site.id=text(q.get(u"id"));a.site.kind=text(q.get(u"kind"));a.guard=readGuard(q.get(u"guard"));ruins.push_back(a);}gate::Wreck wreck;auto &w=r.get(u"wreck");if(w.type!=J::Null){wreck.id=text(w.get(u"id"));auto &guards=w.get(u"guards");for(size_t i=0;i<guards.keys.size();++i)wreck.guards[web::narrow(guards.keys[i])]=readGuard(guards.values[i]);}
 auto *g=gate::guardOf(inside,ruins,w.type==J::Null?nullptr:&wreck);J token;if(g){bool found=false;for(size_t i=0;i<ruins.size();++i)if(&ruins[i].guard==g){token=json("local:"+std::to_string(i));found=true;break;}if(!found){ck(g==&wreck.guards.at("lab"),"orbital pointer aliases owner");token=json("orbital:lab");}}same(token,r.get(u"token"));});
 gate::Identity identity{41023,u"s0",u"p0"};
 int entries=rows("enter",[&](const J&r){Fixture f(text(r.get(u"kind")));f.inside=readInside(r.get(u"inside"));f.guard()=readGuard(r.get(u"guard"));auto s=f.context();auto e=gate::gateEnter(s,identity,readFlags(r.get(u"flags")));same(json(e.entered),r.get(u"ok"));same(modalJson(f.state),r.get(u"modal"));same(tj(f.tool),r.get(u"tool"));same(effectsJson(e),r.get(u"events"));accepted+=e.entered;rejected+=!e.entered;});
 int sequences=rows("sequences",[&](const J&r){Fixture f(text(r.get(u"kind")));auto &initial=r.get(u"initial");f.guard()=readGuard(initial.get(u"guard"));if(int(num(r.get(u"mode")))==9)f.inside->x=77;if(int(num(r.get(u"mode")))==10)f.inside->x=300;if(int(num(r.get(u"mode")))==20)f.inside->x=definition(f.guard().kind).mount;if(int(num(r.get(u"mode")))==21)f.inside->x=definition(f.guard().kind).mount+50;
 auto p=readSuit(initial.get(u"suit"));auto bag=chests::loadBag(initial.get(u"bag"),16);f.tool=readTool(initial.get(u"tool"));auto s=f.context();gate::Flags flags;flags.motion=r.get(u"soft").truth()?gate::Motion::Reduce:gate::Motion::Full;auto room=readRoom(r.get(u"room"));same(snapshot(f,p,bag),initial);auto entry=gate::gateEnter(s,identity,flags);same(json(entry.entered),r.get(u"entered"));same(snapshot(f,p,bag),r.get(u"entry"));same(effectsJson(entry),r.get(u"entryEvents"));wp::Memory memory;int direction=1;
 size_t n=0;for(auto &a:r.get(u"steps").values){auto base=where;where+=" step="+std::to_string(n++);J events;auto before=f.guard().answer;double health=p.health,shield=p.shield;
 if(a.get(u"action").is("gate")){++gateSteps;flags.worldVisible=a.get(u"visible").truth();f.inside->moor=text(a.get(u"moor"));if(a.get(u"injectAnswer").type==J::String)f.guard().answer=text(a.get(u"injectAnswer"));auto e=gate::gateStep(s,flags,num(a.get(u"dt")),readInput(a.get(u"input")));events=effectsJson(e);closed+=e.closed;releases+=e.requireRelease;hidden+=!flags.worldVisible;holds+=f.state.modal&&f.state.modal->hold;
 }else{flags.worldVisible=true;f.inside->moor.clear();f.inside->x=num(a.get(u"x"));ck((!f.state.modal)==a.get(u"active").truth(),"combat dispatch never runs under modal");wp::Deck d;d.x=f.inside->x;d.time=num(a.get(u"time"));d.phase=num(a.get(u"phase"));d.walk=num(a.get(u"walk"));d.direction=direction;wp::Controls c;c.held=a.get(u"held").truth();Events out;if(!f.state.modal){auto *g=gate::guardOf(f.inside,f.ruins,&f.wreck);auto step=wp::step(g,f.inside->watch,f.tool,p,bag,d,memory,room,wp::Viewport{},num(a.get(u"dt")),c);out=step.events;direction=d.direction;++combat;}
 same(json(direction),a.get(u"direction"));events=ej(out);for(auto &e:out)gather+=e.id=="receive";damage+=p.health<health||p.shield<shield;}
 same(snapshot(f,p,bag),a.get(u"state"));same(events,a.get(u"events"));if(before.empty()&&!f.guard().answer.empty()){cleared+=f.guard().answer=="cleared";denied+=f.guard().answer=="denied";}where=base;
 }
 auto &g=f.guard();auto restored=newWatch(g.kind,json(g.hp),g.drop?dropJson(*g.drop):J{},g.pose?poseJson(*g.pose):J{},json(g.answer));same(watchroom::json(restored),r.get(u"restored"));if(r.get(u"persisted").type!=J::Null){same(chests::saveVestiges(identity.seed,"p0",f.ruins),r.get(u"persisted"));auto site=f.ruins[0].site;site.stored=r.get(u"persisted").get(u"sites").values.at(0);auto reloaded=chests::fillVestiges({site},identity.seed);same(chests::saveVestiges(identity.seed,"p0",reloaded),r.get(u"restoredVestiges"));}
 auto again=gate::gateEnter(s,identity,flags);same(json(again.entered),r.get(u"reenter"));same(effectsJson(again),r.get(u"reenterEvents"));});
 where="gate boundaries";
 Fixture f("lab");auto s=f.context();gate::Flags flags;auto entry=gate::gateEnter(s,identity,flags);ck(entry.entered,"entry positive");auto modal=web::stringify(modalJson(f.state));auto tool=web::stringify(tj(f.tool));
 for(double dt:{double(NAN),double(INFINITY),-.01,1.01}){bool reject=false;try{gate::gateStep(s,flags,dt,{});}catch(const std::exception&){reject=true;}ck(reject&&modal==web::stringify(modalJson(f.state))&&tool==web::stringify(tj(f.tool))&&!f.inside->watch,"invalid dt rejected without mutation");}
 // Release is a separate sample: a ready tick that arms cannot also answer.
 f.state.modal->soft=true;gate::Input choice;choice.digits[size_t(f.state.modal->codes.right)]=true;gate::gateStep(s,flags,.24,choice);ck(f.state.modal->armed&&f.guard().answer.empty(),"release then answer on later tick");auto e=gate::gateStep(s,flags,0,choice);ck(f.guard().hp==0&&f.guard().drop->n==6&&e.audio.size()==2,"correct response destroys and triples scrap only");
 gate::gateStep(s,flags,.38,{});ck(f.state.modal&&f.inside->watch->burst,"strict .38 close and .43 burst limits");e=gate::gateStep(s,flags,.05,{});ck(!f.state.modal&&!f.inside->watch->burst&&e.requireRelease&&f.state.consoleHeld,"close releases sampler and expires burst");
 ck(!gate::gateEnter(s,identity,flags).entered,"answered custodian cannot reroll");
 Fixture deniedFixture("dome");auto ds=deniedFixture.context();gate::gateEnter(ds,identity,flags);deniedFixture.state.modal->soft=true;gate::gateStep(ds,flags,.24,{});gate::Input wrong;wrong.digits[size_t((deniedFixture.state.modal->codes.right+1)%3)]=true;gate::gateStep(ds,flags,0,wrong);ck(deniedFixture.ruins[0].guard.hp==24&&!deniedFixture.ruins[0].guard.drop&&deniedFixture.inside->watch->facing==-1,"denied leaves live guard and faces player");
 // Full-motion close is strictly greater than .9; pause/lost precedence never advances the modal clock.
 deniedFixture.state.modal->soft=false;gate::gateStep(ds,flags,.9,{});ck(deniedFixture.state.modal&&deniedFixture.state.modal->age==.9,"full close boundary inclusive wait");
 gate::Input lost;lost.lost=true;lost.menu=true;gate::gateStep(ds,flags,.1,lost);ck(deniedFixture.state.modal->hold&&deniedFixture.state.modal->age==.9,"lost wins over pause and freezes age");
 gate::Input resume;resume.confirm=true;gate::gateStep(ds,flags,0,resume);ck(!deniedFixture.state.modal->hold&&!deniedFixture.state.modal->armed,"resume never auto-arms");
 e=gate::gateStep(ds,flags,.0001,{});ck(e.closed&&e.requireRelease,"full close just beyond .9");
 Fixture hiddenFixture("lab");auto hs=hiddenFixture.context();gate::gateEnter(hs,identity,flags);auto hiddenModal=web::stringify(modalJson(hiddenFixture.state));flags.worldVisible=false;e=gate::gateStep(hs,flags,NAN,lost);ck(e.audio.empty()&&hiddenModal==web::stringify(modalJson(hiddenFixture.state)),"hidden gate ignores lost/input/dt before validation");flags.worldVisible=true;hiddenFixture.inside->moor="yard";e=gate::gateStep(hs,flags,NAN,{});ck(e.closed&&!e.requireRelease&&!hiddenFixture.state.consoleHeld,"missing guard closes without normal-close release effects");
 gate::Modal selectionModal;selectionModal.focus=2;gate::Input select;select.confirm=true;select.hit=u"code\u00a0";ck(gate::selection(selectionModal,select)==0,"single whitespace suffix follows Number conversion");select.hit=u"code";ck(gate::selection(selectionModal,select)==-1,"missing hit suffix does not fall through to confirm");select.hit=u"code2junk";select.digits={true,true,true};ck(gate::selection(selectionModal,select)==0,"digits 1 then 2 then 3 outrank hit/confirm");
 ck(codes==8192&&resolve==256&&entries==4096&&sequences==192&&accepted>0&&rejected>0&&cleared>0&&denied>0&&closed>0&&releases>0&&holds>0&&hidden>0&&gather>0&&damage>0&&combat>0,"all positive gate branches exercised");
 std::cout<<"GATE56_PASS codes="<<codes<<" resolutions="<<resolve<<" entries="<<entries<<" sequences="<<sequences<<" gateSteps="<<gateSteps<<" combatSteps="<<combat<<" admitted="<<accepted<<" blocked="<<rejected<<" cleared="<<cleared<<" denied="<<denied<<" closed="<<closed<<" releaseSignals="<<releases<<" heldSteps="<<holds<<" hiddenSteps="<<hidden<<" gatherSteps="<<gather<<" suitDamageSteps="<<damage<<" checks="<<checks<<" maxError="<<maxError<<'\n';
 }catch(const std::exception&e){std::cerr<<"GATE56_FAIL "<<where<<": "<<e.what()<<'\n';return 1;}}
