#pragma once
#include "journey_local_nav_layout.hpp"
#include "journey_local_nav_art178.hpp"
#include "journey_panel.hpp"
namespace vy::expedition {
// Stateless original-style local navigation. Actions/keys/quotes are taken only
// from live Panel; there is no mutable owner, remote load or command here.
struct JourneyLocalNav {
 using L=JourneyLocalNavLayout;using P=JourneyPanel;using K=P::Kind;using I=JourneyInk;
 static constexpr uint32_t GOLD=0xffcf6bff,INK=0xcfe3ffff,CYAN=0x7ee7efff,DIM=0x7f8db0ff;
 static constexpr uint32_t DARK=0x12232cff,LINE=0x50656bff,STRIP=0x263b42ff,PAPER=0xf2e7ceff,MINT=0xa6e2d9ff,AMBER=0xffd08bff,MUTED=0xb4c4bfff;
 template<class T>static void label(T t,const std::string&s,double x,double y,double w,uint32_t c){t(startup::BookUI::shortText(s,int(w)),x,y,w,c);}
 template<class R>static void key(R r,double x,double y){for(const auto&a:localnav178art::key)r(x+a.x,y+a.y,a.w,a.h,a.color);}
 template<class R,class T>static void button(const P&p,size_t index,L::Rect a,const std::string&name,bool chart,R r,T t){
  if(index>=p.buttons.size())return;const auto&b=p.buttons[index];bool focus=index==p.selected;
  if(chart){r(a.x,a.y,a.w,a.h,focus?0x244846ff:0x17283bff);r(a.x,a.y,a.w,1,focus?0x91e1b8ff:0x36536aff);r(a.x,a.y+a.h-1,a.w,1,focus?0x91e1b8ff:0x36536aff);}
  else I::action(r,a.x,a.y,a.w,a.h,focus);
  // Chevrons are geometry, not missing '<'/'>' glyphs in the native font.
  if(name=="<"||name==">"){auto c=chart?0xe4f2f8ff:PAPER;double cx=a.x+std::floor(a.w/2),cy=a.y+std::floor(a.h/2);for(int dy=-3;dy<=3;++dy)r(cx+(name=="<"?std::abs(dy)-2:2-std::abs(dy)),cy+dy,1,1,c);return;}
  auto s=startup::BookUI::shortText(name,int(a.w-8));label(t,s,a.x+(a.w-startup::BookUI::width(s))/2,a.y+std::floor((a.h-7)/2),startup::BookUI::width(s),!b.enabled?(focus?0x40544eff:MUTED):chart?(focus?0xd3ffddff:0xe4f2f8ff):(focus?I::black:PAPER));
  if(!b.enabled)r(a.x+2,a.y+2,2,a.h-4,LINE);
 }
 template<class R,class T>static void orbit(const P&p,R r,T t){
  // Underlying raster retains the native fixed-epoch catalogue diagram. Hide
  // its old sidebar instructions and replace only the header/status/controls.
  r(0,0,480,26,0x04050cff);label(t,"CARTA ORBITAL LOCAL",8,5,240,GOLD);label(t,"ORIGEN "+p.orbitMap.data->origin,290,5,182,CYAN);
  label(t,"Seleccionar no viaja / epoca fija 0",8,16,460,DIM);r(0,216,480,54,0x080a16ff);
  auto id=p.orbitMap.target();const auto*b=p.orbitMap.data->system.find(id);label(t,id+(id==p.orbitMap.data->origin?" / ACTUAL":"")+(b?" / "+b->name:" / ORBE S0"),12,219,b?216:460,INK);
  //277 Lectura de hostiles antes de viajar, con los colores de la ficha original.
  if(b){static constexpr uint32_t marker[]={0x91e1b8ff,0xffd081ff,0xff9378ff};auto q=JourneyDestinationScope::reachable(*b)?p.orbitRisk:JourneyDestinationScope::Risk{2,"FORTALEZA"};int level=std::clamp(q.level,0,2);for(int i=0;i<3;++i)r(233+i*3,224-i*2,2,3+i*2,i<=level?marker[level]:0x36536aff);label(t,q.text,244,219,228,marker[level]);}
  label(t,p.orbitNotice,12,231,460,CYAN);
  for(size_t i=0;i<p.buttons.size();++i){const auto&b=p.buttons[i];switch(b.kind){case K::OrbitClose:button(p,i,L::mapClose,"Cerrar",true,r,t);break;case K::OrbitPrevious:button(p,i,L::mapPrevious,"<",true,r,t);break;case K::OrbitNext:button(p,i,L::mapNext,">",true,r,t);break;case K::OrbitAccept:button(p,i,L::mapTravel,p.orbitOffer&&p.orbitOffer->kind==K::DeferredDestination?"Pendiente":"Viajar",true,r,t);break;default:break;}}
  label(t,std::to_string(p.orbitMap.selected+1)+" / "+std::to_string(p.orbitMap.data->ids.size())+" - Esc/B: cerrar",142,251,232,DIM);
 }
 template<class R,class T>static void signalCard(const P&p,R r,T t){
  auto b=L::signalPanel;r(0,0,480,270,0x0c171dd1);I::plate(r,b.x,b.y,b.w,b.h,DARK,LINE);r(b.x+2,b.y+2,b.w-4,18,STRIP);r(b.x+3,b.y+3,3,15,MINT);label(t,"LR-01 / SENALES",b.x+11,b.y+8,250,PAPER);
  auto s=p.returnBook.current();if(s){auto count=std::to_string(p.returnBook.selected+1)+" / "+std::to_string(p.returnBook.rows->size());label(t,count,b.x+b.w-10-startup::BookUI::width(count),b.y+8,startup::BookUI::width(count),MUTED);
   I::cut(r,b.x+9,b.y+24,46,50,STRIP,2);key(r,b.x+12,b.y+26);double tx=b.x+62,end=b.x+b.w-10;
   label(t,"SENAL #"+std::to_string(s->key.id),tx,b.y+26,156,AMBER);label(t,s->selected?"RUMBO ACTIVO":s->current?"SELLADO LOCAL":"SELLADO REMOTO",end-96,b.y+26,96,s->selected?MINT:MUTED);
   label(t,s->world,tx,b.y+39,end-tx,PAPER);label(t,signals::place(s->key),tx,b.y+51,end-tx,MUTED);label(t,std::to_string(s->slots)+" pilas / "+std::to_string(s->amount)+" uds",tx,b.y+63,end-tx,MUTED);
   r(b.x+10,b.y+79,b.w-20,1,LINE);label(t,"Caida",b.x+12,b.y+85,48,0x9cb9b6ff);label(t,s->kind+" / X "+std::to_string(int(s->fall.x))+" / "+std::to_string(int(s->depth))+"t",b.x+65,b.y+85,b.w-78,PAPER);
   label(t,"Anclaje",b.x+12,b.y+98,48,0x9cb9b6ff);label(t,s->kind.rfind("interior ",0)==0?"Revalidar misma camara / distancia":s->anchor?"X "+std::to_string(int(s->anchor->x))+" / Y "+std::to_string(int(s->anchor->y)):"Pendiente / buscar al volver",b.x+65,b.y+98,b.w-78,PAPER);
   label(t,"Protegidas: "+std::to_string(s->favorites)+" / clave LOCAL + estrella + cuerpo",b.x+12,b.y+112,b.w-24,MUTED);
   label(t,"Guiar no viaja / Recoger exige estar alli",b.x+12,b.y+126,b.w-24,MUTED);
   label(t,"Cambiar ficha no cambia el rumbo",b.x+56,190,b.w-112,MUTED);
  }else{label(t,"Sin cargas selladas pendientes",b.x+18,b.y+70,b.w-36,AMBER);label(t,"Ninguna carga se crea al consultar",b.x+18,b.y+86,b.w-36,MUTED);}
  for(size_t i=0;i<p.buttons.size();++i){const auto&bt=p.buttons[i];L::Rect a;std::string name;switch(bt.kind){case K::SignalsClose:a=L::signalClose;name="Cerrar";break;case K::SignalsPrevious:a=L::signalPrevious;name="<";break;case K::SignalsNext:a=L::signalNext;name=">";break;case K::SignalAtlas:a=L::signalAtlas;name="Ver estrella / no viaja";break;case K::SignalOrbit:a=L::signalOrbit;name="Ver cuerpo / no viaja";break;case K::Game:if(bt.action==P::Controller::Action::RecoverySelect){a=L::signalGuide;name="Guiar";}else if(bt.action==P::Controller::Action::RecoveryCollect){a=L::signalCollect;name="Recoger";}break;default:break;}if(a.w)button(p,i,a,name,false,r,t);
   if(bt.kind==K::Game&&bt.action==P::Controller::Action::RecoveryCollect)label(t,bt.label,8,8,464,bt.enabled?MINT:AMBER);
  }
  if(p.selected<p.buttons.size())label(t,p.buttons[p.selected].label,8,22,464,MUTED);
 }
};
}
