#pragma once
#include "journey_local_nav.hpp"
#include "journey_survey_layout.hpp"
namespace vy::expedition {
// Presentation only: the native two-step foundation and all commands stay in
// Scene/Controller. The current plan/kit labels come from the existing Panel.
struct JourneySurveyPanels {
 using P=JourneyPanel;using K=P::Kind;using L=JourneySurveyLayout;using I=JourneyInk;
 static constexpr uint32_t INK=0x12232cff,STEEL=0x576a6bff,PALE=0xe1d8baff,ORANGE=0xf3ae72ff,MINT=0xa4e1c9ff;
 template<class T>static void label(T t,const std::string&s,double x,double y,double w,uint32_t c){JourneyLocalNav::label(t,s,x,y,w,c);}
 template<class R,class T>static void draw(const P&p,R r,T t){
  if(!p.survey.open||!p.surveyPlan)return;
  const auto&plan=*p.surveyPlan;std::string reason=habitat163::reason(plan.why);auto h=L::header(startup::BookUI::width(reason));
  I::plate(r,h.x,h.y,h.w,h.h,INK,STEEL);r(h.x+2,7,2,23,ORANGE);
  std::string title=p.state.paused?"PAUSA / N-01":"REPLANTEO / N-01";
  label(t,title,240-startup::BookUI::width(title)/2.,9,h.w-12,PALE);
  label(t,reason,240-startup::BookUI::width(reason)/2.,22,h.w-10,plan.why.empty()?MINT:ORANGE);
  // Preserve the visible, unbuilt blueprint. Only header, kit strip and footer
  // cover the world; this is not an opaque replacement for terrain inspection.
  r(4,169,472,54,0x12232cf5);
  label(t,"KITS EVA / libres "+std::to_string(p.surveyKits.first)+" / protegidos "+std::to_string(p.surveyKits.second),9,173,462,PALE);
  for(size_t k=0;k<16;++k){auto a=L::kit(k);r(a.x,a.y,a.w,a.h,0x21343cff);label(t,"E"+std::to_string(k+1)+" / --",a.x+3,a.y+5,a.w-6,STEEL);}
  for(size_t i=0;i<p.buttons.size();++i){const auto&b=p.buttons[i];std::string s;switch(b.kind){
   case K::SurveyClose:s="Cancelar";break;case K::SurveyLeft:s="<";break;case K::SurveyRight:s=">";break;
   case K::SurveyKit:s=std::string("E")+std::to_string(b.cargoIndex+1)+" x"+std::to_string(b.cargoQty);break;
   case K::SurveyFound:s="CONFIRMAR";break;case K::SurveyConfirm:s="Revisar";break;case K::SurveyOpen:s="Elegir kit";break;
   case K::Pause:s="Pausa / Esc";break;case K::Resume:s="Continuar / Esc";break;case K::Checkpoint:s="Guardar F5";break;case K::Reload:s="Recargar";break;default:break;}
   if(!s.empty()){auto a=p.layout.targets.at(i);JourneyLocalNav::button(p,i,{a.x/2,a.y/2,a.w/2,a.h/2},s,false,r,t);if(b.kind==K::SurveyKit&&b.cargoIndex==p.survey.slot)r(a.x/2+3,a.y/2+1,6,2,ORANGE);}
  }
  if(p.survey.confirm){
   I::plate(r,4,40,472,34,INK,STEEL);r(6,43,2,27,ORANGE);
   label(t,"CONFIRMAR / consume 1 kit EVA E"+std::to_string(p.survey.slot+1),12,46,456,ORANGE);
   label(t,"Un puesto por mundo / Cancelar no gasta",12,60,456,PALE);
  }else{r(4,40,472,14,0x12232cdd);label(t,"A-D / stick mueve / +/-16 / elige kit y revisa",9,44,462,PALE);}
  double statusY=p.survey.confirm?78:58;r(4,statusY,472,14,0x12232cdd);
  label(t,p.state.paused?"PAUSA / plano y mundo inmoviles":p.releaseRequired?"SUELTA BOTONES Y EJES PARA CONTINUAR":p.survey.slot<0?"El plano no reserva kits / F5 no guarda el plano":"Kit elegido / mover el plano cancela la confirmacion",9,statusY+4,462,MINT);
 }
};
}
