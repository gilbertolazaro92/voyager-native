#pragma once
#include "fortress_inside.hpp"
#include "inventory.hpp"
//285 fort_watch.js1.8.4 sobre la Visit real: guarnición por sala (patrulla, persecución
//y pulso-proyectil por unidad), bolts del traje, botín en suelo con persistencia
//inmediata, salas selladas y cofres F0. Los helpers puros (plan, registro, botín)
//viven en fortress_inside.hpp (oráculo 278); aquí sólo el runtime de la visita.
//La salud por unidad y el botín se escriben al registro al momento (el JS sólo lo
//hace al guardar con guardarProgresoFortalezaActiva; al instante es indistinguible
//para el jugador y sobrevive a cualquier checkpoint de la sesión).
namespace vy::yard {
inline constexpr double FORT_RANGE=78*1.1,FORT_HIT=16,FORT_DETECT=148,FORT_CHASE_STOP=42,FORT_PATROL_SPEED=20,FORT_CHASE_SPEED=34;
inline constexpr double FORT_WIND=.62,FORT_REST=.78,FORT_SUIT_BOLT_SPEED=308,FORT_SUIT_BOLT_LIFETIME=1.16;
inline constexpr double FORT_HOSTILE_BOLT_SPEED=119,FORT_HOSTILE_BOLT_LIFETIME=1.8,FORT_SHOT_DAMAGE=3,FORT_BURST_TIME=.43;
// ellipseContact (fort_watch.js): primer contacto de un barrido contra una elipse.
inline double fortEllipse(double bx,double by,double dx,double dy,double cx,double cy,double rx,double ry){
 const double ox=(bx-cx)/rx,oy=(by-cy)/ry,vx=dx/rx,vy=dy/ry,a=vx*vx+vy*vy,c=ox*ox+oy*oy-1;
 if(c<=0)return 0;
 if(a<1e-8)return INFINITY;
 const double t=-(ox*vx+oy*vy)/a;
 if(t<0||t>1)return INFINITY;
 const double xx=ox+vx*t,yy=oy+vy*t;
 return xx*xx+yy*yy<=1?t:INFINITY;
}
inline std::string Visit::fortBodyId()const{return vestiges::stringValue(fort::jget(fortBody_,"id"));}
inline void Visit::adoptFortress(const catalog::Station&def,const J&body,const J&record){
 def_=def;fortBody_=body;
 // El registro llega por-cuerpo ({inside:{...}}, estilo Journey.fortProgress_) o como
 // mapa completo ya envuelto (snapshot de sesión): fortRecord_ guarda siempre un mapa
 // {bodyId: registro} de una entrada, que es la forma de los helpers de fort_inside.
 auto id=fortBodyId();
 J per=catalog::object();
 if(record.type==J::Object){
  const J&nested=record.get(web::u16(id));
  if(nested.type==J::Object)per=nested;
  else if(record.has(u"inside"))per=record;
 }
 auto wrapped=catalog::object();
 catalog::put(wrapped,id.c_str(),std::move(per));
 fortRecord_=std::move(wrapped);
 fortSquad_.reset();fortLive_.reset();fortToast_.clear();
 fortRebuildLoot();
 eva.x=doorFoot();eva.y=0;
}
inline std::vector<double> Visit::fortHpRoom(const std::string&room,int n)const{
 std::vector<double> out(n>0?size_t(n):0,double(fort::GUARD_HP));
 if(!def_.fortress||n<=0)return out;
 auto rec=fort::bodyRecord(fortRecord_,fortBodyId());
 auto m=fort::cleanFortGuardHp(fort::jget(fort::insideOf(rec),"guardHp"),&def_,fortBody_);
 auto it=m.find(room);
 if(it!=m.end())for(int k=0;k<n&&k<int(it->second.size());++k)out[size_t(k)]=it->second[size_t(k)];
 return out;
}
inline void Visit::fortWriteHp(const std::string&room,const std::vector<double>&hp){
 auto obj=fort::fortGuardHealthOf(fortRecord_,fortBodyId(),&def_,fortBody_);
 bool hurt=false;for(double v:hp)if(v<double(fort::GUARD_HP))hurt=true;
 if(hurt){auto a=catalog::array();for(double v:hp)a.values.push_back(catalog::json(v));obj.put(web::u16(room),std::move(a));}
 else obj=fort::eraseKey(obj,room);
 fortRecord_=fort::saveFortGuardHealth(fortRecord_,fortBodyId(),obj,&def_,fortBody_);
}
inline void Visit::fortPersistLoot(){
 auto lootJ=catalog::object();
 for(auto&[room,list]:fortLoot_){
  if(list.empty())continue;
  auto arr=catalog::array();
  for(auto&q:list){auto o=catalog::object();catalog::put(o,"key",catalog::json(q.key));catalog::put(o,"kind",catalog::json(q.kind));catalog::put(o,"n",catalog::json(double(q.n)));catalog::put(o,"x",catalog::json(q.x));catalog::put(o,"y",catalog::json(q.y));catalog::put(o,"vy",catalog::json(q.vy));arr.values.push_back(std::move(o));}
  catalog::put(lootJ,room.c_str(),std::move(arr));
 }
 fortRecord_=fort::saveFortLoot(fortRecord_,fortBodyId(),lootJ,&def_);
}
inline void Visit::fortRebuildLoot(){
 fortLoot_.clear();
 auto obj=fort::fortLootOf(fortRecord_,fortBodyId(),&def_);
 if(obj.type!=J::Object)return;
 for(size_t i=0;i<obj.keys.size();++i){
  auto room=web::narrow(obj.keys[i]);auto&list=obj.values[i];if(list.type!=J::Array)continue;
  std::vector<FortLootItem> items;
  for(auto&q:list.values){if(q.type!=J::Object)continue;FortLootItem it;it.key=vestiges::stringValue(fort::jget(q,"key"));it.kind=vestiges::stringValue(fort::jget(q,"kind"));it.n=int(fort::jget(q,"n").number);it.x=fort::jget(q,"x").number;it.y=fort::jget(q,"y").number;it.vy=fort::jget(q,"vy").number;items.push_back(it);}
  if(!items.empty())fortLoot_[room]=std::move(items);
 }
}
inline double Visit::fortGuardHome()const{
 const auto&n=cell();double width=n.width>0?n.width:80;
 if(n.type=="wing")return watchroom::roundJS(width/2.);
 double ax=watchroom::roundJS(width/2.);
 for(auto&a:n.anchors)if(a.kind=="fixture-01"){ax=a.x;break;}
 const double side=ax>width/2.?-1:1;
 return std::clamp(watchroom::roundJS(ax+side*54),26.,width-26);
}
inline FortSquad&Visit::fortEnsureSquad(){
 auto plan=fort::fortGuards(&def_,fortBody_);
 int n=1;if(plan)for(auto&s:plan->guards)if(s.room==node)n=s.n;
 if(fortSquad_&&fortSquad_->room==node&&int(fortSquad_->units.size())==n)return *fortSquad_;
 const double home=fortGuardHome(),width=cell().width>0?cell().width:80,spread=n>1?28:0;
 FortSquad sq;sq.room=node;
 for(int i=0;i<n;++i){
  const double dx=n>1?(i==0?-spread:spread):0,x=std::clamp(home+dx,26.,width-26);
  FortUnit u;u.index=i;u.x=x;u.home=x;u.dir=i%2?-1:1;sq.units.push_back(u);
 }
 fortSquad_=std::move(sq);return *fortSquad_;
}
inline bool Visit::fortGuardAlive()const{
 if(!def_.fortress||stage!="walk")return false;
 auto plan=fort::fortGuards(&def_,fortBody_);if(!plan)return false;
 const fort::GuardSpec*spec=nullptr;for(auto&s:plan->guards)if(s.room==node)spec=&s;
 if(!spec)return false;
 auto cleaned=fort::cleanedRooms(fortRecord_,fortBodyId(),&def_);
 if(std::find(cleaned.begin(),cleaned.end(),node)!=cleaned.end())return false;
 auto hp=fortHpRoom(node,spec->n);
 for(double v:hp)if(v>0)return true;
 return false;
}
inline bool Visit::fortAllClear()const{return def_.fortress&&fort::fortCleared(fortRecord_,fortBodyId(),&def_);}
inline void Visit::fortGuardSave(){if(def_.fortress)fortPersistLoot();}
inline std::optional<Near> Visit::fortNear()const{
 if(!def_.fortress||stage!="walk")return {};
 auto plan=fort::fortGuards(&def_,fortBody_);
 const fort::GuardSpec*spec=nullptr;if(plan)for(auto&s:plan->guards)if(s.room==node)spec=&s;
 if(spec&&fortGuardAlive()){
  double slot=fortGuardHome();
  if(fortSquad_&&fortSquad_->room==node){
   auto hp=fortHpRoom(node,spec->n);bool any=false;double best=0;
   for(auto&q:fortSquad_->units){if(!(q.index<int(hp.size())&&hp[size_t(q.index)]>0))continue;if(!any||std::abs(q.x-eva.x)<std::abs(best-eva.x))best=q.x;any=true;}
   if(any)slot=best;
  }else{
   const double home=fortGuardHome(),spread=spec->n>1?28:0;
   double best=home;bool any=false;
   for(int i=0;i<spec->n;++i){double x=home+(spec->n>1?(i==0?-spread:spread):0);if(!any||std::abs(x-eva.x)<std::abs(best-eva.x))best=x;any=true;}
   slot=best;
  }
  if(std::abs(slot-eva.x)<=46)return Near{"guard","",slot,{}};
 }
 auto boxes=fort::fortChests(&def_,fortBody_);
 if(boxes){
  auto opened=fort::openedBoxes(fortRecord_,fortBodyId(),double(boxes->size()));
  for(auto&c:*boxes){if(c.room!=node)continue;if(std::find(opened.begin(),opened.end(),c.ix)!=opened.end())continue;if(std::abs(c.x-eva.x)<=26)return Near{"box",std::to_string(int(c.ix)),c.x,{}};}
 }
 return {};
}
inline bool Visit::fortOpenBox(int ix){
 if(!def_.fortress||stage!="walk")return false;
 auto boxes=fort::fortChests(&def_,fortBody_);if(!boxes)return false;
 const fort::Box*found=nullptr;for(auto&b:*boxes)if(b.ix==ix)found=&b;
 if(!found||node!=found->room)return false;
 auto opened=fort::openedBoxes(fortRecord_,fortBodyId(),double(boxes->size()));
 if(std::find(opened.begin(),opened.end(),double(ix))!=opened.end()){fortLive_.reset();return false;}
 auto old=fort::fortBoxRemaining(fortRecord_,fortBodyId(),double(found->ix));
 bool legacy=false;std::vector<FortBoxLive::Slot> left;auto migrated=catalog::array();
 if(old)for(auto&q:old->values){
  auto id=vestiges::stringValue(fort::jget(q,"id"));bool ac=fort::jget(q,"ac").truth();double nn=fort::jget(q,"n").number;
  bool leg=ac||id=="laser"||id=="missiles";if(leg)legacy=true;
  auto o=catalog::object();catalog::put(o,"id",catalog::json(leg?found->material:id));catalog::put(o,"n",catalog::json(nn));catalog::put(o,"ac",catalog::json(false));
  migrated.values.push_back(std::move(o));left.push_back({leg?found->material:id,int(nn)});
 }
 if(!old||left.empty())left={{found->material,found->n},{found->rare,found->m}};
 if(legacy)fortRecord_=fort::saveFortBoxRemaining(fortRecord_,fortBodyId(),double(found->ix),migrated);
 fortLive_=FortBoxLive{found->key,found->room,int(found->ix),left,false};
 return true;
}
inline int Visit::fortTake(int slot,double qty,Inventory&bag){
 if(!fortLive_||fortLive_->done||slot<0||slot>=int(fortLive_->left.size())||!std::isfinite(qty)||qty<1)return 0;
 auto&q=fortLive_->left[size_t(slot)];
 int n=bag.add(chests::itemId(q.id),std::min(double(q.n),qty),true);
 if(!n)return 0;
 q.n-=n;if(q.n<=0)fortLive_->left.erase(fortLive_->left.begin()+slot);
 auto leftJ=catalog::array();
 for(auto&r:fortLive_->left){auto o=catalog::object();catalog::put(o,"id",catalog::json(r.id));catalog::put(o,"n",catalog::json(double(r.n)));catalog::put(o,"ac",catalog::json(false));leftJ.values.push_back(std::move(o));}
 auto bodyId=fortBodyId();
 fortRecord_=fort::saveFortBoxRemaining(fortRecord_,bodyId,double(fortLive_->ix),leftJ);
 if(fortLive_->left.empty()){fortLive_->done=true;auto p=catalog::object();catalog::put(p,"box",catalog::json(double(fortLive_->ix)));fortRecord_=fort::markInside(fortRecord_,bodyId,p);}
 return n;
}
inline void Visit::fortRecharge(double dt){
 if(eva.shieldRechargeDelay>0)eva.shieldRechargeDelay=std::max(0.,eva.shieldRechargeDelay-dt);
 else eva.shield=std::min(eva.maxShield,eva.shield+dt*25);
}
inline void Visit::fortStrikeEva(double n,watchroom::Events&ev){
 double sh=eva.shield,hp=eva.health;
 if(n>0){eva.shieldRechargeDelay=4;double absorb=std::min(eva.shield,n);eva.shield-=absorb;eva.health=std::max(0.,eva.health-(n-absorb));}
 const char*cue=sh>0&&eva.shield<=0?"shieldBreak":eva.health<hp?"suitHit":eva.shield<sh?"shieldHit":nullptr;
 if(cue)watchroom::play(ev,cue,std::string(cue)=="shieldHit"?.86:1);
}
inline void Visit::fortStepEffects(double dt){
 if(!fortSquad_||fortSquad_->room!=node)return;
 for(auto&b:fortSquad_->bursts)b.t+=dt;
 auto&bursts=fortSquad_->bursts;
 bursts.erase(std::remove_if(bursts.begin(),bursts.end(),[](const FortBurst&b){return !(b.t<FORT_BURST_TIME);}),bursts.end());
}
inline bool Visit::fortStepLoot(double dt,Inventory&bag,watchroom::Events&ev){
 if(stage!="walk")return false;
 auto it=fortLoot_.find(node);if(it==fortLoot_.end()||it->second.empty())return false;
 auto&list=it->second;bool changed=false;
 for(int i=int(list.size())-1;i>=0;--i){
  auto&q=list[size_t(i)];q.vy=std::min(70.,q.vy+180*dt);
  double next=q.y+q.vy*dt;
  if(next>=-3){q.y=-3;q.vy=0;}else q.y=next;
  if(std::abs(eva.x-q.x)>20||std::abs(eva.y-3-q.y)>9)continue;
  int got=bag.add(chests::itemId(q.kind),double(q.n),true);
  if(!got)continue;
  q.n-=got;changed=true;
  fortToast_="+"+std::to_string(got)+" "+q.kind;
  watchroom::tone(ev,535,.08,.13);
  if(!q.n)list.erase(list.begin()+i);
 }
 if(changed)fortPersistLoot();
 return changed;
}
inline void Visit::fortStepGuards(double dt,watchroom::Events&ev){
 if(!fortGuardAlive()){
  if(fortSquad_){for(auto&z:fortSquad_->units)z.pulse.reset();fortSquad_->bolts.clear();}
  return;
 }
 auto&sq=fortEnsureSquad();
 const double cellW=cell().width,cellH=cell().height;
 auto hp=fortHpRoom(node,int(sq.units.size()));
 for(auto&z:sq.units){
  if(!(z.index<int(hp.size())&&hp[size_t(z.index)]>0)){z.pulse.reset();continue;}
  const double x=eva.x,dist=std::abs(x-z.x);
  z.t+=dt;z.glow=std::max(0.,z.glow-dt);z.stung=std::max(0.,z.stung-dt);
  z.alerted=dist<=FORT_DETECT;
  if(z.alerted){
   const double toward=watchroom::sign(x-z.x),gap=std::abs(x-z.x);
   if(gap>FORT_CHASE_STOP)z.x=std::clamp(z.x+toward*std::min(FORT_CHASE_SPEED*dt,gap-FORT_CHASE_STOP),26.,cellW-26);
  }else{
   const double lo=cell().type=="wing"?32.:std::max(26.,z.home-24),hi=cell().type=="wing"?cellW-32:std::min(cellW-26,z.home+24);
   z.x=std::clamp(z.x,lo,hi);
   double nx=z.x+z.dir*FORT_PATROL_SPEED*dt;
   if(nx<=lo){nx=lo;z.dir=1;}else if(nx>=hi){nx=hi;z.dir=-1;}
   z.x=nx;
  }
  const double dx=x-z.x,range=std::abs(dx);
  int sgn=watchroom::sign(dx);if(sgn)z.facing=sgn;
  if(z.pulse){
   auto&p=*z.pulse;const double span=std::min(dt,p.life),vx=p.vx*span,vy=p.vy*span;
   const bool wallX=p.x+vx<0||p.x+vx>cellW;
   const double hit=fortEllipse(p.x,p.y,vx,vy,eva.x,-32,12,19);
   if(hit<=1&&!wallX){p.x+=vx*hit;p.y+=vy*hit;z.pulse.reset();z.stung=.19;fortStrikeEva(FORT_HIT,ev);}
   else if(wallX||p.y+vy<-cellH||p.y+vy>8||(p.life-=span)<=0)z.pulse.reset();
   else{p.x+=vx;p.y+=vy;}
  }
  if(z.mode=="rest"){z.left=std::max(0.,z.left-dt);if(z.left<=0)z.mode="scan";}
  if(range>FORT_RANGE){z.left=0;z.mode="scan";continue;}
  if(z.mode=="scan"){z.mode="wind";z.left=FORT_WIND;z.mark=x;watchroom::tone(ev,483,.095,.12);}
  else if(z.mode=="wind"){
   z.left-=dt;
   if(z.left<=0){
    const double fromX=z.x+watchroom::sign(dx)*12,fromY=-22,toX=z.mark,toY=-32;
    const double ddx=toX-fromX,ddy=toY-fromY;double nn=std::hypot(ddx,ddy);if(nn<1e-9)nn=1; //285 sin normalizar el pulso viajaba a dd*119 px/s
    z.pulse=FortPulse{fromX,fromY,(ddx/nn)*FORT_HOSTILE_BOLT_SPEED,(ddy/nn)*FORT_HOSTILE_BOLT_SPEED,FORT_HOSTILE_BOLT_LIFETIME};
    z.mode="rest";z.left=FORT_REST;watchroom::tone(ev,281,.082,.16);
   }
  }
 }
}
inline bool Visit::fortStepBolts(double dt,watchroom::Events&ev){
 if(!fortSquad_||fortSquad_->room!=node)return false;
 auto&sq=*fortSquad_;bool changed=false;
 const double width=cell().width;
 for(int i=int(sq.bolts.size())-1;i>=0;--i){
  auto&b=sq.bolts[size_t(i)];
  const double span=std::min(dt,b.life),dx=b.vx*span,dy=b.vy*span,endX=b.x+dx,endY=b.y+dy;
  double wall=INFINITY;
  if(endX<0&&dx<0)wall=(0-b.x)/dx;
  else if(endX>width&&dx>0)wall=(width-b.x)/dx;
  if(endY<-cell().height||endY>8)wall=std::min(wall,1.);
  auto hp=fortHpRoom(node,int(sq.units.size()));
  int target=-1;double actor=INFINITY;
  for(auto&q:sq.units){
   if(!(q.index<int(hp.size())&&hp[size_t(q.index)]>0))continue;
   double t=fortEllipse(b.x,b.y,dx,dy,q.x,-18,18,14);
   if(t<actor){actor=t;target=q.index;}
  }
  if(target>=0&&actor<=1&&actor<wall){
   b.x+=dx*actor;b.y+=dy*actor;
   const double nhp=std::max(0.,hp[size_t(target)]-FORT_SHOT_DAMAGE);
   hp[size_t(target)]=nhp;fortWriteHp(node,hp);
   auto&victim=sq.units[size_t(target)];victim.glow=.13;
   if(!nhp){
    victim.pulse.reset();sq.bursts.push_back({victim.x,-18,0});
    const std::string key=node+":"+std::to_string(victim.index);
    auto&list=fortLoot_[node];
    bool dup=false;for(auto&q:list)if(q.key==key)dup=true;
    if(!dup){
     auto fl=fort::rollFortLoot(&def_,fortBody_,catalog::json(node),catalog::json(double(victim.index)),catalog::json(victim.x));
     list.push_back({fl.key,fl.kind,fl.n,fl.x,fl.y,fl.vy});
     fortPersistLoot();
    }
   }
   auto hp2=fortHpRoom(node,int(sq.units.size()));
   bool anyAlive=false;for(double v:hp2)if(v>0)anyAlive=true;
   auto cleaned=fort::cleanedRooms(fortRecord_,fortBodyId(),&def_);
   if(!nhp&&!anyAlive&&std::find(cleaned.begin(),cleaned.end(),node)==cleaned.end()){
    changed=true;
    for(auto&q:sq.units)q.pulse.reset();
    watchroom::play(ev,"robotBurst",.82);
    fortToast_="Zona despejada"; // fortRoomClear (texts.js es)
    auto patch=catalog::object();catalog::put(patch,"room",catalog::json(node));
    fortRecord_=fort::markInside(fortRecord_,fortBodyId(),patch);
    sq.bolts.clear();
    break; // la sala quedó limpia: no quedan bolts (el JS seguiría iterando sobre la lista vaciada)
   }else watchroom::play(ev,nhp?"wall":"robotBurst",nhp?.62:.82);
   sq.bolts.erase(sq.bolts.begin()+i);
   continue;
  }
  if(wall<=1){b.x+=dx*wall;b.y+=dy*wall;watchroom::play(ev,"wall",.46);sq.bolts.erase(sq.bolts.begin()+i);continue;}
  b.x=endX;b.y=endY;b.life-=span;
  if(b.life<=1e-8)sq.bolts.erase(sq.bolts.begin()+i);
 }
 return changed;
}
inline void Visit::fortSpawnBolt(double angle){
 if(!fortSquad_||fortSquad_->room!=node)return;
 if(fortSquad_->bolts.size()>=24)return;
 const double facing=eva.facing<0?-1:1; //285 (eva.facing||1 sería siempre +1)
 fortSquad_->bolts.push_back({eva.x+facing*18,-20,FORT_SUIT_BOLT_SPEED*std::cos(angle)*facing,FORT_SUIT_BOLT_SPEED*std::sin(angle),FORT_SUIT_BOLT_LIFETIME});
}
inline std::optional<FortView> Visit::fortView()const{
 if(!def_.fortress)return {};
 FortView v;v.room=node;
 auto plan=fort::fortGuards(&def_,fortBody_);
 const fort::GuardSpec*spec=nullptr;if(plan)for(auto&s:plan->guards)if(s.room==node)spec=&s;
 if(spec){
  auto hp=fortHpRoom(node,spec->n);
  for(int i=0;i<spec->n;++i){
   if(!(i<int(hp.size())&&hp[size_t(i)]>0))continue;
   double x=fortGuardHome()+(spec->n>1?(i==0?-28:28):0);
   int facing=-1;
   if(fortSquad_&&fortSquad_->room==node&&i<int(fortSquad_->units.size())){auto&u=fortSquad_->units[size_t(i)];x=u.x;facing=u.facing;if(u.pulse)v.pulses.push_back(*u.pulse);v.units.push_back({x,hp[size_t(i)],double(fort::GUARD_HP),u.glow,facing,spec->kind});}
   else v.units.push_back({x,hp[size_t(i)],double(fort::GUARD_HP),0,facing,spec->kind});
  }
  if(fortSquad_&&fortSquad_->room==node){v.bolts=fortSquad_->bolts;v.bursts=fortSquad_->bursts;}
 }
 auto lit=fortLoot_.find(node);if(lit!=fortLoot_.end())v.loot=lit->second;
 auto boxes=fort::fortChests(&def_,fortBody_);
 if(boxes){
  auto opened=fort::openedBoxes(fortRecord_,fortBodyId(),double(boxes->size()));
  for(auto&c:*boxes)if(c.room==node)v.chests.push_back({c.x,std::find(opened.begin(),opened.end(),c.ix)!=opened.end()});
 }
 return v;
}
} // namespace vy::yard
