//249: el recorrido del trayecto pagado del sorteo a través del CONTROLADOR
//(AlcaudonContact / SettleLeg / BeginBoarding), con checkpoint real ligado al
//repositorio y la clase de fault injection del controlador. Los crafts offline
//(frame de victoria, dotación agotada) se aplican al archivo y SITÚÁN un
//controlador recién reanudado desde disco, como cualquier editor externo
//legítimo del formato; el owner anterior del controlador se descarta.
//
//Secuencia continua (una sola partida; cada pierna fija el serial):
//   A serial 1 (P5L0, pacífico) → contacto REFUSED → liquidación REFUSED → cancelar
//   B serial 2 (P5L0, contacto) → contacto APPLIED → settle con BeforeRename inyectado
//       → owner bloqueado, disco byte-idéntico → recover(DiscardLocal) → settle PUBLISHED
//   C serial 3 (P0L0, contacto) → victoria artesanal → settle PUBLISHED → la
//       chatarra (+9) aterriza tras acceptArrival por el controlador
//   D serial 4 (P0L0→P4L0, contacto) → dotación agotada → BeginBoarding PUBLISHED
//       con recibo {pack, hold}
//   E monotonía del serial a lo largo del recorrido
//
//Fixture: nativo 25 (sistema 11, P4 — origen calmado). AC-01 instalado EN EL
//ASTILLERO antes de la partida pagada (mismo fixture que la ronda-248).
#include "bench174_support.hpp"
#include "station88_support.hpp"
#include "../src/morph_sequence.hpp"
#include "../src/sortie_model.hpp"
#include "../src/journey_repository.hpp"
#include <zlib.h>
namespace fs=std::filesystem;
using Phase249=expedition::Journey::Phase;
using Repo249=expedition::JourneyRepository;
using C249=expedition::JourneyController;
using A249=C249::Action;
using Ar249=expedition::JourneyArchive;
using J249=expedition::Journey;
static int ck249n_=0;
#define ck249(cond,msg) do{++ck249n_;if(!(cond))throw std::runtime_error(std::string("249: ")+msg);}while(0)

static std::string source249(){
 auto r=parsePrototype(doorstep(native(25)));auto p=planetForRecord(r);Player e;e.spawn(p.world);SaveMeta m;int bag[5]{};
 applyPrototype(r,p.world,e,bag,&m);m.inventory=Inventory{};m.cargoHold=Inventory{32};m.credits=200;
 auto&v=m.inventory->slots;v[0]={4,60,false};v[1]={2,25,false};v[2]={2,7,true};v[3]={6,24,false};v[4]={7,24,false};v[5]={12,10,false};v[6]={13,10,false};v[7]={12,9,true};v[8]={13,9,true};v[9]={4,9,true};
 m.cargoHold->slots[31]={2,50,false};for(int i=0;i<5;++i)bag[i]=m.inventory->count(bagItemIds[i]);return serializePrototype(p.world,e,bag,&m);
}
// Partida real: P4 → S0 → AC instalado en el astillero → partida pagada →
// reloj de travesía agotado (la nave sigue en vuelo, ventana natural abierta).
static std::unique_ptr<J249> journey249(){
 auto j=J249::open(source249());ck249(j->context(),"249 physical boarding");
 for(int n=0;n<1000&&!j->flight().ship().seated();++n)j->stepFlight(.025);
 ck249(j->primary(),"249 ignition");
 for(int n=0;n<2000&&!j->flight().orbit();++n)j->stepFlight(.025,0,-1);
 ck249(bool(j->flight().orbit()),"249 orbit");
 auto sys=catalog::makeSystem(j->flight().orbit()->systemSeed);
 j->beginTransit(sys.yard->id);j->stepTransit(1);j->stepTransit(1);
 ck249(j->acceptArrival(),"249 ordinary S0");
 Adapter88 a{*j};capture(a);
 enter(a,"M-01");
 ck249(j->shipyardPage(true),"249 AC tab");
 ck249(j->buyAlcaudon().empty(),"249 actual paid M-01 buy");
 int slot=-1;for(int i=0;i<16;++i)if(j->evaStock().slots[size_t(i)]&&j->evaStock().slots[size_t(i)].id==alcaudon::AC_ITEM)slot=i;
 ck249(slot>=0,"249 module slot located");
 enter(a,"D0");release(a);
 ck249(j->alcaudonReason(slot).empty(),"249 install permitted aboard at the yard");
 ck249(j->alcaudonChange(slot).changed,"249 yard cabin install publishes");
 ck249(j->acceptDeparture()&&j->beginReturn(),"249 settled paid Return");
 j->stepFlight(1);j->stepFlight(1);
 ck249(j->returning().arrived(),"249 outbound clock elapsed, ship still flying");
 ck249(bool(j->orbit()),"249 in natural-travel window");
 return j;
}
static int salvageCount249(const C249&c){
 const auto&j=c.journey();
 const int a=vy::ledger::salvageIndex(0),b=vy::ledger::salvageIndex(1),d=vy::ledger::salvageIndex(2);
 return j.evaStock().count(a)+j.holdStock().count(a)+j.evaStock().count(b)+j.holdStock().count(b)+j.evaStock().count(d)+j.holdStock().count(d);
}
static void arm249(C249&c){if(!c.view().armed)c.frame({c.view().generation,.025});}
static C249::Result cmd249(C249&c,A249 a,const std::string&id=""){arm249(c);C249::Command k;k.action=a;k.generation=c.view().generation;k.serial=c.view().lastCommand+1;k.id=id;return c.execute(k);}
static C249::Result fault249(C249&c,A249 a,const std::string&id,C249::Fault f){arm249(c);C249::Command k;k.action=a;k.id=id;k.generation=c.view().generation;k.serial=c.view().lastCommand+1;return c.execute(k,f);}
static std::string disk249(const fs::path&p){std::ifstream f(p,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
static void put249(const fs::path&p,const std::string&s){std::ofstream f(p,std::ios::binary);f<<s;ck249(bool(f),"249 fixture IO");}
static void durableCheckpoint249(C249&c){if(c.view().dirty){auto cp=c.checkpoint();ck249(cp.durable,"249 checkpoint durable");}}

namespace {
std::string rebuildEnvelope(const std::string&head,const std::string&body){
 return head+std::to_string(body.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size())))+"\n"+body;
}
web::Json* prop(web::Json&v,const char*key){
 if(v.type!=web::Json::Object)return nullptr;
 for(size_t i=0;i<v.keys.size();++i)if(v.keys[i]==web::u16(key))return &v.values[i];
 return nullptr;
}
// Frame artesanal de victoria (fase result, down==metalKills==issued==3) sobre
// el air armado; el lector recomputa result=won (casco intacto, down>=meta).
bool craftAir(web::Json&leg){
 web::Json*air=prop(leg,"air");if(!air)return false;
 auto setNum=[&](const char*k,double v){air->put(web::u16(k),catalog::json(v));};
 air->put(web::u16("phase"),catalog::json("result"));
 air->put(web::u16("result"),catalog::json("won"));
 setNum("issued",3);setNum("down",3);setNum("metalKills",3);setNum("age",2.0);setNum("clock",5.0);
 return true;
}
std::string craftVictoryRaw(const std::string&raw){
 auto nl1=raw.find('\n'),nl2=raw.find('\n',nl1+1),nl3=raw.find('\n',nl2+1);
 std::string head=raw.substr(0,nl1+1),body=raw.substr(nl3+1);
 web::Parser parser{body};auto j=parser.parse();
 bool ok=false;
 if(web::Json*st=prop(j,"state")){
   if(web::Json*leg=prop(*st,"leg"))ok=craftAir(*leg);
   else if(web::Json*local=prop(*st,"local"))if(local->type==web::Json::String){
     std::string s=web::narrow(local->string);
     try{local->string=web::u16(craftVictoryRaw(s));ok=true;}catch(...){ok=false;}
   }
 }
 if(!ok)throw std::runtime_error("249 crafted victory needs an air frame");
 return rebuildEnvelope(head,web::stringify(j));
}
// Dotación agotada: láser/misiles a cero en los objetos alcaudón del archivo
// (el bastimento re-estadiza desde ellos al cargar).
std::string zeroAlcaudon(const std::string&raw){
 auto nl1=raw.find('\n'),nl2=raw.find('\n',nl1+1),nl3=raw.find('\n',nl2+1);
 std::string head=raw.substr(0,nl1+1),body=raw.substr(nl3+1);
 web::Parser parser{body};auto j=parser.parse();
 struct Walker{static void apply(web::Json&v){
   if(v.type==web::Json::String){std::string s=web::narrow(v.string);if(s.rfind("VY-",0)==0&&s.find("alcaudon")!=std::string::npos){try{v.string=web::u16(zeroAlcaudon(s));}catch(...){}}}
   else if(v.type==web::Json::Object||v.type==web::Json::Array)for(auto&c:v.values)apply(c);}};
 Walker::apply(j);
 struct Zero{static void apply(web::Json&v){
   if(v.type==web::Json::Object){
     for(size_t i=0;i<v.keys.size();++i){
       if(v.keys[i]!=web::u16("alcaudon"))continue;
       auto&a=v.values[i];
       for(size_t k=0;k<a.keys.size();++k)
         if(a.keys[k]==web::u16("laser")||a.keys[k]==web::u16("missiles"))a.values[k].number=0;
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
  root=fs::temp_directory_path()/("sortie249-"+std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root/"store");
  const fs::path file=root/"store"/"journey.vyjourney";
  auto j=journey249();
  Repo249 repo((root/"store").string());auto born=repo.save(*j,"",Repo249::Fault::None);
  ck249(born.published,"249 fixture baseline published");
  {
   auto c=C249::resume((root/"store").string());
   ck249(c->journey().flightLog().serial==0,"249 fresh ledger recovered");
   ck249(c->journey().flightLog().lastPort=="G00","249 docked at G00");

   // ===== A: pacífico serial 1 — contacto/liquidación no admitidos =====
   const double noiseA=vy::sortie::legNoise(11,1,"P4","P5L0");
   ck249(noiseA>=0.25,"249 fixture signal stays pacific (recomputed in-test)");
   auto go=cmd249(*c,A249::BeginTransit,"P5L0");
   ck249(go.published,"249 pacific transit publishes through the controller");
   ck249(c->journey().phase()==Phase249::Transit,"249 leg entered transit through the controller");
   ck249(c->journey().flightLog().serial==1,"249 serial consumed with the leg");
   auto contact=cmd249(*c,A249::AlcaudonContact);
   ck249(contact.code==C249::Code::Refused,"249 pacific leg refuses the contact");
   ck249(c->journey().legAir()==nullptr,"249 pacific leg stays unarmed");
   auto settle=cmd249(*c,A249::SettleLeg,"retired");
   ck249(settle.code==C249::Code::Refused,"249 settlement without an armed sortie refuses");
   auto cancel=cmd249(*c,A249::CancelTransit);
   ck249(cancel.published,"249 pacific transit cancels cleanly through the controller");
   ck249(c->journey().flightLog().serial==1,"249 cancelling does not refund the serial");

   // ===== B: contacto serial 2 — rollback íntegro y recuperación explícita =====
   const double noiseB=vy::sortie::legNoise(11,2,"P4","P5L0");
   ck249(noiseB<0.25,"249 fixture signal decides contact (recomputed in-test)");
   auto go2=cmd249(*c,A249::BeginTransit,"P5L0");
   ck249(go2.published&&c->journey().flightLog().serial==2,"249 contact leg publishes with serial 2");
   const int salvageBefore=salvageCount249(*c);
   auto armed=cmd249(*c,A249::AlcaudonContact);
   ck249(armed.code==C249::Code::Applied&&c->journey().legAir()!=nullptr,"249 controller arms the contact sortie");
   durableCheckpoint249(*c);
   const std::string armedBytes=disk249(file);
   bool threw=false;
   try{ fault249(*c,A249::SettleLeg,"retired",C249::Fault::BeforeRename); }catch(const std::exception&){ threw=true; }
   ck249(threw,"249 injected settlement fault propagates out of execute()");
   ck249(c->view().blocked,"249 injected settlement fault blocks the controller pending storage recovery");
   ck249(disk249(file)==armedBytes,"249 failed settlement leaves the disk byte-identical");
   ck249(c->journey().legAir()!=nullptr&&c->journey().flightLog().serial==2,"249 failed settlement keeps the leg armed in memory");
   ck249(salvageCount249(*c)==salvageBefore,"249 failed settlement moves no salvage");
   ck249(cmd249(*c,A249::SettleLeg,"retired").code==C249::Code::Refused,"249 blocked controller refuses further settlements");
   ck249(c->recover(C249::Recovery::KeepLocal).code==C249::Code::Refused,"249 keeping local state cannot bypass the storage block");
   ck249(c->recover(C249::Recovery::DiscardLocal).code==C249::Code::Reloaded,"249 explicit discard reloads the last durable leg");
   auto armedAgain=cmd249(*c,A249::AlcaudonContact);
   ck249(armedAgain.code==C249::Code::NoEffect,"249 reloaded armed leg does not double-arm");
   auto retired=cmd249(*c,A249::SettleLeg,"retired");
   ck249(retired.published&&retired.durable,"249 retired settlement publishes durably through the controller");
   ck249(c->journey().legAir()==nullptr&&c->journey().flightLog().serial==2,"249 retired recorded; serial preserved; air released");
   ck249(!c->view().dirty,"249 controller confirms the settlement durable (dirty cleared)");
   ck249(salvageCount249(*c)==salvageBefore,"249 retirement moves no salvage");
   auto cancel2=cmd249(*c,A249::CancelTransit);
   ck249(cancel2.published,"249 retired leg cancels cleanly through the controller");

   // ===== C: victoria artesanal serial 3 — la chatarra llega al inventario =====
   const double noiseC=vy::sortie::legNoise(11,3,"P4","P0L0");
  ck249(noiseC<0.25,"249 fixture signal decides contact on the third leg");
   auto go3=cmd249(*c,A249::BeginTransit,"P0L0");
   ck249(go3.published&&c->journey().flightLog().serial==3,"249 third transit publishes with serial 3");
   auto armedC=cmd249(*c,A249::AlcaudonContact);
   ck249(armedC.code==C249::Code::Applied,"249 third leg armed through the controller");
   durableCheckpoint249(*c);
   put249(file,craftVictoryRaw(disk249(file))); // marco result=won artesanal, fuera de banda
  }
  {
   auto c=C249::resume((root/"store").string());
   ck249(c->journey().legAir()&&c->journey().legAir()->phase=="result"&&c->journey().legAir()->result=="won",
         "249 crafted result frame reloads armed");
   const int salvageBefore=salvageCount249(*c);
   auto settled=cmd249(*c,A249::SettleLeg,"won");
   ck249(settled.published&&settled.durable,"249 won settlement publishes durably through the controller");
   ck249(c->journey().legTicket()&&c->journey().legTicket()->settled=="won","249 won recorded on the leg");
   ck249(salvageCount249(*c)==salvageBefore+9,"249 won salvage reaches the live inventory through the controller");
   // Avanzar la travesía hasta el arribo (frames dt=1): la ventana se cierra.
   // (Tras settle la generación quedó fenced: la primera frame solo ARMA; hay
   // que armar y luego dar los steps.)
   arm249(*c);
   auto step1=c->frame({c->view().generation,1.0});
   auto step2=c->frame({c->view().generation,1.0});
   ck249(step1.code==C249::Code::Applied||step1.code==C249::Code::NeedsCheckpoint,"249 leg advances after settlement");
   ck249(step2.code==C249::Code::Applied||step2.code==C249::Code::NeedsCheckpoint,"249 leg reaches the arrival gate");
   ck249(c->journey().phase()==Phase249::Arrival,"249 traversal completes into the arrival gate");
   auto arrived=cmd249(*c,A249::AcceptArrival);
   ck249(arrived.published,"249 arrival accepted through the controller");
   ck249(!c->journey().naturalPassage(),"249 the arrival consumes the paid leg");
   ck249(salvageCount249(*c)==salvageBefore+9,"249 salvage survives the arrival through the controller");
   ck249(c->journey().flightLog().serial==3,"249 serial preserved across settle and arrival");

   // ===== D: dotación agotada serial 4 — abordaje en seco con recibo =====
   // Tras acceptArrival el owner pagado reanuda como Return (reloj agotado,
   // ventana natural abierta): la señal se recomputa in-test con el origen real.
   const double noiseD=vy::sortie::legNoise(11,4,"P0L0","P4L0");
   ck249(noiseD<0.25,"249 fixture signal decides contact on the fourth leg");
   auto go4=cmd249(*c,A249::BeginTransit,"P4L0");
   ck249(go4.published&&c->journey().flightLog().serial==4,"249 fourth leg publishes with serial 4");
   auto armedD=cmd249(*c,A249::AlcaudonContact);
   ck249(armedD.code==C249::Code::Applied,"249 fourth leg armed through the controller");
   durableCheckpoint249(*c);
   put249(file,zeroAlcaudon(disk249(file))); // dotación láser/misiles a cero, fuera de banda
  }
  {
   auto c=C249::resume((root/"store").string());
   ck249(c->journey().legAir()&&c->journey().legAir()->stock&&c->journey().legAir()->stock->laser==0&&
         c->journey().legAir()->stock->missiles==0,"249 zeroed dotation survives save/load");
   auto boarding=cmd249(*c,A249::BeginBoarding);
   ck249(boarding.published&&boarding.durable,"249 dry-flight boarding publishes durably through the controller");
   ck249(c->journey().legAir()&&c->journey().legAir()->phase=="boarding","249 boarding phase adopted");
   const auto*board=c->journey().legBoard();
   ck249(board!=nullptr,"249 boarding receipt annotated in the leg");
   int totalHalves=0;
   for(const auto&kv:board->pack){totalHalves+=kv.second;ck249(vy::ledger::knownId(kv.first)&&kv.second>=1&&kv.second<=2048,"249 pack receipt carries known ids, bounded counts");}
   for(const auto&kv:board->hold){totalHalves+=kv.second;ck249(vy::ledger::knownId(kv.first)&&kv.second>=1&&kv.second<=2048,"249 hold receipt carries known ids, bounded counts");}
   ck249(totalHalves>0,"249 boarding split moves cargo (halved per stack, floor)");
   ck249(c->journey().flightLog().serial==4,"249 serial book advances monotonically across the whole recorride");
  }

  fs::remove_all(root);
  std::cout<<"SORTIE249_CPU_PASS checks="<<ck249n_<<"\n";
  return 0;
 }catch(const std::exception&e){
  std::cerr<<"SORTIE249_CPU_FAIL "<<e.what()<<"\n";
  return 1;
 }
}
