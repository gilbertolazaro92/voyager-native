#pragma once
#include "journey_controller.hpp"
#include "journey_ink.hpp"
#include "journey_pause_layout.hpp"
#include "journey_notebooks_layout.hpp"
#include "journey_local_nav_layout.hpp"
#include "journey_navigation_layout.hpp"
#include "journey_interior_layout.hpp"
#include "journey_survey_layout.hpp"
#include "journey_interior_data.hpp"
#include "journey_pack_layout.hpp"
#include "journey_trade_layout.hpp"
#include "journey_bench_data.hpp"
#include "alcaudon_model.hpp"
#include "journey_book.hpp"
#include "journey_destination_scope.hpp"
#include "journey_service_panel.hpp"
#include "journey_engineering_panel.hpp"
#include "journey_gear_book.hpp"
#include "journey_atlas.hpp"
#include "journey_orbit_map.hpp"
#include "journey_recovery_book.hpp"
#include "journey_habitat_survey.hpp"
#include <optional>
#include <vector>
namespace vy::expedition {
//080 Renderer-neutral presentation only. Offers are advisory; the controller and
// actual fixture remain authoritative. No resource owner or mutable world view.
struct JourneyPanel {
 using Controller=JourneyController;
 enum class Kind {Checkpoint,Reload,AskDiscard,ConfirmDiscard,CancelDiscard,Pause,Resume,Game,CargoOpen,CargoClose,CargoContainer,CargoPrevious,CargoNext,CargoQuantity,BookOpen,BookClose,BodyPlan,BodyCancel,DeferredDestination,GearOpen,GearClose,GearRow,GearBack,GearPrevious,GearNext,AtlasOpen,AtlasClose,AtlasCommand,ExchangeBatch,OrbitOpen,OrbitClose,OrbitPrevious,OrbitNext,OrbitSelect,OrbitAccept,SignalsOpen,SignalsClose,SignalsPrevious,SignalsNext,SignalAtlas,SignalOrbit,SurveyOpen,SurveyClose,SurveyLeft,SurveyRight,SurveyKit,SurveyConfirm,SurveyFound,NameChar,NameDelete,NameSpace,NameApply,NameCancel,CargoTab,CargoPage,CargoAmount,TradeRow,BenchRow,BenchAdjust,BenchNextBatch};
 struct Stamp {uint64_t generation=0,revision=0;};
 struct Rect {
  double x=0,y=0,w=0,h=0;
  bool contains(double px,double py)const{return px>=x&&py>=y&&px<x+w&&py<y+h;}
 };
 struct Button {
  Kind kind;std::string label;bool enabled;
  Controller::Action action=Controller::Action::ClosePanel;
  std::string id;int soil=4;int cargoIndex=0,cargoQty=1;uint64_t recoveryId=0;std::string batch="all";std::optional<signals::Key>recoveryKey;
 };
 struct Layout {
  double scale=1,offsetX=0,offsetY=0;size_t first=0;bool pack=false;std::vector<Rect>targets;double zoom=1;
  static constexpr size_t ROWS=10;
  static Layout fit(int w,int h,size_t selected){
   if(w<320||h<180||w>16384||h>16384)throw std::runtime_error("Invalid journey viewport");
   double scale=std::min(w/960.,h/540.);
   return {scale,(w-960*scale)/2,(h-540*scale)/2,(selected/ROWS)*ROWS};
  }
  std::optional<std::pair<double,double>>point(double x,double y)const{
   if(!std::isfinite(x)||!std::isfinite(y))return {};
   x=(x-offsetX)/scale;y=(y-offsetY)/scale;
   if(x<0||x>=960||y<0||y>=540)return {};
   return std::pair<double,double>{x,y};
  }
  // Uniform full-width world view; only vertical excess is clipped.
  Layout world()const{auto v=*this;v.scale*=960./674.*zoom;v.offsetX+=(960*scale-674*v.scale)/2;v.offsetY+=(540*scale-445*v.scale)/2;return v;}
  std::optional<std::pair<double,double>>worldPoint(double x,double y)const{
   if(!point(x,y))return {};auto v=world();return std::pair<double,double>{(x-v.offsetX)/v.scale,(y-v.offsetY)/v.scale};
  }
  static Rect row(size_t visible){return {690,138+double(visible)*32,254,28};}
  bool panel(double x,double y)const{auto p=point(x,y);return p&&(pack?Rect{0,0,960,540}:Rect{674,0,286,540}).contains(p->first,p->second);}
  std::optional<size_t>hit(double x,double y,size_t count)const{
   auto p=point(x,y);if(!p)return {};
   if(pack){for(size_t i=0;i<targets.size()&&i<count;++i)if(targets[i].contains(p->first,p->second))return i;return {};}
   for(size_t i=0;i<ROWS&&first+i<count;++i)if(row(i).contains(p->first,p->second))return first+i;
   return {};
  }
 };
 JourneyOrbitMap orbitMap;std::optional<Button>orbitOffer;std::string orbitNotice;
 JourneyBook library;JourneyGearBook gear;JourneyAtlas atlas;std::string bookSummary;
 Stamp stamp;Controller::View state;
 JourneyHabitatSurvey survey;std::optional<habitat163::Plan>surveyPlan;std::pair<int,int>surveyKits{};
 JourneyRecoveryBook returnBook;
 JourneyInteriorData interior;
 std::string nameText,namePreview;
 std::string title,location,modal,storage,reactorSummary,recoverySummary,recoveryDetail,destinationSummary;
 bool roomInterior=false,surfaceView=false;
 std::optional<reactor::Reading>reactorReserve;
 std::vector<std::string>engineeringLines;
 struct RouteReadout {bool active=false,arrival=false,returning=false;std::string from,to;double elapsed=0,duration=1;};
 RouteReadout route;
 double shipFuel=0,jetFuel=0,progress=0;
 suit::Capabilities capabilities;
 std::optional<double>health,shield;
 std::optional<int64_t>credits;
 std::vector<Button>buttons;
 size_t selected=0;bool panelFocus=false,confirming=false,releaseRequired=true;
 Layout layout;
 struct TradeOffer {std::string id;int item=-1,rate=0,free=0,lots=0,remainder=0;};
 JourneyBenchData bench;
 bool tradeOpen=false;size_t tradeRow=0;std::vector<TradeOffer>tradeRows;int tradeIolite=0,tradeTX=0;bool tradeReceipt=false;
 bool cargoOpen=false,cargoHold=false,cargoActions=false;std::vector<ItemStack>cargoItems;size_t cargoSlot=0;int cargoQty=1;
 static Rect cargoRow(size_t i){auto r=JourneyPackLayout::slot(i);return {r.x*2,r.y*2,r.w*2,r.h*2};}
 std::optional<size_t>cargoHit(double x,double y)const{
  if(!cargoOpen)return {};auto p=layout.point(x,y);if(!p)return {};
  for(size_t i=(cargoSlot/16)*16;i<std::min(cargoRows.size(),(cargoSlot/16+1)*16);++i)if(cargoRow(i).contains(p->first,p->second))return i;return {};
 }
 bool visible()const{return (panelFocus||confirming||cargoOpen||library.open||gear.open||atlas.open()||orbitMap.open()||returnBook.open()||survey.open||!modal.empty()||state.paused||state.blocked)&&state.phase!=Journey::Phase::Transit&&state.phase!=Journey::Phase::Arrival;} //238: el warp a pantalla completa no ofrece panel
 static Rect hudTool(){return {8,104,264,46};}
 static Rect hudBag(){return {880,60,72,32};}
 static Rect hudMenu(){return {704,100,120,32};}
 static Rect hudAudio(){return {832,100,120,32};}
 static Rect hudLamp(){return {704,138,248,26};}
 bool hudControl(double x,double y)const{return hudBag().contains(x,y)||hudMenu().contains(x,y)||hudAudio().contains(x,y)||(surfaceView&&(hudLamp().contains(x,y)||hudTool().contains(x,y)));}
 std::vector<std::string>cargoRows;std::string cargoSummary,cargoPermission;

 bool pauseSheet()const{return state.paused&&!confirming&&!library.open&&!gear.open&&!atlas.open()&&!orbitMap.open()&&!returnBook.open()&&!survey.open&&modal!="name"&&modal!="chest"&&modal!="locker"&&modal!="passcode";}

 bool actionSheet()const{return (panelFocus||state.blocked)&&visible()&&!pauseSheet()&&!state.paused&&!confirming&&!cargoOpen&&!tradeOpen&&!bench.open()&&!survey.open&&!library.open&&!gear.open&&!atlas.open()&&!orbitMap.open()&&!returnBook.open()&&modal.empty()&&state.phase!=Journey::Phase::Transit&&state.phase!=Journey::Phase::Arrival;}

 // Logical 960x540 draw list. The future GL1.4 host applies layout's transform
 // and clips every text primitive to rect. No font/texture/GL allocation here.
 struct Paint {enum class Kind {Fill,Text};Kind kind;Rect rect;uint32_t rgba;std::string text;};
 std::vector<Paint>paint()const{
  std::vector<Paint>out;if(!visible()||actionSheet()||survey.open||JourneyInteriorData::accepts(modal)||atlas.open()||modal=="natural-confirm"||orbitMap.open()||returnBook.open()||library.open||gear.open||pauseSheet()||confirming||cargoOpen||tradeOpen||bench.open())return out;
  auto fill=[&](Rect r,uint32_t color){out.push_back({Paint::Kind::Fill,r,color,{}});};
  auto text=[&](Rect r,const std::string&s,uint32_t color=0xd9e5efff){out.push_back({Paint::Kind::Text,r,color,s});};
  if(visible()){
  JourneyInk::plate([&](double x,double y,double w,double h,uint32_t c){fill({x,y,w,h},c);},674,0,286,540);
  text({690,12,254,22},title);
  text({690,36,254,20},location);
  text({690,60,254,20},storage,state.blocked?0xff847aff:0xf4cf82ff);
  text({690,84,254,18},"Fuel "+std::to_string(int(shipFuel))+" / Jet "+std::to_string(int(jetFuel))+"/"+std::to_string(capabilities.maxJet()));
  std::string suit=health?"HP "+std::to_string(int(*health))+"/"+std::to_string(capabilities.maxHealth()):"HP --";
  suit+=shield?" / Shield "+std::to_string(int(*shield))+"/"+std::to_string(capabilities.maxShield()):" / Shield --";
  suit+=credits?" / Cr "+std::to_string(*credits):" / Cr --";
  text({690,106,254,20},suit);
  for(size_t row=0;row<Layout::ROWS&&layout.first+row<buttons.size();++row){
   size_t i=layout.first+row;auto r=Layout::row(row);const auto&b=buttons[i];
   JourneyInk::action([&](double x,double y,double w,double h,uint32_t c){fill({x,y,w,h},c);},r.x,r.y,r.w,r.h,i==selected);
   text({r.x+10,r.y+8,r.w-18,r.h-12},b.label,b.enabled?(i==selected?JourneyInk::black:JourneyInk::type):JourneyInk::dim);
  }
  text({690,462,254,18},survey.open?"Flechas/stick: plano / E-X: cerrar":modal=="passcode"?"1-2-3 / flechas + Enter-A":modal=="name"?"Enter firma / X-B cancela":modal=="locker"?"Armario: Enter/A / E-X cierra":modal=="chest"?"Cofre: Enter/A toma / E-X cierra":confirming?"Descarte: confirmar o cancelar":panelFocus?"Panel: Enter/A elige / Esc pausa":state.phase==Journey::Phase::Arrival?"Enter / A: guarda y acepta":"Mundo: Esc pausa > EXPERIMENTAL");
  text({690,484,254,18},releaseRequired?"Suelta botones y ejes para continuar":state.paused?"Pausa":!state.focused?"Sin foco":modal.empty()?"Sin servicio abierto":modal);
  text({690,506,254,18},"Acciones "+std::to_string(buttons.empty()?0:layout.first+1)+"-"+std::to_string(std::min(buttons.size(),layout.first+Layout::ROWS))+" / "+std::to_string(buttons.size()));
  } // contextual panel, never a permanent world column
  if(modal=="name"){
   fill({16,326,642,90},0x10212bee);text({26,334,620,18},"PLACA / "+(namePreview.empty()?std::string("SIN NOMBRE VALIDO"):namePreview),0xa6f6d2ff);
   text({26,357,620,18},"Escribe o usa letras del panel. Enter firma; X / B cancela.");text({26,380,620,18},"Backspace borra / "+std::to_string(nameText.size())+" de 256 bytes. F5 no firma el borrador.");
  }
  if(modal=="passcode"){
   fill({100,104,474,120},0x101e28ee);text({116,116,442,22},"CANAL DEL CUSTODIO",0x99e3dbff);
   text({116,150,442,20},"Una respuesta. No hay pistas ni reintento.");
   text({116,182,442,20},"1-2-3 / flechas + Enter-A / Esc pausa",0xf4cf82ff);
  }
  if(modal=="natural-confirm"&&!destinationSummary.empty()){
   fill({12,195,650,62},0x14283df4);text({20,204,630,18},"DESTINO / FICHA ORBITAL 1.7.37",0x99e3dbff);
   text({20,228,630,20},destinationSummary);
  }
  if(modal=="systems"){
   fill({0,0,674,444},0x101e28ff);text({20,20,630,24},"SISTEMAS / RI-01",0xf4cf82ff);
   text({20,60,630,24},reactorSummary);
   text({20,102,630,24},"Recarga: 1 termoxita libre = 1 unidad de reserva");
   text({20,138,630,24},"Maximo 100 / 20 por banda de salto (viajes no habilitados)");
   text({20,174,630,24},"El material protegido no se consume. Solo mochila, no bodega.");
   text({20,210,630,24},"Instalacion desde la pila seleccionada en MOCHILA y en cabina.");
   if(reactorReserve)for(size_t i=0;i<5;++i){fill({20+double(i)*124,258,112,22},0x294b65ff);fill({20+double(i)*124,258,112*reactorReserve->segments[i]/20.,22},0x64d8b5ff);}
  }
  if(!survey.open&&!orbitMap.open()&&engineeringLines.empty()&&!library.open&&!gear.open&&!returnBook.open()&&!atlas.open()&&!bookSummary.empty())text({18,424,630,18},bookSummary,0xf4cf82ff);
  if(!survey.open&&!orbitMap.open()&&engineeringLines.empty()&&!library.open&&!gear.open&&!returnBook.open()&&!atlas.open()&&!cargoOpen&&modal!="natural-confirm"&&!recoverySummary.empty()){
   double y=roomInterior?372:190;fill({10,y,650,44},0x14283ddd);text({18,y+3,634,18},recoverySummary,0xf4cf82ff);text({18,y+24,634,17},recoveryDetail,0x99e3dbff);
  }
  // Draw service cards AFTER the recovery HUD: no covered status lines.
  if(!cargoOpen&&!library.open&&!gear.open&&!returnBook.open()&&!atlas.open()&&!engineeringLines.empty()){
   bool sys=modal=="systems";double top=sys?296:0;
   fill({0,top,674,444-top},0x101e28ff);
   for(size_t i=0;i<engineeringLines.size();++i)text({20,top+12+double(i)*(sys?28:46),630,24},engineeringLines[i],i==0?0xf4cf82ff:0xd9e5efff);
  }

  return out;
 }
 // Translate the machine travel-reason codes used by Journey::bodyTravelReason
 // into player-facing Spanish text for disabled-state notices. This never
 // grants or revokes travel authority; the owner still revalidates live.
 static std::string travelReasonText(const std::string&why){
  if(why=="complete-surface")return "Completa la EVA inicial del mundo para viajar.";
  if(why=="return-not-ready")return "El regreso no esta listo.";
  if(why=="physical-linked-orbit")return "Requiere una orbita fisica ligada.";
  if(why=="sealed-cabin")return "Cabina no sellada: asiento, escotilla, rampa y piloto.";
  if(why=="hostile-origin-not-integrated")return "Origen hostil o fortaleza no integrada.";
  if(why=="different-natural-body")return "Ese es el cuerpo actual.";
  if(why=="hostile-orbit-not-integrated")return "Orbita hostil no integrada. No se inicia viaje.";
  if(why=="visited-world-limit")return "Limite de mundos visitados alcanzado.";
  return why;
 }
 static JourneyPanel project(const Controller&c,uint64_t revision,bool ready,bool panelFocus,bool confirming,size_t selected,int width,int height,bool cargoOpen=false,bool cargoHold=false,size_t cargoSlot=0,int cargoQty=1,JourneyBook library={},const std::string&bodyTarget="",JourneyGearBook gear={},JourneyAtlas atlas={},bool exchangeOne=false,JourneyOrbitMap orbitMap={},JourneyRecoveryBook returnBook={},JourneyHabitatSurvey survey={},const std::string*nameDraft=nullptr,bool cargoActions=false,size_t tradeRow=0,size_t benchRow=0,int benchSoil=4,const std::string&benchNotice="",bool benchReceipt=false){
  JourneyPanel out;out.returnBook=returnBook;out.orbitMap=orbitMap;out.library=library;out.gear=gear;out.atlas=atlas;out.state=c.view();out.stamp={out.state.generation,revision};
  out.cargoOpen=cargoOpen&&!confirming&&(c.journey().cargoPanelReady());out.cargoHold=cargoHold;out.cargoActions=cargoActions;
  out.cargoQty=cargoQty==10||cargoQty==64?cargoQty:1;
  out.panelFocus=panelFocus;out.confirming=confirming;out.releaseRequired=!ready;
  out.storage=out.state.blocked?"Guardado bloqueado: reintentar o recuperar":out.state.dirty?"Cambios sin guardar":out.state.durability==Controller::Durability::Uncertain?"Publicado: durabilidad incierta":out.state.durability==Controller::Durability::Unknown?"Cargado: durabilidad no confirmada":"Guardado confirmado";
  const bool ui=ready&&out.state.focused;
  const bool game=ui&&!out.state.paused&&!out.state.blocked&&out.state.armed;
  auto add=[&](Kind kind,const std::string&label,bool enabled){out.buttons.push_back({kind,label,enabled});};
  auto command=[&](const std::string&label,Controller::Action action,bool available,const std::string&id="",int soil=4){out.buttons.push_back({Kind::Game,label,game&&available,action,id,soil});};
  const auto&journey=c.journey();out.surfaceView=journey.surfaceActive();out.capabilities=journey.capabilities();
  if(out.state.phase==Journey::Phase::Flight){
   const auto&f=journey.flight();out.title="Superficie / vuelo: "+f.ship().phase;
   out.shipFuel=f.ship().fuel;out.jetFuel=f.passenger().fuel;
   out.credits=f.creditsOption();if(f.surfaceActive()){auto v=f.surface();out.health=v.vital().health;out.shield=v.shield().value;}
   auto presence=f.orbit();out.location=presence?presence->body:"Sin presencia orbital ligada";
  }else if(out.state.phase==Journey::Phase::Return){
   const auto&r=journey.returning();const auto&f=r.trajectory();const auto&v=r.resources().state();auto surface=r.surface();
   out.title=r.arrived()?"Regreso / "+f.ship().phase:"Transito al planeta de origen";out.location=r.from()+" -> "+r.to();if(journey.interstellar()){auto at=f.retainedMeta().origin->stellar;out.title="Expedicion interestelar / "+f.ship().phase;out.location="G"+(at->star<10?std::string("0"):std::string())+std::to_string(at->star)+" / "+r.to()+(r.anchoredHere()?" / S0 de origen":" / recibo de otro sistema");}
   out.shipFuel=f.ship().fuel;out.jetFuel=surface.passenger().fuel;out.health=surface.vital().health;out.shield=surface.shield().value;out.credits=v.work.credits;
   out.reactorReserve=reactor::reserve(v.core);out.reactorSummary=std::string(v.core.installed?"Instalado":"No instalado")+" / Reserva "+std::to_string(out.reactorReserve->charge)+"/100 / Bandas "+std::to_string(out.reactorReserve->jumps)+"/5";out.modal=journey.modal();out.progress=r.elapsed()/ReturnFlight::DURATION;if(!r.arrived())out.route={true,false,true,r.from(),r.to(),r.elapsed(),ReturnFlight::DURATION};
  }else if(out.state.phase==Journey::Phase::Transit||out.state.phase==Journey::Phase::Arrival){
   const auto&t=journey.passage();
   out.title=out.state.phase==Journey::Phase::Arrival?"Llegada":"Viaje";
   out.location=t.from+" -> "+t.to;out.shipFuel=t.fuel;out.jetFuel=t.jet;
   // 236: natural/local legs render as the full-screen warp animation, not a route card.
  }else{
   const auto&s=journey.station();const auto&session=s.session();const auto&v=session.yard().visit();
   out.title=s.holding()?"Espera en estacion":"Visita "+std::to_string(s.visitNumber())+": "+v.stage;
   out.location=s.body()+" / "+v.node;if(auto o=s.retainedSurfaceHistory().retainedMeta().origin;o&&o->stellar)out.location=catalog::originStar(o->systemSeed,*o->stellar).id+" / "+out.location;out.modal=session.yard().modal();out.shipFuel=v.fuel;out.jetFuel=v.eva.jetFuel;
   out.health=v.eva.health;out.shield=v.eva.shield;out.credits=session.yard().state().work.credits;
   out.reactorReserve=s.reserve();auto reserve=*out.reactorReserve;out.reactorSummary=std::string(session.yard().state().core.installed?"Instalado":"No instalado")+" / Reserva "+std::to_string(reserve.charge)+"/100 / Bandas "+std::to_string(reserve.jumps)+"/5";
  }
  if(journey.surfaceActive()||out.state.phase==Journey::Phase::Return){
   auto surface=journey.surface();out.roomInterior=surface.interior();if(surface.habitatVisit())out.location=surface.habitatVisit()->bunk?"N01 / CAMAROTE":"N01 / ESCLUSA";if(surface.rooms()&&surface.rooms()->inside)out.location="CAMARA "+surface.ruins()->sites[size_t(surface.rooms()->inside->site)].kind+" / "+std::to_string(surface.rooms()->inside->site);const auto&ledger=surface.recovery();out.recoverySummary="Cargas selladas: "+std::to_string(ledger.rows.size());
   if(const auto*q=ledger.get(ledger.selected)){
    int amount=0;for(const auto&a:q->load)if(a)amount+=a.n;
    out.recoverySummary+=" / #"+std::to_string(q->id)+" / "+std::to_string(amount)+" uds";
    auto point=q->anchor.value_or(q->fall);double dx=wrapDelta(surface.passenger().x,point.x,surface.world().width());
    out.recoveryDetail=std::string(q->anchor?"Baliza ":"Anclaje pendiente ")+(dx<0?"< ":"> ")+std::to_string(int(std::abs(dx)/16))+"t / profundidad "+std::to_string(int(q->depth))+" / "+q->kind;
    if(auto*l=rooms::locator(surface.rooms()?&*surface.rooms():nullptr,q->id))out.recoveryDetail="Interior / camara "+std::to_string(l->site)+" / solo misma sala, alcance24";
    else if(out.roomInterior)out.recoveryDetail="Carga exterior: sal de esta camara para recuperarla";
    auto why=journey.recoveryReason(true,q->id);out.recoveryDetail+=why.empty()?" / LISTA":(" / "+why);
   }else out.recoveryDetail=ledger.phase?"Rescate en curso; espera para recuperar":"Sin cargas pendientes";
   if(out.roomInterior&&ledger.rows.empty()&&!ledger.phase)out.recoverySummary.clear();
  }
  if(journey.surfaceActive())out.modal=journey.modal();
  if(journey.surfaceActive()){
   const auto&b=journey.surface().book();out.bookSummary="LIBRO "+std::to_string(b.data.known.size())+"/"+std::to_string(items::COUNT)+" / NUEVO "+std::to_string(b.data.unread.size())+" / K-L3 en cabina";
  }
  if(survey.open&&JourneyHabitatSurvey::available(journey)){
   out.survey=survey;out.surveyPlan=survey.project(journey);out.surveyKits=JourneyHabitatSurvey::kits(journey);out.modal="hab-survey";
   out.title=survey.confirm?"N-01 / CONSUMIR 1 KIT?":"REPLANTEO N-01 / CONSULTA";out.location=habitat163::reason(out.surveyPlan->why);
   bool move=ui&&!out.state.paused&&!out.state.blocked;
   add(Kind::SurveyClose,"Cerrar replanteo (no funda)",ui);
   add(Kind::SurveyLeft,"Desplazar -16",move);add(Kind::SurveyRight,"Desplazar +16",move);
   for(size_t k=0;k<journey.evaStock().slots.size();++k){const auto&a=journey.evaStock().slots[k];if(a&&a.id==5&&!a.favorite){add(Kind::SurveyKit,std::string(survey.slot==int(k)?"KIT ELEGIDO ":"Elegir kit EVA ")+std::to_string(k+1)+" / "+std::to_string(a.n),move);out.buttons.back().cargoIndex=int(k);out.buttons.back().cargoQty=a.n;}}
   bool kit=survey.slot>=0&&size_t(survey.slot)<journey.evaStock().slots.size();if(kit){auto&a=journey.evaStock().slots[size_t(survey.slot)];kit=a&&a.id==5&&!a.favorite;}
   bool valid=game&&kit&&out.surveyPlan->why.empty();
   if(survey.confirm)add(Kind::SurveyFound,"CONFIRMAR / consumir 1 kit",valid);
   else if(kit)add(Kind::SurveyConfirm,"Fundar aqui / revisar confirmacion",valid);
   else add(Kind::SurveyOpen,"Fundar / elige un kit EVA libre",false);
   add(out.state.paused?Kind::Resume:Kind::Pause,out.state.paused?"Continuar":"Pausar",ui);
   add(Kind::Checkpoint,"Guardar partida / no guarda plano",ui);
   add(Kind::Reload,"Recargar partida / cierra plano",ui&&!out.state.dirty&&!out.state.blocked);
  }else if(out.modal=="beaconLog"){
   out.title="RASTROS / PARTE DE CAMPO";out.location="L-07 / D-12 / B-03";command("Cerrar parte / E-X-B",Controller::Action::BeaconLogClose,true);add(out.state.paused?Kind::Resume:Kind::Pause,out.state.paused?"Continuar":"Pausar",ui);add(Kind::Checkpoint,"Guardar / el parte se cierra al cargar",ui);add(Kind::Reload,"Recargar partida",ui&&!out.state.dirty&&!out.state.blocked);
  }else if(out.modal=="passcode"){
   const auto&d=*journey.surface().roomGate();out.title="CUSTODIO / "+d.model;out.location=!d.result.empty()?(d.result=="cleared"?"ACEPTADA / custodio desactivado":"DENEGADA / defensa activa"):d.age<gate::readyAt(d)?"Sincronizando canal...":"Una respuesta / sin reintento";
   for(int k=0;k<3;++k){command(std::to_string(k+1)+" / "+d.codes.labels[size_t(k)],Controller::Action::GateAnswer,d.armed&&d.result.empty()&&d.age>=gate::readyAt(d));out.buttons.back().cargoIndex=k;}
  }else if(out.modal=="name"){
   out.title="N01 / FIRMAR PLACA";out.nameText=nameDraft?*nameDraft:journey.surface().habitatName().value_or("");out.namePreview=habitat167::normalize(out.nameText);out.location="Solo este mundo / 18 caracteres";
   add(Kind::NameCancel,"Cancelar / no cambia la placa",ui);add(Kind::NameApply,"FIRMAR: "+out.namePreview,game&&!out.namePreview.empty());
   add(Kind::NameDelete,"Borrar ultimo caracter",game&&!out.nameText.empty());add(Kind::NameSpace,"Anadir espacio",game&&out.nameText.size()<256);
   for(const auto&ch:habitat167::alphabet()){add(Kind::NameChar,"Escribir: "+ch,game&&out.nameText.size()+ch.size()<=256);out.buttons.back().id=ch;}
   add(out.state.paused?Kind::Resume:Kind::Pause,out.state.paused?"Continuar":"Pausar",ui);add(Kind::Checkpoint,"F5 guarda solo placa firmada",ui);add(Kind::Reload,"Recargar / descartar borrador",ui&&!out.state.dirty&&!out.state.blocked);
  }else if(out.modal=="locker"){
   auto v=journey.surface();const auto&store=*v.habitatLocker();out.title="ARMARIO N01 / 8 HUECOS";out.location="LOCAL / "+std::to_string(store.used())+" de 8 / favoritas";
   command("Cerrar armario",Controller::Action::LockerClose,true);
   auto rows=[&](const Inventory&from,const Inventory&to,bool put){for(size_t k=0;k<from.slots.size();++k)if(const auto&a=from.slots[k]){
    for(int qty:{1,64}){command(std::string(put?"Dep.":"Ret.")+(qty==1?"1 ":"pila ")+(put?"E":"A")+std::to_string(k+1)+" "+items::catalog[a.id].id+" x"+std::to_string(a.n),put?Controller::Action::LockerPut:Controller::Action::LockerTake,!a.favorite&&to.room(a.id,true)>0);out.buttons.back().cargoIndex=int(k);out.buttons.back().cargoQty=qty;}
    command(std::string(a.favorite?"Desproteger ":"Proteger ")+(put?"E":"A")+std::to_string(k+1)+" "+items::catalog[a.id].id,put?Controller::Action::LockerFavoriteEva:Controller::Action::LockerFavorite,true);out.buttons.back().cargoIndex=int(k);
   }};
   rows(store,journey.evaStock(),false);rows(journey.evaStock(),store,true);

  }else if(out.modal=="chest"&&journey.phase()==Journey::Phase::Station&&journey.station().fortress()){
   //285 Cofre F0 (openFortBox): filas de retirada a la mochila desde el cofre vivo.
   out.title="COFRE F0";
   out.location="Solo retirada a mochila / E-X cierra";
   command("Cerrar cofre",Controller::Action::ChestClose,true);
   if(const auto&live=journey.station().fortBoxLive()){
    bool any=false;
    for(size_t k=0;k<live->left.size();++k){any=true;const auto&a=live->left[k];
     for(int qty:{1,64}){command(std::string(qty==1?"Tomar 1 ":"Tomar pila ")+a.id+" ("+std::to_string(a.n)+")",Controller::Action::ChestTake,true);out.buttons.back().cargoIndex=int(k);out.buttons.back().cargoQty=qty;}
    }
    if(!any)out.location="VACIO / E-X cierra";
   }
  }else if(out.modal=="chest"){
   auto v=journey.surface();auto&r=*v.rooms();int box=v.roomChest();bool lab=v.ruins()->sites[size_t(r.inside->site)].kind=="lab";out.title=std::string(lab?"COFRE L-07 / CR / ":"COFRE D-12 / ")+std::to_string(box+1);out.location="Solo retirada a mochila / alcance 25 / E-X cierra";
   command("Cerrar cofre",Controller::Action::ChestClose,true);
   if(lab){int n=(*r.cash)[size_t(r.inside->site)][box];out.location=(n?"Saldo CR / ":"VACIO / ")+std::to_string(journey.credits())+" CR / E-X cierra";
    if(n)for(int qty:{1,64}){command(std::string(qty==1?"Tomar 1 CR":"Tomar todos CR")+" ("+std::to_string(n)+")",Controller::Action::ChestTake,journey.credits()<=rooms::CREDIT_LIMIT-std::min(n,qty));out.buttons.back().cargoIndex=0;out.buttons.back().cargoQty=qty;}

   }else{
   const auto&bag=(*r.boxes)[size_t(r.inside->site)][box];bool any=false;
   for(size_t k=0;k<bag.slots.size();++k)if(auto&a=bag.slots[k]){any=true;for(int qty:{1,64}){command(std::string(qty==1?"Tomar 1 ":"Tomar pila ")+items::catalog[a.id].id+" ("+std::to_string(a.n)+")",Controller::Action::ChestTake,true);out.buttons.back().cargoIndex=int(k);out.buttons.back().cargoQty=qty;}}
   if(!any)out.location+=" / VACIO";
   }
  }else if(!bodyTarget.empty()){
   out.modal="natural-confirm";out.title="CONFIRMAR VIAJE NATURAL";out.location="Destino "+bodyTarget+" / entornos completos: "+std::to_string(journey.parkedCount());
   if(auto presence=journey.orbit()){auto system=surfaceChart(journey,presence->systemSeed,presence->stellar);if(const auto*b=system.find(bodyTarget)){out.destinationSummary=JourneyDestinationScope::survey(*b)+" / ancho "+std::to_string(b->width);if(b->fortress.value_or(false))out.destinationSummary+=journey.siegeSealed(*b,presence->systemSeed)?" / FORTALEZA / orbita sellada: asedio obligado":" / FORTALEZA / orbita limpia";}}
   command("VIAJAR a "+bodyTarget+" / guarda y parte (1.7 s)",Controller::Action::BeginTransit,journey.bodyTravelReason(bodyTarget).empty(),bodyTarget);
   add(Kind::BodyCancel,"CANCELAR (predeterminado)",ui);
  }else if(out.returnBook.open()){
   out.title="LR-01 / indice galactico";out.location="Carga sellada en su mundo / sin recogida remota";
   add(Kind::SignalsClose,"Cerrar senales LR-01",ui);add(Kind::SignalsPrevious,"Senal anterior",ui);add(Kind::SignalsNext,"Senal siguiente",ui);
   if(auto*s=out.returnBook.current()){
    auto why=journey.signalReason(s->key);command("Guiar esta senal local"+(why.empty()?std::string{}:" / "+why),Controller::Action::RecoverySelect,game&&why.empty());out.buttons.back().recoveryKey=s->key;
    auto collect=why.empty()?journey.recoveryReason(true,s->key.id):why;
    command("Recoger #"+std::to_string(s->key.id)+(collect.empty()?std::string{}:" / "+collect),Controller::Action::RecoveryCollect,game&&collect.empty());out.buttons.back().recoveryId=s->key.id;out.buttons.back().recoveryKey=s->key;
    auto at=journey.recoveryLocation();bool star=at&&at->stellar&&s->key.stellar&&at->stellar->galaxySeed==s->key.stellar->galaxySeed;
    add(Kind::SignalAtlas,"Ver estrella en carta / no viaja",ui&&star);
    auto orbit=journey.orbit();bool local=orbit&&orbit->systemSeed==s->key.seed&&orbit->stellar==s->key.stellar;
    add(Kind::SignalOrbit,"Ver cuerpo en carta orbital / no viaja",ui&&local);
   }
  }else if(out.orbitMap.open()){
   out.title="Carta orbital LOCAL";out.location="Origen real "+out.orbitMap.data->origin;
   // Reuse the actual live offers, never reconstruct travel eligibility here.
   auto base=project(c,revision,ready,panelFocus,false,0,width,height,false,false,0,1,{},"",{},{},exchangeOne);
   auto target=out.orbitMap.target();
   for(const auto&b:base.buttons)if(b.id==target&&(b.kind==Kind::BodyPlan||b.kind==Kind::DeferredDestination||b.kind==Kind::Game&&b.action==Controller::Action::BeginTransit)){out.orbitOffer=b;break;}
   const auto*body=out.orbitMap.data->system.find(target);
   const std::string travelWhy=(body&&target!=out.orbitMap.data->origin)?journey.bodyTravelReason(target):std::string{};
   out.orbitNotice=target==out.orbitMap.data->origin?"Cuerpo actual: cierra carta para maniobrar.":out.orbitOffer&&out.orbitOffer->kind==Kind::DeferredDestination?"Estacion fortaleza F0: asedio orbital; en orbita limpia la accion contextual aborda.":out.orbitOffer&&out.orbitOffer->enabled?(out.state.dirty?"El viaje guarda antes de partir.":out.orbitOffer->kind==Kind::BodyPlan?"Preparar viaje: confirmacion con cancelar predeterminado.":"Astillero S0: ruta local existente, requiere combustible."):!travelWhy.empty()?travelReasonText(travelWhy):out.orbitOffer&&out.orbitOffer->kind==Kind::BodyPlan&&!game?"Controles ocupados: suelta todo y confirma.":"Ruta no disponible en el estado actual.";
   add(Kind::OrbitClose,"Cerrar carta orbital",ui);
   add(Kind::OrbitPrevious,"Cuerpo anterior",ui);add(Kind::OrbitNext,"Cuerpo siguiente",ui);
   add(Kind::OrbitAccept,out.orbitOffer&&out.orbitOffer->kind==Kind::DeferredDestination?"F0: asedio orbital":out.orbitOffer&&out.orbitOffer->kind==Kind::BodyPlan?"Preparar viaje a "+target:"Viajar a "+target,game&&out.orbitOffer&&out.orbitOffer->enabled);
  }else if(out.atlas.open()){
   out.title=out.atlas.confirming?"Confirmar cruce interestelar":"Carta estelar / consulta";out.location=out.atlas.location();
   if(!out.atlas.confirming)add(Kind::AtlasClose,"Cerrar carta estelar",ui);
   auto chart=[&](const char*label,int id){add(Kind::AtlasCommand,label,ui);out.buttons.back().cargoIndex=id;};
   if(out.atlas.confirming){auto star=out.atlas.data->chart.star();command("CONFIRMAR SALTO / llegada guardada",Controller::Action::Jump,star&&journey.jumpReason(star->id).empty(),star?star->id:"");chart("CANCELAR (predeterminado)",14);out.location="Ida "+(out.atlas.quote()->cost?std::to_string(*out.atlas.quote()->cost):"--")+" RI01 / llegada "+out.atlas.data->system->start;}
   else if(out.atlas.remote()){chart("Volver a la carta",8);chart("Cuerpo anterior",1);chart("Cuerpo siguiente",2);if(out.atlas.located()){chart("Preparar salto / confirmar despues",13);out.buttons.back().enabled=game&&journey.jumpReason(out.atlas.data->chart.star()->id).empty();}}
   else{if(out.atlas.located()){chart("Volver al origen guardado",12);chart("Seleccionar primera escala",11);}chart("Consultar sistema (sin viajar)",3);chart("Siguiente puerto",4);chart("Mostrar / ocultar ruta",5);chart("Referencia SOL",10);chart("Ver codigo (sin copiar partida)",9);}
  }else if(out.gear.open){
   const auto work=JourneyGearBook::work(journey);out.title="Cuaderno de equipo EVA / consulta";
   if(out.gear.sheet>=0){add(Kind::GearBack,"Volver al indice EVA",ui);add(Kind::GearPrevious,"Pagina anterior",ui&&out.gear.page>0);add(Kind::GearNext,"Pagina siguiente",ui&&out.gear.page+1<out.gear.pages(work));add(Kind::GearClose,"Cerrar cuaderno EVA",ui);}
   else{add(Kind::GearClose,"Cerrar cuaderno EVA",ui);int i=0;for(auto&r:JourneyGearBook::rows(work)){add(Kind::GearRow,r.title+" / "+(r.kind=="level"?std::to_string(r.n)+"/"+std::to_string(r.max):r.state=="on"?"INSTALADO":"PENDIENTE"),ui);out.buttons.back().cargoIndex=i++;}}
  }else if(out.library.open){
   add(Kind::BookClose,"Cerrar libro de campo",ui);
  }else if(confirming){
   add(Kind::ConfirmDiscard,"CONFIRMAR descarte local y recargar",ui);
   add(Kind::CancelDiscard,"Cancelar: conservar estado local",ui);
  }else{
   add(Kind::Checkpoint,out.state.blocked?"Reintentar guardado":"Guardar cambios / confirmar disco",ui);
   add(Kind::Reload,"Recargar sin descartar cambios",ui&&!out.state.dirty&&!out.state.blocked);
   add(Kind::AskDiscard,"Descartar estado local y recargar...",ui&&(out.state.dirty||out.state.blocked));
   add(out.state.paused?Kind::Resume:Kind::Pause,out.state.paused?"Continuar":"Pausar",ui);
   if(out.cargoOpen){
    const auto&f=journey;const auto&e=f.evaStock();const auto&h=f.holdStock();const auto&v=cargoHold?h:e;
    out.cargoSlot=std::min(cargoSlot,v.slots.size()-1);out.cargoItems=v.slots;
    out.cargoSummary="Mochila "+std::to_string(e.used())+"/16 ("+std::to_string(e.total())+") / Bodega "+std::to_string(h.used())+"/32 ("+std::to_string(h.total())+")";
    auto link=cargo::link(f.cargoContext());out.cargoPermission="Enlace: "+link.kind+" / retiro solo con enlace de cabina";
    for(size_t i=0;i<v.slots.size();++i){const auto&a=v.slots[i];out.cargoRows.push_back(std::to_string(i+1)+" / "+(a?std::string(items::catalog[a.id].id)+" x"+std::to_string(a.n)+(a.favorite?" [P]":""):"--"));}
    add(Kind::CargoClose,"X",ui);
    add(Kind::CargoContainer,cargoHold?"EVA":"ALONDRA",ui);
    add(Kind::CargoPrevious,"< HUECO",ui);add(Kind::CargoNext,"HUECO >",ui);
    add(Kind::CargoQuantity,"10",ui);
    using Op=SurfaceFlight::CargoOp;auto op=cargoHold?Op::Withdraw:Op::Send;auto favorite=cargoHold?Op::FavoriteHold:Op::FavoriteEva;
    auto transferWhy=f.cargoReason(op,int(out.cargoSlot),out.cargoQty);auto favoriteWhy=f.cargoReason(favorite,int(out.cargoSlot),out.cargoQty);
    auto cargoCommand=[&](std::string label,Controller::Action action,const std::string&why){
     command(label+(why.empty()?"":" / "+why),action,why.empty());out.buttons.back().cargoIndex=int(out.cargoSlot);out.buttons.back().cargoQty=out.cargoQty;
    };
    cargoCommand(cargoHold?"Retirar a mochila":"Enviar a bodega",cargoHold?Controller::Action::CargoWithdraw:Controller::Action::CargoSend,transferWhy);
    cargoCommand(v.slots[out.cargoSlot].favorite?"Desmarcar":"Favorito",cargoHold?Controller::Action::CargoFavoriteHold:Controller::Action::CargoFavoriteEva,favoriteWhy);
    auto match=f.cargoReason(Op::Match,0);command("Enviar coincidentes libres"+(match.empty()?std::string{}:" / "+match),Controller::Action::CargoMatch,match.empty());
    if((out.state.phase==Journey::Phase::Station||out.state.phase==Journey::Phase::Return)&&!cargoHold&&v.slots[out.cargoSlot]&&v.slots[out.cargoSlot].id==reactor::CORE_ITEM){
     auto why=journey.installReason(int(out.cargoSlot));cargoCommand("Instalar RI-01 (consume 1)",Controller::Action::ReactorInstall,why.empty()?"":"ver aviso");if(!why.empty())out.cargoPermission=engineering148::text(why);
    }
    if((out.state.phase==Journey::Phase::Station||out.state.phase==Journey::Phase::Return)&&!cargoHold&&v.slots[out.cargoSlot]&&v.slots[out.cargoSlot].id==alcaudon::AC_ITEM){
     auto why=journey.alcaudonReason(int(out.cargoSlot));cargoCommand("Instalar AC-01 (consume 1)",Controller::Action::AlcaudonInstall,why.empty()?"":"ver aviso");if(!why.empty())out.cargoPermission=engineering148::text(why);
    }
    add(Kind::CargoTab,cargoHold?"ALONDRA":"EVA",ui);
    if(cargoHold)add(Kind::CargoPage,std::to_string(out.cargoSlot/16+1)+" / 2 >",ui);
    add(Kind::CargoAmount,"Pila",ui);out.buttons.back().cargoQty=64;
    add(Kind::CargoAmount,"Una",ui);out.buttons.back().cargoQty=1;

   }else if(JourneyBenchData::accepts(journey)){
    out.bench=JourneyBenchData::project(journey,benchRow,benchSoil);out.bench.notice=benchNotice;out.bench.receipt=benchReceipt;const auto&d=out.bench;using V=JourneyBenchLayout::View;
    if(d.view==V::Modules||d.view==V::Environment){
     for(size_t k=0;k<d.rows.size();++k){add(Kind::BenchRow,d.rows[k].title,ui);out.buttons.back().cargoIndex=int(k);out.buttons.back().id=d.rows[k].id;}
     command(d.view==V::Modules?"PROTECCION AMBIENTAL":"MEJORAS DEL TRAJE",d.view==V::Modules?Controller::Action::EnvironmentOpen:Controller::Action::EnvironmentClose,true);
     command("SALIR",Controller::Action::ClosePanel,true);const auto&q=d.rows[d.selected];command(q.price?"INSTALAR "+std::to_string(q.price)+" CR":"MAXIMO",d.view==V::Modules?Controller::Action::Upgrade:Controller::Action::Liner,d.confirm,q.id);
    }else if(d.view==V::Core||d.view==V::Shrike){command("VOLVER",Controller::Action::ClosePanel,true);
     if(d.view==V::Core)command("ADQUIRIR",Controller::Action::BuyCore,d.confirm);
     else command("ADQUIRIR AC-01",Controller::Action::BuyAlcaudon,d.confirm);
     command(d.view==V::Shrike?"VER RI-01":"VER AC-01",Controller::Action::ShipyardPage,true);out.buttons.back().cargoIndex=d.view==V::Shrike?0:1;}
    else if(d.view==V::SystemsEmpty||d.view==V::SystemsPower){command("VOLVER",Controller::Action::SystemsClose,true);if(d.view==V::SystemsPower)command("RECARGAR +"+std::to_string(d.load),Controller::Action::ReactorRecharge,d.confirm);}
    else{
     add(Kind::BenchAdjust,"-",ui&&d.less&&!d.receipt);out.buttons.back().soil=d.soil-1;add(Kind::BenchAdjust,"+",ui&&d.more&&!d.receipt);out.buttons.back().soil=d.soil+1;
     if(d.receipt)add(Kind::BenchNextBatch,"OTRO LOTE",ui);else command("RECICLAR",Controller::Action::Mill,d.confirm,"",d.soil);command("CERRAR",Controller::Action::ClosePanel,true);
    }
   }else if(JourneyTradeLayout::accepts(out.modal)&&out.state.phase==Journey::Phase::Station){
    //173 Advisory copies only. The existing owner revalidates every command.
    out.tradeOpen=true;const auto&s=journey.station();const auto&yard=s.session().yard();const auto&stock=yard.state();double sale=yard.visit().saleTime;
    out.tradeIolite=reactor::spendable(stock.eva,4);out.tradeTX=stock.eva.count(2);out.tradeReceipt=yard.page()=="receipt";
    if(out.modal=="shop"){
     command("SALIR",Controller::Action::ClosePanel,true);
     auto q=JourneyServicePanel::kit(stock,sale);command("N-01",Controller::Action::VendKit,q.enabled);
     command("CANJE",Controller::Action::ExchangeOpen,true);command("TX x20",Controller::Action::CounterOpen,true,"ore");command("COBRE / HIERRO",Controller::Action::CounterOpen,true,"metals");
     out.engineeringLines={q.label};
    }else if(out.modal=="orbeOre"){
     command("VOLVER",Controller::Action::CounterClose,true);auto q=JourneyServicePanel::lot(stock,sale,out.tradeReceipt);command("COMPRAR 20 TX",Controller::Action::BuyLot,q.enabled);out.engineeringLines={q.label};
    }else{
     if(out.modal=="recycle")for(const auto&i:supply::EXCHANGE_ITEMS){auto q=*supply::exchangeQuote(stock.eva,i.id);out.tradeRows.push_back({i.id,i.item,q.cost,q.free,q.lots,q.remainder});}
     else for(auto id:{"copper","iron"}){auto q=*supply::metalQuote(stock,id);out.tradeRows.push_back({id,q.item,q.price,q.free,0,0});}
     out.tradeRow=std::min(tradeRow,out.tradeRows.size()-1);
     for(size_t k=0;k<out.tradeRows.size();++k){add(Kind::TradeRow,out.tradeRows[k].id,ui);out.buttons.back().cargoIndex=int(k);out.buttons.back().id=out.tradeRows[k].id;}
     const auto&id=out.tradeRows[out.tradeRow].id;
     command("VOLVER",out.modal=="recycle"?Controller::Action::ExchangeClose:Controller::Action::CounterClose,true);
     if(out.modal=="recycle")for(auto batch:{"one","all"}){auto q=JourneyServicePanel::exchange(stock,id,sale,batch);command(batch==std::string("one")?"UN LOTE":"TODOS",Controller::Action::Recycle,q.enabled,id);out.buttons.back().batch=batch;out.engineeringLines.push_back(q.label);}
     else{auto q=JourneyServicePanel::metal(stock,id,sale);command("COMPRAR UNA",Controller::Action::BuyMetal,q.enabled,id);out.engineeringLines={q.label};}
    }
   }else if(out.state.phase==Journey::Phase::Flight){
    if(journey.surfaceActive()){auto v=journey.surface();if(v.rooms()&&v.rooms()->inside&&v.ruins()->sites[size_t(v.rooms()->inside->site)].kind=="dome"&&std::min(std::abs(v.rooms()->inside->x-137),std::abs(v.rooms()->inside->x-258))<=25)command("Abrir cofre D-12 / E-X",Controller::Action::ChestOpen,true);}
    auto presence=journey.flight().orbit();
    if(presence){auto system=catalog::originSystem(presence->systemSeed,presence->stellar);if(system.yard){if(JourneyDestinationScope::fortress(*system.yard))out.buttons.push_back({Kind::DeferredDestination,system.yard->id+" / F0: asedio orbital",ui,Controller::Action::ClosePanel,system.yard->id});else command("Viajar a "+system.yard->id,Controller::Action::BeginTransit,true,system.yard->id);}
     for(const auto&b:system.bodies)if(b.id!=presence->body){
      auto why=journey.bodyTravelReason(b.id);out.buttons.push_back({Kind::BodyPlan,"Viaje natural: "+b.id+" / "+b.name+(journey.visitedBody(b.id)?" / VISITADO":" / nuevo"),game&&why.empty(),Controller::Action::BeginTransit,b.id});
     }
    }
    add(Kind::CargoOpen,"Mochila / bodega...",ui&&journey.cargoPanelReady());
    if(!journey.surfaceActive())command("Activar EVA inicial completa",Controller::Action::ActivateInitialSurface,ship::accessPhase(journey.flight().ship().phase)&&!journey.flight().ship().mooredWreck);
    else{
     const auto&ledger=journey.surface().recovery();auto next=journey.recoveryReason(false),why=journey.recoveryReason(true,ledger.selected);
     command("Seguir otra carga"+(next.empty()?std::string{}:" / "+next),Controller::Action::RecoveryNext,next.empty()&&ledger.rows.size()>1);
     command("Recoger carga #"+std::to_string(ledger.selected)+(why.empty()?std::string{}:" / "+why),Controller::Action::RecoveryCollect,why.empty());out.buttons.back().recoveryId=ledger.selected;
    }
   }else if(out.state.phase==Journey::Phase::Return){
    if(journey.surfaceActive()){auto v=journey.surface();if(v.rooms()&&v.rooms()->inside&&v.ruins()->sites[size_t(v.rooms()->inside->site)].kind=="dome"&&std::min(std::abs(v.rooms()->inside->x-137),std::abs(v.rooms()->inside->x-258))<=25)command("Abrir cofre D-12 / E-X",Controller::Action::ChestOpen,true);}
    auto presence=journey.orbit();
    if(presence){auto system=catalog::originSystem(presence->systemSeed,presence->stellar);if(system.yard){if(JourneyDestinationScope::fortress(*system.yard))out.buttons.push_back({Kind::DeferredDestination,system.yard->id+" / F0: asedio orbital",ui,Controller::Action::ClosePanel,system.yard->id});else command("Viajar a "+system.yard->id+" / estacion de este sistema",Controller::Action::BeginTransit,true,system.yard->id);}
     for(const auto&b:system.bodies)if(b.id!=presence->body){
      auto why=journey.bodyTravelReason(b.id);out.buttons.push_back({Kind::BodyPlan,"Viaje natural: "+b.id+" / "+b.name+(journey.visitedBody(b.id)?" / VISITADO":" / nuevo"),game&&why.empty(),Controller::Action::BeginTransit,b.id});
     }
    }
    add(Kind::CargoOpen,"Mochila / bodega...",ui&&journey.returning().cargoPanelReady());
    const auto&r=journey.returning();const auto&ledger=r.surface().recovery();
    auto nextWhy=journey.recoveryReason(false);
    command("Seguir otra carga"+(nextWhy.empty()?std::string{}:" / "+nextWhy),Controller::Action::RecoveryNext,nextWhy.empty()&&ledger.rows.size()>1);
    auto collectWhy=journey.recoveryReason(true,ledger.selected);
    command("Recoger carga #"+std::to_string(ledger.selected)+(collectWhy.empty()?std::string{}:" / "+collectWhy),Controller::Action::RecoveryCollect,collectWhy.empty());out.buttons.back().recoveryId=ledger.selected;
    if(out.modal=="systems"){
     command("Cerrar sistemas",Controller::Action::SystemsClose,true);
     auto quote=journey.chargeQuote();auto offer=JourneyEngineeringPanel::charge(quote);command(offer.label,Controller::Action::ReactorRecharge,offer.enabled);out.engineeringLines=JourneyEngineeringPanel::systemsLines(quote,*out.reactorReserve);
    }else{
     auto why=journey.systemsReason(true);command("Sistemas RI-01"+(why.empty()?std::string{}:" / "+engineering148::text(why)),Controller::Action::SystemsOpen,why.empty());
    }
   }else if(out.state.phase==Journey::Phase::Transit||out.state.phase==Journey::Phase::Arrival){
    //238 xdc flow: the warp is full-screen and self-driving; no cancel, no
    //arrival button. The arrival is accepted by the scene's boundary.
   }else{
    const auto&s=journey.station();const auto&session=s.session();const auto&v=session.yard().visit();
    add(Kind::CargoOpen,"Mochila / bodega...",ui&&out.modal.empty());
    if(out.modal=="systems"){
     command("Cerrar sistemas",Controller::Action::SystemsClose,true);
     auto quote=s.chargeQuote();auto offer=JourneyEngineeringPanel::charge(quote);command(offer.label,Controller::Action::ReactorRecharge,offer.enabled);out.engineeringLines=JourneyEngineeringPanel::systemsLines(quote,*out.reactorReserve);
    }else {
     auto why=s.systemsReason(true);command("Sistemas RI-01"+(why.empty()?std::string{}:" / "+engineering148::text(why)),Controller::Action::SystemsOpen,why.empty());
    }
    if(s.holding()){
     command("Regresar al planeta de origen",Controller::Action::BeginReturn,!out.state.dirty&&out.modal.empty()&&s.resources().fuel()>0);
     command("Volver a entrar en esta estacion",Controller::Action::DockAgain,!out.state.dirty&&out.modal.empty());
    }
    else{
     // No archive serialization/copy on every HUD projection. This const view
     // observes completion only; the consuming transaction revalidates it.
     command("Aceptar salida fisica",Controller::Action::AcceptDeparture,!out.state.dirty&&session.departureReady());
     if(!out.modal.empty()&&out.modal!="systems")command("Cerrar panel de servicio",Controller::Action::ClosePanel,true);
     if(out.modal=="shop"){
      command("Abrir intercambio (L = libres)",Controller::Action::ExchangeOpen,true);
      command("Lotes de termoxita (20)",Controller::Action::CounterOpen,true,"ore");
      command("Comprar cobre / hierro",Controller::Action::CounterOpen,true,"metals");
      auto q=JourneyServicePanel::kit(session.yard().state(),v.saleTime);command(q.label,Controller::Action::VendKit,q.enabled);
     }else if(out.modal=="recycle"){
      command("Volver a tienda / R = resto",Controller::Action::ExchangeClose,true);
      add(Kind::ExchangeBatch,exchangeOne?"Lotes: UNO (cambiar)":"Lotes: TODOS (cambiar)",game);
      for(const auto&offer:supply::EXCHANGE_ITEMS){auto q=JourneyServicePanel::exchange(session.yard().state(),offer.id,v.saleTime,exchangeOne?"one":"all");command(q.label,Controller::Action::Recycle,q.enabled,offer.id);out.buttons.back().batch=exchangeOne?"one":"all";}
     }else if(out.modal=="orbeOre"||out.modal=="orbeMetals"){
      command("Volver a tienda ORBE",Controller::Action::CounterClose,true);
      auto stock=session.yard().state();stock.ctx.walk=v.walk();stock.ctx.node=v.node;auto near=v.near();stock.ctx.near=near?near->to:"";
      if(out.modal=="orbeOre"){auto q=JourneyServicePanel::lot(stock,v.saleTime,session.yard().page()=="receipt");command(q.label,Controller::Action::BuyLot,q.enabled);}
      else for(auto id:{"copper","iron"}){auto q=JourneyServicePanel::metal(stock,id,v.saleTime);command(q.label,Controller::Action::BuyMetal,q.enabled,id);}
     }else if(out.modal=="workbench"){
      const auto&stock=session.yard().state();
      if(session.yard().page()=="env"){
       command("Pagina de modulos EVA",Controller::Action::EnvironmentClose,true);
       for(auto id:workshop::CHANNELS){auto q=JourneyServicePanel::liner(stock,id);command(q.label,Controller::Action::Liner,q.enabled,id);}
      }else{
       auto mine=JourneyServicePanel::upgrade(stock,"mine");command(mine.label,Controller::Action::Upgrade,mine.enabled,"mine");
       command("Pagina de proteccion ambiental",Controller::Action::EnvironmentOpen,true);
       for(auto id:workshop::BRANCHES){auto q=JourneyServicePanel::upgrade(stock,id);command(q.label,Controller::Action::Upgrade,q.enabled,id);}
      }
     }else if(out.modal=="mineralMill"){
      out.engineeringLines=JourneyEngineeringPanel::millLines(session.yard().state(),v.millTime);
      for(int soil=0;soil<=8;++soil){auto offer=JourneyEngineeringPanel::mix(session.yard().state(),soil,v.millTime);command(offer.offer.label,Controller::Action::Mill,offer.offer.enabled,"",soil);}
     }else if(out.modal=="shipyard"){
      auto quote=s.coreQuote();auto state=session.yard().reactorState();auto offer=JourneyEngineeringPanel::core(state,quote);command(offer.label,Controller::Action::BuyCore,offer.enabled);out.engineeringLines=JourneyEngineeringPanel::coreLines(state,quote);
     }
    }
   }
  }
  const bool routePhase=out.state.phase==Journey::Phase::Transit||out.state.phase==Journey::Phase::Arrival; //238: el warp a pantalla completa no ofrece hoja experimental
  if(routePhase)out.buttons.clear(); //238: ningun boton proyectado en transito/llegada; la frontera acepta sola
  if(!routePhase&&!out.bench.open()&&!out.tradeOpen&&!out.survey.open&&out.modal!="beaconLog"&&out.modal!="passcode"&&out.modal!="chest"&&out.modal!="locker"&&out.modal!="name"&&!out.returnBook.open()&&!out.orbitMap.open()&&!out.gear.open&&!out.atlas.open()&&!out.library.open&&!confirming&&!out.cargoOpen&&bodyTarget.empty())add(Kind::OrbitOpen,"Carta orbital local / destinos",game&&JourneyOrbitMap::available(journey));
  if(!out.bench.open()&&!out.tradeOpen&&!out.survey.open&&out.modal!="beaconLog"&&out.modal!="passcode"&&out.modal!="chest"&&out.modal!="locker"&&out.modal!="name"&&!out.returnBook.open()&&!out.orbitMap.open()&&!out.gear.open&&!out.atlas.open()&&!out.library.open&&!confirming&&!out.cargoOpen&&!routePhase&&bodyTarget.empty()&&journey.surfaceActive())add(Kind::BookOpen,"Libro de campo / cabina",game&&journey.bookReason().empty()&&out.modal.empty());
  if(!out.bench.open()&&!out.tradeOpen&&!out.survey.open&&out.modal!="beaconLog"&&out.modal!="passcode"&&out.modal!="chest"&&out.modal!="locker"&&out.modal!="name"&&!out.returnBook.open()&&!out.orbitMap.open()&&!out.gear.open&&!out.atlas.open()&&!out.library.open&&!confirming&&!out.cargoOpen&&!routePhase&&bodyTarget.empty())add(Kind::GearOpen,"Cuaderno EVA / solo consulta",game&&JourneyGearBook::available(journey));
  if(!out.bench.open()&&!out.tradeOpen&&!out.survey.open&&out.modal!="beaconLog"&&out.modal!="passcode"&&out.modal!="chest"&&out.modal!="locker"&&out.modal!="name"&&!out.returnBook.open()&&!out.orbitMap.open()&&!out.atlas.open()&&!out.gear.open&&!out.library.open&&!confirming&&!out.cargoOpen&&!routePhase&&bodyTarget.empty())add(Kind::AtlasOpen,"Carta estelar / solo consulta",game&&JourneyAtlas::available(journey));
  if(!out.bench.open()&&!out.tradeOpen&&!out.survey.open&&out.modal!="beaconLog"&&out.modal!="passcode"&&out.modal!="chest"&&out.modal!="locker"&&out.modal!="name"&&!out.returnBook.open()&&!out.orbitMap.open()&&!out.atlas.open()&&!out.gear.open&&!out.library.open&&!confirming&&!out.cargoOpen&&!routePhase&&bodyTarget.empty())add(Kind::SignalsOpen,"LR-01 / cargas de otros mundos",game&&JourneyRecoveryBook::available(journey));
  if(!routePhase&&!out.bench.open()&&!out.tradeOpen&&!out.survey.open&&out.modal.empty()&&!out.returnBook.open()&&!out.orbitMap.open()&&!out.gear.open&&!out.atlas.open()&&!out.library.open&&!confirming&&!out.cargoOpen&&bodyTarget.empty()&&JourneyHabitatSurvey::available(journey))add(Kind::SurveyOpen,"Replanteo N-01 / fundar con kit",game);
  out.selected=out.buttons.empty()?0:std::min(selected,out.buttons.size()-1);
  out.layout=Layout::fit(width,height,out.selected);
  if(out.cargoOpen){
   out.layout.pack=true;out.layout.targets.resize(out.buttons.size());
   using L=JourneyPackLayout;
   for(size_t i=0;i<out.buttons.size();++i){const auto&b=out.buttons[i];L::Rect r;
    switch(b.kind){
     case Kind::Checkpoint:r=L::system(0);break;case Kind::Reload:r=L::system(1);break;case Kind::AskDiscard:r=L::system(2);break;case Kind::Pause:case Kind::Resume:r=L::system(3);break;
     case Kind::CargoClose:r=L::close;break;case Kind::CargoContainer:r=cargoHold?L::eva:L::hold;break;case Kind::CargoTab:r=cargoHold?L::hold:L::eva;break;case Kind::CargoPage:r=L::page;break;
     case Kind::CargoPrevious:r={43,202,62,13};break;case Kind::CargoNext:r={111,202,62,13};break;
     case Kind::CargoQuantity:r=L::amount(1);break;case Kind::CargoAmount:r=L::amount(b.cargoQty==64?0:2);break;
     case Kind::Game:if(b.action==Controller::Action::CargoSend||b.action==Controller::Action::CargoWithdraw)r=L::action(0);else if(b.action==Controller::Action::CargoFavoriteEva||b.action==Controller::Action::CargoFavoriteHold)r=L::action(1);else if(b.action==Controller::Action::CargoMatch)r=L::action(2);else if(b.action==Controller::Action::ReactorInstall)r=L::action(3);break;
     default:break;
    }
    out.layout.targets[i]={r.x*2,r.y*2,r.w*2,r.h*2};
   }
  }
  if(out.tradeOpen){
   using L=JourneyTradeLayout;out.layout.pack=true;out.layout.targets.resize(out.buttons.size());
   for(size_t i=0;i<out.buttons.size();++i){const auto&b=out.buttons[i];L::Rect r;
    if(b.kind==Kind::Checkpoint)r=L::system(0);else if(b.kind==Kind::Reload)r=L::system(1);else if(b.kind==Kind::AskDiscard)r=L::system(2);else if(b.kind==Kind::Pause||b.kind==Kind::Resume)r=L::system(3);
    else if(b.kind==Kind::TradeRow)r=L::row(out.modal,size_t(b.cargoIndex));
    else if(b.kind==Kind::Game){std::string key;
     switch(b.action){case Controller::Action::ClosePanel:case Controller::Action::CounterClose:case Controller::Action::ExchangeClose:key="back";break;case Controller::Action::VendKit:key="buy";break;case Controller::Action::ExchangeOpen:key="recycle";break;case Controller::Action::CounterOpen:key=b.id=="ore"?"oreLots":"metals";break;case Controller::Action::BuyLot:key="lotBuy";break;case Controller::Action::BuyMetal:key="metalBuy";break;case Controller::Action::Recycle:key=b.batch=="one"?"lot":"trade";break;default:break;}r=L::target(out.modal,key);
    }
    out.layout.targets[i]={r.x*2,r.y*2,r.w*2,r.h*2};
   }
  }
  if(out.bench.open()){
   using L=JourneyBenchLayout;out.layout.pack=true;out.layout.targets.resize(out.buttons.size());
   for(size_t i=0;i<out.buttons.size();++i){const auto&b=out.buttons[i];L::Rect r;
    if(b.kind==Kind::Checkpoint)r=L::system(0);else if(b.kind==Kind::Reload)r=L::system(1);else if(b.kind==Kind::AskDiscard)r=L::system(2);else if(b.kind==Kind::Pause||b.kind==Kind::Resume)r=L::system(3);
    else if(b.kind==Kind::BenchRow)r=L::row(out.bench.view,size_t(b.cargoIndex));else if(b.kind==Kind::BenchNextBatch)r=L::target(out.bench.view,"press");else if(b.kind==Kind::BenchAdjust)r=L::target(out.bench.view,b.soil<out.bench.soil?"less":"more");
    else if(b.kind==Kind::Game){std::string key;
     switch(b.action){case Controller::Action::ClosePanel:case Controller::Action::SystemsClose:key="back";break;case Controller::Action::EnvironmentOpen:case Controller::Action::EnvironmentClose:key="section";break;case Controller::Action::Upgrade:case Controller::Action::Liner:key="fit";break;case Controller::Action::BuyCore:key="buyCore";break;case Controller::Action::BuyAlcaudon:key="buyShrike";break;case Controller::Action::ShipyardPage:key=b.cargoIndex==0?"page:reactor":"page:shrike";break;case Controller::Action::ReactorRecharge:key="charge";break;case Controller::Action::Mill:key="press";break;default:break;}r=L::target(out.bench.view,key);
    }
    out.layout.targets[i]={r.x*2,r.y*2,r.w*2,r.h*2};
   }
  }
  if(out.survey.open){
   using L=JourneySurveyLayout;out.layout.pack=true;out.layout.targets.assign(out.buttons.size(),{});
   for(size_t i=0;i<out.buttons.size();++i){const auto&b=out.buttons[i];L::Rect a;
    switch(b.kind){case Kind::SurveyClose:a=L::cancel;break;case Kind::SurveyLeft:a=L::left;break;case Kind::SurveyRight:a=L::right;break;
     case Kind::SurveyKit:a=L::kit(size_t(b.cargoIndex));break;case Kind::SurveyFound:case Kind::SurveyConfirm:case Kind::SurveyOpen:a=L::build;break;
     case Kind::Pause:case Kind::Resume:a=L::system(0);break;case Kind::Checkpoint:a=L::system(1);break;case Kind::Reload:a=L::system(2);break;default:break;}
    out.layout.targets[i]={a.x*2,a.y*2,a.w*2,a.h*2};
   }
  }
  if(JourneyInteriorData::accepts(out.modal)&&!out.confirming){
   out.interior=JourneyInteriorData::project(journey);using L=JourneyInteriorLayout;out.layout.pack=true;out.layout.targets.assign(out.buttons.size(),{});
   for(size_t i=0;i<out.buttons.size();++i){const auto&b=out.buttons[i];L::Rect a;
    switch(b.kind){case Kind::NameCancel:a=L::nameCancel;break;case Kind::NameApply:a=L::nameApply;break;case Kind::NameSpace:a=L::nameSpace;break;case Kind::NameDelete:a=L::nameDelete;break;
     case Kind::NameChar:{const auto&abc=habitat167::alphabet();auto at=std::find(abc.begin(),abc.end(),b.id);if(at!=abc.end())a=L::letter(size_t(at-abc.begin()));break;}
     case Kind::Pause:case Kind::Resume:a=L::system(0);break;case Kind::Checkpoint:a=L::system(1);break;case Kind::Reload:a=L::system(2);break;
     case Kind::Game:switch(b.action){case Controller::Action::GateAnswer:a=L::code(b.cargoIndex);break;case Controller::Action::BeaconLogClose:case Controller::Action::ChestClose:a=L::chestClose;break;
      case Controller::Action::ChestTake:a=out.interior.cash?L::Rect{double(b.cargoQty==1?185:296),196,108,21}:L::take(b.cargoIndex,b.cargoQty!=1);break;
      case Controller::Action::LockerClose:a=L::lockerClose;break;
      case Controller::Action::LockerPut:case Controller::Action::LockerTake:a=L::lockerAction(b.action==Controller::Action::LockerPut,b.cargoIndex,b.cargoQty==1?0:1);break;
      case Controller::Action::LockerFavoriteEva:case Controller::Action::LockerFavorite:a=L::lockerAction(b.action==Controller::Action::LockerFavoriteEva,b.cargoIndex,2);break;default:break;}break;default:break;}
    out.layout.targets[i]={a.x*2,a.y*2,a.w*2,a.h*2};
   }
  }
  if(out.atlas.open()||out.modal=="natural-confirm"){
   using L=JourneyNavigationLayout;out.layout.pack=true;out.layout.targets.assign(out.buttons.size(),{});
   for(size_t i=0;i<out.buttons.size();++i){const auto&b=out.buttons[i];L::Rect a;
    if(b.kind==Kind::AtlasClose)a=L::close;
    else if(b.kind==Kind::BodyCancel)a=L::naturalCancel;
    else if(b.kind==Kind::Game&&b.action==Controller::Action::BeginTransit)a=L::naturalConfirm;
    else if(b.kind==Kind::Game&&b.action==Controller::Action::Jump)a=L::jumpConfirm;
    else if(b.kind==Kind::AtlasCommand)switch(b.cargoIndex){case 14:a=L::jumpCancel;break;case 8:a=L::back;break;case 1:a=L::bodyPrevious;break;case 2:a=L::bodyNext;break;case 13:a=L::prepare;break;case 12:a=L::origin;break;case 11:a=L::first;break;case 3:a=L::inspect;break;case 4:a=L::port;break;case 5:a=L::route;break;case 9:a=L::code;break;case 10:a=L::sol;break;}
    out.layout.targets[i]={a.x*2,a.y*2,a.w*2,a.h*2};
   }
  }
  if(out.orbitMap.open()||out.returnBook.open()){
   using L=JourneyLocalNavLayout;out.layout.pack=true;out.layout.targets.assign(out.buttons.size(),{});
   for(size_t i=0;i<out.buttons.size();++i){const auto&b=out.buttons[i];L::Rect r;
    switch(b.kind){case Kind::OrbitClose:r=L::mapClose;break;case Kind::OrbitPrevious:r=L::mapPrevious;break;case Kind::OrbitNext:r=L::mapNext;break;case Kind::OrbitAccept:r=L::mapTravel;break;
     case Kind::SignalsClose:r=L::signalClose;break;case Kind::SignalsPrevious:r=L::signalPrevious;break;case Kind::SignalsNext:r=L::signalNext;break;case Kind::SignalAtlas:r=L::signalAtlas;break;case Kind::SignalOrbit:r=L::signalOrbit;break;
     case Kind::Game:if(b.action==Controller::Action::RecoverySelect)r=L::signalGuide;else if(b.action==Controller::Action::RecoveryCollect)r=L::signalCollect;break;default:break;}
    out.layout.targets[i]={r.x*2,r.y*2,r.w*2,r.h*2};
   }
  }
  if(out.library.open||out.gear.open){
   using L=JourneyNotebooksLayout;out.layout.pack=true;out.layout.targets.assign(out.buttons.size(),{});
   for(size_t i=0;i<out.buttons.size();++i){const auto&b=out.buttons[i];L::Rect r;
    if(b.kind==Kind::BookClose)r=L::close;
    else if(b.kind==Kind::GearClose)r=out.gear.sheet<0?L::back(false):L::gearClose;
    else if(b.kind==Kind::GearRow)r=L::row(b.cargoIndex);
    else if(b.kind==Kind::GearBack)r=L::back(true);
    else if(b.kind==Kind::GearPrevious)r=L::previous();else if(b.kind==Kind::GearNext)r=L::next();
    out.layout.targets[i]={r.x*2,r.y*2,r.w*2,r.h*2};
   }
  }
  if(out.actionSheet()||out.pauseSheet()||out.confirming){
   using L=JourneyPauseLayout;out.layout.pack=true;out.layout.targets.assign(out.buttons.size(),{});
   bool disabled=false;size_t first=out.selected/L::rows*L::rows;
   for(size_t i=first;i<std::min(first+L::rows,out.buttons.size());++i)disabled|=!out.buttons[i].enabled;
   auto l=L::fit(out.buttons.size(),out.selected,disabled);
   for(size_t i=0;i<out.buttons.size();++i){auto r=out.confirming?L::confirm(i):l.row(i);out.layout.targets[i]={r.x*2,r.y*2,r.w*2,r.h*2};}
  }
  return out;
 }
};
} // namespace vy::expedition
