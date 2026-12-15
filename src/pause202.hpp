#pragma once
#include "journey_pause.hpp"
#include "journey_slots.hpp"
#include "radar202.hpp"
#include "quality.hpp"
#include "journey_graphics.hpp"
#include "journey_render_policy.hpp"
namespace vy::expedition {
// Ephemeral pause desk. All disk operations stay in JourneySlots/Repository.
struct Pause202 {
 enum class Page {Root,Save,Load,Overwrite,LoadConfirm,Settings,Audio,Graphics,Experimental,LegacyLoad,Effects,Rendering};
 Page page=Page::Root;size_t selected=0;int target=-1;bool ready=false;int64_t device=-2;
 std::string expected,status;std::array<JourneySlots::Slot,6>slots{};
 void root(){page=Page::Root;selected=0;target=-1;expected.clear();status.clear();ready=false;}
 static JourneyPauseLayout::Rect row(size_t count,size_t i){int stride=std::min(24,int(232/std::max(size_t(1),count)));double ph=count*stride+24,y=std::floor((270-ph)/2);return {132,y+20+i*stride,217,double(stride-1)};}
 static std::string slotLabel(size_t i,const JourneySlots::Slot&s){return std::to_string(i+1)+" / "+(s.status==JourneySlots::Status::Empty?"VACIA":s.status==JourneySlots::Status::Invalid?"NO COMPATIBLE":s.title);}
 std::vector<JourneyPause::Row>rows(const Config&cfg,bool muted,bool radar,const JourneyGraphics*effects=nullptr,const JourneyRenderSettings*render=nullptr,const JourneyRenderInfo*renderInfo=nullptr)const{
  switch(page){
   case Page::Root:return {{"Continuar"},{"Guardar partida"},{"Cargar partida"},{"Ajustes"},{std::string("Radar: ")+(radar?"SI":"NO")},{"Volver al menu"},{"Experimental"}};
   case Page::Save:case Page::Load:case Page::LegacyLoad:{std::vector<JourneyPause::Row>r;for(size_t i=0;i<(page==Page::LegacyLoad?6u:page==Page::Save?3u:4u);++i)r.push_back({i==3&&page!=Page::LegacyLoad?std::string("AUTOGUARDADO / ")+slots[i].title:slotLabel(i,slots[i]),slots[i].status!=JourneySlots::Status::Invalid&&(page==Page::Save||slots[i].status==JourneySlots::Status::Valid)});r.push_back({"Volver"});return r;}
   case Page::Overwrite:return {{"Cancelar"},{"Sobrescribir esta ranura"}};
   case Page::LoadConfirm:return {{"Cancelar"},{"Cargar / perder cambios sin guardar"}};
   case Page::Experimental:return {{"Acciones nativas"},{"Expediciones anteriores"},{"Volver"}};
   case Page::Settings:return {{"Audio"},{"Graficos"},{"Volver"}};
   case Page::Audio:{std::vector<JourneyPause::Row>r{{std::string("Silencio: ")+(muted?"SI":"NO")}};const char*names[]={"General","Viento","Lluvia y tormentas","Nave","Mochila cohete","Pasos y fauna","Herramientas y combate","Interfaz y avisos","Musica"};for(int i=0;i<9;++i)r.push_back({std::string(names[i])+": "+std::to_string(cfg.levels[i])+"%"});r.push_back({"Restablecer niveles"});r.push_back({"Volver"});return r;}
   case Page::Graphics:return {{std::string("Calidad: ")+(effects&&effects->custom()?"personalizada":qualityLabel(cfg.quality))},{"Zoom: "+std::to_string(cfg.zoom)+"%"},{"Limite: "+frameLimitLabel(cfg.fps)},{"Volver"},{"Efectos independientes"},{"Resolucion y adaptativa"}};
   case Page::Rendering:{JourneyRenderSettings fallback;JourneyRenderInfo info;const auto&r=render?*render:fallback;const auto&i=renderInfo?*renderInfo:info;return {{"Escala mundo: "+std::to_string(r.percent)+"%"},{std::string("Adaptativa: ")+(r.adaptive?"SI":"NO")},{"Efectiva: "+std::to_string(i.width)+"x"+std::to_string(i.height),false},{std::string("Estado: ")+i.status(),false},{"Restablecer render"},{"Reintentar escala"},{"Volver"}};}
   case Page::Effects:{JourneyGraphics fallback;const auto&e=effects?*effects:fallback;std::vector<JourneyPause::Row>r;for(size_t i=0;i<JourneyGraphics::COUNT;++i)r.push_back({e.text(i,cfg.quality)});r.push_back({"Restablecer a PRESET"});r.push_back({"Volver"});return r;}
  }return {};
 }
 static std::string text(const std::string&key){static const std::pair<const char*,const char*>v[]={{"swimHint","ARRIBA / ABAJO: NADAR SIN JET"},{"fuelEmergency","SIN COMBUSTIBLE: DESCENSO DE EMERGENCIA"},{"padCancel","X: CANCELAR ACERCAMIENTO"},{"cancelApproach","E: CANCELAR ACERCAMIENTO"},{"padBoard","X: EMBARCAR"},{"padMine","STICK DER.: APUNTAR   RT: EXTRAER"},{"suaHint","APUNTA Y MANTEN: RAYO SCREW-IT-ALL"},{"padReady","A: DESPEGAR   X: SALIR"},{"padOrbit","Y: MAPA   A: ATERRIZAR"},{"padFly","STICK IZQ.: VOLAR   A: ATERRIZAR"},{"refuelHint","REPOSTANDO: ESPERA O SAL CON LA ESCLUSA"},{"hintBoard","E: EMBARCAR EN ALONDRA"},{"hintTakeoff","ESPACIO: DESPEGAR   E: SALIR"},{"hintMap","M: MAPA ESTELAR"},{"hintDescend","ESPACIO: ATERRIZAR"},{"hintClimb","ARRIBA: ÓRBITA   ESPACIO: ATERRIZAR"},{"siteReturn","LLEVA EL CRISTAL A LA CONSOLA"},{"siteFindOre","CRISTAL AL OESTE DE LA ANTENA"},{"siteNeedImport","TRAE 1 CRISTAL DE OTRA VETA"},{"siteRead","{key}: LEER BALIZA"},{"siteInstall","{key}: INSTALAR 1 CRISTAL"},{"siteInspect","{key}: EXAMINAR TERMINAL"},{"rdPanel","RADAR / VT-02"},{"rdSafe","TOMA ESTABLE"},{"rdLeg","APOYO DESIGUAL"},{"rdRamp","HUECO EN RAMPA"},{"rdSlope","RAMPA EMPINADA"},{"rdBelly","ROCA CENTRAL"},{"vt_approach","ACERCANDO"},{"vt_boarding","EMBARCANDO"},{"vt_closing","SELLANDO"},{"vt_ignition","IGNICIÓN"},{"vt_lift","DESPEGUE"},{"vt_braking","FRENANDO"},{"vt_descent","DESCENSO"},{"vt_flare","NIVELACIÓN"},{"vt_touchdown","CONTACTO"},{"vt_opening","ABRIENDO"},{"vt_disembark","DESEMBARCO"}};for(auto q:v)if(key==q.first)return q.second;return {};}
 static std::string hint(const Journey&j,const JourneyPanel&p,bool pad){
  if(p.visible()||!j.surfaceActive())return {};auto v=j.surface();auto&a=v.access();const bool aboard=a.aboard();std::string key;
  if(!aboard&&water::sampleLiquids(v.world(),v.water(),v.lava(),v.passenger()).fill>0)return text("swimHint");
  const auto&flight=j.phase()==Journey::Phase::Return?j.returning().trajectory().ship():j.flight().ship();if(flight.emergency)return text("fuelEmergency");
  if(v.selene()&&!v.interior()&&!v.recovery().phase){auto e=selene201::near(v);if(e!=selene201::Event::None){auto msg=text(e==selene201::Event::Lit?"siteInstall":e==selene201::Event::Already?"siteRead":"siteInspect");auto k=msg.find("{key}");if(k!=std::string::npos)msg.replace(k,5,pad?"X":"E");return msg;}if(!aboard&&!v.selene()->online)return text(v.evaStock().count(10)?"siteReturn":selene201::hasVein(v.world(),*v.selene())?"siteFindOre":"siteNeedImport");}
  if(a.phase=="approach")key=pad?"padCancel":"cancelApproach";
  else if(a.phase!="outside"&&a.phase!="ready"&&a.phase!="landed"&&a.phase!="flight")key="vt_"+a.phase;
  else if(!aboard){if(a.canBoard(v.world(),v.passenger()))key=pad?"padBoard":"hintBoard";else if(!v.evaStock().total())key=pad?"padMine":"suaHint";}
  else{const auto&s=j.phase()==Journey::Phase::Return?j.returning().trajectory().ship():j.flight().ship();if(s.emergency)key="fuelEmergency";else if((s.phase=="ready"||s.phase=="landed")&&s.fuel<8)key="refuelHint";else if(s.phase=="ready"||s.phase=="landed")key=pad?"padReady":"hintTakeoff";else if(s.spaceBlend>=.5)return text(pad?"padOrbit":"hintMap")+(pad?"":"   "+text("hintDescend"));else key=pad?"padFly":"hintClimb";}
  return text(key);
 }
 const char*heading()const{switch(page){case Page::Root:return "PAUSA";case Page::Save:return "GUARDAR PARTIDA";case Page::Load:return "CARGAR PARTIDA";case Page::Overwrite:return "SOBRESCRIBIR";case Page::LoadConfirm:return "CARGAR PARTIDA";case Page::Settings:return "AJUSTES";case Page::Audio:return "AUDIO";case Page::Graphics:return "GRAFICOS";case Page::Effects:return "EFECTOS";case Page::Rendering:return "RESOLUCION MUNDO";case Page::Experimental:return "EXPERIMENTAL";case Page::LegacyLoad:return "EXPEDICIONES ANTERIORES";}return "PAUSA";}
 bool slotPage()const{return page==Page::Save||page==Page::Load||page==Page::LegacyLoad;}
 JourneyPauseLayout::Rect hitRow(size_t total,size_t i)const{if(slotPage())return i==total-1?JourneyPauseLayout::Rect{6,4,56,14}:JourneyPauseLayout::Rect{10,42+38*double(i),460,34};size_t first=selected/8*8;return row(std::min(total,first+8)-first,i-first);}
 template<class R,class T>void draw(const Config&cfg,bool muted,bool radar,R r,T t,const JourneyGraphics*effects=nullptr,const JourneyRenderSettings*render=nullptr,const JourneyRenderInfo*renderInfo=nullptr)const{
  using I=JourneyInk;auto all=rows(cfg,muted,radar,effects,render,renderInfo);
  if(slotPage()){r(0,0,480,270,0x05070fe6);JourneyPause::text(t,heading(),120,7,350,I::warm);I::action(r,6,4,56,14,selected==all.size()-1);JourneyPause::text(t,"VOLVER",10,7,50,I::type);r(10,22,460,16,0x294742ff);JourneyPause::text(t,page==Page::LegacyLoad?"ANTERIORES / SOLO CARGA":"LOCALES / PARTIDA COMPLETA",16,26,448,I::type);
   for(size_t i=0;i+1<all.size();++i){auto a=hitRow(all.size(),i);bool automatic=i==3&&page!=Page::LegacyLoad;const auto&slot=slots[i];r(a.x,a.y,a.w,a.h,i==selected?0x7ee7ef29:0x141a2c8c);if(i==selected)r(a.x,a.y,2,a.h,I::mint);
    if(!automatic){r(16,a.y+2,53,30,I::well);r(16,a.y+2,53,1,I::seam);r(16,a.y+31,53,1,I::seam);r(16,a.y+2,1,30,I::seam);r(68,a.y+2,1,30,I::seam);JourneyPause::text(t,"-",41,a.y+13,20,I::dim);}
    double tx=automatic?16:79;JourneyPause::text(t,automatic?"AUTOGUARDADO":"ESPACIO "+std::to_string(i+1),tx,a.y+4,470-tx,all[i].enabled?I::type:I::dim);
    JourneyPause::text(t,slot.status==JourneySlots::Status::Empty?"VACIO":slot.status==JourneySlots::Status::Invalid?"NO COMPATIBLE":slot.date.empty()?"FECHA NO DISPONIBLE":slot.date+"  "+slot.time,tx,a.y+15,470-tx,I::dim);
    if(slot.status==JourneySlots::Status::Valid)JourneyPause::text(t,slot.title,tx,a.y+25,470-tx,I::dim);
   }
   if(!status.empty())JourneyPause::text(t,status,8,258,464,I::warm);return;}
  r(0,0,480,270,JourneyPause::overlay);size_t count=all.size(),first=selected/8*8,last=std::min(count,first+8);int stride=std::min(24,int(232/std::max(size_t(1),last-first)));double ph=(last-first)*stride+24,y=std::floor((270-ph)/2);
  I::plate(r,127,y,227,ph,I::caseInk,0xa7b2aaff);for(int j=0;j<7;++j){r(137,y+7+j,2,1,I::warm);r(140,y+7+j,2,1,I::warm);}JourneyPause::text(t,heading(),149,y+7,count>8?120:165,I::sun);if(count>8)JourneyPause::text(t,std::to_string(first/8+1)+"/"+std::to_string((count+7)/8),310,y+7,36,I::dim);
  for(size_t i=first;i<last;++i){auto a=row(last-first,i-first);I::action(r,a.x,a.y,a.w,a.h,i==selected);JourneyPause::text(t,all[i].label,a.x+8,a.y+std::floor(a.h/2)-4,a.w-16,all[i].enabled?(i==selected?I::black:I::type):I::dim);}
  if(!status.empty())JourneyPause::text(t,status,8,258,464,I::warm);
 }
};
}
