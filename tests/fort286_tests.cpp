//286: oleadas encadenadas del asedio orbital (sub-bloque 4 del paquete
// fortaleza). Reutiliza la partida real de fort280 (sistema 11, P1 5/3/3):
//   Golpe suelto (serial 2, P0->P5): contacto sin asedio; won+continue liquida normal
//     (sin encadenar: no hay fase).
//   Cadena (serial 4): ships ganado ⇒ settleLeg(won, continueSiege) rearma el
//     ticket sobre sats y presenta el asalto siguiente en el MISMO trayecto
//     (flight_route.js settleLeg continueSiege); sats ganado ⇒ «Retirarse»
//     (wonWithdraw) liquida a órbita conservando {ships,sats}.
//   Guns (serial 6): boss con cañones montados; humo de oleada real
//     (composición por fase); aterrizaje y F0 como en la 280/285.
// + rollback: un checkpoint que no publica no encadena ni marca nada.
//
#include "bench174_support.hpp"
#include "../src/blockade.hpp"
#include "../src/catalog_surface_game.hpp"
#include "../src/sortie_model.hpp"
#include "../src/journey_repository.hpp"
#include <zlib.h>
using Phase286=expedition::Journey::Phase;
using Repo286=expedition::JourneyRepository;
using Tx286=expedition::JourneyTransaction;
static int ck286n_=0;
#define ck286(cond,msg) do{++ck286n_;if(!(cond))throw std::runtime_error(std::string("286: ")+msg);}while(0)

static std::string source286(){
 auto r=parsePrototype(doorstep(native(25)));auto p=planetForRecord(r);Player e;e.spawn(p.world);SaveMeta m;int bag[5]{};
 applyPrototype(r,p.world,e,bag,&m);m.inventory=Inventory{};m.cargoHold=Inventory{32};m.credits=200;
 auto&v=m.inventory->slots;v[0]={4,60,false};v[1]={2,25,false};v[2]={2,7,true};v[3]={6,24,false};v[4]={7,24,false};v[5]={12,10,false};v[6]={13,10,false};v[7]={12,9,true};v[8]={13,9,true};v[9]={4,9,true};
 m.cargoHold->slots[31]={2,50,false};for(int i=0;i<5;++i)bag[i]=m.inventory->count(bagItemIds[i]);return serializePrototype(p.world,e,bag,&m);
}
static std::unique_ptr<J88> journey286(){
 auto j=J88::open(source286());ck286(j->context(),"286 physical boarding");
 for(int n=0;n<1000&&!j->flight().ship().seated();++n)j->stepFlight(.025);
 ck286(j->primary(),"286 ignition");
 for(int n=0;n<2000&&!j->flight().orbit();++n)j->stepFlight(.025,0,-1);
 ck286(bool(j->flight().orbit()),"286 orbit");
 auto sys=catalog::makeSystem(j->flight().orbit()->systemSeed);
 j->beginTransit(sys.yard->id);j->stepTransit(1);j->stepTransit(1);
 ck286(j->acceptArrival(),"286 ordinary S0");
 Adapter88 a{*j};capture(a);
 enter(a,"M-01");
 ck286(j->shipyardPage(true),"286 AC tab");
 ck286(j->buyAlcaudon().empty(),"286 actual paid M-01 buy");
 int slot=-1;for(int i=0;i<16;++i)if(j->evaStock().slots[size_t(i)]&&j->evaStock().slots[size_t(i)].id==alcaudon::AC_ITEM)slot=i;
 ck286(slot>=0,"286 module slot located");
 enter(a,"D0");release(a);
 ck286(j->alcaudonReason(slot).empty(),"286 install permitted aboard at the yard");
 ck286(j->alcaudonChange(slot).changed,"286 yard cabin install publishes");
 ck286(j->acceptDeparture()&&j->beginReturn(),"286 settled paid Return");
 j->stepFlight(1);j->stepFlight(1);
 ck286(j->returning().arrived(),"286 outbound clock elapsed, ship still flying");
 ck286(bool(j->orbit()),"286 in natural-travel window");
 return j;
}
static std::unique_ptr<J88> load286(Repo286&repo){std::unique_ptr<J88> live;repo.loadInto(live);return live;}

// Misma reescritura acotada que fort280: fabrica el frame result/won con
// issued==down==metalKills==meta de la fase.
namespace {
std::string rebuildEnvelope286(const std::string&head,const std::string&body){
 return head+std::to_string(body.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size())))+"\n"+body;
}
web::Json* prop286(web::Json&v,const char*key){
 if(v.type!=web::Json::Object)return nullptr;
 for(size_t i=0;i<v.keys.size();++i)if(v.keys[i]==web::u16(key))return &v.values[i];
 return nullptr;
}
bool craftAir286(web::Json&leg,int goal){
 web::Json*air=prop286(leg,"air");if(!air)return false;
 auto setNum=[&](const char*k,double v){air->put(web::u16(k),catalog::json(v));};
 air->put(web::u16("phase"),catalog::json("result"));
 air->put(web::u16("result"),catalog::json("won"));
 setNum("issued",goal);setNum("down",goal);setNum("metalKills",goal);setNum("age",2.0);setNum("clock",5.0);
 return true;
}
std::string craftVictory286(const std::string&raw,int goal){
 auto nl1=raw.find('\n'),nl2=raw.find('\n',nl1+1),nl3=raw.find('\n',nl2+1);
 std::string head=raw.substr(0,nl1+1),body=raw.substr(nl3+1);
 web::Parser parser{body};auto j=parser.parse();
 bool ok=false;
 if(web::Json*st=prop286(j,"state")){
  if(web::Json*leg=prop286(*st,"leg"))ok=craftAir286(*leg,goal);
  else if(web::Json*local=prop286(*st,"local"))if(local->type==web::Json::String){
   std::string s=web::narrow(local->string);
   try{local->string=web::u16(craftVictory286(s,goal));ok=true;}catch(...){ok=false;}
  }
 }
 if(!ok)throw std::runtime_error("286 crafted victory needs an air frame");
 return rebuildEnvelope286(head,web::stringify(j));
}
catalog::J bodyJ286(const catalog::Celestial&b){
 auto j=catalog::object();
 catalog::put(j,"id",catalog::json(b.id));
 catalog::put(j,"danger",catalog::json(double(b.danger)));
 catalog::put(j,"widthTiles",catalog::json(double(b.width)));
 catalog::put(j,"seed",catalog::json(double(b.seed)));
 if(b.fortress.value_or(false))catalog::put(j,"fortress",catalog::json(true));
 return j;
}
} // namespace

static std::string pickAway286(const J88&j,uint32_t serial){
 auto at=*j.orbit();auto sys=catalog::makeSystem(at.systemSeed);
 for(auto&b:sys.bodies){
  if(b.id==at.body||b.fortress.value_or(false))continue;
  if(b.kind!="planeta"&&b.kind!="luna")continue;
  if(vy::sortie::legNoise(at.systemSeed,serial,at.body,b.id)>=0.25)return b.id;
 }
 throw std::runtime_error("286 no peaceful relocation body");
}
// Destino con contacto suelto (señal baja, sin fortaleza) para la guarda won+continue.
static std::string pickContact286(const J88&j,uint32_t serial){
 auto at=*j.orbit();auto sys=catalog::makeSystem(at.systemSeed);
 for(auto&b:sys.bodies){
  if(b.id==at.body||b.fortress.value_or(false))continue;
  if(b.kind!="planeta"&&b.kind!="luna")continue;
  if(vy::sortie::legNoise(at.systemSeed,serial,at.body,b.id)<0.25)return b.id;
 }
 throw std::runtime_error("286 no loose-contact body");
}

// Humo de oleada real: avanza el asalto en vacío hasta ver enemigos de la
// fase (todos de su clase; en guns, montados y con la estación aproximando).
static void smokeWave286(J88&j,const char*foeKind,bool mountedWanted){
 bool saw=false;double stationMin=1e9;
 for(int n=0;n<4000&&!saw;++n){
  j.sortieTick(0.05,vy::sortie::Command{});
  const auto*air=j.legAir();if(!air)break;
  if(air->boss)stationMin=std::min(stationMin,air->stationX);
  for(auto&e:air->foes){
   ck286(e.foe==foeKind,"286 wave spawns only its phase foe kind");
   if(mountedWanted)ck286(e.mounted,"286 guns foes are mounted cannons");
   saw=true;
  }
 }
 ck286(saw,"286 wave actually spawned foes");
 if(mountedWanted)ck286(stationMin<410,"286 boss station approaches during the wave");
}

static void arrive286(std::unique_ptr<J88>&j,Repo286&repo){
 auto s1=Tx286::stepTransitInto(j,repo,repo.load().token,1.0);
 auto s2=Tx286::stepTransitInto(j,repo,repo.load().token,1.0);
 ck286(s1.published&&s2.published,"286 leg advances to arrival");
 auto arrived=Tx286::arriveInto(j,repo,repo.load().token);
 ck286(arrived.published&&!j->naturalPassage(),"286 arrival publishes and consumes the leg");
}
static void awayLeg286(std::unique_ptr<J88>&j,Repo286&repo){
 j->stepFlight(1);j->stepFlight(1);
 ck286(bool(j->orbit()),"286 fresh natural-travel window after arrival");
 const uint32_t serial=j->flightLog().serial+1;
 std::string dest=pickAway286(*j,serial);
 auto go=Tx286::beginTransitInto(j,repo,repo.load().token,dest,Repo286::Fault::None);
 ck286(go.published,"286 relocation transit publishes");
 arrive286(j,repo);
}

// Pierna de asedio con victoria artesanal ya publicada (como fort280).
static std::unique_ptr<J88> siegeWon286(std::unique_ptr<J88>&j,Repo286&repo,const std::string&dest,const std::string&key,int goal){
 auto go=Tx286::beginTransitInto(j,repo,repo.load().token,dest,Repo286::Fault::None);
 ck286(go.published,"286 siege transit publishes toward the fortress");
 auto*tk=j->legTicket();
 ck286(tk&&tk->contact&&tk->siegeBody==dest&&tk->siegeKey==key&&tk->settled.empty()&&!tk->landFortress,
       "286 ticket carries the pending siege phase");
 j->makeContact();
 ck286(j->legAir()&&j->legAir()->phase=="alert"&&j->legAir()->siegeKey==key&&j->legAir()->goal==goal,
       "286 contact armed with the phase foe/goal from the plan");
 auto armed=repo.save(*j,repo.load().token,Repo286::Fault::None);
 ck286(armed.published,"286 armed siege frame persists");
 {
 auto candidate=Ar88::decode(craftVictory286(Ar88::encode(*j),goal));
 ck286(candidate&&candidate->legAir()&&candidate->legAir()->phase=="result"&&candidate->legAir()->result=="won",
       "286 crafted siege victory decodes with recomputed won");
 auto saved=repo.save(*candidate,repo.load().token,Repo286::Fault::None);
 ck286(saved.published,"286 crafted siege victory publishes");
 }
 auto live=load286(repo);
 ck286(live->legAir()&&live->legAir()->phase=="result"&&live->legAir()->result=="won","286 siege result reloads armed");
 return live;
}

int main(){
 fs::path root;
 try{
  root=fs::temp_directory_path()/("fort286-"+std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root);
  Repo286 repo(root.string());
  auto j=journey286();  auto born=repo.save(*j,"",Repo286::Fault::None);ck286(born.published,"286 baseline published");
  // Guardas sin trayecto: ni liquidación ni siguiente oleada inventadas.
  ck286(j->settleLeg("won",true,[]{return true;},true)==vy::ledger::LedgerVerdict::Refused,"286 settle without a leg refuses even with continue");
  ck286(!j->nextSiegeKey(),"286 no next wave without a live assault");

  auto seed11=catalog::makeSystem(11);
  const catalog::Celestial*p1=nullptr;for(auto&b:seed11.bodies)if(b.id=="P1")p1=&b;
  ck286(p1&&p1->fortress.value_or(false),"286 fixture: P1 is a fortress planet in system 11");
  auto plan=vy::blockade::blockadePlan(bodyJ286(*p1),11);
  ck286(plan&&plan->counts.ships>0&&plan->counts.sats>0&&plan->counts.guns>0,"286 fixture: three-phase plan");

  awayLeg286(j,repo); // serial 1 (P4->P0): recoloca para el contacto suelto
  ck286(j->flightLog().serial==1,"286 relocation consumed serial 1");

  // ===== Guarda: contacto suelto (sin asedio) con won+continue ========== (serial 2)
  {
   const uint32_t serial=j->flightLog().serial+1;
   std::string dest=pickContact286(*j,serial);   auto go=Tx286::beginTransitInto(j,repo,repo.load().token,dest,Repo286::Fault::None);   ck286(go.published,"286 loose-contact transit publishes");
   auto*tk=j->legTicket();
   ck286(tk&&tk->contact&&tk->siegeKey.empty(),"286 loose ticket has contact without siege phase");
   j->makeContact();   ck286(j->legAir()&&j->legAir()->phase=="alert"&&j->legAir()->foe=="nave"&&j->legAir()->goal==vy::sortie::TRACK_GOAL,
         "286 loose contact keeps the generic wave");
   auto armed=repo.save(*j,repo.load().token,Repo286::Fault::None);
   ck286(armed.published,"286 loose contact persists");
   auto candidate=Ar88::decode(craftVictory286(Ar88::encode(*j),vy::sortie::TRACK_GOAL));
   auto saved=repo.save(*candidate,repo.load().token,Repo286::Fault::None);
   ck286(saved.published,"286 loose victory publishes");
   auto live=load286(repo);
      auto settled=Tx286::settleLegInto(live,repo,repo.load().token,"won",true,Repo286::Fault::None,true);   ck286(settled.published,"286 loose won+continue publishes as a plain settlement");
   ck286(live->legTicket()->settled=="won"&&live->legTicket()->siegeKey.empty()&&!live->legAir(),
         "286 without siege there is no chaining (settled, air released)");
   ck286(live->siegeCleared("P1").empty(),"286 loose win marks no siege phase");
   arrive286(live,repo);
   j=std::move(live);
  }
    awayLeg286(j,repo); // serial 2
    ck286(j->flightLog().serial==3,"286 relocation consumed serial 3");

  // ===== Cadena: ships ⇒ sats en el MISMO trayecto (serial 4) ============
  {
   auto live=siegeWon286(j,repo,"P1","ships",plan->counts.ships);   const uint32_t serial3=j->flightLog().serial;
   ck286(serial3==4,"286 chain leg is serial 4");
   ck286(live->nextSiegeKey()&&*live->nextSiegeKey()=="sats","286 after ships the next wave is sats");
   ck286(live->legAir()->foe=="nave"&&!live->legAir()->boss,"286 ships wave is the generic foe, no boss");

   // Rollback del encadenado: si el checkpoint no publica, nada se encadena.
   const std::string diskBefore=repo.load().token;
   bool rolled=false;
   try{Tx286::settleLegInto(live,repo,repo.load().token,"won",true,Repo286::Fault::BeforeRename,true);}catch(const std::exception&){rolled=true;}
   ck286(rolled,"286 chained settlement throws on checkpoint fault (rollback, like sortie248)");
   auto*tk=live->legTicket();
   ck286(tk&&tk->siegeKey=="ships"&&tk->settled.empty()&&!tk->landFortress,"286 rollback keeps the ships ticket untouched");
   ck286(live->legAir()&&live->legAir()->phase=="result"&&live->legAir()->siegeKey=="ships","286 rollback keeps the won assault frame");
   ck286(live->siegeCleared("P1").empty(),"286 rollback marks no phase");
   ck286(repo.load().token==diskBefore,"286 rollback leaves the disk byte-identical");

   // Encadenado real: ships ⇒ sats sin nuevo serial ni vuelta a órbita.
   auto chained=Tx286::settleLegInto(live,repo,repo.load().token,"won",true,Repo286::Fault::None,true);
   ck286(chained.published,"286 chained settlement publishes");
   ck286(live->flightLog().serial==serial3,"286 chaining consumes no new serial (same leg)");
   tk=live->legTicket();
   ck286(tk&&tk->siegeKey=="sats"&&tk->settled.empty()&&!tk->landFortress,"286 ticket rearmed on sats, unsettled");
   const auto*air=live->legAir();
   ck286(air&&air->phase=="alert"&&air->siegeKey=="sats"&&air->foe=="satelite"&&air->goal==plan->counts.sats&&!air->boss,
         "286 next assault is presented armed (satelite wave, alert)");
   ck286(live->siegeCleared("P1")==std::vector<std::string>{"ships"},"286 ships marked inside the chain checkpoint");
   ck286(live->siegeSealed(*p1,11),"286 orbit stays sealed mid-chain");
   ck286(live->nextSiegeKey()&&*live->nextSiegeKey()=="guns","286 after sats the next wave is guns");
   { // El encadenado sobrevive un roundtrip exacto (ticket+air en disco).
    auto saved=repo.save(*live,repo.load().token,Repo286::Fault::None);
    ck286(saved.published,"286 chained state publishes");
    auto twin=load286(repo);
    ck286(twin->legTicket()->siegeKey=="sats"&&twin->legAir()&&twin->legAir()->foe=="satelite"&&twin->legAir()->phase=="alert",
          "286 chained sats contact survives save/load armed");
    ck286(Ar88::encode(*twin)==Ar88::encode(*live),"286 chained archive roundtrip exact");
    live=std::move(twin);
   }
   smokeWave286(*live,"satelite",false);

   // Victoria de sats artesanal y RETIRADA (wonWithdraw): liquida a órbita.
   {
    auto candidate=Ar88::decode(craftVictory286(Ar88::encode(*live),plan->counts.sats));
    auto saved=repo.save(*candidate,repo.load().token,Repo286::Fault::None);
    ck286(saved.published,"286 sats victory publishes");
    live=load286(repo);
   }
   auto withdrawn=Tx286::settleLegInto(live,repo,repo.load().token,"won",true,Repo286::Fault::None,false);
   ck286(withdrawn.published,"286 withdraw settlement publishes");
   ck286(live->legTicket()->settled=="won"&&!live->legTicket()->landFortress&&!live->legAir(),
         "286 withdraw settles the leg (no chain, no landing)");
   ck286(live->siegeCleared("P1")==std::vector<std::string>({"ships","sats"}),"286 withdraw keeps both cleared phases");
   ck286(live->siegeSealed(*p1,11),"286 orbit still sealed (guns pending) after withdraw");
   arrive286(live,repo);
   ck286(!live->primary(),"286 landing denied with guns pending after withdraw");
   j=std::move(live);
  }
  awayLeg286(j,repo); // serial 5
  ck286(j->flightLog().serial==5,"286 relocation consumed serial 5");

  // ===== Guns: boss montado y aterrizaje (serial 6) ======================
  {
   // Como siegeWon286 pero con el humo de oleada sobre el contacto ARMADO
   // (alerta), antes de fabricar la victoria.
   auto go=Tx286::beginTransitInto(j,repo,repo.load().token,"P1",Repo286::Fault::None);
   ck286(go.published,"286 guns transit publishes toward the fortress");
   auto*tk=j->legTicket();
   ck286(tk&&tk->contact&&tk->siegeBody=="P1"&&tk->siegeKey=="guns"&&tk->settled.empty()&&!tk->landFortress,
         "286 ticket carries the pending guns phase");
   j->makeContact();
   ck286(j->legAir()&&j->legAir()->phase=="alert"&&j->legAir()->boss&&j->legAir()->foe=="canon"&&j->legAir()->goal==plan->counts.guns,
         "286 guns contact armed as mounted boss (canon)");
   ck286(!j->nextSiegeKey(),"286 no wave after guns");
   auto armed=repo.save(*j,repo.load().token,Repo286::Fault::None);
   ck286(armed.published,"286 armed guns frame persists");
   smokeWave286(*j,"canon",true);
   auto candidate=Ar88::decode(craftVictory286(Ar88::encode(*j),plan->counts.guns));
   ck286(candidate&&candidate->legAir()&&candidate->legAir()->phase=="result"&&candidate->legAir()->result=="won"&&candidate->legAir()->boss,
         "286 crafted guns victory decodes with the remounted boss");
   auto savedG=repo.save(*candidate,repo.load().token,Repo286::Fault::None);
   ck286(savedG.published,"286 crafted guns victory publishes");
   auto live=load286(repo);
   ck286(live->legAir()&&live->legAir()->phase=="result"&&live->legAir()->result=="won"&&live->legAir()->boss,
         "286 guns result reloads armed");
   ck286(live->requestFortressLanding(),"286 «Aterrizar en estación» arms on result/won/guns");
   live->sortieTick(3.7,vy::sortie::Command{});
   ck286(live->legAir()->phase=="result"&&live->legAir()->result=="won","286 descent completes back to result/won");
   auto settled=Tx286::settleLegInto(live,repo,repo.load().token,"won",true,Repo286::Fault::None);
   ck286(settled.published,"286 guns settlement publishes after the descent");
   ck286(live->legTicket()->settled=="won"&&live->legTicket()->landFortress,"286 landing flag survives the won settlement");
   ck286(live->siegeCleared("P1")==std::vector<std::string>({"ships","sats","guns"}),"286 all three phases cleared in order");
   ck286(!live->siegeSealed(*p1,11),"286 orbit clean after guns");
   arrive286(live,repo);
   ck286(live->phase()==Phase286::Station&&live->station().fortress(),"285/286 clean-orbit landing enters the F0 interior");
   auto saved=repo.save(*live,repo.load().token,Repo286::Fault::None);
   ck286(saved.published,"286 clean journey publishes");
   auto twin=load286(repo);
   ck286(Ar88::encode(*twin)==Ar88::encode(*live),"286 final archive roundtrip exact");
   j=std::move(live);
  }
  ck286(j->flightLog().serial==6,"286 six legs consumed six serials, none reused (chain reuses serial 4)");

  std::cout<<"FORT286_CPU_PASS checks="<<ck286n_<<" seed=11 fortress=P1 serials=6\n";
  fs::remove_all(root);
  return 0;
 }catch(const std::exception&e){
  std::cerr<<"FORT286_CPU_FAIL "<<e.what()<<"\n";
  return 1;
 }
}
