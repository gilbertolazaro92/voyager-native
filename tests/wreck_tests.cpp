#include "../src/orbital_wreck.hpp"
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
  std::string path=std::string("reference/wreck-1.6.7/")+name+".jsonl.gz";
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
static J tj(const Tool &u){auto j=object();put(j,"fire",json(u.fire));put(j,"waitRelease",json(u.waitRelease));put(j,"cap",json(u.cap));put(j,"heat",json(u.heat));put(j,"lock",json(u.lock));put(j,"delay",json(u.delay));put(j,"angle",json(u.angle));put(j,"flash",json(u.flash));return j;}
static J ej(const Events &events){auto j=array();for(auto &e:events){auto a=object();put(a,"type",json(e.type));put(a,"id",json(e.id));put(a,"wave",json(e.wave));put(a,"channel",json(e.channel));put(a,"value",json(e.value));put(a,"duration",json(e.duration));put(a,"gain",json(e.gain));put(a,"pan",json(e.pan));put(a,"pitch",json(e.pitch));put(a,"dialogue",json(e.dialogue));j.values.push_back(a);}return j;}
namespace w=vy::wreck;
static catalog::Celestial readBody(const J &j){catalog::Celestial b;b.id=text(j.get(u"id"));b.kind=text(j.get(u"kind"));b.seed=uint32_t(num(j.get(u"seed")));b.width=int(num(j.get(u"widthTiles")));return b;}
static catalog::System readSystem(const J &j){catalog::System s;s.seed=uint32_t(num(j.get(u"seed")));for(auto &b:j.get(u"bodies").values)s.bodies.push_back(readBody(b));return s;}
static std::optional<w::Wreck> readWreck(const J &j){if(j.type==J::Null)return {};w::Wreck a;a.id=text(j.get(u"id"));a.serial=text(j.get(u"serial"));a.tape=int(num(j.get(u"tape")));a.heard=j.get(u"heard").truth();a.logged=j.get(u"logged").truth();a.bag=chests::loadBag(j.get(u"bag"),8);for(auto &key:j.get(u"guards").keys)a.guards[web::narrow(key)]=readGuard(j.get(u"guards").get(key));return a;}
static J wj(const std::optional<w::Wreck> &a){if(!a)return {};auto j=object(),guards=object();put(j,"id",json(a->id));put(j,"serial",json(a->serial));put(j,"tape",json(a->tape));put(j,"heard",json(a->heard));put(j,"logged",json(a->logged));put(j,"bag",chests::bagJson(a->bag));for(auto &g:a->guards)put(guards,g.first.c_str(),watchroom::json(g.second));put(j,"guards",guards);return j;}
static J sj(const std::optional<w::Signal> &a){if(!a)return {};auto j=object();put(j,"serial",json(a->serial));put(j,"logged",json(a->logged));return j;}
static std::optional<w::Cabin> readCabin(const J &j){if(j.type==J::Null)return {};w::Cabin a;a.orbital=text(j.get(u"orbital"));a.room=text(j.get(u"room"));a.x=num(j.get(u"x"));a.dir=int(num(j.get(u"dir")));a.phase=num(j.get(u"phase"));a.walk=num(j.get(u"walk"));a.flash=num(j.get(u"flash"));if(j.get(u"moor").type!=J::Null)a.moor=w::Moor{int(num(j.get(u"moor").get(u"dir"))),num(j.get(u"moor").get(u"t"))};return a;}
static J cj(const std::optional<w::Cabin> &a){if(!a)return {};auto j=object();put(j,"orbital",json(a->orbital));put(j,"room",json(a->room));put(j,"x",json(a->x));put(j,"dir",json(a->dir));put(j,"phase",json(a->phase));put(j,"walk",json(a->walk));put(j,"flash",json(a->flash));J m;if(a->moor){m=object();put(m,"dir",json(a->moor->dir));put(m,"t",json(a->moor->t));}put(j,"moor",m);return j;}
static std::optional<w::Modal> readModal(const J &j){if(j.type==J::Null)return {};w::Modal d;d.kind=text(j.get(u"kind"));if(j.has(u"from"))d.from=text(j.get(u"from"));if(j.has(u"focus"))d.focus=int(num(j.get(u"focus")));if(j.has(u"key")){d.key=text(j.get(u"key"));d.side=text(j.get(u"side"));d.index=num(j.get(u"index"));}return d;}
static J mj(const std::optional<w::Modal> &d){if(!d)return {};auto j=object();put(j,"kind",json(d->kind));if(d->focus)put(j,"focus",json(*d->focus));if(!d->from.empty())put(j,"from",json(d->from));if(!d->key.empty()){put(j,"key",json(d->key));put(j,"side",json(d->side));put(j,"index",json(d->index));}return j;}
static J shipj(const w::Ship &a){auto j=object();put(j,"canNavigate",json(a.canNavigate));put(j,"mooredWreck",json(a.mooredWreck));put(j,"vx",json(a.vx));put(j,"vy",json(a.vy));put(j,"y",json(a.y));put(j,"targetY",json(a.targetY));return j;}
static J playerj(const w::Player &a){auto j=object();put(j,"health",json(a.health));put(j,"maxHealth",json(a.maxHealth));put(j,"shield",json(a.shield));put(j,"maxShield",json(a.maxShield));put(j,"jetFuel",json(a.jetFuel));put(j,"maxJet",json(a.maxJet));put(j,"shieldRechargeDelay",json(a.shieldRechargeDelay));return j;}
struct Fixture {w::State s;Tool tool;watchroom::pc::Memory aim;Inventory bag;
 explicit Fixture(const J &j):bag(chests::loadBag(j.get(u"bag"),16)){
 s.wreck=readWreck(j.get(u"wreck"));s.inside=readCabin(j.get(u"inside"));s.modal=readModal(j.get(u"modal"));auto &a=j.get(u"ship");s.ship={a.get(u"canNavigate").truth(),a.get(u"mooredWreck").truth(),num(a.get(u"vx")),num(a.get(u"vy")),num(a.get(u"y")),num(a.get(u"targetY"))};auto &p=j.get(u"player");s.player={num(p.get(u"health")),num(p.get(u"maxHealth")),num(p.get(u"shield")),num(p.get(u"maxShield")),num(p.get(u"jetFuel")),num(p.get(u"maxJet")),num(p.get(u"shieldRechargeDelay"))};tool=readTool(j.get(u"tool"));if(j.get(u"padAim").type!=J::Null)aim.padAim=std::array<double,2>{num(j.get(u"padAim").values.at(0)),num(j.get(u"padAim").values.at(1))};s.toolRect=j.get(u"toolRect");s.drillRun=j.get(u"drillRun");s.mining=j.get(u"mining");s.ray=j.get(u"ray");s.consoleHeld=j.get(u"consoleHeld").truth();s.fieldPresent=true;
 }
 w::Context context(){return {s,tool,aim};}
 J snap(){auto j=object();put(j,"wreck",wj(s.wreck));put(j,"inside",cj(s.inside));put(j,"modal",mj(s.modal));put(j,"ship",shipj(s.ship));put(j,"player",playerj(s.player));put(j,"tool",tj(tool));J m;if(aim.padAim){m=array();m.values={json((*aim.padAim)[0]),json((*aim.padAim)[1])};}put(j,"padAim",m);put(j,"bag",chests::bagJson(bag));put(j,"toolRect",s.toolRect);put(j,"drillRun",s.drillRun);put(j,"mining",s.mining);put(j,"ray",s.ray);put(j,"consoleHeld",json(s.consoleHeld));return j;}
};
static J effects(const w::Effects &e){auto events=e.audio;if(e.clearField){Event x;x.type="fieldClear";events.insert(events.begin(),x);}return ej(events);}
static void patch(Fixture &f,const J &p){auto &s=f.s;if(p.has(u"x")&&s.inside)s.inside->x=num(p.get(u"x"));if(p.has(u"modal")&&p.get(u"modal").type==J::Null)s.modal.reset();if(p.has(u"paused"))s.paused=p.get(u"paused").truth();if(p.has(u"invOpen"))s.invOpen=p.get(u"invOpen").truth();if(p.has(u"yard"))s.yard=p.get(u"yard").truth();if(p.has(u"index")&&s.modal)s.modal->index=num(p.get(u"index"));if(p.has(u"side")&&s.modal)s.modal->side=text(p.get(u"side"));if(p.has(u"freeSlot"))f.bag.slots.at(size_t(num(p.get(u"freeSlot"))))={};}
int main(){try{
 long absent=0,made=0,restored=0,rangeYes=0,actions=0,doors=0,moors=0,docks=0,rescues=0,moved=0,clears=0;
 int hosts=rows("hosts",[&](const J&r){auto sys=readSystem(r.get(u"sys"));auto h=w::wreckHost(sys,text(r.get(u"star")));same(json(h),r.get(u"host"));absent+=!h;});
 int makes=rows("make",[&](const J&r){auto sys=readSystem(r.get(u"sys"));std::optional<catalog::Celestial>b;if(r.get(u"body").type!=J::Null)b=readBody(r.get(u"body"));auto a=w::makeWreck(sys,b?&*b:nullptr,text(r.get(u"star")),r.get(u"raw"));same(wj(a),r.get(u"result"));same(w::wreckRecord(a?&*a:nullptr),r.get(u"record"));made+=bool(a);if(a)ck(a->bag.valid()&&a->bag.slots.size()==8,"valid bounded orbital inventory");});
 int signals=rows("signals",[&](const J&r){auto sys=readSystem(r.get(u"sys"));auto live=readWreck(r.get(u"live"));std::optional<catalog::Celestial>b;if(r.get(u"body").type!=J::Null)b=readBody(r.get(u"body"));std::map<std::string,J> progress;auto &p=r.get(u"progress");for(size_t i=0;i<p.keys.size();++i)progress[web::narrow(p.keys[i])]=p.values[i];same(sj(w::knownSignal(sys,text(r.get(u"star")),text(r.get(u"current")),live?&*live:nullptr,progress,b?&*b:nullptr)),r.get(u"result"));});
 int restores=rows("restore",[&](const J&r){Fixture f(r.get(u"initial"));auto c=f.context();auto e=w::restoreBoard(c,r.get(u"raw"));same(json(e.ok),r.get(u"ok"));same(f.snap(),r.get(u"state"));same(w::boardRecord(f.s),r.get(u"board"));same(effects(e),r.get(u"events"));restored+=e.ok;});
 int radios=rows("radio",[&](const J&r){Fixture f(r.get(u"initial"));auto &p=r.get(u"flags");f.s.yard=p.get(u"yard").truth();f.s.paused=p.get(u"paused").truth();f.s.invOpen=p.get(u"invOpen").truth();f.s.travel=p.get(u"travel").truth();f.s.mapOpen=p.get(u"mapOpen").truth();auto yes=w::radioRange(f.s);same(json(yes),r.get(u"range"));rangeYes+=yes;auto e=w::tuneWreck(f.s);same(json(e.ok),r.get(u"ok"));same(f.snap(),r.get(u"state"));same(effects(e),r.get(u"events"));});
 int sequences=rows("sequences",[&](const J&r){Fixture f(r.get(u"initial"));auto sys=readSystem(r.get(u"sys"));auto b=readBody(r.get(u"body"));auto star=text(r.get(u"star"));auto c=f.context();size_t n=0;
 for(auto &a:r.get(u"steps").values){auto base=where;where+=" step="+std::to_string(n++);patch(f,a.get(u"patch"));auto op=text(a.get(u"op"));auto &arg=a.get(u"args");w::Effects e;J result;int total=f.bag.total()+(f.s.wreck?f.s.wreck->bag.total():0);
 if(op=="hear")e=w::hearWreck(f.s);else if(op=="tune")e=w::tuneWreck(f.s);else if(op=="dock"){e=w::dockWreck(c);docks+=e.ok;}else if(op=="moor"){e=w::moorStep(c,num(arg));moors+=e.ok;}else if(op=="door"){e=w::useWreckDoor(c,text(arg));doors+=e.ok;}else if(op=="box")e.ok=w::wreckBox(f.s,text(arg))!=nullptr;else if(op=="open")e.ok=w::openBox(f.s,text(arg));else if(op=="move"){int got=w::moveBox(f.s,f.bag,num(arg));result=json(got);moved+=got;ck(total==f.bag.total()+f.s.wreck->bag.total(),"withdrawal conserves all resources including leftovers");}else if(op=="rescue"){e=w::rescueBoard(c);rescues+=e.ok;}else if(op=="restore")e=w::restoreBoard(c,arg);else if(op=="roundtrip"){auto record=w::wreckRecord(f.s.wreck?&*f.s.wreck:nullptr);f.s.wreck=w::makeWreck(sys,&b,star,record);e.ok=true;}else ck(false,"unknown op");
 if(op!="move")result=json(e.ok);
 same(result,a.get(u"result"));same(f.snap(),a.get(u"state"));same(w::boardRecord(f.s),a.get(u"board"));same(w::wreckRecord(f.s.wreck?&*f.s.wreck:nullptr),a.get(u"record"));same(effects(e),a.get(u"events"));clears+=e.clearField;++actions;where=base;
 }
 // Newly generated Wreck is also a borrowed gate056 source, never a copied guard view.
 std::optional<gate::Inside> inside{gate::Inside{}};inside->orbital=f.s.wreck->id;inside->room="loom";std::vector<chests::Resident> ruins;ck(gate::guardOf(inside,ruins,&*f.s.wreck)==&f.s.wreck->guards.at("loom"),"gate resolver aliases generated orbital guard");
 });
 where="native boundaries";
 auto sys=catalog::makeSystem(4);auto host=w::wreckHost(sys,"G00");ck(bool(host),"home always has a natural host");auto b=sys.find(*host);w::State s;s.wreck=w::makeWreck(sys,b,"G00");s.ship.canNavigate=true;Tool u;watchroom::pc::Memory memory{{std::array<double,2>{1,0}}};w::Context c{s,u,memory};w::tuneWreck(s);w::dockWreck(c);auto before=web::stringify(w::boardRecord(s));
 for(double dt:{double(NAN),double(INFINITY),-.01,1.01}){bool reject=false;try{w::moorStep(c,dt);}catch(const std::exception&){reject=true;}ck(reject&&before==web::stringify(w::boardRecord(s)),"invalid moor dt rejects before mutation");}
 w::moorStep(c,.8);w::moorStep(c,.8);ck(s.inside&&!s.inside->moor,"moor completes at1.6");s.inside->watch=Runtime{};s.inside->watch->kind="loom";s.inside->watch->t=12;s.inside->x=254;w::useWreckDoor(c,"loom");ck(s.inside->room=="loom"&&!s.inside->watch,"door creates fresh per-room runtime");
 s.inside.reset();ck(!w::moorStep(c,NAN).ok,"no moor no-op before validating dt");auto &g=s.wreck->guards.at("loom");g.hp=0;g.answer="cleared";g.drop=Drop{233,9,true,true};s.wreck->heard=true;auto rec=w::wreckRecord(&*s.wreck);auto reload=w::makeWreck(sys,b,"G00",rec);ck(reload&&reload->guards.at("loom").answer=="cleared"&&reload->guards.at("loom").drop->n==9,"answered guard and triple loot persist without regeneration");
 // Composition with gate056 borrows the generated guards, then roundtrips the actual wreck record.
 s.wreck=w::makeWreck(sys,b,"G00");s.wreck->heard=true;
 for(const std::string k:{"loom","spool"}){
  std::optional<gate::Inside> a{gate::Inside{}};a->orbital=s.wreck->id;a->room=k;a->x=100;std::vector<chests::Resident> ruins;gate::State modal;gate::Context gc{a,ruins,u,modal,&*s.wreck};gate::Flags flags;flags.motion=gate::Motion::Reduce;gate::Identity id{sys.seed,u"G00",web::u16(b->id)};
  ck(gate::gateEnter(gc,id,flags).entered,"generated guardian opens original passcode lifecycle");gate::gateStep(gc,flags,.24,{});gate::Input input;input.digits[size_t((modal.modal->codes.right+(k=="spool"?1:0))%3)]=true;gate::gateStep(gc,flags,0,input);
  auto &guard=s.wreck->guards.at(k);ck(k=="loom"?guard.hp==0&&guard.answer=="cleared"&&guard.drop&&guard.drop->n==9:guard.hp==30&&guard.answer=="denied"&&!guard.drop,"gate result mutates generated wreck guard in place");
 }
 rec=w::wreckRecord(&*s.wreck);reload=w::makeWreck(sys,b,"G00",rec);ck(reload&&reload->guards.at("loom").drop->n==9&&reload->guards.at("spool").answer=="denied","actual gate responses persist in wreck record");
 s.inside=w::cabin(*s.wreck,"collar",40,1);before=web::stringify(w::boardRecord(s));auto raw=object();put(raw,"id",json(s.wreck->id));put(raw,"room",json("collar"));J nan=json(double(NAN));put(raw,"x",nan);auto oldTool=web::stringify(tj(u));ck(!w::restoreBoard(c,raw).ok&&before==web::stringify(w::boardRecord(s))&&oldTool==web::stringify(tj(u)),"nonfinite board rejected atomically");
 s.inside.reset();s.modal.reset();s.fieldPresent=false;w::tuneWreck(s);auto absentField=w::dockWreck(c);ck(absentField.ok&&!absentField.clearField,"absent field needs no clear callback");
 ck(hosts==1440&&makes==6912&&signals==2048&&restores==3072&&radios==512&&sequences==64&&absent>0&&made>0&&restored>0&&rangeYes>0&&doors>0&&moors>0&&docks>0&&rescues>0&&moved>0&&clears>0,"all positive branches exercised");
 std::cout<<"WRECK57_PASS hosts="<<hosts<<" makeCases="<<makes<<" signalCases="<<signals<<" restoreCases="<<restores<<" radioCases="<<radios<<" sequences="<<sequences<<" actions="<<actions<<" absentHosts="<<absent<<" made="<<made<<" boardsRestored="<<restored<<" radioReady="<<rangeYes<<" doors="<<doors<<" moorSteps="<<moors<<" docks="<<docks<<" rescues="<<rescues<<" transferred="<<moved<<" fieldClearSignals="<<clears<<" checks="<<checks<<" maxError="<<maxError<<'\n';
 }catch(const std::exception&e){std::cerr<<"WRECK57_FAIL "<<where<<": "<<e.what()<<'\n';return 1;}}
