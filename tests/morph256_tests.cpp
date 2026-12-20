//256: suite morph del asalto AC-01 cableada en el trayecto pagado.
//La transformación Alondra<->Alcaudón (1.8.1: flight_rig.js RIG_TIME=3.6,
//encounter_score.js cue sheet, flight_scene.js SEAL/FOLD) ya vivía en el port
//como módulo CPU puro (ronda-245) SIN wiring. Esta ronda la cablea a los
//bordes que existen en el asalto del trayecto (ronda-250), con el reloj
//nativo del leg (MORPH_SECONDS .9) — NO el RIG_TIME 3.6 de la cinemática.
//Secuencia: (1) hojas PURAS (orden/valores verbatim, buffers y cruce por
//umbral, SEAL/FOLD .85/.76); (2) integración por el controlador (recorrida
//seed-11, igual fixture que 250/251): armar arma, alert→morph canta
//morphSeal (exactamente uno), el reloj morph canta Wings/Drum/Rail/Lock
//verbatim, fase fly en silencio morph, SettleLeg Applied canta morphFold.
//Fixture: nativo 25 (sistema 11, P4); AC instalado EN EL ASTILLERO.
#include "bench174_support.hpp"
#include "station88_support.hpp"
#include "../src/morph_sequence.hpp"
#include "../src/encounter_score.hpp"
#include "../src/sortie_model.hpp"
#include "../src/journey_controller.hpp"
#include "../src/journey_repository.hpp"
#include "../src/yard_transit.hpp"
#include <zlib.h>
#include <map>
#include <string>
namespace fs=std::filesystem;
using Phase256=expedition::Journey::Phase;
using Repo256=expedition::JourneyRepository;
using C256=expedition::JourneyController;
using A256=C256::Action;
using J256=expedition::Journey;
static int ck256n_=0;
#define ck256(cond,msg) do{++ck256n_;if(!(cond))throw std::runtime_error(std::string("256: ")+msg);}while(0)

static std::string source256(){
 auto r=parsePrototype(doorstep(native(25)));auto p=planetForRecord(r);Player e;e.spawn(p.world);SaveMeta m;int bag[5]{};
 applyPrototype(r,p.world,e,bag,&m);m.inventory=Inventory{};m.cargoHold=Inventory{32};m.credits=200;
 auto&v=m.inventory->slots;v[0]={4,60,false};v[1]={2,25,false};v[2]={2,7,true};v[3]={6,24,false};v[4]={7,24,false};v[5]={12,10,false};v[6]={13,10,false};v[7]={12,9,true};v[8]={13,9,true};v[9]={4,9,true};
 m.cargoHold->slots[31]={2,50,false};for(int i=0;i<5;++i)bag[i]=m.inventory->count(bagItemIds[i]);return serializePrototype(p.world,e,bag,&m);
}
static std::unique_ptr<J256> journey256(){
 auto j=J256::open(source256());ck256(j->context(),"256 physical boarding");
 for(int n=0;n<1000&&!j->flight().ship().seated();++n)j->stepFlight(.025);
 ck256(j->primary(),"256 ignition");
 for(int n=0;n<2000&&!j->flight().orbit();++n)j->stepFlight(.025,0,-1);
 ck256(bool(j->flight().orbit()),"256 orbit");
 auto sys=catalog::makeSystem(j->flight().orbit()->systemSeed);
 j->beginTransit(sys.yard->id);j->stepTransit(1);j->stepTransit(1);
 ck256(j->acceptArrival(),"256 ordinary S0");
 Adapter88 a{*j};capture(a);
 enter(a,"M-01");
 ck256(j->shipyardPage(true),"256 AC tab");
 ck256(j->buyAlcaudon().empty(),"256 actual paid M-01 buy");
 int slot=-1;for(int i=0;i<16;++i)if(j->evaStock().slots[size_t(i)]&&j->evaStock().slots[size_t(i)].id==alcaudon::AC_ITEM)slot=i;
 ck256(slot>=0,"256 module slot located");
 enter(a,"D0");release(a);
 ck256(j->alcaudonReason(slot).empty(),"256 install permitted aboard at the yard");
 ck256(j->alcaudonChange(slot).changed,"256 yard cabin install publishes");
 ck256(j->acceptDeparture()&&j->beginReturn(),"256 settled paid Return");
 j->stepFlight(1);j->stepFlight(1);
 ck256(j->returning().arrived(),"256 outbound clock elapsed, ship still flying");
 ck256(bool(j->orbit()),"256 in natural-travel window");
 return j;
}
static void arm256(C256&c){if(!c.view().armed)c.frame({c.view().generation,.025});}
static C256::Result cmd256(C256&c,A256 a,const std::string&id=""){arm256(c);C256::Command k;k.action=a;k.generation=c.view().generation;k.serial=c.view().lastCommand+1;k.id=id;return c.execute(k);}
static std::string disk256(const fs::path&p){std::ifstream f(p,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
static void put256(const fs::path&p,const std::string&s){std::ofstream f(p,std::ios::binary);f<<s;ck256(bool(f),"256 fixture IO");}
static void durableCheckpoint256(C256&c){if(c.view().dirty){auto cp=c.checkpoint();ck256(cp.durable,"256 checkpoint durable");}}

namespace {
std::string rebuildEnvelope(const std::string&head,const std::string&body){
 return head+std::to_string(body.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size())))+"\n"+body;
}
web::Json* prop(web::Json&v,const char*key){
 if(v.type!=web::Json::Object)return nullptr;
 for(size_t i=0;i<v.keys.size();++i)if(v.keys[i]==web::u16(key))return &v.values[i];
 return nullptr;
}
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

static const vy::sortie::OutCue* findCue(const C256::Result&r,const char*id){
 for(size_t i=0;i<r.sortieCues.size;++i)if(std::string(r.sortieCues.items[i].id)==id)return &r.sortieCues.items[i];
 return nullptr;
}
static size_t countCue(const C256::Result&r,const char*id){
 size_t n=0;for(size_t i=0;i<r.sortieCues.size;++i)if(std::string(r.sortieCues.items[i].id)==id)++n;return n;
}

int main(){
 fs::path root;
 try{
  // ===== 1) Hojas PURAS del rig (morph_sequence.hpp, 1.8.1) =====
  {
   using vy::alcaudon::MORPH_BEATS; using vy::alcaudon::SEAL_BEAT; using vy::alcaudon::FOLD_BEAT;
   ck256(vy::alcaudon::RIG_TIME==3.6,"256 RIG_TIME verbatim 3.6");
   ck256(vy::sortie::MORPH_SECONDS==.9,"256 leg morph clock stays the ronda-250 .9 s (NOT RIG_TIME)");
   ck256(MORPH_BEATS.size()==4,"256 cue sheet carries 4 beats");
   ck256(std::string(MORPH_BEATS[0].id)=="morphWings"&&MORPH_BEATS[0].at==0.25&&MORPH_BEATS[0].level==0.82&&MORPH_BEATS[0].pan==0.14,"256 morphWings verbatim .25/.82/.14");
   ck256(std::string(MORPH_BEATS[1].id)=="morphDrum"&&MORPH_BEATS[1].at==0.50&&MORPH_BEATS[1].level==0.72&&MORPH_BEATS[1].pan==-0.10,"256 morphDrum verbatim .50/.72/-.10");
   ck256(std::string(MORPH_BEATS[2].id)=="morphRail"&&MORPH_BEATS[2].at==0.75&&MORPH_BEATS[2].level==0.84&&MORPH_BEATS[2].pan==0.08,"256 morphRail verbatim .75/.84/.08");
   ck256(std::string(MORPH_BEATS[3].id)=="morphLock"&&MORPH_BEATS[3].at==0.885&&MORPH_BEATS[3].level==0.88&&MORPH_BEATS[3].pan==0.0,"256 morphLock verbatim .885/.88/0");
   ck256(std::string(SEAL_BEAT.id)=="morphSeal"&&SEAL_BEAT.level==0.85&&SEAL_BEAT.pan==0.0,"256 SEAL beat verbatim morphSeal .85/0");
   ck256(std::string(FOLD_BEAT.id)=="morphFold"&&FOLD_BEAT.level==0.76&&FOLD_BEAT.pan==0.0,"256 FOLD beat verbatim morphFold .76/0");
   // morphBeat con el reloj del trayecto (.9 s): fracciones verbatim, umbrales absolutos .225/.45/.675/.7965
   { vy::sortie::CueList o; vy::alcaudon::morphBeat(o,0.0,1.0,vy::sortie::MORPH_SECONDS);
     auto f=[&o](const char*id){for(size_t i=0;i<o.size;++i)if(std::string(o.items[i].id)==id)return &o.items[i];return (vy::sortie::OutCue*)nullptr;};
     ck256(f("morphWings")&&f("morphWings")->gain==0.82,"256 morphBeat .225 canta morphWings (.82)");
     ck256(f("morphDrum")&&f("morphDrum")->gain==0.72&&f("morphDrum")->pan==-0.10,"256 morphBeat .45 canta morphDrum (.72/-.1)");
     ck256(f("morphRail")&&f("morphRail")->gain==0.84&&f("morphRail")->pan==0.08,"256 morphBeat .675 canta morphRail (.84/.08)");
     ck256(f("morphLock")&&f("morphLock")->gain==0.88,"256 morphBeat .7965 canta morphLock (.88)");
     ck256(o.size==4,"256 morphBeat cruza los 4 umbrales en un paso entero"); }
   // Umbrales incrementales: nada canta antes de .225, cada umbral canta una vez
   { vy::sortie::CueList o; vy::alcaudon::morphBeat(o,0.0,0.2,vy::sortie::MORPH_SECONDS); ck256(o.size==0,"256 morphBeat antes de .225: silencio"); }
   { vy::sortie::CueList o; vy::alcaudon::morphBeat(o,0.2,0.5,vy::sortie::MORPH_SECONDS);
     size_t wings=0,drum=0; for(size_t i=0;i<o.size;++i){if(std::string(o.items[i].id)=="morphWings")++wings; if(std::string(o.items[i].id)=="morphDrum")++drum;}
     ck256(wings==1&&drum==1,"256 morphBeat cruza .225/.45 una vez cada uno; lock aún no"); }
   { vy::sortie::CueList o; vy::alcaudon::morphBeat(o,0.5,0.9,vy::sortie::MORPH_SECONDS);
     size_t rail=0,lock=0; for(size_t i=0;i<o.size;++i){if(std::string(o.items[i].id)=="morphRail")++rail; if(std::string(o.items[i].id)=="morphLock")++lock;}
     ck256(rail==1&&lock==1,"256 morphBeat cruza .675/.7965 en el último tramo"); }
   // Ya cruzados (prev>=at): sin repetición
   { vy::sortie::CueList o; vy::alcaudon::morphBeat(o,0.7,0.9,vy::sortie::MORPH_SECONDS);
     size_t lock=0,rail=0,drum=0; for(size_t i=0;i<o.size;++i){const std::string id=o.items[i].id;if(id=="morphLock")++lock;else if(id=="morphRail")++rail;else if(id=="morphDrum")++drum;}
     ck256(lock==1&&rail==0&&drum==0,"256 morphBeat: con prev=.7 sólo canta morphLock"); }
   { vy::sortie::CueList o; vy::alcaudon::morphBeat(o,0.8,0.9,vy::sortie::MORPH_SECONDS);
     ck256(o.size==0,"256 morphBeat: ningún umbral cruza de nuevo con prev=.8 (> .7965)"); }
   // skipAllowed sigue inerte fuera de la cinemática (rigSeen=false ⇒ nunca)
   ck256(!vy::alcaudon::skipAllowed(false,1.0),"256 skip inerte sin rigSeen (pierna sin commit)");
   ck256(!vy::alcaudon::skipAllowed(true,0.25),"256 skip respeta .25 s incluso con rigSeen");
   ck256(vy::alcaudon::skipAllowed(true,0.2501),"256 skip permitido con rigSeen y age>.25 (módulo fiel)");
   // Capture.phase viaja en la captura pre-tick (additive)
   { vy::alcaudon::Record st; st.laser=1; st.missiles=1; vy::sortie::Sortie f; f.sim=false; f.stock=&st; f.phase="alert";
     vy::sortie::Capture c=vy::sortie::sortieCapture(f); ck256(c.phase=="alert"&&!c.fly&&!c.boarding,"256 Capture recoge la fase pre-tick"); }
  }

  // ===== 2) Integración por el controlador (recorrida seed-11) =====
  root=fs::temp_directory_path()/("morph256-"+std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root/"store");
  const fs::path file=root/"store"/"journey.vyjourney";
  auto j=journey256();
  Repo256 repo((root/"store").string());auto born=repo.save(*j,"",Repo256::Fault::None);
  ck256(born.published,"256 fixture baseline published");
  {
   auto c=C256::resume((root/"store").string());
   // ===== A: pacífica — sin cues morph =====
   const double noiseA=vy::sortie::legNoise(11,1,"P4","P5L0");
   ck256(noiseA>=0.25,"256 fixture signal stays pacific (recomputed in-test)");
   auto go=cmd256(*c,A256::BeginTransit,"P5L0");
   ck256(go.published,"256 pacific transit publishes through the controller");
   arm256(*c);
   auto fa=c->frame({c->view().generation,1.0});ck256(fa.code==C256::Code::Applied,"256 pacific frame applies");ck256(fa.sortieCues.size==0,"256 pacific frame emits NO morph cues");
   auto cancelA=cmd256(*c,A256::CancelTransit);
   ck256(cancelA.published,"256 pacific leg cancels (window stays at P4)");

   // ===== B: contacto — morph canta =====
   const double noiseB=vy::sortie::legNoise(11,2,"P4","P5L0");
   ck256(noiseB<0.25,"256 fixture signal decides contact (recomputed in-test)");
   auto go2=cmd256(*c,A256::BeginTransit,"P5L0");
   ck256(go2.published&&c->journey().flightLog().serial==2,"256 contact leg publishes with serial 2");
   arm256(*c);
   auto fb1=c->frame({c->view().generation,1.0});
   ck256(fb1.sortieCues.size==0,"256 leg before the .55: no cues");
   auto fb2=c->frame({c->view().generation,1.0});
   ck256(c->journey().legAir()!=nullptr,"256 the .55 arms the sortie automatically");
   ck256(fb2.sortieCues.size==0,"256 the arming frame only arms — no cue yet");
   auto fb3=c->frame({c->view().generation,1.0});
   ck256(c->journey().legAir()&&c->journey().legAir()->phase=="morph","256 alert clock matures into morph");
   ck256(countCue(fb3,"morphSeal")==1,"256 the alert→morph edge sings morphSeal exactly once");
   {const auto*seal=findCue(fb3,"morphSeal");ck256(seal&&seal->gain==0.85&&seal->pan==0.0,"256 morphSeal verbatim (.85, 0)");}
   ck256(countCue(fb3,"morphWings")==0&&countCue(fb3,"morphDrum")==0,"256 the seal edge never leaks wing cues");
   auto fb4=c->frame({c->view().generation,1.0});
   ck256(c->journey().legAir()&&c->journey().legAir()->phase=="fly","256 morph clock matures into fly");
   ck256(countCue(fb4,"morphWings")==1&&countCue(fb4,"morphDrum")==1&&countCue(fb4,"morphRail")==1&&countCue(fb4,"morphLock")==1,"256 one full frame crosses the 4 morph beats");
   {const auto*wings=findCue(fb4,"morphWings");ck256(wings&&wings->gain==0.82&&wings->pan==0.14,"256 morphWings verbatim (.82, .14)");}
   {const auto*drum=findCue(fb4,"morphDrum");ck256(drum&&drum->gain==0.72&&drum->pan==-0.10,"256 morphDrum verbatim (.72, -.10)");}
   {const auto*rail=findCue(fb4,"morphRail");ck256(rail&&rail->gain==0.84&&rail->pan==0.08,"256 morphRail verbatim (.84, .08)");}
   {const auto*lock=findCue(fb4,"morphLock");ck256(lock&&lock->gain==0.88&&lock->pan==0.0,"256 morphLock verbatim (.88, 0)");}
   // Orden del cue sheet preservado dentro del frame
   {const vy::sortie::CueList&q=fb4.sortieCues;
    auto idx=[&q](const char*id){for(size_t i=0;i<q.size;++i)if(std::string(q.items[i].id)==id)return int(i);return -1;};
    ck256(idx("morphWings")>=0&&idx("morphWings")<idx("morphDrum")&&idx("morphDrum")<idx("morphRail")&&idx("morphRail")<idx("morphLock"),"256 beats keep the 1.8.1 sheet order within the frame");}
   const auto*air0=c->journey().legAir();
   const double hullStart=air0&&air0->stock?air0->stock->hull:-1.0;
   int morphCueCount=0; int guardB=0; std::string resultB;
   while(guardB++<4000){
    auto r=c->frame({c->view().generation,.05,0,0,true,false});
    for(size_t i=0;i<r.sortieCues.size;++i){const char*id=r.sortieCues.items[i].id;
     if(!std::string(id).rfind("morph",0)) ++morphCueCount;}
    const auto*air=c->journey().legAir();
    if(!air){resultB="air-lost";break;}
    if(air->phase=="result"){resultB=air->result;break;}
   }
   ck256(resultB=="won"||resultB=="lost","256 the fight resolves");
   ck256(morphCueCount==0,"256 fly frames never emit morph cues (rig yielded)");
   auto settledB=cmd256(*c,A256::SettleLeg,resultB);
   ck256(settledB.published&&settledB.durable,"256 combat settlement publishes durably");
   ck256(countCue(settledB,"morphFold")==1,"256 SettleLeg Applied sings morphFold exactly once");
   {const auto*fold=findCue(settledB,"morphFold");ck256(fold&&fold->gain==0.76&&fold->pan==0.0,"256 morphFold verbatim (.76, 0)");}
   auto cancelB=cmd256(*c,A256::CancelTransit);
   ck256(cancelB.published,"256 the settled leg cancels (window stays at P4)");

   // ===== C: abordaje en seco — morphFold también al liquidar «boarded» =====
   const double noiseC=vy::sortie::legNoise(11,3,"P4","P3L0");
   ck256(noiseC<0.25,"256 fixture signal decides contact on the third leg (recomputed in-test)");
   auto go3=cmd256(*c,A256::BeginTransit,"P3L0");
   ck256(go3.published&&c->journey().flightLog().serial==3,"256 third leg publishes with serial 3");
   arm256(*c);
   c->frame({c->view().generation,1.0});
   c->frame({c->view().generation,1.0}); // .55 auto-arm
   durableCheckpoint256(*c);
   put256(file,craftBoardingAlcaudon(disk256(file))); // dotación seca + casco/escudo sanados
  }
  {
   auto c=C256::resume((root/"store").string());
   auto boarding=cmd256(*c,A256::BeginBoarding);
   ck256(boarding.published&&boarding.durable,"256 dry-flight boarding publishes durably");
   ck256(countCue(boarding,"morphFold")==0,"256 BeginBoarding never sings morphFold (the Alcaudón is still out)");
   arm256(*c);
   c->frame({c->view().generation,1.0});
   c->frame({c->view().generation,1.0});
   c->frame({c->view().generation,1.0});
   auto settledC=cmd256(*c,A256::SettleLeg,"boarded");
   ck256(settledC.published&&settledC.durable,"256 boarded settlement publishes durably");
   ck256(countCue(settledC,"morphFold")==1,"256 boarded settlement sings morphFold exactly once");
   auto cancelC=cmd256(*c,A256::CancelTransit);
   ck256(cancelC.published,"256 the boarded leg cancels (window stays at P4)");
   ck256(c->journey().flightLog().serial==3,"256 serial preserved across boarding and cancel");
  }
  fs::remove_all(root);
  std::cout<<"MORPH256_CPU_PASS checks="<<ck256n_<<"\n";
  return 0;
 }catch(const std::exception&e){
  std::cerr<<"MORPH256_CPU_FAIL "<<e.what()<<"\n";
  return 1;
 }
}
