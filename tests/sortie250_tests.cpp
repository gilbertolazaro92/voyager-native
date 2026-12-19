//250: el trayecto pagado del sorteo AC-01 vuela de verdad a través del
//pipeline de la escena/controlador — no hay artesano de marcos: el contacto se
//arma SOLO en el .55 del trayecto (señal flight_route.js), la alarma y la
//transformación avanzan por reloj nativo (ALERT_SECONDS/MORPH_SECONDS), el
//combate corre con dt=0.05 (los rayos/láser no teleportan entre colisiones),
//el reloj del trayecto se CONGELA mientras el asalto vive (suspended=true) y
//se reanuda al liquidar (settleLeg/beginBoarding vía acciones del controlador).
//
//Secuencia continua (una sola partida; cada pierna fija su serial). Cuerpos
//naturales y SIN peligro/fortaleza (P0L0/P3L0/P4/P4L0/P5L0); el origen fija
//las señales (seed 11) y se recomputan in-test.
//  A serial 1 (P4→P5L0, pacífico) → frames → el reloj avanza SIN suspensión
//     → CancelTransit (la ventana natural se conserva en P4)
//  B serial 2 (P4→P5L0, contacto) → frame .55 auto-arma (alert) → morph →
//     fly → combate REAL con láser → settlement por controlador con el
//     resultado real → CancelTransit (ventana en P4)
//  C serial 3 (P4→P3L0, contacto) → checkpoint en plena alarma → craft de
//     dotación a cero en el archivo → resume en alerta seca → BeginBoarding
//     PUBLISHED (abordaje en seco) → frames → settle "boarded" → CancelTransit
//  D serial 4 (P4→P4L0, pacífico) → frames → la pierna COMPLETA y arriba
//     (acceptArrival) — la ventana natural se mueve a P4L0
//  E serial 5 (P4L0→P5L0, contacto) → combate real → liquidación con el
//     resultado → la pierna se REANUDA hasta el arribo (acceptArrival) →
//     monotonía del serial
//(A..C cancelan el leg liquidado para conservar la ventana en P4; D/E
// aceptan la arribada. Señales (from, serial, to) de seed 11.)
//Escenario de retiro (retired en alarma en seco) cubierto por la lógica
//estática del canSettle (radio alert/hold) — ver ronda-249/247.
//
//Fixture: nativo 25 (sistema 11, P4 — origen calmado). AC-01 instalado EN EL
//ASTILLERO antes de la partida pagada (mismo fixture que la ronda-249).
#include "bench174_support.hpp"
#include "station88_support.hpp"
#include "../src/morph_sequence.hpp"
#include "../src/sortie_model.hpp"
#include "../src/journey_repository.hpp"
#include "../src/yard_transit.hpp"
#include <zlib.h>
namespace fs=std::filesystem;
using Phase250=expedition::Journey::Phase;
using Repo250=expedition::JourneyRepository;
using C250=expedition::JourneyController;
using A250=C250::Action;
using Ar250=expedition::JourneyArchive;
using J250=expedition::Journey;
static int ck250n_=0;
#define ck250(cond,msg) do{++ck250n_;if(!(cond))throw std::runtime_error(std::string("250: ")+msg);}while(0)

static std::string source250(){
 auto r=parsePrototype(doorstep(native(25)));auto p=planetForRecord(r);Player e;e.spawn(p.world);SaveMeta m;int bag[5]{};
 applyPrototype(r,p.world,e,bag,&m);m.inventory=Inventory{};m.cargoHold=Inventory{32};m.credits=200;
 auto&v=m.inventory->slots;v[0]={4,60,false};v[1]={2,25,false};v[2]={2,7,true};v[3]={6,24,false};v[4]={7,24,false};v[5]={12,10,false};v[6]={13,10,false};v[7]={12,9,true};v[8]={13,9,true};v[9]={4,9,true};
 m.cargoHold->slots[31]={2,50,false};for(int i=0;i<5;++i)bag[i]=m.inventory->count(bagItemIds[i]);return serializePrototype(p.world,e,bag,&m);
}
// Partida real: P4 → S0 → AC instalado en el astillero → partida pagada →
// reloj de travesía agotado (la nave sigue en vuelo, ventana natural abierta).
static std::unique_ptr<J250> journey250(){
 auto j=J250::open(source250());ck250(j->context(),"250 physical boarding");
 for(int n=0;n<1000&&!j->flight().ship().seated();++n)j->stepFlight(.025);
 ck250(j->primary(),"250 ignition");
 for(int n=0;n<2000&&!j->flight().orbit();++n)j->stepFlight(.025,0,-1);
 ck250(bool(j->flight().orbit()),"250 orbit");
 auto sys=catalog::makeSystem(j->flight().orbit()->systemSeed);
 j->beginTransit(sys.yard->id);j->stepTransit(1);j->stepTransit(1);
 ck250(j->acceptArrival(),"250 ordinary S0");
 Adapter88 a{*j};capture(a);
 enter(a,"M-01");
 ck250(j->shipyardPage(true),"250 AC tab");
 ck250(j->buyAlcaudon().empty(),"250 actual paid M-01 buy");
 int slot=-1;for(int i=0;i<16;++i)if(j->evaStock().slots[size_t(i)]&&j->evaStock().slots[size_t(i)].id==alcaudon::AC_ITEM)slot=i;
 ck250(slot>=0,"250 module slot located");
 enter(a,"D0");release(a);
 ck250(j->alcaudonReason(slot).empty(),"250 install permitted aboard at the yard");
 ck250(j->alcaudonChange(slot).changed,"250 yard cabin install publishes");
 ck250(j->acceptDeparture()&&j->beginReturn(),"250 settled paid Return");
 j->stepFlight(1);j->stepFlight(1);
 ck250(j->returning().arrived(),"250 outbound clock elapsed, ship still flying");
 ck250(bool(j->orbit()),"250 in natural-travel window");
 return j;
}
static int salvageCount250(const C250&c){
 const auto&j=c.journey();
 const int a=vy::ledger::salvageIndex(0),b=vy::ledger::salvageIndex(1),d=vy::ledger::salvageIndex(2);
 return j.evaStock().count(a)+j.holdStock().count(a)+j.evaStock().count(b)+j.holdStock().count(b)+j.evaStock().count(d)+j.holdStock().count(d);
}
static void arm250(C250&c){if(!c.view().armed)c.frame({c.view().generation,.025});}
static C250::Result cmd250(C250&c,A250 a,const std::string&id=""){arm250(c);C250::Command k;k.action=a;k.generation=c.view().generation;k.serial=c.view().lastCommand+1;k.id=id;return c.execute(k);}
static C250::Result fault250(C250&c,A250 a,const std::string&id,C250::Fault f){arm250(c);C250::Command k;k.action=a;k.id=id;k.generation=c.view().generation;k.serial=c.view().lastCommand+1;return c.execute(k,f);}
static std::string disk250(const fs::path&p){std::ifstream f(p,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
static void put250(const fs::path&p,const std::string&s){std::ofstream f(p,std::ios::binary);f<<s;ck250(bool(f),"250 fixture IO");}
static void durableCheckpoint250(C250&c){if(c.view().dirty){auto cp=c.checkpoint();ck250(cp.durable,"250 checkpoint durable");}}

namespace {
std::string rebuildEnvelope(const std::string&head,const std::string&body){
 return head+std::to_string(body.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size())))+"\n"+body;
}
web::Json* prop(web::Json&v,const char*key){
 if(v.type!=web::Json::Object)return nullptr;
 for(size_t i=0;i<v.keys.size();++i)if(v.keys[i]==web::u16(key))return &v.values[i];
 return nullptr;
}
// Dotación agotada + módulo sanado: láser/misiles a cero y casco/escudo a
// 100/50 en TODOS los objetos alcaudón (el gemelo re-estadiza desde ellos).
// El sanado garantiza el abordaje en seco sin depender del resultado del
// combate previo (independiente del orden A/B).
std::string craftBoardingAlcaudon(const std::string&raw){
 auto nl1=raw.find('\n'),nl2=raw.find('\n',nl1+1),nl3=raw.find('\n',nl2+1);
 std::string head=raw.substr(0,nl1+1),body=raw.substr(nl3+1);
 web::Parser parser{body};auto j=parser.parse();
 struct Walker{static void apply(web::Json&v){
   if(v.type==web::Json::String){std::string s=web::narrow(v.string);if(s.rfind("VY-",0)==0&&s.find("alcaudon")!=std::string::npos){try{v.string=web::u16(craftBoardingAlcaudon(s));}catch(...){}}}
   else if(v.type==web::Json::Object||v.type==web::Json::Array)for(auto&c:v.values)apply(c);}};
 Walker::apply(j);
 struct Zero{static void apply(web::Json&v){
   if(v.type==web::Json::Object){
     for(size_t i=0;i<v.keys.size();++i){
       if(v.keys[i]!=web::u16("alcaudon"))continue;
       auto&a=v.values[i];
       for(size_t k=0;k<a.keys.size();++k){
         if(a.keys[k]==web::u16("laser")||a.keys[k]==web::u16("missiles"))a.values[k].number=0;
         if(a.keys[k]==web::u16("hull"))a.values[k].number=100;
         if(a.keys[k]==web::u16("shield"))a.values[k].number=50;
       }
     }
     for(auto&c:v.values)apply(c);return;
   }
   if(v.type==web::Json::Array)for(auto&c:v.values)apply(c);}};
 Zero::apply(j);
 return rebuildEnvelope(head,web::stringify(j));
}
} // namespace

int main(){
 fs::path root;
 try{
  root=fs::temp_directory_path()/("sortie250-"+std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root/"store");
  const fs::path file=root/"store"/"journey.vyjourney";
  auto j=journey250();
  Repo250 repo((root/"store").string());auto born=repo.save(*j,"",Repo250::Fault::None);
  ck250(born.published,"250 fixture baseline published");
  {
   auto c=C250::resume((root/"store").string());
   ck250(c->journey().flightLog().serial==0,"250 fresh ledger recovered");
   ck250(c->journey().flightLog().lastPort=="G00","250 docked at G00");

   // ===== A: pacífico serial 1 (P4→P5L0) — los frames avanzan el leg SIN suspensión =====
   const double noiseA=vy::sortie::legNoise(11,1,"P4","P5L0");
   ck250(noiseA>=0.25,"250 fixture signal stays pacific (recomputed in-test)");
   auto go=cmd250(*c,A250::BeginTransit,"P5L0");
   ck250(go.published,"250 pacific transit publishes through the controller");
   ck250(c->journey().phase()==Phase250::Transit,"250 leg entered transit through the controller");
   ck250(c->journey().flightLog().serial==1,"250 serial consumed with the leg");
   arm250(*c);
   auto fa1=c->frame({c->view().generation,1.0});
   ck250(fa1.code==C250::Code::Applied,"250 pacific leg steps 1");
   ck250(c->journey().passage().elapsed>=1.0,"250 pacific leg advances its clock (no suspension without sortie)");
   ck250(c->journey().legAir()==nullptr,"250 pacific leg never armed");
   auto cancelA=cmd250(*c,A250::CancelTransit);
   ck250(cancelA.published,"250 pacific leg cancels cleanly through the controller (window stays at P4)");

   // ===== B: contacto serial 2 (P4→P5L0) — el .55 arma SOLO; combate real hasta el resultado =====
   const double noiseB=vy::sortie::legNoise(11,2,"P4","P5L0");
   ck250(noiseB<0.25,"250 fixture signal decides contact (recomputed in-test)");
   auto go2=cmd250(*c,A250::BeginTransit,"P5L0");
   ck250(go2.published&&c->journey().flightLog().serial==2,"250 contact leg publishes with serial 2");
   arm250(*c);
   auto fb1=c->frame({c->view().generation,1.0});
   ck250(fb1.code==C250::Code::Applied,"250 contact leg advances towards the .55 gate");
   ck250(c->journey().legAir()==nullptr,"250 contact not armed before the .55 signal");
   auto fb2=c->frame({c->view().generation,1.0});
   ck250(c->journey().legAir()!=nullptr,"250 the .55 arms the sortie AUTOMATICALLY (full-screen scene behavior)");
   ck250(c->journey().legAir()&&c->journey().legAir()->phase=="alert","250 sortie enters the alarm at the .55");
   const double frozenElapsed=c->journey().passage().elapsed;
   ck250(frozenElapsed>=0.9&&frozenElapsed<expedition::YardTransit::DURATION,"250 the leg froze at the contact point");
   auto fb3=c->frame({c->view().generation,1.0}); // alarma .9 s → morph
   ck250(c->journey().legAir()&&c->journey().legAir()->phase=="morph","250 alarm yields to the transform on the native clock");
   ck250(c->journey().passage().elapsed==frozenElapsed,"250 the clock of the leg stays frozen under fire");
   auto fb4=c->frame({c->view().generation,1.0}); // transform .9 s → fly
   ck250(c->journey().legAir()&&c->journey().legAir()->phase=="fly","250 transform yields to the attack flight");
   ck250(c->journey().passage().elapsed==frozenElapsed,"250 still frozen entering flight");
   const int laserBefore=c->journey().legAir()->stock?c->journey().legAir()->stock->laser:0;
   std::string resultB;int boltsSeen=0,guardB=0;
   while(guardB++<4000){
    c->frame({c->view().generation,.05,0,0,true,false}); // primary=LÁSER sostenido
    const auto*air=c->journey().legAir();
    if(!air){resultB="air-lost";break;}
    boltsSeen+=int(air->bolts.size());
    if(air->phase=="result"){resultB=air->result;break;}
   }
   ck250(resultB=="won"||resultB=="lost","250 the paid leg fight RESOLVES into a result (won|lost), never stalls");
   ck250(boltsSeen>0,"250 the attack actually threw bolts through the pipeline");
   const int laserAfter=c->journey().legAir()->stock?c->journey().legAir()->stock->laser:-1;
   ck250(laserAfter<laserBefore,"250 the shared AC stock feeds the trigger (laser dotation consumed)");
   ck250(c->journey().passage().elapsed==frozenElapsed,"250 the clock stays frozen through the whole fight");
   const int salvageBefore=salvageCount250(*c);
   auto settledB=cmd250(*c,A250::SettleLeg,resultB);
   ck250(settledB.published&&settledB.durable,"250 combat settlement publishes durably through the controller (outcome taken from the fight)");
   ck250(c->journey().legAir()==nullptr,"250 settlement releases the sortie");
   ck250(c->journey().legTicket()&&c->journey().legTicket()->settled==resultB,"250 settlement recorded on the leg with the fought outcome");
   auto cancelB=cmd250(*c,A250::CancelTransit);
   ck250(cancelB.published,"250 the settled leg cancels cleanly through the controller (window stays at P4)");
   ck250(c->journey().flightLog().serial==2,"250 serial preserved across fight, settle and cancel");
   if(resultB=="won"){
    ck250(salvageCount250(*c)==salvageBefore+9,"250 won salvage reaches the live inventory through the controller");
   }else{
    ck250(salvageCount250(*c)==salvageBefore,"250 a lost fight moves no salvage");
   }

   // ===== C: contacto serial 3 (P4→P3L0) — checkpoint en plena alarma; abordaje en seco =====
   const double noiseC=vy::sortie::legNoise(11,3,"P4","P3L0");
   ck250(noiseC<0.25,"250 fixture signal decides contact on the third leg (recomputed in-test)");
   auto go3=cmd250(*c,A250::BeginTransit,"P3L0");
   ck250(go3.published&&c->journey().flightLog().serial==3,"250 third transit publishes with serial 3");
   arm250(*c);
   c->frame({c->view().generation,1.0});
   c->frame({c->view().generation,1.0}); // .55 gate: armed in alert
   ck250(c->journey().legAir()&&c->journey().legAir()->phase=="alert","250 third leg armed in alert");
   durableCheckpoint250(*c);
   put250(file,craftBoardingAlcaudon(disk250(file))); // dotación a cero + casco/escudo sanados, fuera de banda
  }
  {
   auto c=C250::resume((root/"store").string());
   ck250(c->journey().legAir()&&c->journey().legAir()->stock&&c->journey().legAir()->stock->laser==0&&
         c->journey().legAir()->stock->missiles==0,"250 zeroed dotation survives save/load");
   ck250(c->journey().phase()==Phase250::Transit,"250 resumed paid leg stays in transit");
   auto boarding=cmd250(*c,A250::BeginBoarding);
   ck250(boarding.published&&boarding.durable,"250 dry-flight boarding publishes durably through the controller");
   ck250(c->journey().legAir()&&c->journey().legAir()->phase=="boarding","250 boarding phase adopted");
   const auto*board=c->journey().legBoard();
   ck250(board!=nullptr,"250 boarding receipt annotated in the leg");
   int totalHalves=0;
   for(const auto&kv:board->pack){totalHalves+=kv.second;ck250(vy::ledger::knownId(kv.first)&&kv.second>=1&&kv.second<=2048,"250 pack receipt carries known ids, bounded counts");}
   for(const auto&kv:board->hold){totalHalves+=kv.second;ck250(vy::ledger::knownId(kv.first)&&kv.second>=1&&kv.second<=2048,"250 hold receipt carries known ids, bounded counts");}
   ck250(totalHalves>0,"250 boarding split moves cargo (halved per stack, floor)");
   arm250(*c);
   for(int i=0;i<4;++i)c->frame({c->view().generation,1.0}); // ventana de abordaje 2.8 s
   auto settledC=cmd250(*c,A250::SettleLeg,"boarded");
   ck250(settledC.published&&settledC.durable,"250 boarded settlement publishes durably through the controller");
   ck250(c->journey().legAir()==nullptr,"250 boarded settlement releases the sortie");
   ck250(c->journey().legTicket()&&c->journey().legTicket()->settled=="boarded","250 boarded recorded on the leg");
   auto cancelC=cmd250(*c,A250::CancelTransit);
   ck250(cancelC.published,"250 the boarded leg cancels cleanly through the controller (window stays at P4)");
   ck250(c->journey().flightLog().serial==3,"250 serial preserved across boarding and cancel");

   // ===== D: pacífico serial 4 (P4→P4L0) — la pierna completa y ARRIBA =====
   const double noiseD=vy::sortie::legNoise(11,4,"P4","P4L0");
   ck250(noiseD>=0.25,"250 fixture signal stays pacific on the fourth leg (recomputed in-test)");
   auto go4=cmd250(*c,A250::BeginTransit,"P4L0");
   ck250(go4.published&&c->journey().flightLog().serial==4,"250 fourth leg publishes with serial 4");
   arm250(*c);
   for(int i=0;i<3;++i)c->frame({c->view().generation,1.0}); // 1.0 → 1.7 puertas
   ck250(c->journey().phase()==Phase250::Arrival,"250 the pacific leg completes into the arrival gate through the frame pipeline");
   auto arrived4=cmd250(*c,A250::AcceptArrival);
   ck250(arrived4.published,"250 arrival accepted through the controller");
   ck250(!c->journey().naturalPassage(),"250 the arrival consumes the paid leg");
   ck250(c->journey().flightLog().serial==4,"250 serial preserved across the pacific arrival");

   // ===== E: contacto serial 5 (P4L0→P5L0) — combate real, settlement y arribada =====
   const double noiseE=vy::sortie::legNoise(11,5,"P4L0","P5L0");
   ck250(noiseE<0.25,"250 fixture signal decides contact on the fifth leg (recomputed in-test)");
   auto go5=cmd250(*c,A250::BeginTransit,"P5L0");
   ck250(go5.published&&c->journey().flightLog().serial==5,"250 fifth leg publishes with serial 5");
   arm250(*c);
   c->frame({c->view().generation,1.0});
   c->frame({c->view().generation,1.0}); // .55 gate (auto-arm)
   ck250(c->journey().legAir()!=nullptr,"250 fifth leg armed automatically at the .55");
   c->frame({c->view().generation,1.0}); // alert → morph
   c->frame({c->view().generation,1.0}); // morph → fly
   std::string resultE;int guardE=0;
   while(guardE++<4000){
    c->frame({c->view().generation,.05,0,0,true,false});
    const auto*air=c->journey().legAir();
    if(!air){resultE="air-lost";break;}
    if(air->phase=="result"){resultE=air->result;break;}
   }
   ck250(resultE=="won"||resultE=="lost","250 fifth paid leg fight resolves");
   auto settledE=cmd250(*c,A250::SettleLeg,resultE);
   ck250(settledE.published,"250 fifth leg settles with the fought outcome");
   arm250(*c);
   c->frame({c->view().generation,1.0});
   ck250(c->journey().phase()==Phase250::Arrival,"250 the contact leg RESUMES after settlement and completes into the arrival gate");
   auto arrived5=cmd250(*c,A250::AcceptArrival);
   ck250(arrived5.published,"250 arrival accepted through the controller");
   ck250(!c->journey().naturalPassage(),"250 the arrival consumes the paid leg");
   ck250(c->journey().flightLog().serial==5,"250 serial book advances monotonically across the whole recorride");
  }
  fs::remove_all(root);
  std::cout<<"SORTIE250_CPU_PASS checks="<<ck250n_<<"\n";
  return 0;
 }catch(const std::exception&e){
  std::cerr<<"SORTIE250_CPU_FAIL "<<e.what()<<"\n";
  return 1;
 }
}
