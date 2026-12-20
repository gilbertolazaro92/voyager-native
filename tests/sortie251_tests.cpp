//251: audio del asalto/abordaje — port verbatim de encounter_score.js 1.6.7
//(sortieSounds / boardingBeat) cableado al viaje pagado: los bordes del
//encuentro se platean en Result::sortieCues desde el controlador y los
//reproduce JourneyAudio bajo el gate audible/sin pausa/sin bloqueo.
//
//Secuencia: (1) hojas PURAS del tablero (deltas exactos, bordes exactos);
//(2) integración por el controlador con seed-11 (mismo fixtures/recorrida que
//la ronda-250): pierna pacífica — ningún frame emite cues; combate REAL —
//el tablero canta (acRay / acIncoming / acImpact / reactorBurst cuando hay
//bajas); BeginBoarding Applied — boardApproach (boardTime>1); ventana de
//abordaje — boardClamp → boardTransfer → manifestSeal en sus fracciones
//verbatim .38/.61/1.0.
//
//Fixture: nativo 25 (sistema 11, P4); AC instalado EN EL ASTILLERO.
#include "bench174_support.hpp"
#include "station88_support.hpp"
#include "../src/morph_sequence.hpp"
#include "../src/sortie_model.hpp"
#include "../src/encounter_score.hpp"
#include "../src/journey_controller.hpp"
#include "../src/journey_repository.hpp"
#include "../src/yard_transit.hpp"
#include <zlib.h>
#include <map>
namespace fs=std::filesystem;
using Phase251=expedition::Journey::Phase;
using Repo251=expedition::JourneyRepository;
using C251=expedition::JourneyController;
using A251=C251::Action;
using J251=expedition::Journey;
static int ck251n_=0;
#define ck251(cond,msg) do{++ck251n_;if(!(cond))throw std::runtime_error(std::string("251: ")+msg);}while(0)

static std::string source251(){
 auto r=parsePrototype(doorstep(native(25)));auto p=planetForRecord(r);Player e;e.spawn(p.world);SaveMeta m;int bag[5]{};
 applyPrototype(r,p.world,e,bag,&m);m.inventory=Inventory{};m.cargoHold=Inventory{32};m.credits=200;
 auto&v=m.inventory->slots;v[0]={4,60,false};v[1]={2,25,false};v[2]={2,7,true};v[3]={6,24,false};v[4]={7,24,false};v[5]={12,10,false};v[6]={13,10,false};v[7]={12,9,true};v[8]={13,9,true};v[9]={4,9,true};
 m.cargoHold->slots[31]={2,50,false};for(int i=0;i<5;++i)bag[i]=m.inventory->count(bagItemIds[i]);return serializePrototype(p.world,e,bag,&m);
}
static std::unique_ptr<J251> journey251(){
 auto j=J251::open(source251());ck251(j->context(),"251 physical boarding");
 for(int n=0;n<1000&&!j->flight().ship().seated();++n)j->stepFlight(.025);
 ck251(j->primary(),"251 ignition");
 for(int n=0;n<2000&&!j->flight().orbit();++n)j->stepFlight(.025,0,-1);
 ck251(bool(j->flight().orbit()),"251 orbit");
 auto sys=catalog::makeSystem(j->flight().orbit()->systemSeed);
 j->beginTransit(sys.yard->id);j->stepTransit(1);j->stepTransit(1);
 ck251(j->acceptArrival(),"251 ordinary S0");
 Adapter88 a{*j};capture(a);
 enter(a,"M-01");
 ck251(j->shipyardPage(true),"251 AC tab");
 ck251(j->buyAlcaudon().empty(),"251 actual paid M-01 buy");
 int slot=-1;for(int i=0;i<16;++i)if(j->evaStock().slots[size_t(i)]&&j->evaStock().slots[size_t(i)].id==alcaudon::AC_ITEM)slot=i;
 ck251(slot>=0,"251 module slot located");
 enter(a,"D0");release(a);
 ck251(j->alcaudonReason(slot).empty(),"251 install permitted aboard at the yard");
 ck251(j->alcaudonChange(slot).changed,"251 yard cabin install publishes");
 ck251(j->acceptDeparture()&&j->beginReturn(),"251 settled paid Return");
 j->stepFlight(1);j->stepFlight(1);
 ck251(j->returning().arrived(),"251 outbound clock elapsed, ship still flying");
 ck251(bool(j->orbit()),"251 in natural-travel window");
 return j;
}
static void arm251(C251&c){if(!c.view().armed)c.frame({c.view().generation,.025});}
static C251::Result cmd251(C251&c,A251 a,const std::string&id=""){arm251(c);C251::Command k;k.action=a;k.generation=c.view().generation;k.serial=c.view().lastCommand+1;k.id=id;return c.execute(k);}
static std::string disk251(const fs::path&p){std::ifstream f(p,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
static void put251(const fs::path&p,const std::string&s){std::ofstream f(p,std::ios::binary);f<<s;ck251(bool(f),"251 fixture IO");}
static void durableCheckpoint251(C251&c){if(c.view().dirty){auto cp=c.checkpoint();ck251(cp.durable,"251 checkpoint durable");}}

namespace {
std::string rebuildEnvelope(const std::string&head,const std::string&body){
 return head+std::to_string(body.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size())))+"\n"+body;
}
web::Json* prop(web::Json&v,const char*key){
 if(v.type!=web::Json::Object)return nullptr;
 for(size_t i=0;i<v.keys.size();++i)if(v.keys[i]==web::u16(key))return &v.values[i];
 return nullptr;
}
// Dotación seca + casco/escudo sanados (mismo craft que la ronda-250):
// abordaje en seco garantizado sin depender del resultado del combate.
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

static const vy::sortie::OutCue* findCue(const C251::Result&r,const char*id){
 for(size_t i=0;i<r.sortieCues.size;++i)if(std::string(r.sortieCues.items[i].id)==id)return &r.sortieCues.items[i];
 return nullptr;
}
static bool hasCue(const std::map<std::string,int>&m,const char*id){auto it=m.find(id);return it!=m.end()&&it->second>0;}

int main(){
 fs::path root;
 try{
  // ===== 1) Hojas PURAS del tablero (encounter_score.js verbatim) =====
  {
   using vy::sortie::Sortie; using vy::sortie::Capture; using vy::sortie::CueList;
   vy::alcaudon::Record stock;stock.laser=2;stock.missiles=1;stock.hull=82;stock.shield=40;
   Sortie f;f.sim=false;f.phase="fly";f.stock=&stock;f.x=81;f.y=108;
   f.bolts.push_back(vy::sortie::Bolt{});   // k='l', age 0+dt tras tick — no es 'e'
   {vy::sortie::Bolt b;b.k='e';b.age=0.05;f.bolts.push_back(b);} // enemigo NACE este tick
   {vy::sortie::Bolt b;b.k='e';b.age=0.40;f.bolts.push_back(b);} // viejo: NO canta
   f.down=2;
   vy::sortie::Spark s1;s1.x=200;f.sparks.push_back(s1);          // pan  0
   vy::sortie::Spark s2;s2.x=10;f.sparks.push_back(s2);           // pan -1 → clamp -.8
   Capture pre;pre.laser=3;pre.missiles=2;pre.hull=100;pre.shield=50;pre.down=0;pre.fly=true;
   CueList out;vy::sortie::sortieSounds(out,f,pre,0.05);
   auto finds=[&out](const char*id){for(size_t i=0;i<out.size;++i)if(std::string(out.items[i].id)==id)return &out.items[i];return (vy::sortie::OutCue*)nullptr;};
   ck251(finds("acRay")&&finds("acRay")->gain==0.51&&finds("acRay")->pan==-0.32,"251 sortieSounds: acRay verbatim (gain .51 pan -.32)");
   ck251(finds("acSeeker")&&finds("acSeeker")->gain==0.65&&finds("acSeeker")->pan==-0.24,"251 sortieSounds: acSeeker verbatim (gain .65 pan -.24)");
   int incoming=0;for(size_t i=0;i<out.size;++i)if(std::string(out.items[i].id)=="acIncoming"){++incoming;ck251(out.items[i].gain==0.39&&out.items[i].pan==0.48,"251 sortieSounds: acIncoming verbatim (gain .39 pan .48)");}
   ck251(incoming==1,"251 sortieSounds: acIncoming SOLO para bolos 'e' con age==dt (nacidos este tick)");
   int bursts=0;for(size_t i=0;i<out.size;++i)if(std::string(out.items[i].id)=="reactorBurst"){++bursts;ck251(out.items[i].gain==0.72,"251 sortieSounds: reactorBurst gain .72 verbatim");ck251(out.items[i].pan>=-0.8&&out.items[i].pan<=0.8,"251 sortieSounds: reactorBurst pan clamped [-.8,.8]");}
   ck251(bursts==2,"251 sortieSounds: reactorBurst por baja (slice(-kills))");
   ck251(finds("acImpact")&&finds("acImpact")->gain==0.82&&finds("acImpact")->pan==-0.21,"251 sortieSounds: acImpact con baja de casco (0.82, pan -.21)");
   // Blindado sólo (escudo cae, casco intacto): gain .6
   {vy::alcaudon::Record st;st.laser=2;st.missiles=1;st.hull=100;st.shield=10;Sortie g;g.sim=false;g.stock=&st;g.phase="fly";Capture p;p.laser=2;p.missiles=1;p.hull=100;p.shield=50;p.down=0;CueList o;vy::sortie::sortieSounds(o,g,p,0.05);bool found=false;for(size_t i=0;i<o.size;++i)if(std::string(o.items[i].id)=="acImpact"){found=true;ck251(o.items[i].gain==0.6,"251 sortieSounds: acImpact con escudo solo (0.6, pan -.21)");}ck251(found,"251 sortieSounds: escudo dañado dispara acImpact");}
   // Sin deltas: silencio
   {vy::alcaudon::Record st;st.laser=2;st.missiles=1;st.hull=100;st.shield=50;Sortie g;g.sim=false;g.stock=&st;g.phase="fly";Capture p;p.laser=2;p.missiles=1;p.hull=100;p.shield=50;p.down=0;CueList o;vy::sortie::sortieSounds(o,g,p,0.05);ck251(o.size==0,"251 sortieSounds: sin deltas no canta nada");}
   // boardingBeat — duración normal 2.8 (.38→1.064 / .61→1.708 / 1→2.8)
   {CueList o;vy::sortie::boardingBeat(o,0.0,1.0,2.8);ck251(o.size==0,"251 boardingBeat: antes del primer umbral no canta");}
   {CueList o;vy::sortie::boardingBeat(o,1.0,2.0,2.8);auto f=[&o](const char*id){for(size_t i=0;i<o.size;++i)if(std::string(o.items[i].id)==id)return &o.items[i];return (vy::sortie::OutCue*)nullptr;};
    ck251(f("boardClamp")&&f("boardClamp")->gain==0.69&&f("boardClamp")->pan==-0.11,"251 boardingBeat: boardClamp en .38 (0.69, -.11)");
    ck251(f("boardTransfer")&&f("boardTransfer")->gain==0.55&&f("boardTransfer")->pan==0.18,"251 boardingBeat: boardTransfer en .61 (0.55, .18)");
    ck251(!f("manifestSeal"),"251 boardingBeat: manifestSeal aún no cruza");}
   {CueList o;vy::sortie::boardingBeat(o,2.0,2.8,2.8);auto f=[&o](const char*id){for(size_t i=0;i<o.size;++i)if(std::string(o.items[i].id)==id)return &o.items[i];return (vy::sortie::OutCue*)nullptr;};
    ck251(f("manifestSeal")&&f("manifestSeal")->gain==0.52&&f("manifestSeal")->pan==0.0,"251 boardingBeat: manifestSeal en 1.0 (0.52, 0)");}
   // Ventana corta (<1): sólo manifestSeal
   {CueList o;vy::sortie::boardingBeat(o,0.3,0.38,0.38);auto f=[&o](const char*id){for(size_t i=0;i<o.size;++i)if(std::string(o.items[i].id)==id)return &o.items[i];return (vy::sortie::OutCue*)nullptr;};
    ck251(f("manifestSeal")&&f("manifestSeal")->gain==0.46&&f("manifestSeal")->pan==0.0,"251 boardingBeat: ventana corta canta manifestSeal (0.46, 0)");
    ck251(o.size==1,"251 boardingBeat: ventana corta NO canta boardClamp/boardTransfer");}
   // Umbral ya cruzado (prev>=at): sin repetición
   {CueList o;vy::sortie::boardingBeat(o,1.5,2.5,2.8);bool hasClamp=false;for(size_t i=0;i<o.size;++i)if(std::string(o.items[i].id)=="boardClamp")hasClamp=true;ck251(!hasClamp,"251 boardingBeat: un umbral ya cruzado no repite (prev>=at)");}
  }

  // ===== 2) Integración por el controlador (recorrida seed-11) =====
  root=fs::temp_directory_path()/("sortie251-"+std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root/"store");
  const fs::path file=root/"store"/"journey.vyjourney";
  auto j=journey251();
  Repo251 repo((root/"store").string());auto born=repo.save(*j,"",Repo251::Fault::None);
  ck251(born.published,"251 fixture baseline published");
  {
   auto c=C251::resume((root/"store").string());
   // ===== A: pacífico — NINGÚN frame emite cues del encuentro =====
   const double noiseA=vy::sortie::legNoise(11,1,"P4","P5L0");
   ck251(noiseA>=0.25,"251 fixture signal stays pacific (recomputed in-test)");
   auto go=cmd251(*c,A251::BeginTransit,"P5L0");
   ck251(go.published,"251 pacific transit publishes through the controller");
   arm251(*c);
   auto fa=c->frame({c->view().generation,1.0});ck251(fa.code==C251::Code::Applied,"251 pacific frame applies (code="+std::to_string(int(fa.code))+")");ck251(fa.sortieCues.size==0,"251 pacific frame emits ZERO sortie cues");ck251(c->journey().passage().elapsed>=1.0,"251 pacific frame advances the leg clock");
   auto cancelA=cmd251(*c,A251::CancelTransit);
   ck251(cancelA.published,"251 pacific leg cancels (window stays at P4)");

   // ===== B: contacto — el warp canta =====
   const double noiseB=vy::sortie::legNoise(11,2,"P4","P5L0");
   ck251(noiseB<0.25,"251 fixture signal decides contact (recomputed in-test)");
   auto go2=cmd251(*c,A251::BeginTransit,"P5L0");
   ck251(go2.published&&c->journey().flightLog().serial==2,"251 contact leg publishes with serial 2");
   arm251(*c);
   auto fb1=c->frame({c->view().generation,1.0});
   ck251(fb1.sortieCues.size==0,"251 leg before the .55: no sortie cues");
   auto fb2=c->frame({c->view().generation,1.0});
   ck251(c->journey().legAir()!=nullptr,"251 the .55 arms the sortie automatically");
   ck251(fb2.sortieCues.size==0,"251 the arming frame only arms — no cue yet");
   auto fb3=c->frame({c->view().generation,1.0});
   // ronda-256: la arista alert→morph canta morphSeal (.85/0); contrato 251 intacto: sin cues de vuelo aún.
   ck251(fb3.sortieCues.size==1&&std::string(fb3.sortieCues.items[0].id)=="morphSeal","251 alert clock: sin cues de vuelo; morphSeal entra en ronda-256");
   auto fb4=c->frame({c->view().generation,1.0});
   ck251(c->journey().legAir()&&c->journey().legAir()->phase=="fly","251 entering flight");
   // ronda-256: el reloj morph canta el cue sheet verbatim (Wings/Drum/Rail/Lock); siguen SIN cues de vuelo.
   ck251(fb4.sortieCues.size==4,"251 morph clock: 4 cues de la suite morph (ronda-256); sin cues de vuelo aún");
   const auto*air0=c->journey().legAir();
   const double hullStart=air0&&air0->stock?air0->stock->hull:-1.0;
   std::map<std::string,int> cueCount;bool pansBounded=true;double minHull=1e9;int maxDown=0;std::string resultB;int guardB=0;
   while(guardB++<4000){
    auto r=c->frame({c->view().generation,.05,0,0,true,false});
    for(size_t i=0;i<r.sortieCues.size;++i){const auto&cue=r.sortieCues.items[i];++cueCount[cue.id];if(std::string(cue.id)=="reactorBurst"&&(cue.pan<-0.8||cue.pan>0.8))pansBounded=false;}
    const auto*air=c->journey().legAir();
    if(!air){resultB="air-lost";break;}
    if(air->stock&&air->stock->hull<minHull)minHull=air->stock->hull;
    if(air->down>maxDown)maxDown=air->down;
    if(air->phase=="result"){resultB=air->result;break;}
   }
   ck251(resultB=="won"||resultB=="lost","251 the fight resolves");
   ck251(hasCue(cueCount,"acRay"),"251 the warp fires acRay (laser economy audible)");
   ck251(hasCue(cueCount,"acIncoming"),"251 enemy bolts sing acIncoming when spawned");
   if(minHull<hullStart)ck251(hasCue(cueCount,"acImpact"),"251 hull damage sings acImpact");
   if(maxDown>0){ck251(hasCue(cueCount,"reactorBurst"),"251 kills sing reactorBurst");ck251(pansBounded,"251 reactorBurst pans stay within [-.8,.8]");}
   auto settledB=cmd251(*c,A251::SettleLeg,resultB);
   ck251(settledB.published&&settledB.durable,"251 combat settlement publishes durably (fight outcome)");
   auto cancelB=cmd251(*c,A251::CancelTransit);
   ck251(cancelB.published,"251 the settled leg cancels (window stays at P4)");

   // ===== C: abordaje en seco — boardApproach al abrir + boardingBeat =====
   const double noiseC=vy::sortie::legNoise(11,3,"P4","P3L0");
   ck251(noiseC<0.25,"251 fixture signal decides contact on the third leg (recomputed in-test)");
   auto go3=cmd251(*c,A251::BeginTransit,"P3L0");
   ck251(go3.published&&c->journey().flightLog().serial==3,"251 third leg publishes with serial 3");
   arm251(*c);
   c->frame({c->view().generation,1.0});
   c->frame({c->view().generation,1.0}); // .55 auto-arm
   durableCheckpoint251(*c);
   put251(file,craftBoardingAlcaudon(disk251(file))); // dotación seca + casco/escudo sanados
  }
  {
   auto c=C251::resume((root/"store").string());
   auto boarding=cmd251(*c,A251::BeginBoarding);
   ck251(boarding.published&&boarding.durable,"251 dry-flight boarding publishes durably");
   const auto*approach=findCue(boarding,"boardApproach");
   ck251(approach!=nullptr,"251 beginBoarding Applied sings boardApproach (boardTime 2.8 > 1)");
   ck251(approach&&approach->gain==0.66&&approach->pan==0.46,"251 boardApproach verbatim (0.66, .46)");
   ck251(!findCue(boarding,"boardClamp"),"251 boardTime>1 canta approach, no clamp");
   arm251(*c);
   auto f1=c->frame({c->view().generation,1.0}); // age 0 → 1
   ck251(f1.code==C251::Code::Applied,"251 boarding window frame 1 applies");
   ck251(f1.sortieCues.size==0,"251 before .38·2.8=1.064s: silence");
   auto f2=c->frame({c->view().generation,1.0}); // age 1 → 2: cruza .38 y .61
   const auto*clampCue=findCue(f2,"boardClamp");
   const auto*transferCue=findCue(f2,"boardTransfer");
   ck251(clampCue!=nullptr,"251 boardClamp sings at .38 (1.064s)");
   ck251(clampCue&&clampCue->gain==0.69&&clampCue->pan==-0.11,"251 boardClamp verbatim (0.69, -.11)");
   ck251(transferCue!=nullptr,"251 boardTransfer sings at .61 (1.708s)");
   ck251(transferCue&&transferCue->gain==0.55&&transferCue->pan==0.18,"251 boardTransfer verbatim (0.55, .18)");
   ck251(!findCue(f2,"manifestSeal"),"251 manifestSeal aún no cruza (2.0 < 2.8)");
   auto f3=c->frame({c->view().generation,1.0}); // age 2 → 2.8: cruza 1.0
   const auto*sealCue=findCue(f3,"manifestSeal");
   ck251(sealCue!=nullptr,"251 manifestSeal sings at 1.0 (2.8s)");
   ck251(sealCue&&sealCue->gain==0.52&&sealCue->pan==0.0,"251 manifestSeal verbatim (0.52, 0)");
   auto settledC=cmd251(*c,A251::SettleLeg,"boarded");
   ck251(settledC.published&&settledC.durable,"251 boarded settlement publishes durably");
   auto cancelC=cmd251(*c,A251::CancelTransit);
   ck251(cancelC.published,"251 the boarded leg cancels (window stays at P4)");
   ck251(c->journey().flightLog().serial==3,"251 serial preserved across boarding and cancel");
  }
  fs::remove_all(root);
  std::cout<<"SORTIE251_CPU_PASS checks="<<ck251n_<<"\n";
  return 0;
 }catch(const std::exception&e){
  std::cerr<<"SORTIE251_CPU_FAIL "<<e.what()<<"\n";
  return 1;
 }
}
