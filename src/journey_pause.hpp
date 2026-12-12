#pragma once
#include "journey_pause_layout.hpp"
#include "journey_ink.hpp"
#include "journey_visual.hpp"
#include <string>
#include <vector>
namespace vy::expedition {
// Stateless presentation only. Actions, persistence and durability stay with
// Panel/Scene/Host; neither rendering nor projection executes an operation.
struct JourneyPause {
 using L=JourneyPauseLayout;using I=JourneyInk;
 static constexpr uint32_t overlay=0x0c171dd1,confirmFill=0x05070ff5,confirmRim=0xffcf6b8c,cyan=0x7ee7efff;
 struct Row {std::string label;bool enabled=true;};
 static std::string shorten(const std::string&s,size_t n){auto c=JourneyVisual::codepoints(s);if(c.size()<=n)return s;if(n<3)return {};size_t pos=0,count=0;while(pos<s.size()&&count<n-2){++pos;while(pos<s.size()&&(static_cast<unsigned char>(s[pos])&0xc0)==0x80)++pos;++count;}return s.substr(0,pos)+"..";}
 template<class T>static void text(T t,const std::string&s,double x,double y,double w,uint32_t c){t(shorten(s,size_t(std::max(0.,std::floor((w+1)/6)))),x,y,w,c);}
 template<class R,class T>static void draw(const std::vector<Row>&rows,size_t selected,bool confirming,bool ready,R r,T t,const std::string&notice={},const std::string&heading="PAUSA"){
  r(0,0,480,270,overlay);
  auto border=[&](L::Rect b,uint32_t fill,uint32_t edge){r(b.x,b.y,b.w,b.h,fill);r(b.x,b.y,b.w,1,edge);r(b.x,b.y+b.h-1,b.w,1,edge);r(b.x,b.y,1,b.h,edge);r(b.x+b.w-1,b.y,1,b.h,edge);};
  if(confirming){auto b=L::confirmPlate;border(b,confirmFill,confirmRim);
   text(t,"RECARGAR DEL DISCO",b.x+8,b.y+10,b.w-16,0xffcf6bff);
   text(t,"Se pierde el cambio local",b.x+8,b.y+26,b.w-16,0xcfe3ffff);
   text(t,"No elimina la partida",b.x+8,b.y+38,b.w-16,0x7f8db0ff);
   for(size_t i=0;i<2;++i){auto a=L::confirm(i);bool focus=i==selected;border(a,focus?0x7ee7ef38:0x141a2cd9,focus?cyan:0x7ee7ef73);std::string s=i==1?"Cancelar":"Recargar";text(t,s,a.x+(a.w-s.size()*6+1)/2,a.y+6,a.w-4,focus?0xffffffff:0xcfe3ffff);}
  }else{
   bool disabled=false;size_t first=selected/L::rows*L::rows;for(size_t i=first;i<std::min(first+L::rows,rows.size());++i)disabled|=!rows[i].enabled;
   auto l=L::fit(rows.size(),selected,disabled);auto b=l.plate;I::plate(r,b.x,b.y,b.w,b.h,I::caseInk,0xa7b2aaff);
   // Original seven-row pause sign, two pairs of two-pixel bars.
   for(int y=0;y<7;++y){r(b.x+10,b.y+7+y,2,1,I::warm);r(b.x+13,b.y+7+y,2,1,I::warm);}
   text(t,heading,b.x+22,b.y+7,110,I::sun);text(t,"VT-02",b.x+b.w-37,b.y+7,30,I::dim);
   for(size_t i=l.first;i<l.first+l.count;++i){auto a=l.row(i);bool focus=i==selected;I::action(r,a.x,a.y,a.w,a.h,focus);
    double mid=a.y+std::floor(a.h/2);text(t,rows[i].label,a.x+8,mid-4,a.w-16,rows[i].enabled?(focus?I::black:I::type):(focus?0x40544eff:I::dim));
    if(!rows[i].enabled)r(a.x+1,a.y+1,2,a.h-3,I::seam);
   }
   if(rows.size()>L::rows){std::string page=std::to_string(selected/L::rows+1)+"/"+std::to_string((rows.size()+L::rows-1)/L::rows);text(t,page,8,8,80,I::sun);}
  }
  if(!confirming&&selected<rows.size())text(t,rows[selected].label,8,237,464,I::type);
  text(t,ready?(confirming?"ELIGE CANCELAR O RECARGAR - ENTER/A":"ARRIBA/ABAJO - ENTER/A - ESC/PAUSA"):"SUELTA BOTONES Y EJES PARA CONTINUAR",8,249,464,I::sun);
  if(!notice.empty())text(t,notice,8,260,464,I::type);
 }
 template<class P,class R,class T>static void panel(const P&p,R r,T t,const std::string&notice={}){std::vector<Row>rows;for(const auto&b:p.buttons)rows.push_back({b.label,b.enabled});draw(rows,p.selected,p.confirming,!p.releaseRequired,r,t,notice);}
 template<class R,class T>static void close(int selected,bool ready,R r,T t,const std::string&notice={}){
  std::vector<Row>rows={{"Guardar y salir",true},{"Volver / predeterminado",true},{"Descartar local y salir",true}};draw(rows,size_t(selected),false,ready,r,t,notice,"SALIR");
  text(t,"SALIR / GUARDA SOLO SI DISCO CONFIRMADO",8,224,464,I::sun);
 }
};
}
