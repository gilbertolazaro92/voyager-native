#pragma once
#include "journey_desk_layout.hpp"
#include "journey_ink.hpp"
#include "journey_visual.hpp"
namespace vy::expedition {
//175 Palette and structural roles from original1750 SaveDesk CSS/DOM. PC-specific
// ten-page workflow is retained, not the browser's save format or slot banks.
struct JourneyDesk {
 enum class Page {Slots,Browse,Entries,Confirm,ExportBrowse,ExportConfirm,NewSetup,NewBodies,NewConfirm,NewStars,DeleteConfirm};
 static constexpr uint32_t PAPER=0xeae8d6ff,BG=0x172a2eff,EDGE=0x78918aff,SUN=0xf5b674ff,HEAD=0x23383bff,FOOT=0x1c3034ff,ROW=0x233d3dff,MINT=0xb8dcc9ff,DIM=0xbfcec3ff,STATUS=0xb9dfcfff,ERROR=0xffc091ff;
 struct Row{int index=0;std::string label;bool bad=false;};
 Page page=Page::Slots;int selected=0,total=0;bool armed=false;
 std::string title,subtitle,lead,notice,detail;
 std::vector<Row>rows;
 bool local()const{return page==Page::Slots||page==Page::Browse||page==Page::Entries;}
 bool confirmation()const{return page==Page::Confirm||page==Page::ExportConfirm||page==Page::NewConfirm;}
 static std::string shorten(const std::string&s,size_t n){auto a=JourneyVisual::codepoints(s);if(a.size()<=n)return s;std::string out;for(size_t i=0;i<(n>3?n-3:0);++i){auto c=a[i];if(c<128)out+=char(c);else if(c<2048){out+=char(192|(c>>6));out+=char(128|(c&63));}else if(c<65536){out+=char(224|(c>>12));out+=char(128|((c>>6)&63));out+=char(128|(c&63));}else{out+=char(240|(c>>18));out+=char(128|((c>>12)&63));out+=char(128|((c>>6)&63));out+=char(128|(c&63));}}if(n>=3)out+="...";return out;}
 static std::string tail(const std::string&s,size_t n){auto a=JourneyVisual::codepoints(s);if(a.size()<=n)return s;if(n<3)return {};size_t skip=a.size()-(n-3),pos=0;while(skip--&&pos<s.size()){++pos;while(pos<s.size()&&(static_cast<unsigned char>(s[pos])&192)==128)++pos;}return "..."+s.substr(pos);}
 template<class F,class T>static void draw(const JourneyDesk&d,F fill,T text){
  auto plate=[&](double x,double y,double w,double h,uint32_t col,uint32_t edge=EDGE){JourneyInk::plate(fill,x,y,w,h,col,edge);};
  auto label=[&](const std::string&s,double x,double y,double w,uint32_t c=PAPER){text(shorten(s,size_t(std::max(0.,std::floor(w/6)))),x,y,w,c);};
  fill(0,0,480,270,0x061419ff);for(int x=4;x<480;x+=16)fill(x,0,1,270,0x0e2025ff);
  plate(6,6,468,258,BG);fill(7,6,466,2,SUN);fill(7,9,466,38,HEAD);fill(7,47,466,1,0x425c55ff);
  label("VOYAGER / BITACORA",14,11,300,0xf3c191ff);label(d.title,14,22,452);label(d.subtitle,14,35,452,DIM);
  auto tool=[&](int n,const std::string&s){auto r=JourneyDeskLayout::tool(n);r.x/=2;r.y/=2;r.w/=2;r.h/=2;plate(r.x,r.y,r.w,r.h,ROW,0x66847dff);label(s,r.x+3,r.y+2,r.w-6,MINT);};
  if(d.local())tool(0,"LOCALES F7 / LB");if(d.page==Page::Slots){tool(1,"NUEVA F8 / RB");tool(2,"F6/X COPIAR");}
  if(!d.local()&&d.page!=Page::Slots)label(d.confirmation()?"CONFIRMACION / CANCELAR PREDETERMINADO":"SELECCION / SOLO SE ACTUA AL CONFIRMAR",14,52,452,STATUS);
  for(const auto&item:d.rows){auto r=JourneyDeskLayout::row(item.index);r.x/=2;r.y/=2;r.w/=2;r.h/=2;bool active=item.index==d.selected;uint32_t bg=active?0x294742ff:BG;plate(r.x,r.y,r.w,r.h,bg,active?0x9bd6beff:0x354c49ff);if(active)fill(r.x,r.y,2,r.h,0x7ee7efff);
   double left=r.x+5;
   if(d.page==Page::Slots&&item.index<6){plate(r.x+5,r.y+2,14,11,0x0e2025ff,0x47655eff);label("-",r.x+9,r.y+4,6,DIM);left=r.x+24;}
   label(item.label,left,r.y+4,r.w-(left-r.x)-5,item.bad?ERROR:active?0xe6efe1ff:PAPER);
  }
  if(d.total>8)label(std::to_string(d.selected+1)+" / "+std::to_string(d.total)+"  /  PAG "+std::to_string(d.selected/8+1),14,207,452,DIM);
  // Separate selected detail and status: no path overlay on confirmation buttons.
  label(d.detail,14,217,452,DIM);label(JourneyVisual::codepoints(d.detail).size()>75?tail(d.detail,75):d.lead,14,227,452,0xf3c191ff);label(d.notice,14,237,452,STATUS);
  fill(7,247,466,16,FOOT);fill(7,247,466,1,0x405955ff);
  label(d.armed?"FLECHAS/STICK ELEGIR / ENTER-A CLIC / ESC-B VOLVER":"SUELTA TECLAS, BOTONES Y EJES PARA CONTINUAR",14,252,452,d.armed?STATUS:SUN);
 }
};
}
