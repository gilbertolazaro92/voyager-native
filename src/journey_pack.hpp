#pragma once
#include "journey_visual.hpp"
#include <array>
namespace vy::expedition {
// Read-only inv_ui.js1750 composition, with the existing PC owner's operations.
// No PackUI mutation helpers, resource aliases, GL objects or persisted state.
struct JourneyPack {
 static constexpr uint32_t INK=0xddebf0ff,MINT=0x95dfbbff,GOLD=0xffd082ff,DIM=0x9badbdff,LINE=0x395466ff,DARK=0x101e2fff;
 template<class F>static void icon(int id,double x,double y,F f){
  if(!Inventory::item(id))return;
  static const auto palette=[](){std::array<std::array<uint32_t,4>,19>p{};for(int i=0;i<19;++i)for(int n=0;n<4;++n){auto c=startup::rgb(items::palettes[i][n]);p[i][n]=uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|255;}return p;}();
  for(int row=0;row<12;++row){std::string_view line=items::patterns[id][row];for(size_t col=0;col<line.size()&&col<12;++col)if(line[col]>='1'&&line[col]<='4'&&row+1<12)f(x+col,y+row+1,1,1,palette[id][line[col]-'1']);}
 }
 template<class F,class T>static void draw(const JourneyPanel&p,F fill,T text){
  if(!p.cargoOpen||p.cargoItems.size()<16)return;
  auto label=[&](const std::string&s,double x,double y,double w,uint32_t c=INK){text(s,x,y,w,c);};
  auto right=[&](const std::string&s,double x,double y,uint32_t c){label(s,x-JourneyVisual::codepoints(s).size()*6,y,200,c);};
  fill(0,0,480,270,0x040913cc);fill(34,28,412,214,LINE);fill(35,29,410,212,0x0e1b2aff);fill(35,29,410,18,0x1b3041ff);fill(35,29,3,18,MINT);
  label("MOCHILA",43,34,92);right(p.cargoHold?"ALONDRA":"EVA",408,34,MINT);
  size_t used=0;for(const auto&s:p.cargoItems)used+=bool(s);right("HUECOS "+std::to_string(used)+"/"+std::to_string(p.cargoItems.size()),437,55,DIM);
  fill(178,70,1,130,0x2f4354ff);
  for(size_t j=0;j<16;++j){size_t i=(p.cargoSlot/16)*16+j;auto r=JourneyPackLayout::slot(j);bool selected=i==p.cargoSlot;const auto&q=p.cargoItems[i];
   fill(r.x,r.y,31,31,selected?MINT:LINE);fill(r.x+1,r.y+1,29,29,selected?0x223e43ff:DARK);
   if(q){
    // Pixel-nearest18x18 magnification, matching the original12x12 silhouettes.
    std::array<uint32_t,144>pixels{};icon(q.id,0,0,[&](double x,double y,double,double,uint32_t c){pixels[size_t(y)*12+size_t(x)]=c;});
    for(int y=0;y<18;++y)for(int x=0;x<18;++x){int sx=((2*x+1)*12-1)/36,sy=((2*y+1)*12-1)/36;auto c=pixels[size_t(sy)*12+sx];if(c)fill(r.x+6+x,r.y+2+y,1,1,c);}
    right(std::to_string(q.n),r.x+29,r.y+22,INK);
    if(q.favorite){fill(r.x+2,r.y+2,5,6,0x533f2cff);fill(r.x+2,r.y+2,5,3,GOLD);fill(r.x+2,r.y+5,2,2,GOLD);fill(r.x+5,r.y+5,2,2,GOLD);}
   }else fill(r.x+14,r.y+15,3,1,0x2a3d4cff);
  }
  const auto&q=p.cargoItems[p.cargoSlot];const auto*def=q?&items::catalog[q.id]:nullptr;
  label(def?def->es:"HUECO VACIO",185,71,196,def?GOLD:INK);right(q?std::to_string(q.n)+" / 64":"--",436,71,DIM);
  const char*cats[]={"ORGANICO","MINERAL","TECNICO"};label(def?std::string(cats[def->category])+(q.favorite?" / FAV":""):"SIN OBJETOS",185,83,174,q.favorite?GOLD:DIM);right("CANT. "+std::to_string(p.cargoQty),436,83,MINT);
  // Original button frames. Targets are built once by JourneyPanel and consumed
  // by both this renderer and JourneyScene; never reconstruct a second hit map.
  for(size_t i=0;i<p.buttons.size();++i){const auto&b=p.buttons[i];auto r=p.layout.targets[i];r={r.x/2,r.y/2,r.w/2,r.h/2};if(r.w<=0||r.h<=0)continue;
   bool selected=p.cargoActions&&p.selected==i;
   if(b.kind==JourneyPanel::Kind::CargoTab)selected=true;
   if(b.kind==JourneyPanel::Kind::CargoAmount)selected=selected||b.cargoQty==p.cargoQty;
   if(b.kind==JourneyPanel::Kind::CargoQuantity)selected=selected||p.cargoQty==10;
   fill(r.x,r.y,r.w,r.h,selected?MINT:b.enabled?LINE:0x2a3b49ff);fill(r.x+1,r.y+1,r.w-2,r.h-2,selected?0x25443eff:b.enabled?0x203447ff:0x172533ff);
   std::string s=b.label;
   switch(b.kind){case JourneyPanel::Kind::Checkpoint:s=p.state.blocked?"REINTENTAR F5":"GUARDAR F5";break;case JourneyPanel::Kind::Reload:s="RECARGAR";break;case JourneyPanel::Kind::AskDiscard:s="DESCARTAR...";break;case JourneyPanel::Kind::Pause:case JourneyPanel::Kind::Resume:s=p.state.paused?"CONTINUAR":"PAUSA";break;default:break;}
   if(auto cut=s.find(" / ");cut!=std::string::npos&&b.kind==JourneyPanel::Kind::Game)s.resize(cut);
   double tw=std::min(double(JourneyVisual::codepoints(s).size())*6,r.w-6);label(s,r.x+(r.w-tw)/2,r.y+std::floor((r.h-7)/2),r.w-6,b.enabled?(selected?0xd5f9deff:INK):0x85919cff);
  }
  label(p.cargoPermission,185,165,252,DIM);
  label(p.state.paused?"PAUSA":p.cargoActions?"ACCIONES: FLECHAS + ENTER/A":"REJILLA: FLECHAS / STICK",185,184,252,MINT);
  label("F/X: ACCIONES  I/TAB/B: CERRAR",185,196,252,DIM);
  if(p.cargoActions&&p.selected<p.buttons.size()&&!p.buttons[p.selected].enabled)label(p.buttons[p.selected].label,185,207,252,GOLD);
 }
};
}
