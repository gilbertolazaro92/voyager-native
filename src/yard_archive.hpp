#pragma once
#include "yard_session.hpp"
#include "alcaudon_model.hpp"
#include <zlib.h>
#include <set>
//071 standalone, bounded archive of an ordinary mechanical Session. Not .vyn / Native30.
namespace vy::expedition {class StationArchive;}
namespace vy::yard {
class SessionArchive {
 friend class ::vy::expedition::StationArchive;
 static void require(bool b){if(!b)throw std::runtime_error("Invalid yard session archive");}
 static double num(const J&j,double lo,double hi,bool integer=false){require(j.type==J::Number&&std::isfinite(j.number)&&j.number>=lo&&j.number<=hi&&(!integer||std::floor(j.number)==j.number));return j.number;}
 static bool bit(const J&j){require(j.type==J::Bool);return j.boolean;}
 static std::string str(const J&j,size_t max=128){require(j.type==J::String&&j.string.size()<=max);return web::narrow(j.string);}
 static void shape(const J&j,std::initializer_list<const char*>keys){require(j.type==J::Object&&j.keys.size()==keys.size()&&j.values.size()==keys.size());for(auto k:keys)require(j.has(web::u16(k)));}
 static void tree(const J&j,size_t depth,size_t&nodes){require(depth<=32&&++nodes<=50000&&j.string.size()<=262144);if(j.type==J::Number)require(std::isfinite(j.number));if(j.type==J::Object){require(j.keys.size()==j.values.size());std::set<std::u16string>keys;for(auto&k:j.keys)require(k.size()<=1024&&keys.insert(k).second);}else{require(j.keys.empty());if(j.type!=J::Array)require(j.values.empty());}for(auto&v:j.values)tree(v,depth+1,nodes);}
 static J inventory(const Inventory&inv){require(inv.valid()&&inv.stockEpoch<=9007199254740991ull);auto j=catalog::object(),a=catalog::array();catalog::put(j,"epoch",catalog::json(double(inv.stockEpoch)));for(auto&s:inv.slots){if(!s){a.values.push_back({});continue;}auto q=catalog::object();catalog::put(q,"id",catalog::json(items::catalog[s.id].id));catalog::put(q,"n",catalog::json(s.n));catalog::put(q,"favorite",catalog::json(s.favorite));a.values.push_back(q);}catalog::put(j,"slots",a);return j;}
 static Inventory inventory(const J&j,int size){shape(j,{"epoch","slots"});Inventory inv(size);inv.stockEpoch=uint64_t(num(j.get(u"epoch"),0,9007199254740991.,true));auto&a=j.get(u"slots");require(a.type==J::Array&&a.values.size()==size_t(size));for(int i=0;i<size;++i){auto&q=a.values[i];if(q.type==J::Null)continue;shape(q,{"id","n","favorite"});auto id=str(q.get(u"id"));int n=-1;for(int k=0;k<int(std::size(items::catalog));++k)if(id==items::catalog[k].id)n=k;require(n>=0);inv.slots[i]={n,int(num(q.get(u"n"),1,64,true)),bit(q.get(u"favorite"))};}require(inv.valid());return inv;}
 static J state(const supply::State&s){auto j=catalog::object(),p=catalog::object(),sources=catalog::object();catalog::put(j,"eva",inventory(s.eva));catalog::put(j,"cargo",inventory(s.cargo));catalog::put(j,"work",workshop::json(s.work));catalog::put(j,"core",reactor::json(s.core));catalog::put(j,"alcaudon",alcaudon::json(s.alcaudon));catalog::put(j,"millCount",catalog::json(s.millCount));catalog::put(j,"toolAvailable",catalog::json(s.toolAvailable));catalog::put(p,"health",catalog::json(s.health));catalog::put(p,"shield",catalog::json(s.shield));catalog::put(p,"jetFuel",catalog::json(s.jetFuel));catalog::put(p,"shieldRechargeDelay",catalog::json(s.shieldRechargeDelay));catalog::put(j,"vitals",p);catalog::put(sources,"star",catalog::json(s.storage.star));catalog::put(sources,"body",catalog::json(s.storage.body));catalog::put(sources,"habitation",catalog::json(s.storage.habitation));catalog::put(sources,"locker",inventory(s.storage.locker));catalog::put(sources,"progress",s.storage.progress);catalog::put(sources,"distant",s.storage.distant);catalog::put(j,"sources",sources);return j;}
 static supply::State state(const J&j){
  const bool hasAlcaudon=j.has(u"alcaudon");
  if(hasAlcaudon)shape(j,{"eva","cargo","work","core","alcaudon","millCount","toolAvailable","vitals","sources"});else shape(j,{"eva","cargo","work","core","millCount","toolAvailable","vitals","sources"});supply::State s;s.eva=inventory(j.get(u"eva"),16);s.cargo=inventory(j.get(u"cargo"),32);
  auto&w=j.get(u"work");shape(w,{"v","credits","levels","env"});bool mining=num(w.get(u"v"),3,4,true)==4;s.work.credits=int64_t(num(w.get(u"credits"),0,double(workshop::MAX_CREDITS),true));auto&l=w.get(u"levels");if(mining){shape(l,{"health","shield","walk","flight","tank","charger","mine"});s.work.mine=int(num(l.get(u"mine"),1,2,true));}else shape(l,{"health","shield","walk","flight","tank","charger"});for(int i=0;i<6;++i)s.work.levels[i]=int(num(l.get(web::u16(workshop::BRANCHES[i])),0,3,true));auto&e=w.get(u"env");shape(e,{"cold","heat","rad"});for(int i=0;i<3;++i)s.work.env[i]=bit(e.get(web::u16(workshop::CHANNELS[i])));s.stats=workshop::suitStats(s.work);
  auto&c=j.get(u"core");shape(c,{"v","installed","charge"});num(c.get(u"v"),2,2,true);s.core={bit(c.get(u"installed")),int(num(c.get(u"charge"),0,100,true))};require(s.core.installed||s.core.charge==0);
  if(hasAlcaudon){auto&a=j.get(u"alcaudon");shape(a,{"v","issued","installed","hull","shield","delay","laser","missiles"});num(a.get(u"v"),1,1,true);s.alcaudon=alcaudon::record(a);num(a.get(u"laser"),0,alcaudon::LASER,true);num(a.get(u"missiles"),0,alcaudon::MISSILES,true);num(a.get(u"hull"),0,alcaudon::HULL);num(a.get(u"shield"),0,alcaudon::SHIELD);num(a.get(u"delay"),0,alcaudon::SHIELD_DELAY);require(s.alcaudon.installed||(s.alcaudon.laser==0&&s.alcaudon.missiles==0));}
  s.millCount=num(j.get(u"millCount"),0,4294967294.,true);s.toolAvailable=bit(j.get(u"toolAvailable"));auto&v=j.get(u"vitals");shape(v,{"health","shield","jetFuel","shieldRechargeDelay"});s.health=num(v.get(u"health"),0,s.stats.maxHealth);s.shield=num(v.get(u"shield"),0,s.stats.maxShield);s.jetFuel=num(v.get(u"jetFuel"),0,s.stats.maxJet);s.shieldRechargeDelay=num(v.get(u"shieldRechargeDelay"),0,99);
  auto&so=j.get(u"sources");shape(so,{"star","body","habitation","locker","progress","distant"});s.storage.star=str(so.get(u"star"));s.storage.body=str(so.get(u"body"));s.storage.habitation=bit(so.get(u"habitation"));s.storage.locker=inventory(so.get(u"locker"),8);s.storage.progress=so.get(u"progress");s.storage.distant=so.get(u"distant");require(s.storage.progress.type==J::Object&&s.storage.distant.type==J::Object);return s;
 }
 static J frame(const Session::Frame&f){auto j=catalog::object(),v=f.yard.visit().snapshot();auto&y=f.yard.visit();catalog::put(v,"doorFlash",catalog::json(y.doorFlash));catalog::put(v,"millTime",catalog::json(y.millTime));catalog::put(v,"walk",catalog::json(y.eva.walk));catalog::put(v,"phase",catalog::json(y.eva.phase));catalog::put(v,"fuel",catalog::json(y.fuel));catalog::put(j,"visit",v);catalog::put(j,"state",state(Session::resources(f)));catalog::put(j,"captured",catalog::json(f.captured));catalog::put(j,"departed",catalog::json(f.departed));J t;if(f.tool){t=f.tool->save();catalog::put(t,"cap",catalog::json(f.tool->cap()));}catalog::put(j,"tool",t);return j;}
 static std::unique_ptr<Session::Frame>frame(const J&j,uint32_t seed,const J&fortBody={}){
  shape(j,{"visit","state","captured","departed","tool"});auto s=state(j.get(u"state"));auto&v=j.get(u"visit");
  require(v.type==J::Object);const bool sale=v.has(u"saleTime");const bool fz=v.has(u"fortress"); //285: "fortress" sólo en visitas F0
  if(sale&&fz)shape(v,{"schema","seed","stage","node","x","y","facing","timer","clock","saleTime","seen","doorFlash","millTime","walk","phase","fuel","fortress"});
  else if(sale)shape(v,{"schema","seed","stage","node","x","y","facing","timer","clock","saleTime","seen","doorFlash","millTime","walk","phase","fuel"});
  else if(fz)shape(v,{"schema","seed","stage","node","x","y","facing","timer","clock","seen","doorFlash","millTime","walk","phase","fuel","fortress"});
  else shape(v,{"schema","seed","stage","node","x","y","facing","timer","clock","seen","doorFlash","millTime","walk","phase","fuel"});
  require(fz==(fortBody.type==J::Object&&!fortBody.keys.empty())); //285: la clave fortress del visit casa con el cuerpo raíz
  num(v.get(u"schema"),1,1,true);num(v.get(u"seed"),seed^0xaef35197u,seed^0xaef35197u,true);auto f=std::make_unique<Session::Frame>(seed,s,num(v.get(u"fuel"),0,100),J{});auto&y=f->yard.visit_;
  if(fz){
   //285: reconstruir el plano F0. `seed` es la semilla mezclada del payload
   //(def.seed^SALT); makeFortress mezcla él solo: se le pasa el systemSeed real
   //(XOR involutivo) para regenerar exactamente el mismo plano e id F0.
   const auto&fzv=v.get(u"fortress");shape(fzv,{"record"});require(fzv.get(u"record").type==J::Object);
   auto bodySeed=uint32_t(num(fortBody.get(u"seed"),0,4294967295.,true));
   auto def=catalog::makeFortress(bodySeed,str(fortBody.get(u"id"),64),str(fortBody.get(u"name"),64),seed^0x7c1a5e3bu^((bodySeed+1u)*0x9e3779b1u));
   require(def.seed==(seed^0xaef35197u));
   y.adoptFortress(def,fortBody,fzv.get(u"record"));
  }
  y.stage=str(v.get(u"stage"));bool found=false;for(auto k:{"hold","capture","berth","exit","walk","board","release"})if(y.stage==k)found=true;require(found);y.node=str(v.get(u"node"));found=false;for(auto&n:y.def().nodes)if(y.node==n.id)found=true;require(found&&(y.walk()||y.node=="D0"));y.eva.x=num(v.get(u"x"),15,y.cell().width-15);y.eva.y=num(v.get(u"y"),-24,0);require(!y.walk()||y.eva.y==0);y.eva.facing=int(num(v.get(u"facing"),-1,1,true));require(y.eva.facing!=0);y.timer=num(v.get(u"timer"),0,duration(y.stage)>0?duration(y.stage):1e10);y.clock=num(v.get(u"clock"),0,1e10);require(y.timer<=y.clock);y.saleTime=sale?num(v.get(u"saleTime"),0,2.1):0;require(!sale||y.saleTime>0);y.doorFlash=num(v.get(u"doorFlash"),0,.26);y.millTime=num(v.get(u"millTime"),0,.95);y.eva.walk=num(v.get(u"walk"),0,1);y.eva.phase=num(v.get(u"phase"),0,1e12);
  auto&seen=v.get(u"seen");require(seen.type==J::Array&&seen.values.size()<=y.def().nodes.size());for(auto&r:seen.values){auto id=str(r);found=false;for(auto&n:y.def().nodes)if(n.id==id)found=true;require(found&&std::find(y.seen.begin(),y.seen.end(),id)==y.seen.end());y.seen.push_back(id);}if(y.walk())require(std::find(y.seen.begin(),y.seen.end(),y.node)!=y.seen.end());
  f->captured=bit(j.get(u"captured"));f->departed=bit(j.get(u"departed"));require(!f->departed||f->captured);require(f->captured||(!f->departed&&y.stage=="hold"));require(!(f->captured&&y.stage=="hold")||f->departed);
  auto&t=j.get(u"tool");if(s.toolAvailable){shape(t,{"v","mode","heat","lock","delay","cap"});num(t.get(u"v"),1,1,true);auto mode=str(t.get(u"mode"));require(mode=="fuego"||mode=="broca");int cap=int(num(t.get(u"cap"),8,14,true));require(cap==workshop::shotLimit(s.work));f->tool.emplace();f->tool->fire_=mode=="fuego";f->tool->cap_=cap;f->tool->heat_=num(t.get(u"heat"),0,cap);f->tool->lock_=num(t.get(u"lock"),0,2);f->tool->delay_=num(t.get(u"delay"),0,.18);f->tool->interrupt();}else require(t.type==J::Null);
  return f;
 }
 //109 Closed typed staging: the SAME shape/tree/frame/value and wire-size
 // acceptance as encode/decode, without CRC-envelope creation or text parsing.
 // The bound is essential even for a legitimate live source with growing ledgers.
 static std::unique_ptr<Session>stage(const Session&s){
  auto j=payload(s);auto out=fromPayload(j);
  require(web::stringify(j).size()<=MAX_BYTES-96);return out;
 }
public:
 static constexpr size_t MAX_BYTES=2*1024*1024;
 static J payload(const Session&s){auto j=catalog::object();catalog::put(j,"format",catalog::json("VoyagerYardSession"));catalog::put(j,"version",catalog::json(1));catalog::put(j,"systemSeed",catalog::json(s.live_->yard.visit().def().seed^0xaef35197u));catalog::put(j,"settled",catalog::json(s.settled_));catalog::put(j,"live",frame(*s.live_));catalog::put(j,"origin",frame(*s.origin_));if(s.live_->yard.visit().def().fortress)catalog::put(j,"fortress",s.live_->yard.visit().fortBody());return j;} //285: cuerpo F0 en la raíz
 static std::unique_ptr<Session>fromPayload(const J&j){
  size_t nodes=0;tree(j,0,nodes);const bool fzRoot=j.has(u"fortress");if(fzRoot)shape(j,{"format","version","systemSeed","settled","live","origin","fortress"});else shape(j,{"format","version","systemSeed","settled","live","origin"});require(j.get(u"format").is("VoyagerYardSession"));num(j.get(u"version"),1,1,true);uint32_t seed=uint32_t(num(j.get(u"systemSeed"),0,4294967295.,true));
  J fortBody;if(fzRoot){fortBody=j.get(u"fortress");shape(fortBody,{"id","seed","name","danger","widthTiles","fortress"});require(fortBody.get(u"fortress").type==J::Bool&&fortBody.get(u"fortress").boolean);str(fortBody.get(u"id"),64);num(fortBody.get(u"seed"),0,4294967295.,true);str(fortBody.get(u"name"),64);num(fortBody.get(u"danger"),0,2,true);num(fortBody.get(u"widthTiles"),1,100000,true);}
  auto l=frame(j.get(u"live"),seed,fortBody),o=frame(j.get(u"origin"),seed,fortBody);require(!o->captured&&!o->departed&&o->yard.visit().stage=="hold"&&o->yard.visit().clock==0&&o->yard.visit().timer==0);bool settled=bit(j.get(u"settled"));require(!settled||(l->departed&&l->yard.visit().stage=="hold"));
  auto out=std::make_unique<Session>(seed,Session::resources(*o),o->yard.visit().fuel);out->live_.swap(l);out->origin_.swap(o);out->settled_=settled;return out;
 }
 static std::string encode(const Session&s){auto j=payload(s);size_t nodes=0;tree(j,0,nodes);auto validated=fromPayload(j);(void)validated;auto bytes=web::stringify(j);require(bytes.size()<=MAX_BYTES-96);auto crc=::crc32(0,reinterpret_cast<const Bytef*>(bytes.data()),uInt(bytes.size()));return "VY-YARD-SESSION-1\n"+std::to_string(bytes.size())+"\n"+std::to_string(crc)+"\n"+bytes;}
 static std::unique_ptr<Session>decode(const std::string&raw){
  require(raw.size()<=MAX_BYTES&&raw.rfind("VY-YARD-SESSION-1\n",0)==0);size_t a=std::string("VY-YARD-SESSION-1\n").size();auto b=raw.find('\n',a);require(b!=std::string::npos&&b-a<=7);auto c=raw.find('\n',b+1);require(c!=std::string::npos&&c-b<=11);auto body=raw.substr(c+1);require(std::to_string(body.size())==raw.substr(a,b-a));auto crc=::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size()));require(std::to_string(crc)==raw.substr(b+1,c-b-1));web::Parser p{body};p.maxDepth=32;p.maxNodes=50000;auto j=p.parse();require(web::stringify(j)==body);return fromPayload(j);
 }
 // Strong replacement boundary: validation and all allocations finish before publication.
 static void replace(std::unique_ptr<Session>&target,const std::string&raw){auto candidate=decode(raw);target.swap(candidate);}
};
} // namespace vy::yard
