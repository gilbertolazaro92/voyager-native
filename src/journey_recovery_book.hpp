#pragma once
#include "journey_atlas.hpp"
namespace vy::expedition {
// UI-only immutable summaries; no mutable Native, sealed stacks, remote collect
// or saved selection hidden inside a modal. Native crates remain their owners.
struct JourneyRecoveryBook {
 std::shared_ptr<const std::vector<signals::Signal>>rows;size_t selected=0;
 bool open()const{return bool(rows);}void close(){rows.reset();selected=0;}
 static bool available(const Journey&j){return j.modal().empty()&&bool(j.recoveryLocation());}
 bool show(const Journey&j){if(!available(j))return false;auto next=std::make_shared<const std::vector<signals::Signal>>(j.recoveryIndex());rows=std::move(next);selected=0;return true;}
 const signals::Signal* current()const{return open()&&selected<rows->size()?&(*rows)[selected]:nullptr;}
 void move(int delta){if(!open()||rows->empty())return;auto n=int64_t(rows->size());selected=size_t((int64_t(selected)+delta%n+n)%n);}
 startup::Canvas render()const{
  startup::Canvas c(480,270);c.R(0,0,480,270,"#091722");auto text=[&](const std::string&s,int x,int y,const char*color="#d9e5ef"){startup::uiText(c,s,x,y,color);};
  text("LR-01 / SENALES DE MUNDOS VISITADOS",10,9,"#8be1ce");text("Consulta: la carga permanece en su mundo",10,24,"#9db6bc");
  if(!open())return c;if(rows->empty()){text("Sin cargas selladas pendientes",10,60,"#f5e7ab");return c;}
  size_t first=selected/7*7;for(size_t i=first;i<std::min(first+7,rows->size());++i){auto&r=(*rows)[i];int y=47+int(i-first)*15;if(i==selected)c.R(7,y-2,465,13,"#24404d");text(signals::place(r.key)+" / #"+std::to_string(r.key.id)+" / "+std::to_string(r.amount)+" uds"+(r.current?" / ACTUAL":""),10,y,i==selected?"#f5e7ab":"#d9e5ef");}
  auto&s=*current();text(s.world+" / "+s.kind+" / profundidad "+std::to_string(int(s.depth))+"t",10,165,"#8be1ce");text("Carga: "+std::to_string(s.slots)+" pilas / "+std::to_string(s.favorites)+" protegidas",10,181);
  text(s.kind.rfind("interior ",0)==0?"Solo en la misma camara y a 24 unidades":s.anchor?"Anclaje registrado / se revalida en el mundo":"Anclaje pendiente / se buscara al volver",10,197,"#9db6bc");
  text("Clave: estrella + cuerpo + numero LOCAL",10,219,"#f5e7ab");text("Guiar no recoge / Carta no viaja ni paga RI-01",10,235,"#9db6bc");text(std::to_string(selected+1)+" / "+std::to_string(rows->size())+" - flechas / rueda - Esc cerrar",10,252);return c;
 }
};
}
