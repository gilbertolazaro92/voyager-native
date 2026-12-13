#pragma once
#include "journey_notebooks_layout.hpp"
#include "journey_bench.hpp"
namespace vy::expedition {
// Presentation only; this never calls choose/read/pay or mutates a notebook.
struct JourneyNotebooks {
 using L=JourneyNotebooksLayout;using I=JourneyInk;
 static constexpr uint32_t BG=0x15252eff,STRIP=0x263c48ff,PANEL=0x23343eff,SLATE=0x29343dff,LINE=0x50626bff,ASH=0xaeb9c0ff,PAPER=0xf4e8cbff,MINT=0xa8e5c6ff,COPPER=0xffc08bff,COLD=0xa8dceaff;
 template<class R,class T>static void close(R r,T t,L::Rect b=L::close){I::action(r,b.x,b.y,b.w,b.h,false);t("X",b.x+(b.w-6)/2,b.y+5,8,I::type);}
 // Workshop record is supplied by the same current owner used by GearBook.
 template<class R,class T>static void draw(const JourneyPanel&p,const workshop::Record&w,R r,T t){
  const auto&g=p.gear;bool detail=g.sheet>=0;auto b=L::frame(detail);auto rows=JourneyGearBook::rows(w);
  auto label=[&](const std::string&s,double x,double y,double span,uint32_t c=PAPER){t(startup::BookUI::shortText(s,int(span)),x,y,span,c);};
  auto plate=[&](L::Rect a,uint32_t c,uint32_t edge=LINE){I::plate(r,a.x,a.y,a.w,a.h,c,edge);};
  auto button=[&](L::Rect a,const std::string&s,bool focus,bool enabled){I::action(r,a.x,a.y,a.w,a.h,focus);label(s,a.x+(a.w-startup::BookUI::width(s))/2,a.y+6,a.w-4,enabled?(focus?I::black:I::type):ASH);};
  auto selected=[&](JourneyPanel::Kind k,int i=-1){return p.selected<p.buttons.size()&&p.buttons[p.selected].kind==k&&(i<0||p.buttons[p.selected].cargoIndex==i);};
  r(0,0,480,270,0x0c171dd1);plate(b,BG);r(b.x+3,b.y+3,b.w-6,18,STRIP);r(b.x+3,b.y+3,3,18,COPPER);
  label("CUADERNO EVA",b.x+11,b.y+8,180);label("SOLO CONSULTA",b.x+b.w-(detail?112:86),b.y+8,78,MINT);
  if(!detail){
   label("Mejoras del traje",b.x+10,b.y+27,180,MINT);label("Proteccion ambiental",244,b.y+27,180,COLD);
   for(int i=0;i<JourneyGearBook::COUNT;++i){auto a=L::row(i);auto&v=rows[i];bool on=v.state=="on",focus=selected(JourneyPanel::Kind::GearRow,i);plate(a,on?0x243c3cff:SLATE,focus?COPPER:LINE);if(focus)r(a.x+2,a.y+2,2,a.h-4,COPPER);
    int bw=i<7?22:23;double tx=a.x+10+bw,right=a.x+a.w-8,cy=a.y+std::floor((a.h-7)/2);r(a.x+6,a.y+2,bw,a.h-4,0x172b33ff);JourneyBench::stamp(v.id,a.x+7,a.y+3,bw-2,int(a.h)-6,r);
    if(i<7){bool pips=startup::BookUI::width(v.title)+53<=right-tx;label(v.title,tx,cy,right-tx-(pips?53:23),on?MINT:ASH);if(pips)for(int k=0;k<v.max;++k){r(right-43+k*8,cy,6,6,k<v.n?0x598577ff:0x53616cff);r(right-42+k*8,cy+1,4,4,k<v.n?MINT:0x37424cff);}auto rank=std::to_string(v.n)+"/"+std::to_string(v.max);label(rank,right-startup::BookUI::width(rank),cy,24,on?MINT:ASH);}
    else{label(v.title,tx,a.y+5,right-9-tx,on?MINT:ASH);label(JourneyGearBook::t(on?"eqOn":"eqOff"),tx,a.y+19,right-9-tx,on?MINT:ASH);label(">",right-5,cy,8,focus?COPPER:ASH);}
   }
   button(L::back(false),"Volver",selected(JourneyPanel::Kind::GearClose),true);label("Elige una ficha",b.x+b.w-110,b.y+b.h-19,100,ASH);
  }else if(g.sheet<JourneyGearBook::COUNT){
   const auto&v=rows[g.sheet];L::Rect head{b.x+8,b.y+24,b.w-16,42};plate(head,STRIP);r(b.x+11,head.y+2,60,38,0x182b34ff);JourneyBench::stamp(v.id,b.x+14,head.y+3,54,36,r);
   label(v.title,b.x+80,head.y+12,b.w-98);label(v.code+" / "+JourneyGearBook::t(v.state=="on"?"eqOn":"eqOff")+(v.kind=="level"?" / "+std::to_string(v.n)+"/"+std::to_string(v.max):""),b.x+80,head.y+24,b.w-98,v.state=="on"?MINT:ASH);
   auto content=JourneyGearBook::lines(w,g.sheet);int page=std::clamp(g.page,0,g.pages(w)-1);for(int i=0;i<JourneyGearBook::LINES&&page*JourneyGearBook::LINES+i<int(content.size());++i){const auto&line=content[page*JourneyGearBook::LINES+i];label(line.text,b.x+(line.heading?11:15),76+i*12,422,line.heading?COPPER:PAPER);}
   button(L::back(true),"Indice",selected(JourneyPanel::Kind::GearBack),true);button(L::previous(),"<",selected(JourneyPanel::Kind::GearPrevious),page>0);button(L::next(),">",selected(JourneyPanel::Kind::GearNext),page+1<g.pages(w));auto n=std::to_string(page+1)+" / "+std::to_string(g.pages(w));label(n,382,244,40,ASH);
  }
  if(detail)close(r,t,L::gearClose);
 }
};
}
