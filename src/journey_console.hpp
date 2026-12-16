#pragma once
#include "journey_pause.hpp"
#include "journey_panel.hpp"
#include "journey_local_nav.hpp"
namespace vy::expedition {
// Original renderPause composition reused for native expedition actions.
// Route cards are PC adaptations of original enamel primitives, not new travel
// state: every field is projected from the existing current journey.
struct JourneyConsole {
 using P=JourneyPanel;using I=JourneyInk;
 template<class T>static void label(T t,const std::string&s,double x,double y,double w,uint32_t c=I::type){JourneyLocalNav::label(t,s,x,y,w,c);}
 static double fraction(const P::RouteReadout&d){return d.duration>0?std::clamp(d.elapsed/d.duration,0.,1.):0.;}
 static std::string remaining(const P::RouteReadout&d){int tenths=int(std::ceil(std::max(0.,d.duration-d.elapsed)*10-1e-8));return std::to_string(tenths/10)+"."+std::to_string(tenths%10)+" s";}
 template<class R,class T>static void routeCard(const P&p,bool narrow,R r,T t){const auto&d=p.route;double x=narrow?4:127,y=narrow?32:79,w=narrow?115:227;
  I::plate(r,x,y,w,151,I::caseInk,I::seam);label(t,d.returning?"REGRESO":d.arrival?"LLEGADA":"TRANSITO LOCAL",x+7,y+8,w-14,I::warm);
  label(t,"DESDE",x+7,y+26,w-14,I::dim);label(t,d.from,x+7,y+38,w-14,I::sun);
  label(t,"HACIA",x+7,y+56,w-14,I::dim);label(t,d.to,x+7,y+68,w-14,I::sun);
  if(d.returning){
   I::gauge(r,x+7,y+85,w-14,fraction(d),I::mint,5);
   label(t,std::to_string(int(std::round(100*fraction(d))))+"% / "+remaining(d),x+7,y+96,w-14,I::mint);
   label(t,"Espera la orbita",x+7,y+114,w-14,I::type);
   label(t,p.state.paused?"PAUSA":p.panelFocus?"Acciones fijas":"Pausa > Experimental",x+7,y+132,w-14,I::dim);
  }else{
   // Mensaje minimo para transito/llegada: una unica opcion pulsable (la frontera).
   // Nada de la lista de acciones experimentales; el mundo sigue avanzando.
   const bool arrival=d.arrival;
   I::gauge(r,x+7,y+85,w-14,fraction(d),I::mint,5);
   label(t,arrival?(std::to_string(int(std::round(100*fraction(d))))+"% / LISTA PARA ACEPTAR"):(std::to_string(int(std::round(100*fraction(d))))+"% / "+remaining(d)),x+7,y+94,w-14,I::mint);
   I::action(r,x+7,y+106,w-14,20,false);
   label(t,arrival?"ACEPTAR LLEGADA":"CANCELAR TRANSITO",x+13,y+111,w-26,I::sun);
   label(t,"Enter / A o clic (autoguarda)",x+7,y+128,w-14,I::dim);
  }
 }
 template<class R,class T>static void backdrop(const P&p,R r,T t){if(!p.route.active)return;r(0,0,480,270,I::night);if(!p.actionSheet())routeCard(p,false,r,t);}
 template<class R,class T>static void menu(const P&p,R r,T t,const std::string&notice={}){
  std::vector<JourneyPause::Row>rows;for(const auto&b:p.buttons)rows.push_back({b.label,b.enabled});
  JourneyPause::draw(rows,p.selected,false,!p.releaseRequired,r,t,{},p.state.blocked?"RECUPERAR":"EXPERIMENTAL");
  if(p.route.active)routeCard(p,true,r,t);
  else{I::plate(r,4,32,115,151,I::caseInk,I::seam);label(t,"EXPEDICION",11,40,101,I::warm);label(t,p.title,11,59,101);label(t,p.location,11,76,101,I::mint);label(t,p.state.blocked?"GUARDADO BLOQUEADO":p.state.dirty?"CAMBIOS LOCALES":"SIN CAMBIO LOCAL",11,97,101,I::dim);label(t,"Fuel "+std::to_string(int(p.shipFuel)),11,116,101);label(t,"Jet "+std::to_string(int(p.jetFuel)),11,133,101);label(t,p.credits?std::to_string(*p.credits)+" CR":"CR / --",11,150,101,I::sun);}
  I::plate(r,362,32,114,70,I::caseInk,I::seam);label(t,"CONTROL PC",369,40,100,I::warm);label(t,"Arriba/abajo",369,57,100);label(t,"Enter / A",369,71,100);label(t,"Raton elige",369,85,100,I::dim);
  if(p.route.active){label(t,p.route.arrival?"Enter/A guarda y acepta":p.route.returning?"Regreso local":"Cancelar",369,119,100,I::mint);label(t,p.route.arrival?"Aqui mismo":p.route.returning?"hasta la orbita":"autoguarda y vuelve",369,133,100,I::dim);}
  // Replace pause-specific footer: opening this menu never toggles paused.
  r(0,236,480,34,I::night);
  if(p.selected<p.buttons.size())label(t,p.buttons[p.selected].label,8,238,464);
  label(t,p.releaseRequired?"SUELTA BOTONES Y EJES PARA CONTINUAR":p.state.blocked?"REINTENTA GUARDAR O DESCARTA LOCAL EXPLICITAMENTE":p.route.active&&!p.panelFocus?"PAUSA > EXPERIMENTAL / EL VIAJE AVANZA":p.route.active?"ESC ABRE PAUSA / F5 GUARDA":"ESC ABRE PAUSA / F5 GUARDA",8,249,464,I::sun);
  label(t,notice.empty()?p.storage:notice,8,259,464,p.state.blocked?I::red:I::dim);
 }
};
}
