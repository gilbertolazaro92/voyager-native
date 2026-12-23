#pragma once
#include "journey_navigation_layout.hpp"
#include "journey_local_nav.hpp"
namespace vy::expedition {
// Four navigation views. Only immutable snapshots/live offers, no commands,
// discovery flags, destination material estimates or resource reservations.
struct JourneyNavigation {
 using P=JourneyPanel;using K=P::Kind;using A=P::Controller::Action;using L=JourneyNavigationLayout;using Rct=L::Rect;
 static constexpr uint32_t INK=0xe2eee8ff,MUTED=0x9db6bcff,GOLD=0xffd78bff,MINT=0x8be1ceff,LINE=0x31505eff,NIGHT=0x091722ff,PANEL=0x112631ff;
 template<class T>static void label(T t,const std::string&s,double x,double y,double w,uint32_t c=INK){JourneyLocalNav::label(t,s,x,y,w,c);}
 template<class R,class T>static void key(const P&p,size_t i,Rct a,const std::string&name,R r,T t){JourneyLocalNav::button(p,i,{a.x,a.y,a.w,a.h},name,true,r,t);}
 template<class R,class T>static void arrows(Rct a,bool right,R r,T){r(a.x,a.y,a.w,a.h,0x17283bff);r(a.x,a.y,a.w,1,0x36536aff);r(a.x,a.y+a.h-1,a.w,1,0x36536aff);for(int dy=-3;dy<=3;++dy)r(a.x+std::floor(a.w/2)+(right?2-std::abs(dy):std::abs(dy)-2),a.y+std::floor(a.h/2)+dy,1,1,INK);}
 template<class R,class T>static void atlas(const P&p,R r,T t){if(p.atlas.remote())system(p,r,t);else galaxy(p,r,t);}
 template<class R,class T>static void galaxy(const P&p,R r,T t){
  // Chart::draw retains exact native projection, stars and routes; decorate the
  // existing raster without masking any plotted star or assigning visited flags.
  r(0,0,480,23,0x192f3cff);r(0,0,3,19,MINT);label(t,p.atlas.located()?"ATLAS / GALAXIA":"ATLAS / REFERENCIA",8,6,280,INK);
  r(328,26,146,210,PANEL);auto&chart=p.atlas.data->chart;auto&s=*chart.star();auto&home=chart.atlas->stars[chart.from()];uint32_t colors[]={0xffad7cff,0xffdb8fff,0xaddcf9ff};const char*sectors[]={"LIRA","VELA","ARA","CORVO"};r(328,26,3,210,colors[s.spec]);
  label(t,std::string(sectors[s.sector])+" / "+s.id,335,32,133,MUTED);label(t,s.name,335,47,133,colors[s.spec]);label(t,std::string("KGA").substr(s.spec,1)+(s.port?" / PUERTO":" / SIN PUERTO"),335,61,133);
  label(t,p.atlas.located()?"DESDE "+home.id:"SOL ES REFERENCIA",335,78,133,GOLD);auto cost=galaxy::fare(&home,&s);label(t,cost?"DIRECTO "+std::to_string(*cost):"FUERA DE RADIO",335,92,133);
  label(t,chart.path?"RUTA "+std::to_string(chart.path->cost)+" / "+std::to_string(chart.path->stops.size()-1)+" TRAMOS":"SIN RUTA",335,106,133,MINT);label(t,"Coste teorico de ruta",335,120,133,MUTED);label(t,"SELECCIONAR NO VIAJA",335,133,133,GOLD);
  if(chart.path){std::string row;int y=148;for(auto i:chart.path->stops){auto id=chart.atlas->stars[i].id;if(startup::BookUI::width(row+" > "+id)>132){if(y<=178)label(t,row,335,y,133,MUTED);y+=10;row.clear();}row+=(row.empty()?"":" > ")+id;}if(y<=178)label(t,row,335,y,133,MUTED);}
  label(t,p.atlas.code(),335,188,133,INK);label(t,chart.notice.empty()?(p.atlas.located()?"Origen guardado / carta":"Referencia no es GPS"):chart.notice,335,200,133,MUTED);
  r(0,239,480,31,NIGHT);arrows(L::previous,false,r,t);arrows(L::next,true,r,t);
  for(size_t i=0;i<p.buttons.size();++i){auto&b=p.buttons[i];Rct a;std::string name;if(b.kind==K::AtlasClose){a=L::close;name="Cerrar";}else if(b.kind==K::AtlasCommand)switch(b.cargoIndex){case 12:a=L::origin;name="Origen";break;case 11:a=L::first;name="Escala";break;case 3:a=L::inspect;name="Sistema";break;case 4:a=L::port;name="Puerto";break;case 5:a=L::route;name=chart.showRoute?"Ruta ON":"Ruta OFF";break;case 9:a=L::code;name="Codigo";break;case 10:a=L::sol;name="SOL";break;}if(a.w)key(p,i,a,name,r,t);}
 }
 template<class R,class T>static void system(const P&p,R r,T t){
  auto a=L::system;const auto&nav=p.atlas;auto&s=*nav.data->system;auto&star=*nav.data->chart.star();r(0,0,480,270,NIGHT);r(a.x,a.y,a.w,a.h,PANEL);r(a.x,a.y,a.w,1,LINE);r(a.x,a.y+a.h-1,a.w,1,LINE);r(a.x+1,a.y+1,a.w-2,16,0x192f3cff);r(a.x,a.y,3,17,MINT);
  label(t,nav.location(),8,7,nav.confirming?464:388,MUTED);label(t,nav.confirming?"RI-01 / CONFIRMAR SALTO":"RI-01 / FICHA DE RUMBO",a.x+9,a.y+6,274,MINT);label(t,star.id,a.x+a.w-35,a.y+6,30,GOLD);
  label(t,star.name,a.x+10,a.y+23,186);label(t,"NAV "+nav.code(),a.x+200,a.y+23,172,MUTED);r(a.x+9,a.y+42,a.w-18,1,LINE);
  if(nav.body>=0&&nav.body<int(s.bodies.size())){auto&b=s.bodies[size_t(nav.body)];label(t,b.id+" / "+b.name+" / "+b.kind,a.x+10,a.y+49,a.w-20);label(t,JourneyDestinationScope::risk(b).text+(b.id==s.start?" / INICIO":"")+(JourneyDestinationScope::fortress(b)?" / FORTALEZA APLAZADA":" / Solo inspeccion"),a.x+10,a.y+61,a.w-20,JourneyDestinationScope::fortress(b)?GOLD:MUTED);
   label(t,b.id+" "+b.type+" / "+b.zone+" / "+std::to_string(b.temperature)+" C / ancho "+std::to_string(b.width),8,239,412,MINT);label(t,std::to_string(nav.body+1)+" / "+std::to_string(s.bodies.size())+" - "+(JourneyDestinationScope::hasAtmosphere(b)?"Con atmosfera":"Sin atmosfera")+" / clasificacion",8,251,412,MUTED);
  }
  auto q=nav.quote();auto number=[](std::optional<int>n){return n?std::to_string(*n):"--";};double gutter=(a.w-20)/3;
  const std::string labs[]={"Reserva","Ida","Llegada"};std::string nums[]={q?std::to_string(q->charge):"--",q?number(q->cost):"--",q?number(q->left):"--"};
  for(int i=0;i<3;++i){double x=a.x+9+i*gutter;r(x,a.y+76,gutter-2,26,0x0b1d29ff);label(t,labs[i],x+5,a.y+79,gutter-12,MUTED);label(t,nums[i],x+5,a.y+91,gutter-12,i==1?GOLD:INK);}
  label(t,q?JourneyJumpSurvey::reason(*q):"Sin origen estelar / no se cotiza salto",a.x+10,a.y+108,a.w-20,q&&q->why.empty()?MINT:GOLD);
  label(t,q?"TX libre EVA "+std::to_string(nav.data->reserve.evaOre)+" / bodega "+std::to_string(nav.data->reserve.holdOre)+" / local sin sondear":"Solo coordenadas / no es partida",a.x+10,a.y+121,a.w-20,MUTED);
  label(t,nav.confirming?"ARRIBO FIJO "+s.start+" / guarda llegada y debita una vez":s.yard?"S0 ordinaria presente / fortalezas aplazadas":"Sin S0 / fortalezas aplazadas",a.x+10,a.y+134,a.w-20,GOLD);
  label(t,nav.confirming?"Cancelar conserva mundo y RI-01":nav.jumpReason().empty()?"Salto de ida / sin reserva de vuelta obligada":"Salto bloqueado / "+nav.jumpReason(),a.x+10,a.y+146,a.w-20,MUTED);
  for(size_t i=0;i<p.buttons.size();++i){auto&b=p.buttons[i];Rct box;std::string name;if(b.kind==K::AtlasClose){box=L::close;name="Cerrar";}else if(b.kind==K::Game&&b.action==A::Jump){box=L::jumpConfirm;name="Confirmar salto";}else if(b.kind==K::AtlasCommand)switch(b.cargoIndex){case 8:box=L::back;name="Volver";break;case 1:box=L::bodyPrevious;name="<";break;case 2:box=L::bodyNext;name=">";break;case 13:box=L::prepare;name="Preparar";break;case 14:box=L::jumpCancel;name="Cancelar";break;}if(box.w)key(p,i,box,name,r,t);}
  if(nav.confirming)label(t,"El cuerpo inspeccionado NO cambia el arribo",8,24,464,GOLD);
 }
 template<class R,class T>static void natural(const P&p,R r,T t){
  auto a=L::natural;r(0,0,480,270,0x03070fd4);r(a.x,a.y,a.w,a.h,0x0b1727ff);r(a.x,a.y,a.w,1,0x36536aff);r(a.x,a.y+a.h-1,a.w,1,0x36536aff);r(a.x+1,a.y+1,a.w-2,15,0x172c40ff);r(a.x,a.y,3,16,0x91e1b8ff);
  label(t,"NAV / CONFIRMAR VIAJE LOCAL",a.x+10,a.y+5,a.w-20,MINT);label(t,p.location,a.x+10,a.y+25,a.w-20,GOLD);
  auto lines=startup::BookUI::words(p.destinationSummary,int(a.w-24));int y=int(a.y+46);for(auto&line:lines){if(y>a.y+99)break;label(t,line,a.x+12,y,a.w-24);y+=13;}
  r(a.x+10,a.y+109,a.w-20,1,0x36536aff);label(t,"1.7 s / mismo equipo y stock actuales",a.x+12,a.y+121,a.w-24,MINT);label(t,"La ficha no genera terreno ni estima mineral",a.x+12,a.y+136,a.w-24,MUTED);label(t,"Cancelar no inicia viaje ni consume recursos",a.x+12,a.y+151,a.w-24,MUTED);label(t,"Solo viaja tras esta confirmacion",a.x+12,a.y+166,a.w-24,GOLD);
  for(size_t i=0;i<p.buttons.size();++i){auto&b=p.buttons[i];if(b.kind==K::BodyCancel)key(p,i,L::naturalCancel,"Cancelar",r,t);else if(b.kind==K::Game&&b.action==A::BeginTransit)key(p,i,L::naturalConfirm,"Confirmar viaje",r,t);}
 }
};
}
