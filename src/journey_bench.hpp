#pragma once
#include "journey_trade.hpp"
#include "journey_text.hpp"
#include "journey_bench_art174.hpp"
namespace vy::expedition {
//174 Original service composition. No callback may mutate the projected owner.
struct JourneyBench {
 using L=JourneyBenchLayout;using V=L::View;
 static constexpr uint32_t PAPER=0xecdfbfff,MINT=0xa4e1c9ff,WARM=0xf9bd82ff,DIM=0xa3b5b3ff,EDGE=0x52696aff,DEEP=0x1c303bff;
 template<class F>static void stamp(const std::string&id,double x,double y,int w,int h,F fill){
  for(const auto&s:bench174art::sprites)if(id==s.id){double scale=std::min(double(w)/s.w,double(h)/s.h);int dw=std::max(1,int(std::floor(s.w*scale))),dh=std::max(1,int(std::floor(s.h*scale)));double xx=std::floor(x+(w-dw)/2.+.5),yy=std::floor(y+(h-dh)/2.+.5);std::array<uint32_t,1024>pixels{};
   for(int n=s.first;n<s.first+s.count;++n){auto a=bench174art::spans[n];for(int j=0;j<a.w;++j)pixels[a.y*s.w+a.x+j]=a.color;}
   for(int j=0;j<dh;++j)for(int i=0;i<dw;++i){int sx=((2*i+1)*s.w-1)/(2*dw),sy=((2*j+1)*s.h-1)/(2*dh);auto c=pixels[sy*s.w+sx];if(c)fill(xx+i,yy+j,1,1,c);}return;
  }
 }
 template<class F,class T>static void draw(const JourneyPanel&p,F fill,T text){
  const auto&d=p.bench;if(!d.open())return;auto r=L::panel(d.view);double x=r.x,y=r.y,W=r.w,H=r.h;
  auto label=[&](std::string s,double xx,double yy,double w,uint32_t c=PAPER){auto chars=JourneyVisual::codepoints(s);size_t count=size_t(std::max(0.,std::floor(w/6)));if(chars.size()>count){s.clear();for(size_t i=0;i<(count>3?count-3:0);++i)s+=chars[i]<128?char(chars[i]):'?';if(count>=3)s+="...";}text(s,xx,yy,w,c);};
  auto right=[&](const std::string&s,double xx,double yy,uint32_t c=MINT){label(s,xx-s.size()*6,yy,s.size()*6,c);};
  auto plate=[&](double a,double b,double w,double h,uint32_t color=DEEP,uint32_t edge=EDGE){JourneyInk::plate(fill,a,b,w,h,color,edge);};
  auto art=[&](auto draw){services140::Canvas c([&](const services140::Command&a){fill(a[0],a[1],a[2],a[3],uint32_t(a[4])<<24|uint32_t(a[5])<<16|uint32_t(a[6])<<8|255);});draw(c);};
  fill(0,0,480,270,0x060e13c2);
  bool modules=d.view==V::Modules,env=d.view==V::Environment;
  if(modules||env){
   plate(x,y,W,H,modules?0x13242cff:0x15252eff,modules?0x506564ff:0x50626bff);fill(x+3,y+3,W-6,18,modules?0x20373fff:0x263c48ff);fill(x+3,y+3,3,18,0xe7955dff);label(modules?"B-01 / BANCO EVA":"B-01 / PROTECCION AMBIENTAL",x+11,y+8,W-130);right(std::to_string(d.credits)+" CR",x+W-10,y+8);
   for(size_t k=0;k<d.rows.size();++k){const auto&q=d.rows[k];auto a=L::row(d.view,k);bool active=k==d.selected;plate(a.x,a.y,a.w,a.h,active?0x20373fff:0x192d38ff,active?WARM:EDGE);stamp(q.id,a.x+(modules?6:5),a.y+(modules?2:3),modules?21:22,modules?11:35,fill);
    label(q.title,a.x+30,a.y+(modules?4:11),modules?a.w-51:a.w-33,active?PAPER:DIM);
    if(modules)for(int n=0;n<q.max;++n)fill(a.x+a.w-5-q.max*4+4*n,a.y+5,3,5,q.n>n?MINT:0x506564ff);
    else label(q.on?"INSTALADO":std::to_string(q.price)+" CR / -75%",a.x+30,a.y+25,a.w-33,q.on?MINT:DIM);
    if(active)fill(a.x+2,a.y+2,2,a.h-4,0xe7955dff);
    if(p.selected<p.buttons.size()&&p.buttons[p.selected].kind==JourneyPanel::Kind::BenchRow&&p.buttons[p.selected].cargoIndex==int(k))fill(a.x+3,a.y+a.h-2,a.w-6,1,MINT);
   }
   const auto&q=d.rows[d.selected];double rx=modules?220:205,top=modules?73:67,rw=modules?191:220,bot=modules?190:194;plate(rx,top,rw,bot-top,modules?0x192d38ff:0x23343eff);
   if(modules){fill(rx+2,top+2,rw-4,46,0x20373fff);for(int k=int(rx+7);k<rx+rw-3;k+=10)fill(k,top+3,1,44,0x294349ff);for(int j=int(top+7);j<top+46;j+=9)fill(rx+3,j,rw-6,1,0x294349ff);stamp(q.id,rx+114,top+10,32,32,fill);label("EVA-01",rx+8,top+6,96,DIM);label("MOD / 0"+std::to_string(d.selected+1),rx+8,top+18,96,WARM);label(q.title,rx+8,top+52,rw-74);right("LV "+std::to_string(q.n)+"/"+std::to_string(q.max),rx+rw-7,top+52);
    auto value=[&](double n){return q.id=="mine"?"x"+JourneyServicePanel::factor(n):std::to_string(int(n));};label(value(q.from)+(q.price?" > "+value(q.to):""),rx+8,top+65,rw-16);label(q.id=="mine"?"Coste: "+std::to_string(q.copper)+"Cu / "+std::to_string(q.iron)+"Fe libres":q.id=="health"||q.id=="shield"?"Aumenta limite; no cura":q.id=="charger"?"Disparos antes de bloqueo":"Mejora permanente del traje",rx+8,top+78,rw-16,DIM);
   }else{label(q.id=="cold"?"FR-01 / FRIO":q.id=="heat"?"CT-01 / CALOR":"RD-01 / RADIACION",rx+8,top+7,rw-16);label("Modulo pasivo del traje",rx+8,top+27,rw-16,DIM);label("Reduce exposicion un 75%",rx+8,top+40,rw-16,DIM);label("No cura ni recarga escudo",rx+8,top+53,rw-16,DIM);fill(rx+8,bot-32,rw-16,4,EDGE);fill(rx+8,bot-32,std::floor((rw-16)*.75),4,0xa8dceaff);label("FILTRO / 75%",rx+8,bot-25,rw-16,0xa8dceaff);}
   label(d.notice.empty()?d.reason:d.notice,rx+8,bot-12,rw-16,d.confirm?MINT:WARM);
  }else if(d.view==V::Mill){
   plate(x,y,W,H,0x192d36ff,0x93bbaaff);fill(x+2,y+2,3,H-4,0xe5af71ff);label("RECICLADORA / RC-08",x+10,y+9,W-20);art([&](auto&c){services140::millInk(c,x+41,y+70,d.millTime);});label("8 UNIDADES POR LOTE",x+80,y+30,W-91);label("TERMOXITA 50% / IOLITA 50%",x+80,y+44,W-91,0xcda4ddff);label("TIERRA: "+std::to_string(d.soil)+"  PIEDRA: "+std::to_string(d.stone),x+80,y+59,W-91,MINT);label(d.notice.empty()?d.reason:d.notice,x+11,y+82,W-22,WARM);label("LIBRES: "+std::to_string(d.freeSoil)+" TIERRA / "+std::to_string(d.freeStone)+" PIEDRA",x+11,y+96,W-22,DIM);
  }else{
   const bool shrike=d.view==V::Shrike;
   plate(x,y,W,H,0x14242eff);fill(x+2,y+2,W-4,20,0x1c323aff);fill(x+3,y+3,3,17,(d.view==V::Core||shrike)?WARM:MINT);label((d.view==V::Core||shrike)?"M-01":"SISTEMAS",x+10,y+9,120);
   auto tabR=L::target(d.view,"page:reactor");plate(tabR.x,tabR.y,tabR.w,tabR.h,shrike?0x12242cff:0x34504eff);label("RI-01",tabR.x+10,tabR.y+5,42);auto tabS=L::target(d.view,"page:shrike");plate(tabS.x,tabS.y,tabS.w,tabS.h,shrike?0x34504eff:0x12242cff);label("AC-01",tabS.x+14,tabS.y+5,tabS.w-28,shrike?PAPER:DIM);
   if(d.view==V::SystemsPower){
    double top=y+25,bot=y+H-59,lx=x+110,rx=x+W-11;plate(x+8,top,91,90);art([&](auto&c){services140::reactorCoil(c,x+53,top+41,1.38,true);});label("INSTALADO",x+12,bot-12,84,DIM);label("NUCLEO RI-01",lx,top+1,rx-lx);
    auto score=JourneyVisual::codepoints(std::to_string(d.reserve.charge)+"/100");double cursor=lx;for(auto ch:score){if(auto*g=JourneyText::original(ch))for(int i=0;i<g->count;++i){auto a=startup::uiSpans[g->offset+i];fill(cursor+2*a.x,top+20+2*a.y,2*a.w,2,d.reserve.warning.empty()?MINT:WARM);}cursor+=12;}
    label(d.detail,lx,top+39,rx-lx,DIM);double span=rx-lx-12;for(int i=0;i<5;++i){double left=lx+std::floor(i*span/5)+i*3,ww=std::floor((i+1)*span/5)-std::floor(i*span/5);fill(left,bot-25,ww,10,EDGE);fill(left+1,bot-24,ww-2,8,DEEP);int part=d.reserve.segments[i];if(part)fill(left+1,bot-24,std::max(1.,std::floor((ww-2)*part/20.+.5)),8,d.reserve.warning.empty()?0x6eaa9eff:0xce905dff);}
    label("BANDAS: "+std::to_string(d.reserve.jumps)+" / 5",lx,bot-10,rx-lx);fill(x+8,y+H-54,W-16,13,DEEP);label("TERMOXITA LIBRE",x+20,y+H-51,W-60,DIM);right(std::to_string(d.freeTX),rx,y+H-51);label(d.notice.empty()?d.reason:d.notice,x+10,y+H-36,W-20,DIM);
   }else if(shrike){
    //165 Página AC-01 del shipyard de M-01. Sin motor de combate todavía: muestra
    // el estado real del módulo (emitido/acoplado o precio/requisitos), nada más.
    plate(x+8,y+27,100,72);
    fill(x+22,y+46,72,30,0x273c48ff);fill(x+16,y+34,20,54,0x6a8189ff);fill(x+80,y+34,20,54,0x6a8189ff);fill(x+34,y+30,48,6,0xe3a56fff);fill(x+44,y+86,28,8,0xa8dceaff);fill(x+35,y+48,4,16,0xd3e0c9ff);fill(x+77,y+48,4,16,0xd3e0c9ff);
    label("AC / 01",x+34,y+97,60,DIM);double lx=x+119,rx=x+W-12;label("AC-01",lx,y+31,rx-lx,WARM);fill(lx,y+44,rx-lx,1,EDGE);
    if(d.ac.installed){label("ACOPLADO A ALONDRA",lx,y+54,rx-lx,MINT);label("CASCA "+std::to_string(int(d.ac.hull))+" / CUPULA "+std::to_string(int(d.ac.shield)),lx,y+72,rx-lx);label("LASER "+std::to_string(d.ac.laser)+" / MISILES "+std::to_string(d.ac.missiles),lx,y+88,rx-lx,DIM);}else if(d.ac.issued){label("MODULO EN MOCHILA",lx,y+54,rx-lx,WARM);label("En la cabina elige Instalar",lx,y+73,rx-lx);label("Incluye 18 laser / 3 misiles",lx,y+89,rx-lx,DIM);}else{label("MONTAJE: VACIO",lx,y+54,rx-lx,WARM);label("20 CR / 6 Fe / 4 Cu",lx,y+73,rx-lx);label("Instala en cabina (pack EVA)",lx,y+89,rx-lx,DIM);}
    label(d.notice.empty()?d.reason:d.notice,x+10,y+H-48,W-20,WARM);
   }else{
    plate(x+8,y+27,100,72);art([&](auto&c){services140::reactorCoil(c,x+58,y+59,1.48,false);});label("RI / 01",x+34,y+86,60,DIM);double lx=x+119,rx=x+W-12;label("NUCLEO RI-01",lx,y+31,rx-lx,WARM);fill(lx,y+44,rx-lx,1,EDGE);
    if(d.view==V::Core){label("IOLITA LIBRE",lx,y+53,130,DIM);right(std::to_string(d.freeIO)+" / 30",rx,y+53);label("CREDITOS",lx,y+68,120,DIM);right(std::to_string(d.credits)+" / 20",rx,y+68);label("Instala solo en cabina",lx,y+87,rx-lx);}
    else{label("MONTAJE: VACIO",lx,y+54,rx-lx,WARM);label("Pieza: taller M-01",lx,y+73,rx-lx);label("Navegacion: Atlas/Galaxia",lx,y+89,rx-lx,DIM);}
    label(d.notice.empty()?d.reason:d.notice,x+10,y+H-48,W-20,WARM);
   }
  }
  for(size_t i=0;i<p.buttons.size();++i){const auto&b=p.buttons[i];if(b.kind==JourneyPanel::Kind::BenchRow)continue;auto a=p.layout.targets[i];a.x/=2;a.y/=2;a.w/=2;a.h/=2;if(a.w<=0||a.h<=0)continue;bool focus=i==p.selected;plate(a.x,a.y,a.w,a.h,!b.enabled?0x21343cff:focus?0x314d4dff:0x12232cff,b.enabled&&focus?MINT:EDGE);if(focus&&b.enabled)fill(a.x+2,a.y+2,2,a.h-4,WARM);
   std::string s=b.kind==JourneyPanel::Kind::Checkpoint?"GUARDAR F5":b.kind==JourneyPanel::Kind::Reload?"RECARGAR":b.kind==JourneyPanel::Kind::AskDiscard?"DESCARTAR...":b.kind==JourneyPanel::Kind::Pause?"PAUSA":b.kind==JourneyPanel::Kind::Resume?"CONTINUAR":b.label;double width=std::min(a.w-10,double(s.size()*6));label(s,a.x+(a.w-width)/2,a.y+std::floor((a.h-7)/2),width,b.enabled?PAPER:DIM);
  }
  label(p.state.paused?"PAUSA / ESC CONTINUA":p.storage,66,230,348,p.state.blocked?WARM:DIM);
 }
};
}
