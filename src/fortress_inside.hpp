#pragma once
#include "watch_runtime.hpp"
// fort_inside.js + fort_watch.js mechanics and fort chest withdrawal. No YardVisit/App/render/IO.
namespace vy::fort {
using catalog::J;
inline constexpr uint32_t FORT_SALT=0x3f86b21d;
inline constexpr int GUARD_HP=24;
inline constexpr const char *GUARD_ROOMS[]={"B-01","M-01","M-02"};
inline const catalog::Node *node(const catalog::Station *s,const std::string &id){if(s)for(auto &n:s->nodes)if(n.id==id)return &n;return nullptr;}
inline bool integer(const J &j){return j.type==J::Number&&std::isfinite(j.number)&&std::floor(j.number)==j.number;}
inline int guardCount(const J &b){double d=std::trunc(chests::numberValue(b.get(u"danger")));if(!std::isfinite(d))d=0;d=clamp(d,0.,2.);auto &w=b.get(u"widthTiles");bool wide=watchroom::number(w)&&w.number>512;return std::min(2,1+int(d>=2)+int(wide&&d>=1));}
inline uint32_t toUint(const J &j){double n=chests::numberValue(j);return std::isfinite(n)?uint32js(n):0;}
inline uint32_t fortSeed(const J &body,uint32_t seed=0){return seed^FORT_SALT^toUint(body.get(u"seed"));}
struct GuardSpec {std::string room;int max=24,hp=24,n=1;};
struct Guards {std::vector<GuardSpec> guards;double roll=0;};
inline std::optional<Guards> fortGuards(const catalog::Station *def,const J &body){
 if(!def||!def->fortress)return {};
 Guards out;int n=guardCount(body);Rng r(fortSeed(body,def->seed));for(auto k:GUARD_ROOMS)if(node(def,k))out.guards.push_back({k,24,n*24,n});out.roll=r.next();return out;
}
struct Box {std::string key,ammo,rare,room;double ix=0,x=0;int n=0,m=0;};
inline Box fortBox(const catalog::Station *def,const J &body,const J &ix={}){
 double i=integer(ix)&&ix.number>=0?ix.number:0;Rng r(fortSeed(body,def?def->seed:0)^(uint32js(i+1)*0x85ebca6bu));Box c;c.ix=i;c.key="box"+web::numberText(i+1);c.ammo=r.next()<.62?"laser":"missiles";c.n=c.ammo=="laser"?6+int(std::floor(r.next()*7)):1+int(std::floor(r.next()*2));const char *rare[]={"crystal","alloy","gold"};c.rare=rare[int(std::floor(r.next()*3))%3];c.m=1+int(std::floor(r.next()*3));return c;
}
inline std::optional<std::vector<Box>> fortChests(const catalog::Station *def,const J &body){
 if(!def||!def->fortress)return {};
 std::vector<std::string> rooms,picks;for(auto &r:def->rooms)if(node(def,r))rooms.push_back(r);
 auto add=[&](const std::string &r){if(node(def,r)&&std::find(picks.begin(),picks.end(),r)==picks.end())picks.push_back(r);};for(auto r:{"M-02","M-01","B-01"})add(r);for(auto &r:rooms)add(r);
 size_t count=std::min(size_t(4),std::max(size_t(2),rooms.size()/2));std::vector<Box> out;
 for(size_t i=0;i<std::min(count,picks.size());++i){auto c=fortBox(def,body,catalog::json(double(i)));c.room=picks[i];const auto *n=node(def,c.room);c.x=watchroom::roundJS(n->width/2.);for(auto &a:n->anchors)if(a.kind=="fixture-01"){c.x=a.x;break;}out.push_back(c);}return out;
}
inline bool fortOf(const J &body){return body.truth()&&body.get(u"fortress").truth()&&body.get(u"kind").is("planeta");}
struct BoardFlags {bool plan=false,canLandNow=false,ship=false,space=false,yard=false,travel=false,air=false,paused=false,invOpen=false,mapOpen=false;};
inline bool canBoardFort(const BoardFlags &s){return s.plan&&s.canLandNow&&s.ship&&s.space&&!s.yard&&!s.travel&&!s.air&&!s.paused&&!s.invOpen&&!s.mapOpen;}
inline bool roomId(const J &j){if(j.type!=J::String||j.string.size()!=4)return false;auto &s=j.string;return s[0]>=u'A'&&s[0]<=u'Z'&&s[1]==u'-'&&s[2]>=u'0'&&s[2]<=u'9'&&s[3]>=u'0'&&s[3]<=u'9';}
inline J spread(const J &v){auto j=catalog::object();if(v.type==J::Object)return v;if(v.type==J::Array)for(size_t i=0;i<v.values.size();++i)j.put(web::u16(std::to_string(i)),v.values[i]);if(v.type==J::String)for(size_t i=0;i<v.string.size();++i){J x;x.type=J::String;x.string=v.string.substr(i,1);j.put(web::u16(std::to_string(i)),x);}return j;}
inline J prop(const J &v,const std::string &key){if(v.type==J::Object)return v.get(web::u16(key));if(v.type==J::Array||v.type==J::String){size_t size=v.type==J::Array?v.values.size():v.string.size();for(size_t i=0;i<size;++i)if(key==std::to_string(i)){if(v.type==J::Array)return v.values[i];J j;j.type=J::String;j.string=v.string.substr(i,1);return j;}}return {};}
inline std::vector<std::string> cleanedRooms(const J &record,const std::string &body,const catalog::Station *def=nullptr){
 auto list=prop(record,body).get(u"inside").get(u"cleared");std::vector<std::string> out;if(list.type!=J::Array)return out;
 for(auto &v:list.values)if(roomId(v)){auto k=web::narrow(v.string);if(std::find(out.begin(),out.end(),k)==out.end()&&(!def||node(def,k)))out.push_back(k);}
 return out;
}
inline std::vector<double> openedBoxes(const J &record,const std::string &body,double count=4){
 auto list=prop(record,body).get(u"inside").get(u"boxes");std::vector<double> out;if(list.type!=J::Array)return out;for(auto &v:list.values)if(integer(v)&&v.number>=0&&v.number<count&&std::find(out.begin(),out.end(),v.number)==out.end())out.push_back(v.number);std::sort(out.begin(),out.end());return out;
}
inline J markInside(const J &record,const std::string &body,const J &patch){
 auto prev=prop(record,body);if(prev.type!=J::Object&&prev.type!=J::Array)prev=catalog::object();auto inside=prev.get(u"inside");if(inside.type!=J::Object&&inside.type!=J::Array)inside=catalog::object();auto cleared=cleanedRooms(record,body);auto boxes=openedBoxes(record,body,64);auto room=patch.get(u"room"),box=patch.get(u"box");
 if(roomId(room)){auto k=web::narrow(room.string);if(std::find(cleared.begin(),cleared.end(),k)==cleared.end()){cleared.push_back(k);std::sort(cleared.begin(),cleared.end());}}
 if(integer(box)&&std::find(boxes.begin(),boxes.end(),box.number)==boxes.end()){boxes.push_back(box.number);std::sort(boxes.begin(),boxes.end());}
 auto in=catalog::object();catalog::put(in,"v",catalog::json(1));auto p=spread(inside);for(size_t i=0;i<p.keys.size();++i)in.put(p.keys[i],p.values[i]);
 if(!cleared.empty()){auto a=catalog::array();for(auto &v:cleared)a.values.push_back(catalog::json(v));catalog::put(in,"cleared",a);}if(!boxes.empty()){auto a=catalog::array();for(auto v:boxes)a.values.push_back(catalog::json(v));catalog::put(in,"boxes",a);}
 auto next=spread(prev);catalog::put(next,"inside",in);auto out=spread(record);out.put(web::u16(body),next);return out;
}
inline bool fortCleared(const J &record,const std::string &body,const catalog::Station *def){if(!def||!def->fortress)return false;auto done=cleanedRooms(record,body,def);int need=0;for(auto r:GUARD_ROOMS)if(node(def,r)){++need;if(std::find(done.begin(),done.end(),r)==done.end())return false;}return need>0;}
inline std::string fortLine(const J &record,const std::string &body,const catalog::Station *def,bool en=false){if(!def||!def->fortress)return "";auto done=cleanedRooms(record,body,def);int left=0;for(auto r:GUARD_ROOMS)if(node(def,r)&&std::find(done.begin(),done.end(),r)==done.end())++left;if(!left)return en?"Station taken: every room is clear.":"Estación tomada: todas las salas están limpias.";return en?"Hostiles inside: "+std::to_string(left)+(left==1?" room.":" rooms."):"Hostiles dentro: "+std::to_string(left)+(left==1?" sala.":" salas.");}
inline double safeHp(const J &n,double max=24){return watchroom::number(n)?clamp(watchroom::roundJS(n.number),0.,max):max;}
// Runtime is per visit/room, NOT a new persistent format or a YardVisit implementation.
struct Pulse {double fromX=0,x=0,t=0,span=0;};
struct Runtime {std::string room,mode="scan";double t=0,left=0,glow=0,stung=0,mark=0;int facing=-1;std::optional<Pulse> pulse;};
struct Visit {const catalog::Station *def=nullptr;J body,progresoRecord;std::string stage="hold",node;bool walk=false;double x=0;int facing=1;std::optional<std::map<std::string,double>> hp;std::optional<Runtime> guard;};
struct Live {std::string room;double hp=0;int max=24,n=1;};
inline std::optional<Live> guardHere(Visit &y){if(!y.def||!y.def->fortress||y.stage!="walk")return {};auto all=fortGuards(y.def,y.body);for(auto &s:all->guards)if(s.room==y.node){if(!y.hp)y.hp.emplace();auto it=y.hp->find(y.node);double hp=it!=y.hp->end()&&std::isfinite(it->second)?it->second:s.hp;if(hp>0)return Live{s.room,hp,s.max,s.n};return {};}return {};}
inline Runtime &zed(Visit &y){if(!y.guard||y.guard->room!=y.node){Runtime z;z.room=y.node;y.guard=z;}return *y.guard;}
inline double guardSlot(const Visit &y){auto *n=node(y.def,y.node);if(!n)throw std::runtime_error("Fort room requires a real node");double x=watchroom::roundJS(n->width/2.);for(auto &a:n->anchors)if(a.kind=="fixture-01"){x=a.x;break;}int side=x>n->width/2.?-1:1;return clamp(watchroom::roundJS(x+side*74),26.,n->width-26.);}
struct Near {std::string to;double x=0;std::optional<double> box;};
inline std::optional<Near> fortNear(Visit &y){if(!y.def||!y.def->fortress||y.stage!="walk")return {};auto g=guardHere(y);auto boxes=fortChests(y.def,y.body);auto opened=openedBoxes(y.progresoRecord,vestiges::stringValue(y.body.get(u"id")),boxes->size());if(g){double x=guardSlot(y);if(std::abs(x-y.x)<=46)return Near{"guard",x,{}};}for(auto &b:*boxes)if(b.room==y.node&&std::find(opened.begin(),opened.end(),b.ix)==opened.end()&&std::abs(b.x-y.x)<=26)return Near{"box",b.x,b.ix};return {};}
struct Toast {std::string key,color;double life=0;};
struct Effects {bool changed=false;watchroom::Events audio;std::vector<Toast> toasts;};
inline Effects stepFort(Visit &y,watchroom::Tool &u,watchroom::Suit &suit,J &progress,double dt,bool held){
 Effects e;if(!y.def||!y.def->fortress)return e;
 if(!std::isfinite(dt)||dt<0||dt>1)throw std::runtime_error("Fort dt must be finite in [0,1]");
 auto g=guardHere(y);if(!g||y.stage!="walk"){if(y.guard)y.guard->pulse.reset();return e;}auto &z=zed(y);double slot=guardSlot(y),dx=y.x-slot,dist=std::abs(dx);z.t+=dt;z.glow=std::max(0.,z.glow-dt);z.stung=std::max(0.,z.stung-dt);int dir=watchroom::sign(dx);if(dir)z.facing=dir;
 if(held&&u.fire){bool hit=dist>0&&dist<=96;if(hit)y.facing=z.facing;bool shot=u.waitRelease?true:u.step(dt,true);u.waitRelease=false;if(shot){watchroom::tone(e.audio,318,.046,.14);if(hit){g->hp=std::max(0.,g->hp-3);(*y.hp)[y.node]=g->hp;z.glow=.13;if(!g->hp){e.changed=true;z.pulse.reset();watchroom::play(e.audio,"robotBurst",.82);e.toasts.push_back({"fortRoomClear","#a5f6d9",2.6});auto body=vestiges::stringValue(y.body.get(u"id"));auto patch=catalog::object();catalog::put(patch,"room",catalog::json(y.node));progress=markInside(progress,body,patch);y.progresoRecord=prop(progress,body);}else watchroom::play(e.audio,"wall",.62);}}}
 if(z.mode=="rest"){z.left=std::max(0.,z.left-dt);if(z.left<=0)z.mode="scan";}bool clear=dist>30&&dist<=78*1.1;if(!clear){z.pulse.reset();z.left=0;z.mode="scan";return e;}
 if(z.mode=="scan"){z.mode="wind";z.left=.62;z.mark=y.x;watchroom::tone(e.audio,483,.095,.12);}else if(z.mode=="wind"){z.left-=dt;if(z.left<=0){double from=slot+watchroom::sign(dx)*12;z.pulse=Pulse{from,from,0,std::max(.1,dist/420)};z.mode="rest";z.left=.78;watchroom::tone(e.audio,281,.082,.16);}}
 if(z.pulse){z.pulse->t+=dt;if(z.pulse->t>=z.pulse->span){z.pulse.reset();z.stung=.19;if(std::abs(y.x-z.mark)<=22){watchroom::strikeSuit(suit,16,e.audio);e.changed=true;}}}return e;
}
struct Loot {std::string id;int n=0;bool ac=false;};
struct OpenBox {std::string key,room;double ix=0;std::vector<Loot> left;bool done=false;};
struct BoxModal {bool chest=false,fort=false;std::string key;double index=0;};
struct Ammo {bool installed=false;int laser=0,missiles=0;};
inline bool openFortBox(Visit &y,double ix,std::optional<OpenBox> &live,BoxModal &modal,watchroom::Events &events){auto boxes=fortChests(y.def,y.body);if(!boxes||!y.walk)return false;for(auto &b:*boxes)if(b.ix==ix&&b.room==y.node){live=OpenBox{b.key,b.room,b.ix,{{b.ammo,b.n,true},{b.rare,b.m,false}},false};modal={true,true,b.key,0};watchroom::play(events,"panel",1);return true;}return false;}
inline int takeFort(Visit &y,std::optional<OpenBox> &live,BoxModal &d,Inventory &bag,Ammo &a,J &progress,double qty){
 if(!d.chest||!live||live->left.empty()||live->done||!safeInteger(d.index)||d.index<0||d.index>=double(live->left.size())||!safeInteger(qty)||qty<1)return 0;
 auto &q=live->left[size_t(d.index)];int n=0;if(q.ac){int &v=q.id=="laser"?a.laser:a.missiles;int cap=q.id=="laser"?90:12;n=int(std::min({double(a.installed?std::max(0,cap-v):0),double(q.n),qty}));if(n)v+=n;}else n=bag.add(chests::itemId(q.id),std::min(double(q.n),qty),true);if(!n)return 0;q.n-=n;if(q.n<=0)live->left.erase(live->left.begin()+int(d.index));if(live->left.empty()){live->done=true;auto p=catalog::object();catalog::put(p,"box",catalog::json(live->ix));progress=markInside(progress,vestiges::stringValue(y.body.get(u"id")),p);}d.index=std::max(0.,std::min(d.index,double(live->left.size())-1));return n;
}
inline bool allClear(const Visit &y){auto g=fortGuards(y.def,y.body);if(!g||g->guards.empty())return false;auto done=cleanedRooms(y.progresoRecord,vestiges::stringValue(y.body.get(u"id")),y.def);for(auto &s:g->guards)if(std::find(done.begin(),done.end(),s.room)==done.end())return false;return true;}
} // namespace vy::fort
