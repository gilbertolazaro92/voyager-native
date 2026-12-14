#pragma once
#include "journey_local_nav.hpp"
#include "journey_interior_layout.hpp"
#include "journey_interior_art180.hpp"
#include "journey_pack.hpp"
namespace vy::expedition {
struct JourneyInteriorPanels {
 using P=JourneyPanel;using K=P::Kind;using A=P::Controller::Action;using L=JourneyInteriorLayout;using I=JourneyInk;
 static constexpr uint32_t NAME_INK=0x12232cff,NAME_DARK=0x21343cff,STEEL=0x576a6bff,PALE=0xe1d8baff,ORANGE=0xf3ae72ff,NAME_MINT=0xa4e1c9ff;
 static constexpr uint32_t INK=0x10242aff,FACE=0x233b40ff,LINE=0x6f8a84ff,MILK=0xe8e1c5ff,COP=0xf0b884ff,MINT=0xb2dfccff;
 template<class T>static void label(T t,const std::string&s,double x,double y,double w,uint32_t c=MILK){JourneyLocalNav::label(t,s,x,y,w,c);}
 template<class R,class T>static void button(const P&p,size_t i,const std::string&s,R r,T t){auto a=p.layout.targets.at(i);JourneyLocalNav::button(p,i,{a.x/2,a.y/2,a.w/2,a.h/2},s,false,r,t);}
 template<class R>static void portrait(const std::string&model,bool awake,double x,double y,R r){for(const auto&s:interior180art::sprites)if(model==s.model&&awake==s.awake)for(int i=s.first;i<s.first+s.count;++i){auto a=interior180art::spans[i];r(x+(int(a.x)-32)*2,y+(int(a.y)-32)*2,a.w*2,2,a.color);}}
 template<class R,class T>static void draw(const P&p,R r,T t){
  if(p.modal=="passcode"){gate(p,r,t);return;}r(0,0,480,270,0x07151eff);
  if(p.modal=="beaconLog")beaconLog(p,r,t);else if(p.modal=="name")name(p,r,t);else if(p.modal=="locker")locker(p,r,t);else chest(p,r,t);
  if(p.modal!="locker")label(t,p.state.paused?"PAUSA / ESC CONTINUA":p.storage,8,229,464,p.state.blocked?ORANGE:LINE);
  if(p.selected<p.buttons.size()&&p.modal!="name")label(t,p.buttons[p.selected].label,8,p.modal=="locker"?251:259,464,MINT);
 }
 template<class R,class T>static void beaconLog(const P&p,R r,T t){auto a=L::chest;I::plate(r,a.x,a.y,a.w,a.h,INK,LINE);r(a.x+3,a.y+3,a.w-6,23,FACE);if(p.interior.note){const auto&n=*p.interior.note;label(t,n.title,a.x+12,a.y+11,a.w-24,COP);label(t,n.stamp+(p.interior.noteRead?" / LEIDO":""),a.x+12,a.y+37,a.w-24,MINT);double y=a.y+58;for(const auto&para:{n.heading,n.detail}){std::istringstream words(para);std::string word,line;while(words>>word){if(!line.empty()&&line.size()+word.size()+1>45){label(t,line,a.x+12,y,a.w-24);y+=12;line.clear();}if(!line.empty())line+=' ';line+=word;}if(!line.empty()){label(t,line,a.x+12,y,a.w-24);y+=12;}y+=7;}}
  else{label(t,"PARTE DE CAMPO",a.x+12,a.y+11,a.w-24,COP);label(t,"L-07 / B-03",a.x+12,a.y+37,a.w-24,MINT);label(t,"Deje la veleta al "+p.interior.beaconBearing,a.x+12,a.y+60,a.w-24);label(t,"de esta esclusa.",a.x+12,a.y+74,a.w-24);label(t,"La nieve tapo el sensor.",a.x+12,a.y+99,a.w-24);label(t,"Ate su racor al mastil",a.x+12,a.y+113,a.w-24);label(t,"con un cable azul.",a.x+12,a.y+127,a.w-24);}for(size_t i=0;i<p.buttons.size();++i)if(p.buttons[i].action==A::BeaconLogClose||p.buttons[i].kind==K::Checkpoint||p.buttons[i].kind==K::Reload||p.buttons[i].kind==K::Pause||p.buttons[i].kind==K::Resume)button(p,i,p.buttons[i].action==A::BeaconLogClose?"Cerrar":p.buttons[i].kind==K::Checkpoint?"Guardar F5":p.buttons[i].kind==K::Reload?"Recargar":p.state.paused?"Continuar":"Pausa",r,t);}
 template<class R,class T>static void name(const P&p,R r,T t){auto a=L::name;I::plate(r,a.x,a.y,a.w,a.h,NAME_INK,STEEL);label(t,"FIRMAR PLACA / N-01",a.x+9,a.y+8,a.w-18,ORANGE);r(a.x+7,a.y+21,a.w-14,18,NAME_DARK);label(t,p.namePreview.empty()?"SIN NOMBRE VALIDO":p.namePreview,a.x+12,a.y+27,a.w-24,NAME_MINT);label(t,"Borrador / "+std::to_string(p.nameText.size())+" bytes / sin firmar",8,8,464,PALE);label(t,"18 caracteres / Enter firma / Tab-X-B cancela",8,22,464,NAME_MINT);
  for(size_t i=0;i<p.buttons.size();++i){auto&b=p.buttons[i];std::string s;switch(b.kind){case K::NameChar:s=b.id;break;case K::NameCancel:s="Cancelar";break;case K::NameApply:s="Firmar";break;case K::NameSpace:s="Espacio";break;case K::NameDelete:s="Borrar";break;case K::Pause:s="Pausa";break;case K::Resume:s="Continuar";break;case K::Checkpoint:s="Guardar F5";break;case K::Reload:s="Recargar";break;default:break;}if(!s.empty())button(p,i,s,r,t);}
  label(t,"F5 guarda la placa firmada, NO el borrador",8,259,464,LINE);
 }
 template<class R,class T>static void locker(const P&p,R r,T t){auto a=L::locker;I::plate(r,a.x,a.y,a.w,a.h,INK,LINE);r(a.x+3,a.y+3,a.w-6,22,FACE);label(t,"ARMARIO LOCAL N-01",a.x+10,a.y+10,290,COP);
  for(int col=0;col<3;++col)label(t,col==0?"ARMARIO / 8":col==1?"EVA / 1-8":"EVA / 9-16",9+156*col,35,148,MINT);
  for(int k=0;k<24;++k){bool eva=k>=8;int slot=eva?k-8:k;auto a=L::lockerCell(eva,slot);r(a.x,a.y,a.w,a.h,FACE);const auto&q=p.interior.slots[size_t(k)];std::string s=(eva?"E":"A")+std::to_string(slot+1)+" / ";if(q.n){s+=std::string(items::catalog[q.id].id)+" x"+std::to_string(q.n)+(q.favorite?" P":"");}else s+="--";label(t,s,a.x+2,a.y+1,a.w-4,q.favorite?COP:MILK);}
  for(size_t i=0;i<p.buttons.size();++i){auto&b=p.buttons[i];std::string s;if(b.action==A::LockerClose)s="Cerrar";else if(b.action==A::LockerPut||b.action==A::LockerTake)s=b.cargoQty==1?(b.action==A::LockerPut?"Dep1":"Ret1"):"Pila";else if(b.action==A::LockerFavorite||b.action==A::LockerFavoriteEva){size_t k=size_t(b.cargoIndex)+(b.action==A::LockerFavoriteEva?8:0);s=p.interior.slots[k].favorite?"Libre":"Prot";}if(!s.empty())button(p,i,s,r,t);}
  label(t,p.state.paused?"PAUSA / ESC CONTINUA":"P=protegido / F5 guarda / E-X-B cierra",9,240,462,LINE);
 }
 template<class R,class T>static void chest(const P&p,R r,T t){auto a=L::chest;I::plate(r,a.x,a.y,a.w,a.h,INK,LINE);r(a.x+3,a.y+3,a.w-6,18,FACE);r(a.x+4,a.y+4,3,15,COP);label(t,p.title,a.x+12,a.y+9,a.w-24);label(t,p.location,8,8,464,MINT);label(t,p.interior.cash?"DESTINO / SALDO DE CREDITOS":"DESTINO / MOCHILA EVA - sobrante en cofre",a.x+10,a.y+29,a.w-20,COP);
  if(p.interior.cash){label(t,"CR RESTANTES: "+std::to_string(p.interior.remainder),a.x+12,a.y+66,a.w-24,COP);label(t,"No ocupa huecos de inventario",a.x+12,a.y+88,a.w-24,LINE);}
  else for(int k=0;k<8;++k){auto c=L::chestCell(k);I::plate(r,c.x,c.y,c.w,c.h,FACE,LINE);const auto&q=p.interior.slots[size_t(k)];label(t,std::to_string(k+1)+" / "+(q.n?std::string(items::catalog[q.id].id):"--"),c.x+4,c.y+4,c.w-8,q.n?MINT:LINE);if(q.n)label(t,"x"+std::to_string(q.n)+(q.favorite?" P":""),c.x+4,c.y+17,c.w-8,COP);}
  for(size_t i=0;i<p.buttons.size();++i){auto&b=p.buttons[i];if(b.action==A::ChestClose)button(p,i,"Cerrar",r,t);else if(b.action==A::ChestTake)button(p,i,b.cargoQty==1?"1":"Pila",r,t);}
  if(p.interior.cash&&!p.interior.remainder)label(t,"VACIO",a.x+12,a.y+120,a.w-24,LINE);
 }
 template<class R,class T>static void gate(const P&p,R r,T t){const auto&d=p.interior;r(0,0,480,270,0x07151eff);double W=430,bay=187,cx=240,cy=bay*.65;
  for(int j=0;j<5;++j){double k=.17+j*.185,ww=std::floor(W*k+.5),hh=std::floor(bay*k+.5),xx=std::floor(cx-ww/2+.5),yy=std::floor(cy-hh*.61+.5);r(xx,yy,ww,2,0x223d46ff);r(xx,yy,2,hh,0x294752ff);r(xx+ww-2,yy,2,hh,0x294752ff);r(xx,yy+hh,ww,1,0x3e5b59ff);}
  if(d.result!="cleared")portrait(d.model,d.awake,cx,cy,r);else{label(t,"ACCESO AUTORIZADO",140,107,200,NAME_MINT);label(t,"AUTODESTRUCCION",152,124,176,COP);}
  auto h=L::gateHeader;r(h.x,h.y,h.w,h.h,0x102331ff);label(t,"CANAL PRIVADO / "+d.model,h.x+6,h.y+3,h.w-12,0xa0ddc8ff);auto a=L::gateRack;r(a.x,a.y,a.w,a.h,0x102331ff);r(a.x,a.y,a.w,2,0xf0c083ff);label(t,p.state.paused?"PAUSA / ESC CONTINUA":p.location,a.x+8,a.y+8,a.w-16,PALE);
  for(size_t i=0;i<p.buttons.size();++i){auto&b=p.buttons[i];auto s=b.label;button(p,i,s,r,t);}
  label(t,"Una respuesta / sin pistas / 1-2-3 o flechas y A",25,252,430,LINE);
  if(!d.result.empty())label(t,p.location,40,172,400,ORANGE);
 }
};
}
