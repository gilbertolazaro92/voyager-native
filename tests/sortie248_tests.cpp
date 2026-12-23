//248: cableado del sorteo AC-01 (ronda de wiring). Pruebas CPU del owner de
// pierna con checkpoint real ligado al repositorio, save/restore del vuelo
// (flightLog + pierna con ticket/air/board) y rollback verbatim en los fallos
// de frontera. Los números de señal legNoise se recomputan en el test con la
// misma función pura de sortie_model.hpp (no hay literales mágicos).
//
// Secuencia continua (una sola partida; cada tramo fija el serial):
//   A pacífico serial 1 (P5L0, señal .641) → makeContact inerte → settle rehusado
//   B contacto serial 2 (P5L0, señal .036) → armado → roundtrip → retirado
//   C contacto serial 3 (P0L0, señal .211) → armado → frame de victoria artesanal
//       → liquidación "won" (metalKills=3) → chatarra llega al inventario REAL
//       tras acceptArrival (el bastimento pagado pasa a ser el owner vivo)
//   D contacto serial 4 (origen P0L0 tras la arribada del C → P4L0, señal .0119)
//       → armado → dotación agotada en bodega → abordaje (dryFlight) con recibo {pack, hold}
//   E monotonía del serial a través de liquidaciones y cancelaciones
//   F saves anteriores al sorteo (sin flightLog) cargan con el registro fresco
//
// Fixture: nativo 25 (sistema 11, P4 — origen calmado; nativo 29/semilla 0 tiene
// a P0 como fortaleza danger=2 y bodyTravelReason lo rehúsa: "fortress-origin-
// not-integrated" desde la 277). El AC-01 se instala EN EL ASTILLERO antes de la partida
// pagada (tras release, EVA a bordo): es el único punto donde el owner vivo
// puede encajar el módulo antes de que exista la pierna.
#include "bench174_support.hpp"
#include "../src/morph_sequence.hpp"
#include "../src/sortie_model.hpp"
#include "../src/journey_repository.hpp"
#include <zlib.h>
using Phase248=expedition::Journey::Phase;
using Repo248=expedition::JourneyRepository;
using Tx248=expedition::JourneyTransaction;
static int ck248n_=0;
#define ck248(cond,msg) do{++ck248n_;if(!(cond))throw std::runtime_error(std::string("248: ")+msg);}while(0)

static std::string source248(){
 auto r=parsePrototype(doorstep(native(25)));auto p=planetForRecord(r);Player e;e.spawn(p.world);SaveMeta m;int bag[5]{};
 applyPrototype(r,p.world,e,bag,&m);m.inventory=Inventory{};m.cargoHold=Inventory{32};m.credits=200;
 auto&v=m.inventory->slots;v[0]={4,60,false};v[1]={2,25,false};v[2]={2,7,true};v[3]={6,24,false};v[4]={7,24,false};v[5]={12,10,false};v[6]={13,10,false};v[7]={12,9,true};v[8]={13,9,true};v[9]={4,9,true};
 m.cargoHold->slots[31]={2,50,false};for(int i=0;i<5;++i)bag[i]=m.inventory->count(bagItemIds[i]);return serializePrototype(p.world,e,bag,&m);
}
// Partida real: tablero P4 → S0 → AC instalado en el astillero → partida pagada
// → reloj de travesía agotado (la nave Sigue en vuelo): el único estado en el
// que un trayecto natural puede nacer con Alcaudón instalado.
static std::unique_ptr<J88> journey248(){
 auto j=J88::open(source248());ck248(j->context(),"248 physical boarding");
 for(int n=0;n<1000&&!j->flight().ship().seated();++n)j->stepFlight(.025);
 ck248(j->primary(),"248 ignition");
 for(int n=0;n<2000&&!j->flight().orbit();++n)j->stepFlight(.025,0,-1);
 ck248(bool(j->flight().orbit()),"248 orbit");
 auto sys=catalog::makeSystem(j->flight().orbit()->systemSeed);
 j->beginTransit(sys.yard->id);j->stepTransit(1);j->stepTransit(1);
 ck248(j->acceptArrival(),"248 ordinary S0");
 Adapter88 a{*j};capture(a);
 enter(a,"M-01");
 ck248(j->shipyardPage(true),"248 AC tab");
 ck248(j->buyAlcaudon().empty(),"248 actual paid M-01 buy");
 int slot=-1;for(int i=0;i<16;++i)if(j->evaStock().slots[size_t(i)]&&j->evaStock().slots[size_t(i)].id==alcaudon::AC_ITEM)slot=i;
 ck248(slot>=0,"248 module slot located");
 enter(a,"D0");release(a);
 ck248(j->alcaudonReason(slot).empty(),"248 install permitted aboard at the yard");
 ck248(j->alcaudonChange(slot).changed,"248 yard cabin install publishes");
 ck248(j->acceptDeparture()&&j->beginReturn(),"248 settled paid Return");
 j->stepFlight(1);j->stepFlight(1);
 ck248(j->returning().arrived(),"248 outbound clock elapsed, ship still flying");
 ck248(bool(j->orbit()),"248 in natural-travel window");
 return j;
}
static std::unique_ptr<J88> load248(Repo248&repo){std::unique_ptr<J88> live;repo.loadInto(live);return live;}
static int salvageCount248(const J88&j){
 const int idxScrap=vy::ledger::salvageIndex(0),idxIron=vy::ledger::salvageIndex(1),idxCopper=vy::ledger::salvageIndex(2);
 return j.evaStock().count(idxScrap)+j.holdStock().count(idxScrap)+j.evaStock().count(idxIron)+j.holdStock().count(idxIron)+j.evaStock().count(idxCopper)+j.holdStock().count(idxCopper);
}

// Reescritura acotada del sobre (sólo para fixtures): navega el JSON externo y
// cada sobre VY-* embuchadado como cadena; recalcula longitudes y CRC nivel a
// nivel. Nunca repara una partida: los tests sólo fabrican estados.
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
 if(!ok)throw std::runtime_error("248 crafted victory needs an air frame");
 return rebuildEnvelope(head,web::stringify(j));
}
// Dotación agotada: láser/misiles a cero en TODOS los sobre de Alcaudón del
// archivo (el bastimento re-estadiza desde ellos al cargar).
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
// Save de formato legado: suprime "flightLog" (vyn anteriores al sorteo).
std::string stripFlightLog(const std::string&raw){
 auto nl1=raw.find('\n'),nl2=raw.find('\n',nl1+1),nl3=raw.find('\n',nl2+1);
 std::string head=raw.substr(0,nl1+1),body=raw.substr(nl3+1);
 web::Parser parser{body};auto j=parser.parse();
 struct Drop{static void apply(web::Json&v){
   if(v.type==web::Json::Object){
     std::vector<std::u16string>nk;std::vector<web::Json>nv;
     for(size_t i=0;i<v.keys.size();++i){if(v.keys[i]==web::u16("flightLog"))continue;nk.push_back(std::move(v.keys[i]));nv.push_back(std::move(v.values[i]));}
     v.keys=std::move(nk);v.values=std::move(nv);
     for(auto&c:v.values)apply(c);return;
   }
   if(v.type==web::Json::String){std::string s=web::narrow(v.string);if(s.rfind("VY-",0)==0&&s.find("flightLog")!=std::string::npos){try{v.string=web::u16(stripFlightLog(s));}catch(...){}}return;}
   if(v.type==web::Json::Array)for(auto&c:v.values)apply(c);}};
 Drop::apply(j);
 return rebuildEnvelope(head,web::stringify(j));
}
} // namespace

static double ticketFormation248(double noise){return std::floor(noise*4096.0);}

int main(){
 fs::path root;
 try{
  root=fs::temp_directory_path()/("sortie248-"+std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root);
  Repo248 repo(root.string());
  auto j=journey248();
  ck248(j->flightLog().serial==0&&j->flightLog().pending==0&&j->flightLog().lastPort=="G00",
        "248 fresh journey carries the empty sortie ledger (docked at G00)");
  auto born=repo.save(*j,"",Repo248::Fault::None);ck248(born.published,"248 baseline published");

  // ===== A: trayecto pacífico (serial 1) — el sorteo no nace ==========
  const double noiseA=vy::sortie::legNoise(11,1,"P4","P5L0");
  ck248(noiseA>=0.25,"248 fixture signal stays pacific (recomputed in-test)");
  {
   auto go=Tx248::beginTransitInto(j,repo,born.token,"P5L0",Repo248::Fault::None);
   ck248(go.published,"248 pacific transit publishes");
  }
  ck248(j->phase()==Phase248::Transit,"248 leg entered transit");
  auto*tkA=j->legTicket();
  ck248(tkA&&!tkA->contact&&tkA->serial==1&&tkA->from=="P4"&&tkA->to=="P5L0"&&tkA->star=="G00"&&tkA->settled.empty(),
        "248 pacific ticket issued with the leg");
  ck248(tkA->formation==int(std::fmod(ticketFormation248(noiseA),3.0)),"248 formation decided by the legNoise signal");
  ck248(j->flightLog().serial==1,"248 serial consumed with the leg");
  ck248(repo.load().token.find("\"flightLog\"")!=std::string::npos&&repo.load().token.find("\"ticket\"")!=std::string::npos,
        "248 disk carries the sortie ledger and the ticket");
  j->makeContact();
  ck248(j->legAir()==nullptr,"248 pacific leg never arms the sortie");
  {
   auto back=Ar88::decode(Ar88::encode(*j));
   ck248(back->legTicket()&&!back->legTicket()->contact&&back->flightLog().serial==1,
         "248 pacific leg survives an exact save/load roundtrip");
  }
  {
   auto before=Ar88::encode(*j);
   auto refused=Tx248::settleLegInto(j,repo,repo.load().token,"retired",true,Repo248::Fault::None);
   ck248(!refused.published,"248 settlement without contact is refused");
   ck248(Ar88::encode(*j)==before&&repo.load().token==before,"248 refused settlement touches nothing");
  }
  {
   auto cancelled=Tx248::cancelTransitInto(j,repo,repo.load().token,Repo248::Fault::None);
   ck248(cancelled.published,"248 transit cancels cleanly");
   ck248(j->flightLog().serial==1,"248 cancelling does not refund the serial");
  }

  // ===== B: contacto real (serial 2) — armado, roundtrip y retirado =====
  const double noiseB=vy::sortie::legNoise(11,2,"P4","P5L0");
  ck248(noiseB<0.25,"248 fixture signal decides contact (recomputed in-test)");
  {
   auto go=Tx248::beginTransitInto(j,repo,repo.load().token,"P5L0",Repo248::Fault::None);
   ck248(go.published,"248 transit publishes with the ticket aboard");
  }
  auto*tkB=j->legTicket();
  ck248(tkB&&tkB->contact&&tkB->serial==2&&tkB->from=="P4"&&tkB->to=="P5L0"&&tkB->settled.empty(),
        "248 contact ticket issued (serial 2, P4→P5L0)");
  ck248(tkB->formation==int(std::fmod(ticketFormation248(noiseB),3.0)),"248 contact formation decided by the signal");
  j->makeContact();
  ck248(j->legAir()&&j->legAir()->phase=="alert"&&j->legAir()->stock&&j->legAir()->stock->laser==alcaudon::FIRST_LASER&&
        j->legAir()->formation==tkB->formation,"248 contact armed against the paid AC receipt");
  auto armedBytes=Ar88::encode(*j);
  {
   auto back=Ar88::decode(armedBytes);
   ck248(back&&back->legAir()&&back->legAir()->phase=="alert"&&back->legAir()->formation==tkB->formation&&
         back->legAir()->down==0&&back->legAir()->issued==0&&back->legAir()->result.empty(),
         "248 air frame roundtrip (alert)");
   ck248(Ar88::encode(*back)==armedBytes,"248 exact joint archive roundtrip with air frame");
   ck248(back->legAir()->stock&&back->legAir()->stock->laser==alcaudon::FIRST_LASER,
         "248 staged paid receipt survives the roundtrip (installed AC)");
  }
  auto saveArmed=repo.save(*j,repo.load().token,Repo248::Fault::None);
  ck248(saveArmed.published,"248 armed air persists through the repository");
  {
   auto live=load248(repo);
   ck248(live->legAir()&&live->legAir()->phase=="alert"&&live->legTicket()&&live->legTicket()->contact,"248 armed journey reloads with the air frame");
   const std::string token=repo.load().token;
   const int scrap0=salvageCount248(*live);
   bool rollback=false;
   try{Tx248::settleLegInto(live,repo,token,"retired",true,Repo248::Fault::BeforeRename);}catch(const std::exception&){rollback=true;}
   ck248(rollback,"248 injected settlement fault propagates");
   ck248(live->legTicket()->settled.empty()&&live->legAir()!=nullptr,"248 failed settlement keeps the leg armed and unsettled in memory");
   ck248(repo.load().token==token,"248 failed settlement leaves disk byte-identical");
   ck248(salvageCount248(*live)==scrap0,"248 failed settlement moves no salvage");
   auto settled=Tx248::settleLegInto(live,repo,repo.load().token,"retired",true,Repo248::Fault::None);
   ck248(settled.published,"248 retired settlement publishes");
   ck248(live->legTicket()->settled=="retired"&&live->legAir()==nullptr&&live->flightLog().serial==2,
         "248 retired recorded; serial preserved; air released");
   ck248(salvageCount248(*live)==scrap0,"248 retired moves no salvage");
   auto cancelled=Tx248::cancelTransitInto(live,repo,repo.load().token,Repo248::Fault::None);
   ck248(cancelled.published,"248 transit cancels cleanly");
   auto go=Tx248::beginTransitInto(live,repo,repo.load().token,"P0L0",Repo248::Fault::None);
   ck248(go.published,"248 third transit publishes");
   ck248(live->flightLog().serial==3,"248 serial never reuses after a settlement");
   // C continúa sobre `live`
   std::string tokenC=repo.load().token;
   std::string armedC=Ar88::encode(*live);
   auto backC=Ar88::decode(armedC);
   ck248(backC&&backC->legTicket()&&backC->legTicket()->serial==3,"248 third leg reloads with serial 3");
   (void)tokenC;
   // Persistir el progreso: el owner vivo cubre el resto del tramo C/D.
   // (live == disk aquí: settle publica el estado final del leg.)
   // Movemos live de vuelta al owner principal para conservar una sola línea de save.
   j=std::move(live);
  }

  // ===== C: victoria artesanal (serial 3) — la chatarra llega al inventario ==
  const double noiseC=vy::sortie::legNoise(11,3,"P4","P0L0");
  ck248(noiseC<0.25,"248 fixture signal decides contact on the third leg");
  ck248(j->legTicket()&&j->legTicket()->contact&&j->legTicket()->serial==3,"248 third leg carries the serial-3 contact ticket");
  j->makeContact();
  ck248(j->legAir()&&j->legAir()->phase=="alert","248 third leg armed");
  auto saveArmedC=repo.save(*j,repo.load().token,Repo248::Fault::None);
  ck248(saveArmedC.published,"248 third armed frame persists");
  {
   auto candidate=Ar88::decode(craftVictoryRaw(Ar88::encode(*j)));
   ck248(candidate&&candidate->legAir()&&candidate->legAir()->phase=="result"&&candidate->legAir()->result=="won",
         "248 crafted result frame decodes with recomputed won");
   auto savedWon=repo.save(*candidate,repo.load().token,Repo248::Fault::None);
   ck248(savedWon.published,"248 crafted result frame publishes");
  }
  {
   auto won=load248(repo);
   ck248(won->legAir()&&won->legAir()->phase=="result"&&won->legAir()->result=="won","248 result frame reloads armed");
   const int salvageBefore=salvageCount248(*won);
   const std::string tokenWon=repo.load().token;
   bool rollback=false;
   try{Tx248::settleLegInto(won,repo,tokenWon,"won",true,Repo248::Fault::BeforeRename);}catch(const std::exception&){rollback=true;}
   ck248(rollback,"248 injected won settlement fault propagates");
   ck248(won->legTicket()->settled.empty()&&won->legAir()!=nullptr&&won->flightLog().pending==0,
         "248 failed won settlement leaves the leg armed and unsettled");
   ck248(repo.load().token==tokenWon,"248 failed won settlement leaves disk byte-identical");
   ck248(salvageCount248(*won)==salvageBefore,"248 failed won settlement moves no salvage");
   auto settled=Tx248::settleLegInto(won,repo,repo.load().token,"won",true,Repo248::Fault::None);
   ck248(settled.published,"248 won settlement publishes");
   ck248(won->legTicket()->settled=="won"&&won->legAir()==nullptr,"248 won recorded; air released");
   ck248(won->flightLog().pending==0&&won->flightLog().pendingIron==0&&won->flightLog().pendingCopper==0,
         "248 won salvage converted into cargo (nothing stays pending)");
   // El trayecto continúa: avanzar y aceptar el arribo ⇒ el bastimento pagado
   // pasa a ser el owner vivo y la chatarra aterriza en el inventario real.
   auto beforeArrive=Ar88::encode(*won);
   auto step1=Tx248::stepTransitInto(won,repo,repo.load().token,1.0);
   auto step2=Tx248::stepTransitInto(won,repo,repo.load().token,1.0);
   ck248(step1.published&&step2.published,"248 leg advances after settlement");
   auto arrived=Tx248::arriveInto(won,repo,repo.load().token);
   ck248(arrived.published,"248 arrival publishes with the paid leg consumed");
   ck248(!won->naturalPassage(),"248 arrival consumes the leg");
   ck248(salvageCount248(*won)==salvageBefore+9,"248 won salvage (3 scrap + 3 iron + 3 copper) reaches the live inventory");
   ck248(won->flightLog().serial==3,"248 serial preserved across settle and arrival");
   auto roundtrip=Ar88::decode(Ar88::encode(*won));
   ck248(roundtrip&&roundtrip->legTicket()==nullptr&&!roundtrip->naturalPassage(),
         "248 post-arrival archive carries no leg");
   (void)beforeArrive;
   j=std::move(won);
  }

  // ===== D: dotación agotada — abordaje en seco (serial 4) =============
  // El bastimento pagado que heredó el viaje llega con reloj fresco: agota el
  // reloj de travesía una vez más antes de abrir la ventana de viaje natural.
  // El origen retenido ya es P0L0 (arribada del C): la señal se recomputa in-test.
  j->stepFlight(1);j->stepFlight(1);
  ck248(j->returning().arrived()&&bool(j->orbit()),"248 arrived home voyage opens a fresh natural-travel window");
  const double noiseD=vy::sortie::legNoise(11,4,"P0L0","P4L0");
  ck248(noiseD<0.25,"248 fixture signal decides contact on the fourth leg");
  {
   auto go=Tx248::beginTransitInto(j,repo,repo.load().token,"P4L0",Repo248::Fault::None);
   ck248(go.published&&j->flightLog().serial==4,"248 fourth transit publishes");
  }
  auto*tkD=j->legTicket();
  ck248(tkD&&tkD->contact&&tkD->serial==4,"248 fourth leg carries the contact ticket");
  j->makeContact();
  ck248(j->legAir()!=nullptr,"248 fourth leg armed");
  auto saveArmedD=repo.save(*j,repo.load().token,Repo248::Fault::None);
  ck248(saveArmedD.published,"248 fourth armed frame persists");
  {
   auto zeroed=Ar88::decode(zeroAlcaudon(Ar88::encode(*j)));
   ck248(zeroed&&zeroed->legAir()&&zeroed->legAir()->stock,"248 zeroed AC decodes with the leg air armed");
   ck248(zeroed->legAir()->stock->laser==0&&zeroed->legAir()->stock->missiles==0,"248 zeroed AC persists laser/missiles as nought");
   auto savedZero=repo.save(*zeroed,repo.load().token,Repo248::Fault::None);
   ck248(savedZero.published,"248 zeroed AC publishes");
  }
  {
   auto live=load248(repo);
   ck248(live->legAir()&&live->legAir()->stock&&live->legAir()->stock->laser==0,"248 spent dotation survives save/load");
   auto bo=Tx248::beginBoardingInto(live,repo,repo.load().token,Repo248::Fault::None);
   ck248(bo.published,"248 dry-flight boarding publishes");
   ck248(live->legAir()&&live->legAir()->phase=="boarding","248 boarding phase adopted");
   auto*board=live->legBoard();
   ck248(board!=nullptr,"248 boarding receipt annotated in the leg");
   int totalHalves=0;
   for(const auto&kv:board->pack){totalHalves+=kv.second;ck248(vy::ledger::knownId(kv.first)&&kv.second>=1&&kv.second<=2048,"248 pack receipt carries known ids, bounded counts");}
   for(const auto&kv:board->hold){totalHalves+=kv.second;ck248(vy::ledger::knownId(kv.first)&&kv.second>=1&&kv.second<=2048,"248 hold receipt carries known ids, bounded counts");}
   ck248(totalHalves>0,"248 boarding split moves cargo (halved per stack, floor)");
   auto bytes=Ar88::encode(*live);
   auto back=Ar88::decode(bytes);
   ck248(back&&back->legBoard()!=nullptr&&back->legAir()&&back->legAir()->phase=="boarding","248 boarding receipt persists across save/load");
   ck248(Ar88::encode(*back)==bytes,"248 exact joint archive roundtrip after boarding");
  }

  // ===== E: monotonía del serial a través de liquidaciones ==============
  ck248(j->flightLog().serial==4,"248 serial book advances monotonically across all legs");

  // ===== F: save previo al sorteo carga con el registro fresco ==========
  {
   auto legacy=Ar88::decode(stripFlightLog(Ar88::encode(*j)));
   ck248(legacy,"248 archive without flightLog decodes");
   ck248(legacy->flightLog().serial==0&&legacy->flightLog().pending==0,"248 legacy archive loads with a fresh sortie ledger");
  }

  fs::remove_all(root);
  std::cout<<"SORTIE248_CPU_PASS checks="<<ck248n_<<"\n";
  return 0;
 }catch(const std::exception&e){
  std::cerr<<"SORTIE248_CPU_FAIL "<<e.what()<<"\n";
  return 1;
 }
}
