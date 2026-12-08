#include "../src/fortress_inside.hpp"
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
  std::string path=std::string("reference/fort-1.6.7/")+name+".jsonl.gz";
  gzFile file=gzopen(path.c_str(),"rb");ck(file,"missing "+path);char buf[32768];std::string line;int count=0;
  while(gzgets(file,buf,sizeof buf)){
    line+=buf;if(line.back()!='\n')continue;
    where=std::string(name)+" "+std::to_string(count);f(web::Parser{line}.parse());line.clear();++count;
  }
  int err=0;gzerror(file,&err);ck(err==Z_OK||err==Z_STREAM_END,"gzip read");ck(line.empty(),"truncated row");gzclose(file);return count;
}
using namespace vy::watchroom;
static Tool readTool(const J &j){Tool u;u.fire=j.get(u"fire").boolean;u.waitRelease=j.get(u"waitRelease").boolean;u.cap=int(num(j.get(u"cap")));u.heat=num(j.get(u"heat"));u.lock=num(j.get(u"lock"));u.delay=num(j.get(u"delay"));u.angle=num(j.get(u"angle"));u.flash=num(j.get(u"flash"));return u;}
static Suit readSuit(const J &j){return {num(j.get(u"health")),num(j.get(u"shield")),num(j.get(u"delay")),num(j.get(u"grace")),j.get(u"aboard").boolean};}
static J tj(const Tool &u){auto j=object();put(j,"fire",json(u.fire));put(j,"waitRelease",json(u.waitRelease));put(j,"cap",json(u.cap));put(j,"heat",json(u.heat));put(j,"lock",json(u.lock));put(j,"delay",json(u.delay));put(j,"angle",json(u.angle));put(j,"flash",json(u.flash));return j;}
static J pj(const Suit &p){auto j=object();put(j,"health",json(p.health));put(j,"shield",json(p.shield));put(j,"delay",json(p.delay));put(j,"grace",json(p.grace));put(j,"aboard",json(p.aboard));return j;}
static J ej(const Events &events){auto j=array();for(auto &e:events){auto a=object();put(a,"type",json(e.type));put(a,"id",json(e.id));put(a,"wave",json(e.wave));put(a,"channel",json(e.channel));put(a,"value",json(e.value));put(a,"duration",json(e.duration));put(a,"gain",json(e.gain));put(a,"pan",json(e.pan));put(a,"pitch",json(e.pitch));put(a,"dialogue",json(e.dialogue));j.values.push_back(a);}return j;}
namespace f=vy::fort;
static std::optional<catalog::Station> readDef(const J &j){if(j.type==J::Null)return {};catalog::Station d;d.fortress=j.get(u"fortress").truth();d.seed=uint32_t(num(j.get(u"seed")));for(auto &v:j.get(u"rooms").values)d.rooms.push_back(text(v));auto &nodes=j.get(u"nodes");for(size_t i=0;i<nodes.keys.size();++i){catalog::Node n;n.id=web::narrow(nodes.keys[i]);auto &v=nodes.values[i];n.width=int(num(v.get(u"width")));for(auto &a:v.get(u"anchors").values){catalog::Anchor z;z.kind=text(a.get(u"kind"));z.x=int(num(a.get(u"x")));n.anchors.push_back(z);}d.nodes.push_back(n);}return d;}
static J boxj(const f::Box &c,bool placed=false){auto j=object();put(j,"key",json(c.key));put(j,"ammo",json(c.ammo));put(j,"n",json(c.n));put(j,"rare",json(c.rare));put(j,"m",json(c.m));if(placed){put(j,"ix",json(c.ix));put(j,"room",json(c.room));put(j,"x",json(c.x));}return j;}
static J guardsj(const std::optional<f::Guards>&g){if(!g)return {};auto j=object(),a=object();put(j,"v",json(1));for(auto &s:g->guards){auto k=object();put(k,"room",json(s.room));put(k,"max",json(s.max));put(k,"hp",json(s.hp));put(k,"n",json(s.n));a.put(web::u16(s.room),k);}put(j,"guards",a);put(j,"roll",json(g->roll));return j;}
static J boxesj(const std::optional<std::vector<f::Box>>&g){if(!g)return {};auto j=array();for(auto &c:*g)j.values.push_back(boxj(c,true));return j;}
static J strings(const std::vector<std::string>&v){auto j=array();for(auto &s:v)j.values.push_back(json(s));return j;}
static J nums(const std::vector<double>&v){auto j=array();for(auto n:v)j.values.push_back(json(n));return j;}
static J runtimej(const std::optional<f::Runtime>&z){if(!z)return {};auto j=object();put(j,"room",json(z->room));put(j,"mode",json(z->mode));put(j,"t",json(z->t));put(j,"left",json(z->left));put(j,"facing",json(z->facing));put(j,"glow",json(z->glow));put(j,"stung",json(z->stung));put(j,"mark",json(z->mark));J p;if(z->pulse){p=object();put(p,"fromX",json(z->pulse->fromX));put(p,"x",json(z->pulse->x));put(p,"t",json(z->pulse->t));put(p,"span",json(z->pulse->span));}put(j,"pulse",p);return j;}
static J visitj(const f::Visit&y){auto j=object();put(j,"node",json(y.node));put(j,"stage",json(y.stage));put(j,"x",json(y.x));put(j,"facing",json(y.facing));J hp;if(y.hp){hp=object();for(auto &[k,v]:*y.hp)hp.put(web::u16(k),json(v));}put(j,"hp",hp);put(j,"runtime",runtimej(y.guard));put(j,"record",y.progresoRecord);return j;}
static f::Visit readVisit(const J &j,const catalog::Station *def,const J&body){f::Visit y;y.def=def;y.body=body;y.progresoRecord=j.get(u"record");y.stage=text(j.get(u"stage"));y.node=text(j.get(u"node"));y.x=num(j.get(u"x"));y.facing=int(num(j.get(u"facing")));y.walk=true;auto &hp=j.get(u"hp");if(hp.type!=J::Null){y.hp.emplace();for(size_t i=0;i<hp.keys.size();++i)(*y.hp)[web::narrow(hp.keys[i])]=num(hp.values[i]);}return y;}
static J nearj(const std::optional<f::Near>&n){if(!n)return {};auto j=object();put(j,"to",json(n->to));put(j,"x",json(n->x));if(n->box)put(j,"box",json(*n->box));return j;}
static J toastsj(const std::vector<f::Toast>&v){auto j=array();for(auto &x:v){auto t=object();put(t,"key",json(x.key));put(t,"color",json(x.color));put(t,"life",json(x.life));j.values.push_back(t);}return j;}
static J livej(const std::optional<f::OpenBox>&b){if(!b)return {};auto j=object(),a=array();put(j,"key",json(b->key));put(j,"ix",json(b->ix));put(j,"room",json(b->room));put(j,"done",json(b->done));for(auto &q:b->left){auto k=object();put(k,"id",json(q.id));put(k,"n",json(q.n));put(k,"ac",json(q.ac));a.values.push_back(k);}put(j,"left",a);return j;}
static J modalj(const f::BoxModal&m){if(!m.chest)return {};auto j=object();put(j,"chest",json(m.chest));put(j,"fort",json(m.fort));put(j,"key",json(m.key));put(j,"index",json(m.index));return j;}
static f::Ammo readAmmo(const J &j){return {j.get(u"installed").truth(),int(num(j.get(u"laser"))),int(num(j.get(u"missiles")))};}
static J ammoj(const f::Ammo&a){auto j=object();put(j,"installed",json(a.installed));put(j,"laser",json(a.laser));put(j,"missiles",json(a.missiles));return j;}
int main(){try{
 long steps=0,changes=0,kills=0,hurt=0,nearGuards=0,nearBoxes=0,lootSteps=0,transfers=0;
 int policies=rows("policies",[&](const J&r){auto d=readDef(r.get(u"def"));auto &b=r.get(u"body");same(json(f::guardCount(b)),r.get(u"guardCount"));same(json(f::fortSeed(b,d?d->seed:0)),r.get(u"seed"));same(boxj(f::fortBox(d?&*d:nullptr,b,r.get(u"ix"))),r.get(u"box"));same(json(f::fortOf(b)),r.get(u"fort"));same(json(f::safeHp(b.get(u"danger"),48)),r.get(u"safe"));});
 int plans=rows("plans",[&](const J&r){auto d=readDef(r.get(u"def"));same(guardsj(f::fortGuards(&*d,r.get(u"body"))),r.get(u"guards"));same(boxesj(f::fortChests(&*d,r.get(u"body"))),r.get(u"chests"));});
 int records=rows("records",[&](const J&r){auto d=readDef(r.get(u"def"));auto id=text(r.get(u"id"));auto &rec=r.get(u"record");auto before=web::stringify(rec);same(strings(f::cleanedRooms(rec,id,&*d)),r.get(u"cleaned"));same(nums(f::openedBoxes(rec,id,num(r.get(u"count")))),r.get(u"opened"));auto next=f::markInside(rec,id,r.get(u"patch"));same(next,r.get(u"marked"));ck(before==web::stringify(rec),"markInside leaves input untouched");same(json(f::fortCleared(next,id,&*d)),r.get(u"cleared"));same(json(f::fortLine(next,id,&*d)),r.get(u"es"));same(json(f::fortLine(next,id,&*d,true)),r.get(u"en"));});
 int sequences=rows("sequences",[&](const J&r){auto d=readDef(r.get(u"def"));auto &a=r.get(u"initial");auto y=readVisit(a.get(u"visit"),&*d,r.get(u"body"));auto u=readTool(a.get(u"tool"));auto p=readSuit(a.get(u"suit"));auto progress=a.get(u"progress");same(visitj(y),a.get(u"visit"));size_t n=0;for(auto &s:r.get(u"steps").values){auto base=where;where+=" step="+std::to_string(n++);auto &in=s.get(u"input");y.node=text(in.get(u"node"));y.stage=text(in.get(u"stage"));y.x=num(in.get(u"x"));if(in.get(u"wait").type!=J::Null)u.waitRelease=true;if(in.get(u"hp").type!=J::Null){y.hp.emplace();(*y.hp)[y.node]=num(in.get(u"hp"));}if(in.get(u"record").type!=J::Null)y.progresoRecord=in.get(u"record");if(in.get(u"drill").truth())u.fire=false;
 auto near=f::fortNear(y);same(nearj(near),s.get(u"near"));nearGuards+=near&&near->to=="guard";nearBoxes+=near&&near->to=="box";auto before=y.hp;double sh=p.shield,hp=p.health;auto e=f::stepFort(y,u,p,progress,num(s.get(u"dt")),in.get(u"held").truth());same(json(e.changed),s.get(u"changed"));same(visitj(y),s.get(u"visit"));same(tj(u),s.get(u"tool"));same(pj(p),s.get(u"suit"));same(progress,s.get(u"progress"));same(ej(e.audio),s.get(u"events"));same(toastsj(e.toasts),s.get(u"toasts"));same(json(f::allClear(y)),s.get(u"allClear"));++steps;changes+=e.changed;kills+=!e.toasts.empty();hurt+=sh>p.shield||hp>p.health;where=base;}
 });
 int loot=rows("loot",[&](const J&r){auto d=readDef(r.get(u"def"));f::Visit y;y.def=&*d;y.body=r.get(u"body");y.node=text(r.get(u"room"));y.walk=true;auto &b=r.get(u"before");auto bag=chests::loadBag(b.get(u"bag"),16);auto ammo=readAmmo(b.get(u"ammo"));auto progress=b.get(u"progress");std::optional<f::OpenBox> live;f::BoxModal modal;Events events;bool ok=f::openFortBox(y,num(r.get(u"ix")),live,modal,events);same(json(ok),r.get(u"opened"));same(livej(live),r.get(u"open").get(u"live"));same(modalj(modal),r.get(u"open").get(u"modal"));same(ej(events),r.get(u"open").get(u"events"));size_t i=0;for(auto &s:r.get(u"steps").values){auto base=where;where+=" step="+std::to_string(i++);modal.index=num(s.get(u"index"));if(s.get(u"install").truth())ammo.installed=true;if(s.get(u"emptyAmmo").truth())ammo.laser=ammo.missiles=0;if(s.get(u"freeSlot").type!=J::Null)bag.slots.at(size_t(num(s.get(u"freeSlot"))))={};int before=bag.total()+ammo.laser+ammo.missiles;for(auto &q:live->left)before+=q.n;int got=f::takeFort(y,live,modal,bag,ammo,progress,num(s.get(u"qty")));same(json(got),s.get(u"n"));same(livej(live),s.get(u"live"));same(modalj(modal),s.get(u"modal"));same(ammoj(ammo),s.get(u"ammo"));same(chests::bagJson(bag),s.get(u"bag"));same(progress,s.get(u"progress"));int after=bag.total()+ammo.laser+ammo.missiles;for(auto &q:live->left)after+=q.n;ck(before==after&&bag.valid(),"ammo/material transfers conserve leftovers");++lootSteps;transfers+=got;where=base;}});
 where="native boundaries";
 f::BoardFlags flags;flags.plan=flags.canLandNow=flags.ship=flags.space=true;ck(f::canBoardFort(flags),"space approach permits board");flags.air=true;ck(!f::canBoardFort(flags),"active flight blocks boarding");
 auto def=catalog::makeFortress(42,"P0","TEST",4);f::Visit y;y.def=&def;y.body=object();put(y.body,"id",json("P0"));y.node="M-02";y.stage="walk";y.x=f::guardSlot(y)+45;Tool u;u.fire=true;Suit p;J progress=object();
 for(double dt:{double(NAN),double(INFINITY),-.1,1.1}){bool bad=false;try{f::stepFort(y,u,p,progress,dt,true);}catch(const std::exception&){bad=true;}ck(bad&&!y.hp&&!y.guard,"invalid dt rejects before mutation");}
 ck(policies==4096&&plans==512&&records==4096&&sequences==96&&loot==96&&changes>0&&kills>0&&hurt>0&&nearGuards>0&&nearBoxes>0&&transfers>0,"all fort branches exercised");
 std::cout<<"FORT58_PASS policies="<<policies<<" plans="<<plans<<" records="<<records<<" sequences="<<sequences<<" combatSteps="<<steps<<" changedSteps="<<changes<<" clearSteps="<<kills<<" suitDamageSteps="<<hurt<<" nearGuards="<<nearGuards<<" nearBoxes="<<nearBoxes<<" lootCases="<<loot<<" lootSteps="<<lootSteps<<" transferred="<<transfers<<" checks="<<checks<<" maxError="<<maxError<<'\n';
 }catch(const std::exception&e){std::cerr<<"FORT58_FAIL "<<where<<": "<<e.what()<<'\n';return 1;}}
