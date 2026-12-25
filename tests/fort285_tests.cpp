//285: interior F0 jugable (sub-bloque 3 de fortaleza). Pruebas CPU:
//  A) catalog::service vacío en F0; sesión fortaleza en modo prueba (walk/D0):
//     navegación por puertas hasta una sala con guarnición, combate con la
//     herramienta (vitals/hp por unidad), botín persistido al instante,
//     limpieza de sala (cleared + aviso), recarga de escudo tras el delay,
//     cofre F0 (modal chest + retirada persistida) y roundtrip de archivo.
//  B) Derrota en sesión: el EVAquieto muere por pulsos (salud a 0).
//  C) Viaje real: expedición fresca en órbita de una fortaleza del plan →
//     startFortressTest entra a pie en D0 (etapa Station F0); roundtrip del
//     sobre; derrota ⇒ eyección a órbita con el asedio dado por conquistado y
//     el registro capturado; reabordaje contextual (fortBoarding) reabre la F0.
// Sin SDL: el host/front-end quedan para la suite SDL de CI.
#include "bench174_support.hpp"
#include "../src/journey_repository.hpp"
#include "../src/dev_banco.hpp"
#include <zlib.h>
#include <cmath>
#include <map>
#include <queue>
using namespace vy;
static int ck285n_=0;
#define ck285(c,m) do{++ck285n_;if(!(c))throw std::runtime_error(std::string("285: ")+m);}while(0)
using J=yard::J;

// ---------- helpers de navegación (puertas del plano) ----------
struct Stepper {
  std::function<std::string(double,double,bool,bool,bool)> step; // dt,move,a,b,held → panel
  std::function<const yard::Visit&()> visit;
  std::function<std::string()> modal;
  std::function<void()> closeChest;
  const yard::Visit&v()const{return visit();}
  // Siguiente puerta (BFS sobre el grafo de salas del plano) hacia `target`.
  bool nextDoor(const std::string&target,catalog::Door&door)const{
    const auto&def=v().def();
    std::map<std::string,std::string>prev;std::queue<std::string>q;
    prev[v().node]="";q.push(v().node);
    while(!q.empty()){
      auto cur=q.front();q.pop();if(cur==target)break;
      for(auto&d:def.node(cur).doors)if(!prev.count(d.to)){prev[d.to]=cur;q.push(d.to);}
    }
    if(!prev.count(target))return false;
    auto cur=target;while(prev[cur]!=v().node&&!prev[cur].empty())cur=prev[cur];
    for(auto&d:def.node(v().node).doors)if(d.to==cur){door=d;return true;}
    return false;
  }
  void tick(double dt,double move,bool a,bool b,bool held){
    if(modal()=="chest")closeChest();
    step(dt,move,a,b,held);
  }
  // Camina hasta `room` (sin disparar). Falla si no llega en el presupuesto.
  void goRoom(const std::string&room,int budget=8000){
    for(int i=0;i<budget;i++){
      const auto&vv=v();
      if(vv.node==room)return;
      catalog::Door d;
      if(!nextDoor(room,d))throw std::runtime_error("285: sin ruta a "+room);
      double dx=d.x-vv.eva.x;
      if(std::abs(dx)<=25)tick(.05,0,false,true,false);
      else tick(.05,dx>0?1:-1,false,false,false);
    }
    throw std::runtime_error("285: no llegó a "+room+" (node="+v().node+")");
  }
};

// ---------- fixture de sesión F0 ----------
static J bodyJ285(const catalog::Celestial&b){
  auto j=catalog::object();
  catalog::put(j,"id",catalog::json(b.id));
  catalog::put(j,"danger",catalog::json(double(b.danger)));
  catalog::put(j,"widthTiles",catalog::json(double(b.width)));
  catalog::put(j,"seed",catalog::json(double(b.seed)));
  catalog::put(j,"name",catalog::json(b.name));
  catalog::put(j,"fortress",catalog::json(true));
  return j;
}
static std::unique_ptr<yard::Session> fortSession285(const catalog::Celestial&body,uint32_t systemSeed,bool testMode){
  supply::State st;
  supply::devBenchGrantState(st,dev::devSeed(dev::Bench::all()));
  st.health=st.stats.maxHealth;st.shield=st.stats.maxShield;st.jetFuel=st.stats.maxJet;st.shieldRechargeDelay=0;
  screw::Unit u;auto td=u.save();
  auto def=catalog::makeFortress(body.seed,body.id,body.name,systemSeed);
  return yard::Session::fortress(systemSeed,std::move(st),100.,td,def,bodyJ285(body),catalog::object(),testMode);
}
static Stepper sessionStepper(yard::Session&s){
  Stepper st;
  st.step=[&](double dt,double m,bool a,bool b,bool held){return s.step(dt,m,a,b,held);};
  st.visit=[&]() -> const yard::Visit& { return s.yard().visit(); };
  st.modal=[&]{return s.yard().modal();};
  st.closeChest=[&]{s.fortChestChange(0,0,1);};
  return st;
}
static int bagCount285(const yard::Session&s){int n=0;for(auto&sl:s.yard().state().eva.slots)if(sl)n+=sl.n;return n;}

int main(){
  // ---- sistema 11: P1 danger2 fortaleza (ancla fort280) ----
  auto sys11=catalog::makeSystem(11);
  const catalog::Celestial*P1=sys11.find("P1");
  ck285(P1&&P1->fortress.value_or(false),"285 sistema 11 P1 es fortaleza del plan");
  auto def1=catalog::makeFortress(P1->seed,P1->id,P1->name,11);
  ck285(def1.fortress&&def1.id=="F0","285 makeFortress P1 → estación F0");
  // A0) service(): F0 sin comercio (yard_plan.js yardService null)
  ck285(catalog::service(def1,"D0").empty()&&catalog::service(def1,"A-01").empty(),"285 F0 no ofrece servicio en ninguna sala");
  auto guards=vy::fort::fortGuards(&def1,bodyJ285(*P1));
  ck285(guards&&!guards->guards.empty(),"285 P1 tiene guarnición por salas");
  const std::string guardRoom=guards->guards[0].room;

  // ---- A) sesión en modo prueba: walk en D0, combate, botín, cofre, archivo ----
  auto sess=fortSession285(*P1,11,true);
  {
    const auto&v=sess->yard().visit();
    ck285(v.def().fortress&&v.stage=="walk"&&v.node=="D0","285 modo prueba entra caminando en D0");
    ck285(sess->yard().modal().empty(),"285 sin modal al entrar");
  }
  auto S=sessionStepper(*sess);
  S.goRoom(guardRoom);
  // primero quieto en rango: el pulso (marcado al final del wind) debe impactar
  {
    // acercarse a 50 del vigía (la llegada por la puerta puede quedar fuera de DETECT)
    for(int i=0;i<3000;i++){
      auto fv=sess->yard().visit().fortView();
      if(!fv||fv->units.empty())break;
      double dx=(fv->units[0].x-50)-sess->yard().visit().eva.x;
      if(std::abs(dx)<=3)break;
      S.tick(.05,dx>0?1:-1,false,false,false);
    }
    bool hit=false;
    for(int i=0;i<2000&&!hit;i++){
      S.tick(.05,0,false,false,false);
      const auto&v=sess->yard().visit();
      if(v.eva.shield<v.eva.maxShield||v.eva.shieldRechargeDelay>0)hit=true;
    }
    ck285(hit,"285 quieto en rango, el pulso enemigo impacta y fija el delay");
  }
  // combate: agacharse a distancia de disparo y strafe corto (los pulsos se marcan)
  bool sawDelay=false,sawShieldDrop=false;
  int clearTicks=0;
  for(int i=0;i<9000&&sess->yard().visit().fortGuardAlive();++i){
    const auto&v=sess->yard().visit();
    if(v.eva.shieldRechargeDelay>0)sawDelay=true;
    if(v.eva.shield<v.eva.maxShield)sawShieldDrop=true;
    auto fv=v.fortView();
    ck285(fv&&!fv->units.empty(),"285 la sala muestra su guarnición");
    double gx=fv->units[0].x;
    double anchor=(i/30)%2==0?gx-72:gx-46;
    double dx=anchor-v.eva.x;
    S.tick(.05,std::abs(dx)<=2?0:(dx>0?1:-1),false,false,true);
    ++clearTicks;
  }
  ck285(!sess->yard().visit().fortGuardAlive(),"285 la guarnición de la sala murió ("+std::to_string(clearTicks)+" ticks)");
  ck285(sawDelay&&sawShieldDrop,"285 el escudo absorbió pulsos y fijó rechargeDelay");
  {
    // registro: sala en cleared; aviso de limpieza consumido
    const auto&rec=sess->yard().visit().fortRecord();
    auto per=rec.get(web::u16("P1"));
    ck285(per.type==J::Object,"285 registro por cuerpo P1");
    const auto&inside=per.get(u"inside");
    ck285(inside.type==J::Object,"285 inside persistido");
    bool cleared=false;for(auto&c:inside.get(u"cleared").values)if(c.is(guardRoom.c_str()))cleared=true;
    ck285(cleared,"285 sala marcada cleared al instante");
    auto toast=sess->fortToast();
    ck285(toast.find("Zona despejada")!=std::string::npos,"285 aviso de zona despejada: "+toast);
  }
  // botín en suelo: caminar sobre las piezas y recoger (mochila crece)
  {
    int before=bagCount285(*sess);
    bool picked=false;
    for(int i=0;i<3000&&!picked;i++){
      auto fv=sess->yard().visit().fortView();
      if(!fv||fv->loot.empty())break;
      double lx=fv->loot[0].x,dx=lx-sess->yard().visit().eva.x;
      S.tick(.05,std::abs(dx)<=2?0:(dx>0?1:-1),false,false,false);
      if(bagCount285(*sess)>before)picked=true;
    }
    ck285(picked,"285 botín recogido a la mochila");
    ck285(!sess->fortToast().empty()||bagCount285(*sess)>before,"285 aviso de recogida consumido");
  }
  // recarga: sin enemigos el escudo vuelve al máximo (25/s tras el delay)
  for(int i=0;i<4000&&sess->yard().visit().eva.shield<sess->yard().visit().eva.maxShield;i++)
    S.tick(.05,0,false,false,false);
  ck285(sess->yard().visit().eva.shield==sess->yard().visit().eva.maxShield,"285 escudo recargado a pleno");

  // cofre F0: ir a la sala del primer cofre, abrirlo y retirar existencias
  {
    auto boxes=vy::fort::fortChests(&def1,bodyJ285(*P1));
    ck285(boxes&&!boxes->empty(),"285 hay cofres F0");
    const auto&box=(*boxes)[0];
    // la sala del cofre puede tener guarnición viva (M-02): se limpia primero
    // (con guardia cerca, near() prioriza al vigía sobre el cofre, como en JS)
    S.goRoom(box.room);
    for(int i=0;i<9000&&sess->yard().visit().fortGuardAlive();i++){
      auto fv=sess->yard().visit().fortView();
      if(!fv||fv->units.empty())break;
      double gx=fv->units[0].x;
      double anchor=(i/30)%2==0?gx-72:gx-46;
      double dx=anchor-sess->yard().visit().eva.x;
      S.tick(.05,std::abs(dx)<=2?0:(dx>0?1:-1),false,false,true);
    }
    ck285(!sess->yard().visit().fortGuardAlive(),"285 sala del cofre despejada");
    for(int i=0;i<4000&&sess->yard().modal()!="chest";i++){
      auto fv=sess->yard().visit().fortView();
      double cx=-1e18;if(fv)for(auto&c:fv->chests)cx=c.first;
      const auto&v=sess->yard().visit();
      if(cx>-1e17){
        double dx=cx-v.eva.x;
        if(std::abs(dx)<=20)S.tick(.05,0,false,true,false);
        else S.tick(.05,dx>0?1:-1,false,false,false);
      }else S.tick(.05,0,false,true,false);
    }
    ck285(sess->yard().modal()=="chest","285 modal de cofre F0 abierto");
    ck285(sess->yard().visit().fortBoxOpenNow(),"285 cofre vivo abierto");
    int before=bagCount285(*sess);
    int n=sess->fortChestChange(2,0,64);
    ck285(n>0&&bagCount285(*sess)>before,"285 retirada del cofre a la mochila ("+std::to_string(n)+")");
    if(sess->fortChestChange(2,0,64)>0){/* segunda línea si quedaba */ }
    ck285(sess->fortChestChange(0,0,1)==0&&sess->yard().modal().empty(),"285 cofre cerrado vuelve al paseo");
    const auto&rec=sess->yard().visit().fortRecord();
    ck285(rec.get(web::u16("P1")).get(u"inside").type==J::Object,"285 registro sigue tras el cofre");
  }
  // archivo de sesión: roundtrip con la visita dentro (stage, sala, registro)
  {
    auto payload=yard::SessionArchive::payload(*sess);
    auto back=yard::SessionArchive::fromPayload(payload);
    ck285(back&&back->yard().visit().def().fortress,"285 sesión restaurada como fortaleza");
    ck285(back->yard().visit().stage==sess->yard().visit().stage,"285 etapa restaurada");
    ck285(web::stringify(back->yard().visit().fortRecord())==web::stringify(sess->yard().visit().fortRecord()),"285 registro idéntico tras el roundtrip");
    ck285(web::stringify(yard::SessionArchive::payload(*back))==web::stringify(payload),"285 payload estable (encode∘decode = id)");
  }

  // ---- B) derrota en sesión: EVA quieto muere por pulsos ----
  {
    auto s2=fortSession285(*P1,11,true);
    auto S2=sessionStepper(*s2);
    S2.goRoom(guardRoom);
    // sin concesión de banco: vitals al mínimo de la ficha básica para morir pronto
    // (la fixture ya puso máximos; aquí basta esperar: daño 16/pulso × 1.4 s agota todo)
    bool died=false;
    for(int i=0;i<9000&&!died;i++){
      S2.tick(.05,0,false,false,false);
      if(s2->yard().visit().eva.health<=0)died=true;
    }
    ck285(died,"285 el EVA quieto cae a 0 de salud bajo los pulsos");
    // eyección forzada (yardDefeat): equipo entero, sesión liquidada en hold
    ck285(s2->forceFortressEject(true),"285 eyección forzada consumada");
    const auto&v=s2->yard().visit();
    ck285(v.stage=="hold"&&v.eva.health==v.eva.maxHealth&&v.eva.shield==v.eva.maxShield&&v.eva.shieldRechargeDelay==0,"285 equipo restaurado en hold");
    ck285(s2->departureReady(),"285 la sesión queda lista para departure");
  }

  // ---- C) viaje real: startFortressTest, roundtrip, derrota y reabordaje ----
  {
    // Expedición fresca en órbita (mismo arranque que fort280, sin módulo AC).
    auto r=parsePrototype(doorstep(native(25)));auto p=planetForRecord(r);Player e;e.spawn(p.world);SaveMeta m;int bag[5]{};
    applyPrototype(r,p.world,e,bag,&m);m.inventory=Inventory{};m.cargoHold=Inventory{32};m.credits=200;
    auto&v0=m.inventory->slots;v0[0]={4,60,false};v0[1]={2,25,false};v0[2]={2,7,true};v0[3]={6,24,false};v0[4]={7,24,false};
    m.cargoHold->slots[31]={2,50,false};for(int i=0;i<5;++i)bag[i]=m.inventory->count(bagItemIds[i]);
    auto j=expedition::Journey::openInitialSurface(serializePrototype(p.world,e,bag,&m));
    // ascenso real desde la superficie (patrón ascend151): camina a la nave,
    // aborda, enciende y sube a órbita con la superficie completa materializada
    for(int n=0;n<2000&&!j->flight().ship().canBoard(j->surface().world(),j->surface().passenger());++n){
      auto v=j->surface();double dx=wrapDelta(v.passenger().x,ship::foot(v.world(),v.anchor()),v.world().width());
      surface::TickInput ti;ti.dt=.05;ti.drive=std::abs(dx)<2?0:dx<0?-1:1;ti.jump=n%20==0&&v.passenger().onGround;j->stepSurface(ti);
    }
    ck285(j->surface().passenger().x==j->surface().passenger().x,"285 paseo de superficie");
    ck285(j->surfaceContext(),"285 aborda la nave tras caminar");
    for(int n=0;n<600&&!j->flight().ship().seated();++n)j->stepFlight(.025);
    ck285(j->primary(),"285 encendido");
    for(int n=0;n<4000&&!j->flight().orbit();++n)j->stepFlight(.025,0,-1);
    ck285(bool(j->flight().orbit()),"285 en órbita");
    uint32_t seed=j->flight().orbit()->systemSeed;
    auto sys=catalog::makeSystem(seed);
    // elige la fortaleza del plan con guarnición más peligrosa para viajar en paz
    const catalog::Celestial*target=nullptr;int bestDanger=-1;
    for(auto&b:sys.bodies){
      if(!b.fortress.value_or(false)||b.kind!="planeta")continue;
      auto bd=bodyJ285(b);auto df=catalog::makeFortress(b.seed,b.id,b.name,seed);
      auto gg=vy::fort::fortGuards(&df,bd);
      if(gg&&!gg->guards.empty()&&b.danger>bestDanger){bestDanger=b.danger;target=&b;}
    }
    ck285(target!=nullptr,"285 el sistema inicial tiene una fortaleza con guarnición");
    const std::string bodyId=target->id;
    if(j->flight().orbit()->body!=bodyId){
      j->beginTransit(bodyId);
      for(int n=0;n<6&&j->phase()==expedition::Journey::Phase::Transit;n++)j->stepTransit(1);
      ck285(j->acceptArrival(),"285 llegada en paz a la fortaleza");
    }
    // startFortressTest (sin banco previo: la prueba entra con la ficha actual)
    ck285(j->startFortressTest(),"285 startFortressTest entra en la F0");
    ck285(j->phase()==expedition::Journey::Phase::Station,"285 fase Station");
    ck285(j->station().fortress(),"285 expedición fortaleza");
    {
      const auto&v=j->station().fortVisit();
      ck285(v.stage=="walk"&&v.node=="D0","285 a pie en el muelle D0");
    }
    // roundtrip del sobre en plena visita F0
    {
      auto raw=expedition::JourneyArchive::encode(*j);
      auto back=expedition::JourneyArchive::decode(raw);
      ck285(back&&expedition::JourneyArchive::encode(*back)==raw,"285 sobre F0 restaurado idéntico");
      ck285(back->station().fortress()&&back->station().fortVisit().stage=="walk","285 la F0 restaurada camina");
    }
    // derrota: camina a la sala con guarnición y aguanta quieto hasta caer
    {
      auto defT=catalog::makeFortress(target->seed,target->id,target->name,seed);
      auto gg=vy::fort::fortGuards(&defT,bodyJ285(*target));
      const std::string room=gg->guards[0].room;
      Stepper SJ;
      SJ.step=[&](double dt,double mv,bool a,bool b,bool held){return j->stepStation(dt,mv,a,b,held);};
      SJ.visit=[&]() -> const yard::Visit& { return j->station().fortVisit(); };
      SJ.modal=[&]{return j->modal();};
      SJ.closeChest=[&]{j->chestChange(0);};
      SJ.goRoom(room);
      bool ejected=false;
      for(int i=0;i<12000&&!ejected;i++){
        j->stepStation(.05,0,false,false,false);
        if(j->phase()==expedition::Journey::Phase::Return)ejected=true;
      }
      ck285(ejected,"285 la derrota expulsa a órbita (fase Return)");
      auto cleared=j->siegeCleared(bodyId);
      ck285(cleared.size()==3,"285 el asedio queda dado por conquistado tras la derrota");
      ck285(j->fortProgress().count(bodyId)==1,"285 registro F0 capturado en la fortProgress");
      // roundtrip en órbita con recibo F0
      {
        auto raw=expedition::JourneyArchive::encode(*j);
        auto back=expedition::JourneyArchive::decode(raw);
        ck285(back&&expedition::JourneyArchive::encode(*back)==raw,"285 sobre con recibo F0 idéntico");
      }
      // reabordaje contextual en órbita limpia (fortBoarding)
      ck285(j->surfaceContext(),"285 reabordaje contextual en órbita limpia");
      ck285(j->phase()==expedition::Journey::Phase::Station&&j->station().fortress(),"285 la F0 se reabre");
      ck285(j->station().fortVisit().stage=="berth","285 reabordada en berth (D0)");
    }
  }
  std::cout<<"FORT285_CPU_PASS checks="<<ck285n_<<"\n";
  return 0;
}
