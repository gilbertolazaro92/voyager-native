#pragma once
#include "watch_runtime.hpp"
// fort_inside.js (1.8.4) + fort_watch.js mechanics and fort chest withdrawal.
// No YardVisit/App/render/IO. Pure record/plan/loot functions are a 1:1 port of
// the public tag v1.8.4 (see rounds/000278-*.json oracle); the Visit runtime
// below (stepFort) remains the port's simplified per-visit adaptation of
// fort_watch.js (single hp per room) until the interior wiring round — the
// persisted per-enemy hp arrays (cleanFortGuardHp) are already 1.8.4-exact.
namespace vy::fort {
using catalog::J;
inline constexpr uint32_t FORT_SALT=0x3f86b21d;
inline constexpr int GUARD_HP=24;
// fort_inside.js: pool de botín de vigía F0 y piezas raras de cofre.
inline constexpr const char *FORT_LOOT_POOL[]={"iron","copper","gold","alloy","crystal","iolite","termoxita","vesperita","stone"};
inline constexpr const char *RARE[]={"crystal","alloy","gold"};
inline constexpr const char *FORT_BOX_MATERIALS[]={"iron","copper","iolite","termoxita","vesperita","stone"};
inline constexpr const char *GUARD_KINDS[]={"lab","dome","loom","spool"};
inline const catalog::Node *node(const catalog::Station *s,const std::string &id){if(s)for(auto &n:s->nodes)if(n.id==id)return &n;return nullptr;}
inline bool integer(const J &j){return j.type==J::Number&&std::isfinite(j.number)&&std::floor(j.number)==j.number;}
inline bool finiteNumber(const J &j){return j.type==J::Number&&std::isfinite(j.number);}
inline bool safeIntegerValue(double n){return std::isfinite(n)&&std::floor(n)==n&&std::abs(n)<=9007199254740991.;}
inline const J &jget(const J &o,const std::string &key){static const J nullJ;return o.type==J::Object?o.get(web::u16(key)):nullJ;}
inline bool objectLike(const J &j){return j.type==J::Object||j.type==J::Array;}
inline int guardCount(const J &b){double d=std::trunc(chests::numberValue(jget(b,"danger")));if(!std::isfinite(d))d=0.;d=clamp(d,0.,2.);auto &w=jget(b,"widthTiles");bool wide=finiteNumber(w)&&w.number>512;return std::min(2,1+int(d>=2)+int(wide&&d>=1));}
inline uint32_t toUint(const J &j){double n=chests::numberValue(j);return std::isfinite(n)?uint32js(n):0;}
inline uint32_t fortSeed(const J &body,uint32_t seed=0){return seed^FORT_SALT^toUint(jget(body,"seed"));}
// fortGuardRooms: salas del plano con nodo (orden del plano, sin repetidos) + corredores A/B.
inline std::vector<std::string> fortGuardRooms(const catalog::Station *def){
 std::vector<std::string> out;
 if(!def||!def->fortress)return out;
 auto add=[&](const std::string &r){if(node(def,r)&&std::find(out.begin(),out.end(),r)==out.end())out.push_back(r);};
 for(auto &r:def->rooms)add(r);
 add("A");add("B");
 return out;
}
// passcodeRooms: en 1.8.4 F0 no lleva acertijos; la función se conserva vacía (partidas viejas).
inline std::vector<std::string> passcodeRooms(const catalog::Station*,const J&){return {};}
struct GuardSpec {std::string room,kind;int max=24,hp=24,n=1;};
struct Guards {std::vector<GuardSpec> guards;double roll=0;};
inline std::optional<Guards> fortGuards(const catalog::Station *def,const J &body){
 if(!def||!def->fortress)return {};
 Guards out;int n=guardCount(body);Rng r(fortSeed(body,def->seed));
 for(auto &room:fortGuardRooms(def)){
  int ki=int(std::floor(r.next()*4));if(ki>3)ki=3;if(ki<0)ki=0;
  out.guards.push_back({room,GUARD_KINDS[ki],n*GUARD_HP,n*GUARD_HP,n});
 }
 out.roll=r.next();return out;
}
struct Box {std::string key,material,rare,room;double ix=0,x=0;int n=0,m=0;};
// fortBox (1.8.4): dos pilas de materiales, nunca munición.
inline Box fortBox(const catalog::Station *def,const J &body,const J &ix={}){
 double i=integer(ix)&&ix.number>=0?ix.number:0;
 Rng r(fortSeed(body,def?def->seed:0)^(uint32js(i+1)*0x85ebca6bu));Box c;c.ix=i;c.key="box"+web::numberText(i+1);
 c.material=FORT_BOX_MATERIALS[int(std::floor(r.next()*6))%6];c.n=1+int(std::floor(r.next()*3));
 std::vector<const char*> rarePool;for(auto *x:RARE)if(c.material!=x)rarePool.push_back(x);
 c.rare=rarePool[int(std::floor(r.next()*double(rarePool.size())))%rarePool.size()];c.m=1+int(std::floor(r.next()*3));return c;
}
inline std::optional<std::vector<Box>> fortChests(const catalog::Station *def,const J &body){
 if(!def||!def->fortress)return {};
 std::vector<std::string> rooms,picks;for(auto &r:def->rooms)if(node(def,r))rooms.push_back(r);
 auto add=[&](const std::string &r){if(node(def,r)&&std::find(picks.begin(),picks.end(),r)==picks.end())picks.push_back(r);};
 for(auto r:{"M-02","M-01","B-01"})add(r);for(auto &r:rooms)add(r);
 size_t count=std::min(size_t(4),std::max(size_t(2),rooms.size()/2));std::vector<Box> out;
 for(size_t i=0;i<std::min(count,picks.size());++i){auto c=fortBox(def,body,catalog::json(double(i)));c.room=picks[i];const auto *n=node(def,c.room);c.x=watchroom::roundJS(n->width/2.);for(auto &a:n->anchors)if(a.kind=="fixture-01"){c.x=a.x;break;}out.push_back(c);}return out;
}
// rollFortLoot: botín en suelo de un vigía. Adaptación de tipos JS->J: se aceptan
// J para room/index/x porque el JS mezcla tipos (String(...), isInteger, isFinite);
// el centinela de cadena "$undef$" (solo arnés/tests) representa `undefined`,
// que J no distingue de null. En datos del juego room es un id y todo es número.
struct FloorLoot {std::string key,kind;int n=0;double x=0,y=-16,vy=-22;};
inline std::string jsRawString(const J &v){
 if(v.type==J::String&&web::narrow(v.string)=="$undef$")return "undefined";
 return vestiges::stringValue(v);
}
inline std::string jsTextOrEmpty(const J &v){ // String(v || "")
 if(v.type==J::String&&web::narrow(v.string)=="$undef$")return "";
 bool falsy=v.type==J::Null||(v.type==J::Bool&&!v.boolean)||(v.type==J::Number&&(v.number==0||std::isnan(v.number)))||(v.type==J::String&&v.string.empty());
 return falsy?std::string():vestiges::stringValue(v);
}
inline FloorLoot rollFortLoot(const catalog::Station *def,const J &body,const J &room,const J &index,const J &x){
 uint32_t seed=fortSeed(body,def?def->seed:0);
 std::u16string text=web::u16(jsTextOrEmpty(room));
 for(size_t i=0;i<text.size();){
  char32_t cu=text[i];size_t step=1;
  if(cu>=0xD800&&cu<=0xDBFF&&i+1<text.size()&&text[i+1]>=0xDC00&&text[i+1]<=0xDFFF)step=2; // for..of: 1 code point, charCodeAt(0)
  seed=uint32_t((seed^uint32_t(cu))*16777619u);i+=step;
 }
 double idx=integer(index)?index.number:0;
 seed^=uint32js(idx+1)*0x85ebca6bu;
 Rng r(seed);FloorLoot out;
 out.key=jsRawString(room)+":"+jsRawString(index);
 out.kind=FORT_LOOT_POOL[int(std::floor(r.next()*9))%9];out.n=1+int(std::floor(r.next()*3));
 out.x=finiteNumber(x)?x.number:0;out.y=-16;out.vy=-22;return out;
}
inline bool fortOf(const J &body){return objectLike(body)&&jget(body,"fortress").truth()&&jget(body,"kind").is("planeta");}
struct BoardFlags {bool plan=false,canLandNow=false,ship=false,space=false,yard=false,travel=false,air=false,paused=false,invOpen=false,mapOpen=false;};
inline bool canBoardFort(const BoardFlags &s){return s.plan&&s.canLandNow&&s.ship&&s.space&&!s.yard&&!s.travel&&!s.air&&!s.paused&&!s.invOpen&&!s.mapOpen;}
// ids(): /^[A-Z]-[0-9]{2}$/ o los corredores "A"/"B".
inline bool fortRoomIdText(const std::string &s){
 if(s=="A"||s=="B")return true;
 return s.size()==4&&s[0]>='A'&&s[0]<='Z'&&s[1]=='-'&&s[2]>='0'&&s[2]<='9'&&s[3]>='0'&&s[3]<='9';
}
// passcodeAnswers (1.8.4) filtra con SOLO /^[A-Z]-[0-9]{2}$/: los corredores
// "A"/"B" (válidos en cleanedRooms vía ids()) NO sobreviven como respuestas.
inline bool strictRoomText(const std::string &s){
 return s.size()==4&&s[0]>='A'&&s[0]<='Z'&&s[1]=='-'&&s[2]>='0'&&s[2]<='9'&&s[3]>='0'&&s[3]<='9';
}
inline std::optional<std::string> fortRoomId(const J &j){
 if(j.type!=J::String)return {};
 auto s=web::narrow(j.string);if(!fortRoomIdText(s))return {};return s;
}
inline bool roomId(const J &j){auto r=fortRoomId(j);return r&&r->size()==4;} // alias legado XX-99
inline J spread(const J &v){auto j=catalog::object();if(v.type==J::Object)return v;if(v.type==J::Array)for(size_t i=0;i<v.values.size();++i)j.put(web::u16(std::to_string(i)),v.values[i]);if(v.type==J::String)for(size_t i=0;i<v.string.size();++i){J x;x.type=J::String;x.string=v.string.substr(i,1);j.put(web::u16(std::to_string(i)),x);}return j;}
inline J prop(const J &v,const std::string &key){if(v.type==J::Object)return v.get(web::u16(key));if(v.type==J::Array||v.type==J::String){size_t size=v.type==J::Array?v.values.size():v.string.size();for(size_t i=0;i<size;++i)if(key==std::to_string(i)){if(v.type==J::Array)return v.values[i];J j;j.type=J::String;j.string=v.string.substr(i,1);return j;}}return {};}
inline J eraseKey(const J &o,const std::string &key){auto j=catalog::object();if(o.type!=J::Object)return j;for(size_t i=0;i<o.keys.size();++i)if(web::narrow(o.keys[i])!=key)j.put(o.keys[i],o.values[i]);return j;}
// bodyRecord: registro por cuerpo; si no lo hay, el propio record si lleva `inside` (estilo YardVisit).
inline J bodyRecord(const J &record,const std::string &bodyId){
 if(record.type==J::Object){
  const J &nested=record.get(web::u16(bodyId));
  if(nested.type==J::Object)return nested;
  const J &inside=record.get(u"inside");
  if(objectLike(inside))return record;
 }
 return catalog::object();
}
inline const J &insideOf(const J &rec){static const J nullJ;return objectLike(rec)?rec.get(u"inside"):nullJ;}
inline bool inPool(const std::string &id,const char *const *pool,size_t n){for(size_t i=0;i<n;++i)if(id==pool[i])return true;return false;}
inline J cleanedRoomsJ(const J &record,const std::string &bodyId,const catalog::Station *def){
 auto rec=bodyRecord(record,bodyId);auto list=jget(insideOf(rec),"cleared");
 auto out=catalog::array();if(list.type!=J::Array)return out;
 std::vector<std::string> seen;
 for(auto &v:list.values){auto id=fortRoomId(v);if(!id)continue;if(std::find(seen.begin(),seen.end(),*id)!=seen.end())continue;if(def&&!node(def,*id))continue;seen.push_back(*id);out.values.push_back(catalog::json(*id));}
 return out;
}
inline std::vector<std::string> cleanedRooms(const J &record,const std::string &body,const catalog::Station *def=nullptr){
 auto arr=cleanedRoomsJ(record,body,def);std::vector<std::string> out;for(auto &v:arr.values)out.push_back(web::narrow(v.string));return out;
}
inline std::vector<double> openedBoxes(const J &record,const std::string &body,double count=4){
 auto rec=bodyRecord(record,body);auto list=jget(insideOf(rec),"boxes");std::vector<double> out;
 if(list.type==J::Array)for(auto &v:list.values)if(integer(v)&&v.number>=0&&v.number<count&&std::find(out.begin(),out.end(),v.number)==out.end())out.push_back(v.number);
 std::sort(out.begin(),out.end());return out;
}
inline J passcodeAnswers(const J &record,const std::string &bodyId,const catalog::Station *def=nullptr){
 auto rec=bodyRecord(record,bodyId);auto saved=jget(insideOf(rec),"answers");auto out=catalog::object();
 if(saved.type!=J::Object)return out;
 std::vector<std::string> allowed;
 if(def)allowed=fortGuardRooms(def);
 for(size_t i=0;i<saved.keys.size();++i){
  auto id=web::narrow(saved.keys[i]);if(!strictRoomText(id))continue;
  if(def&&std::find(allowed.begin(),allowed.end(),id)==allowed.end())continue;
  auto &a=saved.values[i];if(a.is("cleared")||a.is("denied"))out.put(saved.keys[i],a);
 }
 return out;
}
inline bool fortBoxItemOk(const J &q,std::string *id=nullptr,int *n=nullptr,bool *ac=nullptr){
 if(q.type!=J::Object)return false;
 auto idj=jget(q,"id");if(idj.type!=J::String)return false;
 std::string s=web::narrow(idj.string);
 if(!inPool(s,FORT_LOOT_POOL,9)&&!inPool(s,RARE,3)&&s!="laser"&&s!="missiles")return false;
 auto nj=jget(q,"n");if(!finiteNumber(nj)||!safeIntegerValue(nj.number)||nj.number<1||nj.number>90)return false;
 auto acj=jget(q,"ac");if(acj.type!=J::Bool)return false;
 if(id)*id=s;if(n)*n=int(nj.number);if(ac)*ac=acj.boolean;return true;
}
inline std::optional<J> fortBoxRemaining(const J &record,const std::string &bodyId,double ix){
 auto rec=bodyRecord(record,bodyId);auto boxLoot=jget(insideOf(rec),"boxLoot");
 const J *src=nullptr;
 if(boxLoot.type==J::Object)src=&boxLoot.get(web::u16(web::numberText(ix)));
 else if(boxLoot.type==J::Array&&std::isfinite(ix)&&std::floor(ix)==ix&&ix>=0&&ix<double(boxLoot.values.size()))src=&boxLoot.values[size_t(ix)];
 if(!src||src->type!=J::Array)return {};
 auto out=catalog::array();
 for(auto &q:src->values){std::string id;int n;bool ac;if(!fortBoxItemOk(q,&id,&n,&ac))continue;auto o=catalog::object();catalog::put(o,"id",catalog::json(id));catalog::put(o,"n",catalog::json(double(n)));catalog::put(o,"ac",catalog::json(ac));out.values.push_back(o);}
 return out;
}
inline J markInside(const J &record,const std::string &body,const J &patch){
 const J &prevRaw=record.type==J::Object?record.get(web::u16(body)):prop(record,body);
 J prev=objectLike(prevRaw)?prevRaw:catalog::object();
 const J &insideRaw=objectLike(prev)?jget(prev,"inside"):prop(prev,"inside");
 J inside=objectLike(insideRaw)?insideRaw:catalog::object();
 auto cleared=cleanedRooms(record,body);auto boxes=openedBoxes(record,body,64);
 auto answers=passcodeAnswers(record,body);
 auto room=fortRoomId(jget(patch,"room"));auto boxJ=jget(patch,"box");auto ansJ=jget(patch,"answer");
 std::string answer=(ansJ.is("cleared")||ansJ.is("denied"))?web::narrow(ansJ.string):"";
 if(room&&std::find(cleared.begin(),cleared.end(),*room)==cleared.end()){cleared.push_back(*room);std::sort(cleared.begin(),cleared.end());}
 if(integer(boxJ)&&std::find(boxes.begin(),boxes.end(),boxJ.number)==boxes.end()){boxes.push_back(boxJ.number);std::sort(boxes.begin(),boxes.end());}
 if(room&&!answer.empty()&&answers.get(web::u16(*room)).type==J::Null)answers.put(web::u16(*room),catalog::json(answer));
 auto in=catalog::object();catalog::put(in,"v",catalog::json(1));auto p=spread(inside);for(size_t i=0;i<p.keys.size();++i)in.put(p.keys[i],p.values[i]);
 if(!cleared.empty()){auto a=catalog::array();for(auto &v:cleared)a.values.push_back(catalog::json(v));catalog::put(in,"cleared",a);}
 if(!boxes.empty()){auto a=catalog::array();for(auto v:boxes)a.values.push_back(catalog::json(v));catalog::put(in,"boxes",a);}
 if(answers.type==J::Object&&!answers.keys.empty())catalog::put(in,"answers",answers);
 auto next=spread(prev);catalog::put(next,"inside",in);auto out=spread(record);out.put(web::u16(body),next);return out;
}
inline bool fortCleared(const J &record,const std::string &body,const catalog::Station *def){
 if(!def||!def->fortress)return false;auto done=cleanedRooms(record,body,def);auto need=fortGuardRooms(def);
 return !need.empty()&&std::all_of(need.begin(),need.end(),[&](const std::string &r){return std::find(done.begin(),done.end(),r)!=done.end();});
}
inline std::string fortLine(const J &record,const std::string &body,const catalog::Station *def,bool en=false){
 if(!def||!def->fortress)return "";auto done=cleanedRooms(record,body,def);auto need=fortGuardRooms(def);
 int left=0;for(auto &r:need)if(std::find(done.begin(),done.end(),r)==done.end())++left;
 if(!left)return en?"Station taken: all rooms and corridors are clear.":"Estación tomada: salas y pasillos despejados.";
 return en?"Hostiles inside: "+std::to_string(left)+(left==1?" zone":" zones")+" (rooms and corridors)."
           :"Hostiles dentro: "+std::to_string(left)+(left==1?" zona":" zonas")+" (salas y pasillos).";
}
inline double safeHp(const J &n,double max=24){return finiteNumber(n)?clamp(watchroom::roundJS(n.number),0.,max):max;}
// safeFortLoot: botín en suelo persistible, saneado por sala (1.8.4).
inline J safeFortLoot(const J &src,const catalog::Station *def){
 auto out=catalog::object();if(src.type!=J::Object||!def)return out;
 for(size_t i=0;i<src.keys.size();++i){
  auto room=web::narrow(src.keys[i]);const auto *nd=node(def,room);auto &list=src.values[i];
  if(!nd||list.type!=J::Array)continue;
  std::vector<std::string> seen;auto items=catalog::array();
  size_t lim=std::min(size_t(32),list.values.size());
  for(size_t k=0;k<lim;++k){
   auto &q=list.values[k];if(q.type!=J::Object)continue;
   auto keyJ=jget(q,"key");if(keyJ.type!=J::String)continue;auto key=web::narrow(keyJ.string);
   if(key.size()>64||std::find(seen.begin(),seen.end(),key)!=seen.end())continue;
   auto kindJ=jget(q,"kind");if(kindJ.type!=J::String)continue;auto kind=web::narrow(kindJ.string);
   if(!inPool(kind,FORT_LOOT_POOL,9))continue;
   auto nJ=jget(q,"n");if(!integer(nJ)||nJ.number<1||nJ.number>3)continue;
   auto xJ=jget(q,"x"),yJ=jget(q,"y");
   if(!finiteNumber(xJ)||!finiteNumber(yJ))continue; // Number.isFinite(x+y) con x,y numéricos
   seen.push_back(key);
   auto o=catalog::object();catalog::put(o,"key",catalog::json(key));catalog::put(o,"kind",catalog::json(kind));
   catalog::put(o,"n",catalog::json(nJ.number));catalog::put(o,"x",catalog::json(clamp(xJ.number,0.,double(nd->width))));
   catalog::put(o,"y",catalog::json(clamp(yJ.number,-double(nd->height),0.)));
   auto vyJ=jget(q,"vy");catalog::put(o,"vy",catalog::json(finiteNumber(vyJ)?clamp(vyJ.number,-30.,100.):0.));
   items.values.push_back(o);
  }
  if(!items.values.empty())out.put(src.keys[i],items);
 }
 return out;
}
inline void splitPrevInside(const J &record,const std::string &bodyId,J &prev,J &inside){
 const J &praw=record.type==J::Object?record.get(web::u16(bodyId)):prop(record,bodyId);
 prev=objectLike(praw)?praw:catalog::object();
 const J &iraw=objectLike(prev)?jget(prev,"inside"):prop(prev,"inside");
 inside=objectLike(iraw)?iraw:catalog::object();
}
inline J fortLootOf(const J &record,const std::string &bodyId,const catalog::Station *def){
 auto rec=bodyRecord(record,bodyId);return safeFortLoot(jget(insideOf(rec),"loot"),def);
}
inline J saveFortLoot(const J &record,const std::string &bodyId,const J &loot,const catalog::Station *def){
 J prev,inside;splitPrevInside(record,bodyId,prev,inside);
 auto safe=safeFortLoot(loot,def);auto nextInside=spread(inside);
 if(safe.type==J::Object&&!safe.keys.empty())catalog::put(nextInside,"loot",safe);else nextInside=eraseKey(nextInside,"loot");
 auto in=catalog::object();catalog::put(in,"v",catalog::json(1));for(size_t i=0;i<nextInside.keys.size();++i)in.put(nextInside.keys[i],nextInside.values[i]);
 auto next=spread(prev);catalog::put(next,"inside",in);auto out=spread(record);out.put(web::u16(bodyId),next);return out;
}
// cleanFortGuardHp: salud por enemigo superviviente (solo salas con algún hp<24).
inline std::map<std::string,std::vector<double>> cleanFortGuardHp(const J &src,const catalog::Station *def,const J &body){
 std::map<std::string,std::vector<double>> out;
 auto plan=fortGuards(def,body);if(!plan||src.type!=J::Object)return out;
 std::map<std::string,int> specN;for(auto &g:plan->guards)specN[g.room]=g.n;
 for(size_t i=0;i<src.keys.size();++i){
  auto room=web::narrow(src.keys[i]);auto it=specN.find(room);if(it==specN.end())continue;
  auto &raw=src.values[i];
  const J *vals=nullptr;
  if(raw.type==J::Array)vals=&raw;
  else {const J &hp=jget(raw,"hp");if(hp.type==J::Array)vals=&hp;}
  if(!vals)continue;
  std::vector<double> hp;
  for(int k=0;k<it->second;++k){
   double v=GUARD_HP;
   if(k<int(vals->values.size())&&finiteNumber(vals->values[size_t(k)]))v=clamp(vals->values[size_t(k)].number,0.,double(GUARD_HP));
   hp.push_back(v);
  }
  if(std::any_of(hp.begin(),hp.end(),[](double v){return v<GUARD_HP;}))out[room]=hp;
 }
 return out;
}
inline J cleanFortGuardHpJ(const J &src,const catalog::Station *def,const J &body){
 auto m=cleanFortGuardHp(src,def,body);auto out=catalog::object();
 for(auto &[room,hp]:m){auto a=catalog::array();for(auto v:hp)a.values.push_back(catalog::json(v));out.put(web::u16(room),a);}
 return out;
}
inline J fortGuardHealthOf(const J &record,const std::string &bodyId,const catalog::Station *def,const J &body){
 auto rec=bodyRecord(record,bodyId);return cleanFortGuardHpJ(jget(insideOf(rec),"guardHp"),def,body);
}
inline J saveFortGuardHealth(const J &record,const std::string &bodyId,const J &hp,const catalog::Station *def,const J &body){
 J prev,inside;splitPrevInside(record,bodyId,prev,inside);
 auto safe=cleanFortGuardHpJ(hp,def,body);
 auto nextInside=catalog::object();catalog::put(nextInside,"v",catalog::json(1));
 auto sp=spread(inside);for(size_t i=0;i<sp.keys.size();++i)nextInside.put(sp.keys[i],sp.values[i]);
 if(safe.type==J::Object&&!safe.keys.empty())catalog::put(nextInside,"guardHp",safe);else nextInside=eraseKey(nextInside,"guardHp");
 auto next=spread(prev);catalog::put(next,"inside",nextInside);auto out=spread(record);out.put(web::u16(bodyId),next);return out;
}
inline J saveFortBoxRemaining(const J &record,const std::string &bodyId,double ix,const J &left){
 J prev,inside;splitPrevInside(record,bodyId,prev,inside);
 auto boxLootRaw=jget(inside,"boxLoot");
 auto boxes=objectLike(boxLootRaw)?spread(boxLootRaw):catalog::object();
 auto safe=catalog::array();
 if(left.type==J::Array)for(auto &q:left.values){std::string id;int n;bool ac;if(!fortBoxItemOk(q,&id,&n,&ac))continue;auto o=catalog::object();catalog::put(o,"id",catalog::json(id));catalog::put(o,"n",catalog::json(double(n)));catalog::put(o,"ac",catalog::json(ac));safe.values.push_back(o);}
 auto key=web::numberText(ix);
 if(!safe.values.empty())boxes.put(web::u16(key),safe);else boxes=eraseKey(boxes,key);
 auto nextInside=catalog::object();catalog::put(nextInside,"v",catalog::json(1));
 auto sp=spread(inside);for(size_t i=0;i<sp.keys.size();++i)nextInside.put(sp.keys[i],sp.values[i]);
 if(boxes.type==J::Object&&!boxes.keys.empty())catalog::put(nextInside,"boxLoot",boxes);else nextInside=eraseKey(nextInside,"boxLoot");
 auto next=spread(prev);catalog::put(next,"inside",nextInside);auto out=spread(record);out.put(web::u16(bodyId),next);return out;
}
// Runtime is per visit/room, NOT a new persistent format or a YardVisit implementation.
struct Pulse {double fromX=0,x=0,t=0,span=0;};
struct Runtime {std::string room,mode="scan";double t=0,left=0,glow=0,stung=0,mark=0;int facing=-1;std::optional<Pulse> pulse;};
struct Visit {const catalog::Station *def=nullptr;J body,progresoRecord;std::string stage="hold",node;bool walk=false;double x=0;int facing=1;std::optional<std::map<std::string,double>> hp;std::optional<Runtime> guard;};
struct Live {std::string room,kind;double hp=0;int max=24,n=1;};
inline std::optional<Live> guardHere(Visit &y){if(!y.def||!y.def->fortress||y.stage!="walk")return {};auto all=fortGuards(y.def,y.body);for(auto &s:all->guards)if(s.room==y.node){if(!y.hp)y.hp.emplace();auto it=y.hp->find(y.node);double hp=it!=y.hp->end()&&std::isfinite(it->second)?it->second:s.hp;if(hp>0)return Live{s.room,s.kind,hp,s.max,s.n};return {};}return {};}
inline Runtime &zed(Visit &y){if(!y.guard||y.guard->room!=y.node){Runtime z;z.room=y.node;y.guard=z;}return *y.guard;}
inline double guardSlot(const Visit &y){auto *n=node(y.def,y.node);if(!n)throw std::runtime_error("Fort room requires a real node");double x=watchroom::roundJS(n->width/2.);for(auto &a:n->anchors)if(a.kind=="fixture-01"){x=a.x;break;}int side=x>n->width/2.?-1:1;return clamp(watchroom::roundJS(x+side*74),26.,n->width-26.);} 
struct Near {std::string to;double x=0;std::optional<double> box;};
inline std::optional<Near> fortNear(Visit &y){if(!y.def||!y.def->fortress||y.stage!="walk")return {};auto g=guardHere(y);auto boxes=fortChests(y.def,y.body);auto opened=openedBoxes(y.progresoRecord,vestiges::stringValue(jget(y.body,"id")),boxes->size());if(g){double x=guardSlot(y);if(std::abs(x-y.x)<=46)return Near{"guard",x,{}};}for(auto &b:*boxes)if(b.room==y.node&&std::find(opened.begin(),opened.end(),b.ix)==opened.end()&&std::abs(b.x-y.x)<=26)return Near{"box",b.x,b.ix};return {};}
struct Toast {std::string key,color;double life=0;};
struct Effects {bool changed=false;watchroom::Events audio;std::vector<Toast> toasts;};
inline Effects stepFort(Visit &y,watchroom::Tool &u,watchroom::Suit &suit,J &progress,double dt,bool held){
 Effects e;if(!y.def||!y.def->fortress)return e;
 if(!std::isfinite(dt)||dt<0||dt>1)throw std::runtime_error("Fort dt must be finite in [0,1]");
 auto g=guardHere(y);if(!g||y.stage!="walk"){if(y.guard)y.guard->pulse.reset();return e;}auto &z=zed(y);double slot=guardSlot(y),dx=y.x-slot,dist=std::abs(dx);z.t+=dt;z.glow=std::max(0.,z.glow-dt);z.stung=std::max(0.,z.stung-dt);int dir=watchroom::sign(dx);if(dir)z.facing=dir;
 if(held&&u.fire){bool hit=dist>0&&dist<=96;if(hit)y.facing=z.facing;bool shot=u.waitRelease?true:u.step(dt,true);u.waitRelease=false;if(shot){watchroom::tone(e.audio,318,.046,.14);if(hit){g->hp=std::max(0.,g->hp-3);(*y.hp)[y.node]=g->hp;z.glow=.13;if(!g->hp){e.changed=true;z.pulse.reset();watchroom::play(e.audio,"robotBurst",.82);e.toasts.push_back({"fortRoomClear","#a5f6d9",2.6});auto body=vestiges::stringValue(jget(y.body,"id"));auto patch=catalog::object();catalog::put(patch,"room",catalog::json(y.node));progress=markInside(progress,body,patch);y.progresoRecord=prop(progress,body);}else watchroom::play(e.audio,"wall",.62);}}}
 if(z.mode=="rest"){z.left=std::max(0.,z.left-dt);if(z.left<=0)z.mode="scan";}bool clear=dist>30&&dist<=78*1.1;if(!clear){z.pulse.reset();z.left=0;z.mode="scan";return e;}
 if(z.mode=="scan"){z.mode="wind";z.left=.62;z.mark=y.x;watchroom::tone(e.audio,483,.095,.12);}else if(z.mode=="wind"){z.left-=dt;if(z.left<=0){double from=slot+watchroom::sign(dx)*12;z.pulse=Pulse{from,from,0,std::max(.1,dist/420)};z.mode="rest";z.left=.78;watchroom::tone(e.audio,281,.082,.16);}}
 if(z.pulse){z.pulse->t+=dt;if(z.pulse->t>=z.pulse->span){z.pulse.reset();z.stung=.19;if(std::abs(y.x-z.mark)<=22){watchroom::strikeSuit(suit,16,e.audio);e.changed=true;}}}return e;
}
struct Loot {std::string id;int n=0;bool ac=false;};
struct OpenBox {std::string key,room;double ix=0;std::vector<Loot> left;bool done=false;};
struct BoxModal {bool chest=false,fort=false;std::string key;double index=0;};
struct Ammo {bool installed=false;int laser=0,missiles=0;};
// openFortBox (adaptación 1.8.4 de fort_watch.js): no reabre cofres ya abiertos en
// el mapa (progress) ni en el registro local, y migra el contenido legado con
// munición (ac/laser/missiles de partidas 1.6.7) a material del cofre actual,
// persistiendo la migración con saveFortBoxRemaining.
inline bool openFortBox(Visit &y,double ix,J &progress,std::optional<OpenBox> &live,BoxModal &modal,watchroom::Events &events){
 auto boxes=fortChests(y.def,y.body);if(!boxes||!y.walk)return false;
 const Box *found=nullptr;for(auto &b:*boxes)if(b.ix==ix)found=&b;
 if(!found||y.node!=found->room)return false;
 auto bodyId=vestiges::stringValue(jget(y.body,"id"));
 auto inOpened=[&](const J &rec){auto o=openedBoxes(rec,bodyId,double(boxes->size()));return std::find(o.begin(),o.end(),ix)!=o.end();};
 if(inOpened(progress)||inOpened(y.progresoRecord)){
  const J &pn=jget(progress,bodyId);if(pn.type==J::Object)y.progresoRecord=pn;
  if(modal.fort&&modal.key==found->key)modal=BoxModal{};
  live.reset();return false;
 }
 auto old=fortBoxRemaining(progress,bodyId,found->ix);
 bool legacy=false;std::vector<Loot> left;auto migrated=catalog::array();
 if(old)for(auto &q:old->values){
  auto id=vestiges::stringValue(jget(q,"id"));bool ac=jget(q,"ac").truth();double nn=jget(q,"n").number;
  bool leg=ac||id=="laser"||id=="missiles";if(leg)legacy=true;
  auto o=catalog::object();catalog::put(o,"id",catalog::json(leg?found->material:id));catalog::put(o,"n",catalog::json(nn));catalog::put(o,"ac",catalog::json(false));
  migrated.values.push_back(o);left.push_back({leg?found->material:id,int(nn),false});
 }
 if(!old||left.empty())left={{found->material,found->n,false},{found->rare,found->m,false}};
 if(legacy){
  progress=saveFortBoxRemaining(progress,bodyId,found->ix,migrated);
  const J &pn=jget(progress,bodyId);if(pn.type==J::Object)y.progresoRecord=pn;
 }
 live=OpenBox{found->key,found->room,found->ix,left,false};modal={true,true,found->key,0};watchroom::play(events,"panel",1);return true;
}
inline int takeFort(Visit &y,std::optional<OpenBox> &live,BoxModal &d,Inventory &bag,Ammo &a,J &progress,double qty){
 if(!d.chest||!live||live->left.empty()||live->done||!safeInteger(d.index)||d.index<0||d.index>=double(live->left.size())||!safeInteger(qty)||qty<1)return 0;
 auto &q=live->left[size_t(d.index)];int n=0;if(q.ac){int &v=q.id=="laser"?a.laser:a.missiles;int cap=q.id=="laser"?90:12;n=int(std::min({double(a.installed?std::max(0,cap-v):0),double(q.n),qty}));if(n)v+=n;}else n=bag.add(chests::itemId(q.id),std::min(double(q.n),qty),true);if(!n)return 0;q.n-=n;if(q.n<=0)live->left.erase(live->left.begin()+int(d.index));
 auto bodyId=vestiges::stringValue(jget(y.body,"id"));
 auto leftJ=catalog::array();for(auto &r:live->left){auto o=catalog::object();catalog::put(o,"id",catalog::json(r.id));catalog::put(o,"n",catalog::json(double(r.n)));catalog::put(o,"ac",catalog::json(r.ac));leftJ.values.push_back(o);}
 progress=saveFortBoxRemaining(progress,bodyId,live->ix,leftJ);
 if(live->left.empty()){live->done=true;auto p=catalog::object();catalog::put(p,"box",catalog::json(live->ix));progress=markInside(progress,bodyId,p);}
 const J &pn=jget(progress,bodyId);if(pn.type==J::Object)y.progresoRecord=pn;
 d.index=std::max(0.,std::min(d.index,double(live->left.size())-1));return n;
}
inline bool allClear(const Visit &y){auto g=fortGuards(y.def,y.body);if(!g||g->guards.empty())return false;auto done=cleanedRooms(y.progresoRecord,vestiges::stringValue(jget(y.body,"id")),y.def);for(auto &s:g->guards)if(std::find(done.begin(),done.end(),s.room)==done.end())return false;return true;}
} // namespace vy::fort
