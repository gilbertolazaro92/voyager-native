//280: visitabilidad de planetas fortaleza (sub-bloque 2). Pruebas CPU de la
// pierna pagada real hacia una fortaleza del sistema 11 (P1: plan 5/3/3):
//   Golpe 1 (serial 1, P4→P1 ships): ticket.siege fuerza el contacto aun con
//     señal pacífica; victoria artesanal ⇒ settle won marca «ships» en el
//     registro; arribo con la órbita aún sellada (primary() deniega).
//   Golpe 2 (serial 3, →P1 sats): la fase pendiente manda (morph = sats).
//   Golpe 3 (serial 5, →P1 guns): boss cañones; «Aterrizar en estación»
//     (requestFortressLanding) arma stationLanding; tras el descenso el won
//     liquida con la bandera viva, deja la órbita limpia y persiste
//     siegeProgress en disco (roundtrip exacto).
//285: el arribo con landFortress entra en la F0 (fase Station interior), no
//     en Return de vuelo; primary() cede el paso a la estación F0.
// + roster danger-0 fortaleza (patrol.js 1.8.4): guarnición/rueda surface.
//
#include "bench174_support.hpp"
#include "../src/blockade.hpp"
#include "../src/catalog_surface_game.hpp"
#include "../src/sortie_model.hpp"
#include "../src/journey_repository.hpp"
#include <zlib.h>
using Phase280=expedition::Journey::Phase;
using Repo280=expedition::JourneyRepository;
using Tx280=expedition::JourneyTransaction;
static int ck280n_=0;
#define ck280(cond,msg) do{++ck280n_;if(!(cond))throw std::runtime_error(std::string("280: ")+msg);}while(0)

static std::string source280(){
 auto r=parsePrototype(doorstep(native(25)));auto p=planetForRecord(r);Player e;e.spawn(p.world);SaveMeta m;int bag[5]{};
 applyPrototype(r,p.world,e,bag,&m);m.inventory=Inventory{};m.cargoHold=Inventory{32};m.credits=200;
 auto&v=m.inventory->slots;v[0]={4,60,false};v[1]={2,25,false};v[2]={2,7,true};v[3]={6,24,false};v[4]={7,24,false};v[5]={12,10,false};v[6]={13,10,false};v[7]={12,9,true};v[8]={13,9,true};v[9]={4,9,true};
 m.cargoHold->slots[31]={2,50,false};for(int i=0;i<5;++i)bag[i]=m.inventory->count(bagItemIds[i]);return serializePrototype(p.world,e,bag,&m);
}
// Misma partida real que sortie248: tablero P4 → S0 → AC instalado → ventana
// de viaje natural con el Alcaudón a bordo (único punto de instalación).
static std::unique_ptr<J88> journey280(){
 auto j=J88::open(source280());ck280(j->context(),"280 physical boarding");
 for(int n=0;n<1000&&!j->flight().ship().seated();++n)j->stepFlight(.025);
 ck280(j->primary(),"280 ignition");
 for(int n=0;n<2000&&!j->flight().orbit();++n)j->stepFlight(.025,0,-1);
 ck280(bool(j->flight().orbit()),"280 orbit");
 auto sys=catalog::makeSystem(j->flight().orbit()->systemSeed);
 j->beginTransit(sys.yard->id);j->stepTransit(1);j->stepTransit(1);
 ck280(j->acceptArrival(),"280 ordinary S0");
 Adapter88 a{*j};capture(a);
 enter(a,"M-01");
 ck280(j->shipyardPage(true),"280 AC tab");
 ck280(j->buyAlcaudon().empty(),"280 actual paid M-01 buy");
 int slot=-1;for(int i=0;i<16;++i)if(j->evaStock().slots[size_t(i)]&&j->evaStock().slots[size_t(i)].id==alcaudon::AC_ITEM)slot=i;
 ck280(slot>=0,"280 module slot located");
 enter(a,"D0");release(a);
 ck280(j->alcaudonReason(slot).empty(),"280 install permitted aboard at the yard");
 ck280(j->alcaudonChange(slot).changed,"280 yard cabin install publishes");
 ck280(j->acceptDeparture()&&j->beginReturn(),"280 settled paid Return");
 j->stepFlight(1);j->stepFlight(1);
 ck280(j->returning().arrived(),"280 outbound clock elapsed, ship still flying");
 ck280(bool(j->orbit()),"280 in natural-travel window");
 return j;
}
static std::unique_ptr<J88> load280(Repo280&repo){std::unique_ptr<J88> live;repo.loadInto(live);return live;}

// Reescritura acotada del sobre (como sortie248): fabrica el frame de victoria
// (result/won con issued==down==metalKills==meta de la fase de asedio).
namespace {
std::string rebuildEnvelope280(const std::string&head,const std::string&body){
 return head+std::to_string(body.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size())))+"\n"+body;
}
web::Json* prop280(web::Json&v,const char*key){
 if(v.type!=web::Json::Object)return nullptr;
 for(size_t i=0;i<v.keys.size();++i)if(v.keys[i]==web::u16(key))return &v.values[i];
 return nullptr;
}
bool craftAir280(web::Json&leg,int goal){
 web::Json*air=prop280(leg,"air");if(!air)return false;
 auto setNum=[&](const char*k,double v){air->put(web::u16(k),catalog::json(v));};
 air->put(web::u16("phase"),catalog::json("result"));
 air->put(web::u16("result"),catalog::json("won"));
 setNum("issued",goal);setNum("down",goal);setNum("metalKills",goal);setNum("age",2.0);setNum("clock",5.0);
 return true;
}
std::string craftVictory280(const std::string&raw,int goal){
 auto nl1=raw.find('\n'),nl2=raw.find('\n',nl1+1),nl3=raw.find('\n',nl2+1);
 std::string head=raw.substr(0,nl1+1),body=raw.substr(nl3+1);
 web::Parser parser{body};auto j=parser.parse();
 bool ok=false;
 if(web::Json*st=prop280(j,"state")){
  if(web::Json*leg=prop280(*st,"leg"))ok=craftAir280(*leg,goal);
  else if(web::Json*local=prop280(*st,"local"))if(local->type==web::Json::String){
   std::string s=web::narrow(local->string);
   try{local->string=web::u16(craftVictory280(s,goal));ok=true;}catch(...){ok=false;}
  }
 }
 if(!ok)throw std::runtime_error("280 crafted victory needs an air frame");
 return rebuildEnvelope280(head,web::stringify(j));
}
catalog::J bodyJ280(const catalog::Celestial&b){
 auto j=catalog::object();
 catalog::put(j,"id",catalog::json(b.id));
 catalog::put(j,"danger",catalog::json(double(b.danger)));
 catalog::put(j,"widthTiles",catalog::json(double(b.width)));
 catalog::put(j,"seed",catalog::json(double(b.seed)));
 if(b.fortress.value_or(false))catalog::put(j,"fortress",catalog::json(true));
 return j;
}
} // namespace

// Destino pacífico sin contacto para piernas de recolocación: cuerpo natural
// no fortaleza con señal >= .25 para el serial que la pierna va a consumir.
static std::string pickAway280(const J88&j,uint32_t serial){
 auto at=*j.orbit();auto sys=catalog::makeSystem(at.systemSeed);
 for(auto&b:sys.bodies){
  if(b.id==at.body||b.fortress.value_or(false))continue;
  if(b.kind!="planeta"&&b.kind!="luna")continue;
  if(vy::sortie::legNoise(at.systemSeed,serial,at.body,b.id)>=0.25)return b.id;
 }
 throw std::runtime_error("280 no peaceful relocation body");
}

// Una pierna de asedio completa: tránsito publicado → contacto armado →
// frame de victoria publicado → liquidación won investigada por el llamador.
// Devuelve el owner vivo recargado con el frame result/won en disco.
static std::unique_ptr<J88> siegeLeg280(std::unique_ptr<J88>&j,Repo280&repo,const std::string&dest,const std::string&key,int goal){
 const uint32_t serialBefore=j->flightLog().serial;
 auto go=Tx280::beginTransitInto(j,repo,repo.load().token,dest,Repo280::Fault::None);
 ck280(go.published,"280 siege transit publishes toward the fortress");
 ck280(j->flightLog().serial==serialBefore+1,"280 leg consumes exactly one serial");
 auto*tk=j->legTicket();
 ck280(tk&&tk->contact&&tk->siegeBody==dest&&tk->siegeKey==key&&tk->settled.empty()&&!tk->landFortress,
       "280 ticket carries the pending siege phase (contact forced by the siege)");
 j->makeContact();
 ck280(j->legAir()&&j->legAir()->phase=="alert"&&j->legAir()->siegeBody==dest&&j->legAir()->siegeKey==key&&j->legAir()->goal==goal,
       "280 contact armed with the phase foe/goal from the plan");
 if(key=="guns")ck280(j->legAir()->boss&&j->legAir()->foe=="canon","280 guns phase enters as a mounted boss");
 auto armed=repo.save(*j,repo.load().token,Repo280::Fault::None);
 ck280(armed.published,"280 armed siege frame persists");
 {
 auto craftedRaw=craftVictory280(Ar88::encode(*j),goal);
 auto candidate=Ar88::decode(craftedRaw);
  ck280(candidate&&candidate->legAir()&&candidate->legAir()->phase=="result"&&candidate->legAir()->result=="won",
        "280 crafted siege victory decodes with recomputed won");
  ck280(candidate->legAir()->down==goal,"280 every foe of the phase is down");
  if(key=="guns")ck280(candidate->legAir()->boss,"280 restored guns frame remounts the boss canonically");
  auto saved=repo.save(*candidate,repo.load().token,Repo280::Fault::None);
  ck280(saved.published,"280 crafted siege victory publishes");
 }
 auto live=load280(repo);
 ck280(live->legAir()&&live->legAir()->phase=="result"&&live->legAir()->result=="won","280 siege result reloads armed");
 return live;
}

static void arrive280(std::unique_ptr<J88>&j,Repo280&repo){
 auto s1=Tx280::stepTransitInto(j,repo,repo.load().token,1.0);
 auto s2=Tx280::stepTransitInto(j,repo,repo.load().token,1.0);
 ck280(s1.published&&s2.published,"280 leg advances to arrival");
 auto arrived=Tx280::arriveInto(j,repo,repo.load().token);
 ck280(arrived.published&&!j->naturalPassage(),"280 arrival publishes and consumes the leg");
}
static void awayLeg280(std::unique_ptr<J88>&j,Repo280&repo){
 j->stepFlight(1);j->stepFlight(1);
 ck280(bool(j->orbit()),"280 fresh natural-travel window after arrival");
 const uint32_t serial=j->flightLog().serial+1;
 std::string dest=pickAway280(*j,serial);
 auto go=Tx280::beginTransitInto(j,repo,repo.load().token,dest,Repo280::Fault::None);
 ck280(go.published,"280 relocation transit publishes");
 arrive280(j,repo);
}

int main(){
 fs::path root;
 try{
  root=fs::temp_directory_path()/("fort280-"+std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root);
  Repo280 repo(root.string());
  auto j=journey280();
  auto born=repo.save(*j,"",Repo280::Fault::None);ck280(born.published,"280 baseline published");
  auto seed11=catalog::makeSystem(11);
  const catalog::Celestial*p1=nullptr;for(auto&b:seed11.bodies)if(b.id=="P1")p1=&b;
  ck280(p1&&p1->fortress.value_or(false),"280 fixture: P1 is a fortress planet in system 11");
  auto plan=vy::blockade::blockadePlan(bodyJ280(*p1),11);
  ck280(plan&&plan->counts.ships>0&&plan->counts.sats>0&&plan->counts.guns>0,"280 fixture: three-phase plan");
  ck280(j->siegeSealed(*p1,11),"280 fortress orbit starts sealed");
  ck280(vy::sortie::legNoise(11,1,"P4","P1")>=0.25,"280 fixture signal would be pacific (the siege forces contact)");

  // ===== Golpe 1: ships (serial 1) ======================================
  {
   auto live=siegeLeg280(j,repo,"P1","ships",plan->counts.ships);
   ck280(!live->requestFortressLanding(),"280 landing is only offered on the guns phase");
   auto settled=Tx280::settleLegInto(live,repo,repo.load().token,"won",true,Repo280::Fault::None);
   ck280(settled.published,"280 ships settlement publishes");
   ck280(live->legTicket()->settled=="won"&&!live->legTicket()->landFortress,"280 ships won recorded without landing flag");
   ck280(live->siegeCleared("P1")==std::vector<std::string>{"ships"},"280 ships phase marked in the voyage record");
   ck280(live->siegeSealed(*p1,11),"280 orbit stays sealed after ships (sats/guns pending)");
   arrive280(live,repo);
   ck280(!live->primary(),"280 landing denied while the orbit is sealed (fortLandDenied guard)");
   j=std::move(live);
  }
  awayLeg280(j,repo); // serial 2
  ck280(j->flightLog().serial==2,"280 relocation consumed serial 2");

  // ===== Golpe 2: sats (serial 3) =======================================
  {
   auto live=siegeLeg280(j,repo,"P1","sats",plan->counts.sats);
   auto settled=Tx280::settleLegInto(live,repo,repo.load().token,"won",true,Repo280::Fault::None);
   ck280(settled.published,"280 sats settlement publishes");
   ck280(live->siegeCleared("P1")==std::vector<std::string>({"ships","sats"}),"280 sats phase marked after ships");
   arrive280(live,repo);
   ck280(!live->primary(),"280 landing still denied with guns pending");
   // El progreso sobrevive el disco: recarga exacta y raíz siegeProgress.
   auto saved=repo.save(*live,repo.load().token,Repo280::Fault::None);
   ck280(saved.published,"280 post-sats journey publishes");
   ck280(repo.load().token.find("\"siegeProgress\"")!=std::string::npos,"280 disk carries the siegeProgress root");
   auto twin=load280(repo);
   ck280(twin->siegeCleared("P1")==std::vector<std::string>({"ships","sats"}),"280 cleared phases survive save/load");
   ck280(Ar88::encode(*twin)==Ar88::encode(*live),"280 joint archive roundtrip exact with siege progress");
   j=std::move(twin);
  }
  awayLeg280(j,repo); // serial 4
  ck280(j->flightLog().serial==4,"280 relocation consumed serial 4");

  // ===== Golpe 3: guns + aterrizaje en estación (serial 5) =============
  {
   auto live=siegeLeg280(j,repo,"P1","guns",plan->counts.guns);
   ck280(live->requestFortressLanding(),"280 «Aterrizar en estación» arms on result/won/guns");
   ck280(live->legTicket()->landFortress&&live->legAir()->phase=="stationLanding","280 flag set and frame descending");
   ck280(!live->requestFortressLanding(),"280 landing cannot be armed twice");
   {
    auto back=Ar88::decode(Ar88::encode(*live));
    ck280(back->legTicket()->landFortress&&back->legAir()->phase=="stationLanding"&&back->legAir()->result=="won",
          "280 landing state survives an exact save/load roundtrip");
   }
   live->sortieTick(3.7,vy::sortie::Command{});
   ck280(live->legAir()->phase=="result"&&live->legAir()->result=="won","280 descent completes back to result/won");
   auto settled=Tx280::settleLegInto(live,repo,repo.load().token,"won",true,Repo280::Fault::None);
   ck280(settled.published,"280 guns settlement publishes after the descent");
   ck280(live->legTicket()->settled=="won"&&live->legTicket()->landFortress,"280 landing flag survives the won settlement");
   ck280(live->siegeCleared("P1")==std::vector<std::string>({"ships","sats","guns"}),"280 all three phases cleared in order");
   ck280(!live->siegeSealed(*p1,11),"280 orbit clean after guns");
   arrive280(live,repo);
   //285: con la órbita limpia, stationLanding deja la partida DENTRO de la
   //fortaleza (fase Station F0); el vuelo/primary() sólo vuelve tras salir.
   ck280(live->phase()==J88::Phase::Station&&live->station().fortress(),"285 clean-orbit landing enters the F0 interior");
   auto saved=repo.save(*live,repo.load().token,Repo280::Fault::None);
   ck280(saved.published,"280 clean journey publishes");
   auto twin=load280(repo);
   ck280(twin->siegeCleared("P1")==std::vector<std::string>({"ships","sats","guns"})&&!twin->siegeSealed(*p1,11),
         "280 full clearance survives save/load");
   ck280(Ar88::encode(*twin)==Ar88::encode(*live),"280 final archive roundtrip exact");
   j=std::move(live);
  }
  ck280(j->flightLog().serial==5,"280 five legs consumed five serials, none reused");

  // ===== Roster danger-0 fortaleza (patrol.js 1.8.4) ====================
  {
   auto o=catalog::selectedOrigin(11,"P1");auto p=catalog::originPlanet(o);
   auto body=catalog::originBody(o);ck280(body.fortress.value_or(false),"280 roster fixture is a fortress");
   auto landing=ship::berth(p.world,p.trees,p.world.spawnX+6*TILE);
   double foot=ship::foot(p.world,landing);
   auto calm=body;calm.danger=0;
   auto roster=field::createRoster(p.world,calm,foot,std::nullopt);
   ck280(!roster.empty()&&roster.size()<=40,"280 danger-0 fortress marshals a surface garrison");
   bool guardian=false;int wheels=0;
   for(auto&r:roster){if(!r.cave&&!r.wheel)guardian=true;if(!r.cave&&r.wheel)++wheels;}
   ck280(guardian,"280 danger-0 fortress keeps its surface guardian");
   ck280(wheels>0,"280 danger-0 fortress marshals a surface wheel");
   // La rueda surface usa base 2 (patrol.js) en danger0 fortaleza; con danger2
   // la cuota legada ×5 conserva base 1 (snapshot native29): menos ruedas.
   auto roster2=field::createRoster(p.world,body,foot,std::nullopt);
   int wheels2=0;for(auto&r:roster2)if(!r.cave&&r.wheel)++wheels2;
   ck280(wheels>wheels2,"280 danger-0 fortress wheel quota (base 2) exceeds the danger-2 legacy quota (base 1)");
   auto calmPlain=p1?catalog::originBody(catalog::selectedOrigin(11,"P4")):body;
   auto empty=field::createRoster(p.world,calmPlain,foot,std::nullopt);
   // P4 (danger0, no fortaleza) con el mundo de P1: sin guarnición ni rueda.
   bool anySurface=false;for(auto&r:empty)if(!r.cave)anySurface=true;
   ck280(!anySurface,"280 danger-0 non-fortress marshals no surface patrol");
  }

  std::cout<<"FORT280_CPU_PASS checks="<<ck280n_<<" seed=11 fortress=P1 serials=5\n";
  fs::remove_all(root);
  return 0;
 }catch(const std::exception&e){
  std::cerr<<"FORT280_CPU_FAIL "<<e.what()<<"\n";
  return 1;
 }
}
