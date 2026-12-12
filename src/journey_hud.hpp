#pragma once
#include "journey_panel.hpp"
#include "journey_visual.hpp"
namespace vy::expedition {
// hud.js/panel_ink.js 1.7.50, adapted to existing PC actions. All coordinates
// below are the original logical480x270 visor, independent of world zoom.
struct JourneyHUD {
 using U=JourneyInk;
 template<class F,class T>static void draw(const Journey&j,const JourneyPanel&p,bool lamp,bool muted,bool available,const std::string&notice,F f,T text){
  auto box=[&](double x,double y,double w,double h){U::plate(f,x,y,w,h,0x16262ceb);};
  auto label=[&](std::string s,double x,double y,uint32_t c,int cols){auto v=JourneyVisual::codepoints(s);if(int(v.size())>cols){v.resize(std::max(0,cols-3));v.insert(v.end(),{'.','.','.'});}std::string out;for(auto ch:v){if(ch<128)out+=char(ch);else if(ch<2048){out+=char(0xc0|(ch>>6));out+=char(0x80|(ch&63));}else if(ch<65536){out+=char(0xe0|(ch>>12));out+=char(0x80|((ch>>6)&63));out+=char(0x80|(ch&63));}else out+='?';}text(out,x,y,c);};
  std::string location=p.location;
  if(j.surfaceActive()&&!p.roomInterior){const auto&origin=j.phase()==Journey::Phase::Return?j.returning().trajectory().retainedMeta().origin:j.flight().retainedMeta().origin;if(origin)location=origin->body;}
  box(4,4,132,24);U::sign(f,"location",8,8,U::warm);label(location,19,8,U::sun,12);
  if(j.surfaceActive()){
   double hour=wrap(12+j.surface().clock()/60,24.);int hh=int(hour),mm=int((hour-hh)*60);
   std::string clock=(hh<10?"0":"")+std::to_string(hh)+":"+(mm<10?"0":"")+std::to_string(mm);
   uint32_t ink=hour>=6&&hour<18?U::amber:U::mint;f(95,9,5,3,ink);f(96,8,3,5,ink);text(clock,101,8,ink);
  }
  label(j.surfaceActive()?"SUPERFICIE":j.phase()==Journey::Phase::Station?"ESTACION":"NAVEGACION",9,18,U::dim,20);
  box(4,29,132,21);
  auto readout=[&](const char*name,double value,double cap,int y,uint32_t tint){U::sign(f,std::string(name)=="VIDA"?"heart":"shield",9,y,tint);label(name,19,y,U::dim,6);U::gauge(f,58,y+1,cap==100?46:29,cap>0?value/cap:0,tint,5);auto s=cap==100?std::to_string(int(std::round(value)))+"%":std::to_string(int(std::round(value)))+"/"+std::to_string(int(cap));text(s,131-int(s.size())*6,y,U::type);};
  readout("VIDA",p.health.value_or(0),p.capabilities.maxHealth(),33,p.health.value_or(0)<.3*p.capabilities.maxHealth()?U::red:p.health.value_or(0)<.6*p.capabilities.maxHealth()?U::amber:0xd6d6bcff);readout("ESCUDO",p.shield.value_or(0),p.capabilities.maxShield(),42,U::mint);
  box(352,4,124,24);
  const ship::Flight*flight=j.phase()==Journey::Phase::Return?&j.returning().trajectory().ship():j.phase()==Journey::Phase::Flight?&j.flight().ship():nullptr;
  bool surface=j.surfaceActive();bool aboard=!surface||!j.surface().access().free();
  U::sign(f,aboard?"ship":"jet",356,8,aboard?U::warm:U::mint);label(aboard?"ALTITUD":"JET",367,8,U::dim,8);
  std::string value=aboard?(surface?JourneyVisual::integer(flight->altitude)+"M":"--"):std::to_string(int(std::round(100*p.jetFuel/p.capabilities.maxJet())))+"%";
  text(value,471-int(value.size())*6,8,U::type);
  label(aboard?(surface?flight->phase:p.title):"EXTERIOR",357,18,U::type,aboard?12:10);
  if(aboard){auto fuel=std::to_string(int(p.shipFuel))+"%";U::sign(f,"gas",436,18,p.shipFuel<15?U::red:U::warm);text(fuel,471-int(fuel.size())*6,18,p.shipFuel<15?U::red:U::warm);}
  else U::gauge(f,425,19,46,p.jetFuel/p.capabilities.maxJet(),p.jetFuel<.25*p.capabilities.maxJet()?U::red:U::mint);
  if(surface){
   const auto&u=j.surface().tool();U::plate(f,4,52,132,23,U::caseInk,U::rim);U::cut(f,6,54,29,19,U::well,1);f(6,55,2,17,u.fire?U::warm:U::mint);
   // Native tool icon silhouette, without allocating textures in the HUD.
   f(12,60,16,4,U::rim);f(16,64,5,6,U::warm);f(27,59,4,6,U::mint);
   label(u.fire?"FUEGO":"BROCA",39,56,u.fire?U::warm:U::mint,10);text("Q/B",112,56,U::dim);
   int cap=p.capabilities.shots(),cell=std::max(2,std::min(4,71/std::max(1,cap))),gap=cell>2?cell:cell+1;
   for(int n=0;n<cap&&39+gap*n<112;++n){f(39+gap*n,66,cell-1,5,n<u.bars(p.capabilities)?(u.lock>0?U::amber:U::warm):U::seam);if(n<u.bars(p.capabilities))f(39+gap*n,66,cell-1,1,U::sun);}
   label(u.lock>0?"ENFRIA":std::to_string(u.bars(p.capabilities))+"/"+std::to_string(cap),105,65,U::dim,5);
  }
  box(352,30,124,16);label(p.credits?std::to_string(*p.credits)+" CR":"CARGA",357,35,0xd6d6bcff,12);
  U::action(f,440,30,36,16,false);U::sign(f,"bag",444,34,U::warm);text("[I]",454,35,U::type);
  U::action(f,352,50,60,16,false);text("MENU TAB",357,55,U::type);
  U::action(f,416,50,60,16,false);text(!available?"SIN AUDIO":muted?"AUDIO OFF":"AUDIO ON",420,55,U::dim);
  if(surface){U::action(f,352,69,124,13,false);text(lamp?"LUZ AUTO / L-LB":"LUZ OFF / L-LB",357,72,U::mint);}
  if(surface&&j.surface().recovery().rows.size()){box(4,105,472,16);label(p.recoveryDetail,9,110,U::warm,76);}
  if(!notice.empty()){box(4,86,472,16);label(notice,9,91,U::amber,76);}
  box(4,237,472,16);label(JourneyVisual::guidance(j,p),9,242,U::type,77);
  U::cut(f,4,259,472,8,U::night,1);f(10,261,460,4,U::caseInk);
  for(int n=0;n<=16;++n)f(10+std::round(459.*n/16),n%4?264:263,1,n%4?1:2,U::rim);
  if(surface){auto v=j.surface();auto at=[&](double x){return 10+std::round(459*wrap(x,v.world().width())/v.world().width());};double a=at(v.passenger().x),b=at(v.access().x);f(b-2,265,5,1,U::orange);f(b-1,264,3,1,U::warm);f(a-2,258,5,1,U::amber);f(a-1,259,3,1,U::amber);f(a,260,1,2,U::amber);}
 }
};
}
