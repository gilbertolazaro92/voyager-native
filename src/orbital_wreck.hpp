#pragma once
#include "guardian_gate.hpp"
#include "watch_pc.hpp"
// orbital_wreck.js CPU state/actions. No flight/App/render/audio playback/touch/scene IO.
namespace vy::wreck {
using catalog::J;
inline constexpr double MOOR_TIME=1.6;
inline bool equals(const J &j,const std::string &s){return j.type==J::String&&j.string==web::u16(s);}
struct Room {const char *id,*code,*tag;double width;std::vector<std::pair<std::string,double>> items;};
inline const std::array<Room,3> ROOMS{{
 {"collar","01","wCollar",290,{{"undock",34},{"loom",254}}},
 {"loom","02","wLoom",368,{{"collar",34},{"spool",331}}},
 {"spool","03","wSpool",340,{{"loom",34},{"record",155},{"box0",279}}}}};
inline const Room *room(const std::string &id){for(auto &r:ROOMS)if(id==r.id)return &r;return nullptr;}
inline std::optional<std::string> wreckHost(const catalog::System &sys,const std::string &star){
 Rng r(sys.seed^0x6e61634cu);double chance=r.next();if(star!="G00"&&chance>=.38)return {};
 std::string kind=r.next()<.5?"luna":"planeta";std::vector<const catalog::Celestial*> all,list;
 for(auto &b:sys.bodies)if(b.kind=="luna"||b.kind=="planeta"){all.push_back(&b);if(b.kind==kind)list.push_back(&b);}
 if(list.empty())list=all;
 // The original consumes this draw even for an empty candidate list.
 double pick=r.next();if(list.empty())return {};
 return list[size_t(std::floor(pick*list.size()))]->id;
}
struct Identity {std::string id,serial;Rng rng;};
inline Identity identity(const catalog::System &sys,const catalog::Celestial &b,const std::string &star){
 Rng r(b.seed^sys.seed^(uint32_t(b.width)*7919u)^0xb9b934e7u);std::string serial="R-"+std::to_string(100+int(std::floor(r.next()*900)));
 return {star+":"+std::to_string(sys.seed)+":"+b.id+":R09",serial,r};
}
// Base carries the same id/guard map borrowed by gate056; no copies of guards in a view.
struct Wreck : gate::Wreck {
 std::string serial;int tape=0;bool heard=false,logged=false;
 Inventory bag{8};
};
inline std::optional<Wreck> makeWreck(const catalog::System &sys,const catalog::Celestial *b,const std::string &star,const J &raw={}){
 if(!b)return {};
 auto host=wreckHost(sys,star);if(!host||b->id!=*host)return {};
 auto a=identity(sys,*b,star);Wreck w;w.id=a.id;w.serial=a.serial;w.tape=int(std::floor(a.rng.next()*3));
 bool saved=raw.get(u"v").type==J::Number&&raw.get(u"v").number==1&&equals(raw.get(u"id"),w.id);
 J rec=saved?raw:J{};
 w.bag.add(chests::itemId("scrap"),3+std::floor(a.rng.next()*4));
 int metal=chests::itemId(a.rng.next()<.5?"iron":"copper");w.bag.add(metal,2+std::floor(a.rng.next()*4));
 int rare=chests::itemId(a.rng.next()<.55?"crystal":"iolite");w.bag.add(rare,1+std::floor(a.rng.next()*2));
 if(saved){auto remain=chests::loadBag(rec.get(u"bag"),8);for(auto &q:w.bag.slots)if(q){int n=std::min(q.n,remain.count(q.id));if(n)q.n=n;else q={};}}
 w.heard=rec.get(u"heard").truth();w.logged=rec.get(u"logged").truth();
 for(const char *k:{"loom","spool"}){auto key=web::u16(k);w.guards.emplace(k,watchroom::newWatch(k,rec.get(u"hp").get(key),rec.get(u"drops").get(key),rec.get(u"poses").get(key),rec.get(u"answers").get(key)));}
 return w;
}
inline J wreckRecord(const Wreck *w){
 if(!w||!w->heard)return {};
 auto j=catalog::object(),hp=catalog::object(),poses=catalog::object(),answers=catalog::object(),drops=catalog::object();
 catalog::put(j,"v",catalog::json(1));catalog::put(j,"id",catalog::json(w->id));catalog::put(j,"heard",catalog::json(true));catalog::put(j,"logged",catalog::json(w->logged));catalog::put(j,"bag",chests::bagJson(w->bag));
 for(const char *k:{"loom","spool"}){const auto &g=w->guards.at(k);catalog::put(hp,k,catalog::json(g.hp));if(!g.answer.empty())catalog::put(answers,k,catalog::json(g.answer));if(g.pose)catalog::put(poses,k,watchroom::poseJson(*g.pose));if(g.drop)catalog::put(drops,k,watchroom::dropJson(*g.drop));}
 catalog::put(j,"answers",answers);catalog::put(j,"poses",poses);catalog::put(j,"hp",hp);if(!drops.keys.empty())catalog::put(j,"drops",drops);return j;
}
struct Signal {std::string serial;bool logged=false;};
inline std::optional<Signal> knownSignal(const catalog::System &sys,const std::string &star,const std::string &current,const Wreck *live,const std::map<std::string,J> &progress,const catalog::Celestial *b){
 if(!b||b->kind=="estacion")return {};
 J rec;
 if(b->id==current){if(live){rec=catalog::object();catalog::put(rec,"id",catalog::json(live->id));catalog::put(rec,"heard",catalog::json(live->heard));catalog::put(rec,"logged",catalog::json(live->logged));}}
 else {auto it=progress.find(b->id);if(it!=progress.end())rec=it->second;}
 if(!rec.get(u"heard").truth())return {};
 auto host=wreckHost(sys,star);if(!host||b->id!=*host)return {};
 auto a=identity(sys,*b,star);if(!equals(rec.get(u"id"),a.id))return {};
 return Signal{a.serial,rec.get(u"logged").truth()};
}
struct Moor {int dir=1;double t=0;};
struct Cabin {
 std::string orbital,room;
 double x=0,phase=0,walk=0,flash=.27;int dir=1;
 std::optional<Moor> moor;
 std::optional<watchroom::Runtime> watch;
};
inline Cabin cabin(const Wreck &w,const std::string &r,double x,int dir){Cabin a;a.orbital=w.id;a.room=r;a.x=x;a.dir=dir;return a;}
struct Ship {bool canNavigate=false,mooredWreck=false;double vx=0,vy=0,y=0,targetY=0;};
struct Player {double health=100,maxHealth=100,shield=100,maxShield=100,jetFuel=100,maxJet=100,shieldRechargeDelay=0;};
struct Modal {std::string kind,from;std::optional<int> focus;std::string key,side="box";double index=0;};
struct State {
 std::optional<Wreck> wreck;
 std::optional<Cabin> inside;
 Ship ship;Player player;
 std::optional<Modal> modal;
 bool yard=false,paused=false,invOpen=false,travel=false,mapOpen=false,consoleHeld=false;
 J toolRect,drillRun,mining,ray;
 bool fieldPresent=false;
};
struct Context {State &s;watchroom::Tool &tool;watchroom::pc::Memory &aim;};
struct Effects {bool ok=false,clearField=false;watchroom::Events audio;};
inline bool radioRange(const State &s){return s.wreck&&!s.yard&&!s.inside&&s.ship.canNavigate&&!s.paused&&!s.invOpen&&!s.travel&&!s.mapOpen;}
inline Effects hearWreck(State &s){Effects e;if(!radioRange(s)||s.wreck->heard)return e;s.wreck->heard=true;e.ok=true;watchroom::play(e.audio,"siteFound",.66);return e;}
inline Effects tuneWreck(State &s){Effects e;if(!radioRange(s)||s.modal)return e;e=hearWreck(s);Modal d;d.kind="receiver";d.focus=1;s.modal=std::move(d);e.ok=true;watchroom::play(e.audio,"panel",.7);return e;}
inline void interrupt(Context &c){c.tool.interrupt();c.aim.padAim.reset();auto &s=c.s;s.toolRect={};s.drillRun={};s.mining={};s.ray={};s.consoleHeld=true;}
inline Effects dockWreck(Context &c){auto &s=c.s;Effects e;if(!radioRange(s)||!s.modal||s.modal->kind!="receiver"||!s.wreck->heard)return e;
 s.modal.reset();interrupt(c);e.clearField=s.fieldPresent;s.inside=cabin(*s.wreck,"collar",40,1);s.inside->moor=Moor{1,0};s.ship.mooredWreck=true;e.ok=true;watchroom::play(e.audio,"gearDown",.65);return e;
}
inline J boardRecord(const State &s){
 if(!s.inside||s.inside->orbital.empty())return {};
 const auto &a=*s.inside;auto j=catalog::object();catalog::put(j,"id",catalog::json(a.orbital));catalog::put(j,"room",catalog::json(a.room));catalog::put(j,"x",catalog::json(a.x));catalog::put(j,"dir",catalog::json(a.dir));
 if(a.moor){auto m=catalog::object();catalog::put(m,"dir",catalog::json(a.moor->dir));catalog::put(m,"t",catalog::json(a.moor->t));catalog::put(j,"moor",m);}return j;
}
inline Effects restoreBoard(Context &c,const J &raw){
 auto &s=c.s;Effects e;auto &id=raw.get(u"id"),&r=raw.get(u"room"),&x=raw.get(u"x");const Room *d=r.type==J::String?room(web::narrow(r.string)):nullptr;
 if(!s.wreck||!s.wreck->heard||!equals(id,s.wreck->id)||!s.ship.canNavigate||!d||!watchroom::number(x))return e;
 auto &dir=raw.get(u"dir");auto a=cabin(*s.wreck,d->id,clamp(x.number,14.,d->width-14),dir.type==J::Number&&dir.number==-1?-1:1);
 auto &m=raw.get(u"moor"),&md=m.get(u"dir"),&mt=m.get(u"t");if(a.room=="collar"&&md.type==J::Number&&(md.number==1||md.number==-1)&&watchroom::number(mt))a.moor=Moor{int(md.number),clamp(mt.number,0.,MOOR_TIME)};
 s.inside=std::move(a);s.ship.mooredWreck=true;interrupt(c);e.ok=true;return e;
}
inline Effects moorStep(Context &c,double dt){
 auto &s=c.s;Effects e;if(!s.inside||!s.inside->moor)return e;
 if(!std::isfinite(dt)||dt<0||dt>1)throw std::runtime_error("Moor dt must be finite in [0,1]");
 auto &a=*s.inside;auto &m=*a.moor;m.t+=dt;e.ok=true;if(m.t+.000001<MOOR_TIME)return e;
 if(m.dir==1){a.moor.reset();a.flash=.25;watchroom::play(e.audio,"dock",.75);}else{s.inside.reset();s.ship.mooredWreck=false;s.ship.vx=s.ship.vy=0;s.ship.targetY=s.ship.y;watchroom::play(e.audio,"gearUp",.7);}
 interrupt(c);return e;
}
inline Inventory *wreckBox(State &s,const std::string &key){
 if(!s.wreck||!s.inside)return nullptr;
 auto &a=*s.inside;return a.orbital==s.wreck->id&&s.ship.mooredWreck&&a.room=="spool"&&!a.moor&&key=="box0"&&std::abs(a.x-279)<=25?&s.wreck->bag:nullptr;
}
inline Effects useWreckDoor(Context &c,const std::string &key){
 auto &s=c.s;Effects e;if(!s.wreck||!s.inside||s.inside->orbital!=s.wreck->id||s.inside->moor||!s.ship.mooredWreck)return e;
 auto &a=*s.inside;auto *r=room(a.room);if(!r)return e;
 bool at=false;for(auto &p:r->items)if(p.first==key&&std::abs(p.second-a.x)<=25){at=true;break;}if(!at)return e;
 if(key=="undock"){a.moor=Moor{-1,0};watchroom::play(e.audio,"hatchSeal",.67);}
 else if(key=="record"){s.wreck->logged=true;Modal d;d.kind="tape";d.from="deck";s.modal=std::move(d);}
 else if(auto *to=room(key)){std::optional<double> back;for(auto &p:to->items)if(p.first==a.room){back=p.second;break;}if(!back)return e;s.inside=cabin(*s.wreck,key,*back,*back<to->width/2?1:-1);}
 else return e;
 interrupt(c);e.ok=true;return e;
}
inline Effects rescueBoard(Context &c){auto &s=c.s;Effects e;if(!s.wreck||!s.inside||s.inside->orbital!=s.wreck->id)return e;
 s.inside=cabin(*s.wreck,"collar",40,1);s.player.health=s.player.maxHealth;s.player.shield=s.player.maxShield;s.player.jetFuel=s.player.maxJet;s.player.shieldRechargeDelay=0;interrupt(c);e.ok=true;return e;
}
// Orbital subset of vestige_chest: withdraw-only, current access rechecked per call.
inline Inventory *boxAt(State &s,const std::string &key){return s.paused||s.invOpen||s.yard?nullptr:wreckBox(s,key);}
inline bool openBox(State &s,const std::string &key){auto *b=boxAt(s,key);if(!b)return false;Modal d;d.kind="chest";d.key=key;for(size_t i=0;i<b->slots.size();++i)if(b->slots[i]){d.index=double(i);break;}s.modal=std::move(d);return true;}
inline Inventory *chestView(State &s){return s.modal&&s.modal->kind=="chest"&&s.modal->side!="bag"?boxAt(s,s.modal->key):nullptr;}
inline int moveBox(State &s,Inventory &bag,double qty){auto *b=chestView(s);if(!b||!s.modal||!safeInteger(s.modal->index)||!safeInteger(qty)||qty<1)return 0;return b->transferAt(s.modal->index,bag,std::min(qty,double(Inventory::STACK)));}
} // namespace vy::wreck
