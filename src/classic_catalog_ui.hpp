#pragma once
#include "startup_console.hpp"
#include "star_system.hpp"
#include "meadow_watch.hpp"
namespace vy::survey {
//189 Pure presentation of the existing reference console. No command or live owner.
struct ClassicCatalogUI {
 using C=startup::StartupConsole;
 static constexpr const char*night="#04050c",*ink="#cfe3ff",*dim="#7f8db0",*cyan="#7ee7ef",*gold="#ffcf6b";
 template<class Rect,class Text>static void label(Rect rect,Text text,const std::string&s,int x,int y,int width,const char*color){
  auto fit=C::shorten(s,std::max(0,width));if(fit.empty())return;
  // Painter's old byte emitter cannot draw UTF8. Use original UI spans only when
  // needed, keeping the existing Text callback for ordinary ASCII callers.
  if(std::all_of(fit.begin(),fit.end(),[](unsigned char a){return a<128;})){text(fit,x,y,color);return;}
  int w=C::width(fit)+1;startup::Canvas c(w,10);startup::uiText(c,fit,0,1,color);
  for(int j=0;j<10;++j)for(int i=0;i<w;){if(!c.r.data[(j*w+i)*4+3]){++i;continue;}int a=i++;while(i<w&&c.r.data[(j*w+i)*4+3])++i;rect(x+a,y+j-1,i-a,1,color);}
 }
 // Original atlas_chart.chartButton, native geometry and native labels.
 template<class Box,class Rect,class Text>static void button(Box b,const std::string&s,bool bright,Rect rect,Text text){
  auto fit=C::shorten(s,std::max(0,int(b.w)-8));rect(b.x,b.y,b.w,b.h,bright?"#244846":"#17283b");rect(b.x,b.y,b.w,1,bright?"#91e1b8":"#36536a");rect(b.x,b.y+b.h-1,b.w,1,bright?"#91e1b8":"#36536a");
  label(rect,text,fit,jr(b.x+b.w/2.-C::width(fit)/2.),b.y+int(std::floor((b.h-7)/2.)),int(b.w)-8,bright?"#d3ffdd":"#e4f2f8");
 }
 // Original starmap_ui fondo: exactly90 points, no persistent cache or RNG owner.
 template<class Dot>static void stars(uint32_t seed,Dot dot){Rng r(seed^0x57417u);for(int i=0;i<90;++i){int x=jr(r.next()*480),y=jr(r.next()*270);double b=r.next();dot(x,y,b);}}
 template<class Model,class Rect,class Text,class Line>static void local(const Model&v,bool es,Rect raw,Text text,Line){
  auto clipped=[&](double x,double y,double w,double h,const char*c){double a=std::max(0.,x),b=std::max(0.,y),r=std::min(480.,x+w),d=std::min(270.,y+h);if(r>a&&d>b)raw(a,b,r-a,d-b,c);};
  auto put=[&](const std::string&s,int x,int y,int width,const char*c=ink){label(clipped,text,s,x,y,std::min(width,480-x),c);};
  auto map=[&](double x,double y,double w,double h,const char*c){double a=std::max(8.,x),b=std::max(53.,y),r=std::min(304.,x+w),d=std::min(199.,y+h);if(r>a&&d>b)clipped(a,b,r-a,d-b,c);};
  auto ellipse=[&](double x,double y,double rx,double ry,const char*c){int n=std::max(28,jr(rx*1.6));for(int i=0;i<n;++i){double a=double(i)/n*catalog::TAU;map(jr(x+std::cos(a)*rx),jr(y+std::sin(a)*ry),1,1,c);}};
  auto disc=[&](double x,double y,int r,const char*c){for(int j=-r;j<=r;++j){double half=std::sqrt(std::max(0.,double(r*r-j*j)));if(half>=.4)map(jr(x-half),jr(y+j),jr(half*2),1,c);}};
  clipped(0,0,480,270,night);stars(v.system->seed,[&](int x,int y,double b){clipped(x,y,1,1,b>.7?"#d9dadd":"#585f79");});
  clipped(0,0,480,29,"#101c2c");clipped(0,29,480,23,"#08131c");
  put(v.remoteView?(es?"SISTEMA / CONSULTA":"SYSTEM / REFERENCE"):(es?"CARTA LOCAL / CONSULTA":"LOCAL CHART / REFERENCE"),8,10,248,gold);
  put((es?"SEMILLA ":"SEED ")+std::to_string(v.system->seed),8,21,248,dim);
  put(v.remoteView?(v.chart.star()->id+" / "+v.chart.star()->name+(es?" / SIN VIAJE":" / NO TRAVEL")):v.origin?((es?"AQUÍ: ":"HERE: ")+v.origin->body+(es?" / SUPERFICIE VINCULADA / SIN VIAJE":" / LINKED SURFACE / NO TRAVEL")):(es?"SUPERFICIE NO VINCULADA / SIN VIAJE":"UNLINKED SURFACE / NO TRAVEL"),8,35,464,gold);
  if(v.remoteView)put(v.chart.notice.empty()?v.chart.code():v.chart.notice,8,45,464,cyan);
  clipped(306,53,1,166,"#36536a");clipped(309,53,164,166,"#0b1727");
  if(!v.plan){auto&s=*v.system;auto l=catalog::layout(s,480,270);
   // This console's native map transform is also used by the unchanged hit().
   const double cx=8+l.cx*.6,cy=34+l.cy*.7;
   for(double dist:{s.band.inner,s.band.outer})ellipse(cx,cy,(l.gap+dist*l.scale)*.6,(l.gap+dist*l.scale*l.flatten)*.7,"#285245");
   if(s.yard)ellipse(cx,cy,(l.gap+s.yard->dist*l.scale)*.6,(l.gap+s.yard->dist*l.scale*l.flatten)*.7,"#784f3a");
   for(const auto&b:s.bodies)if(b.kind=="planeta")ellipse(cx,cy,(l.gap+b.dist*l.scale)*.6,(l.gap+b.dist*l.scale*l.flatten)*.7,"#18303a");
   disc(cx,cy,5,s.starTint.c_str());for(int k=1;k<=3;++k)ellipse(cx,cy,5+k*4,5+k*4,"#372b22");
   for(size_t i=0;i<v.ids.size();++i){auto loc=catalog::resolve(s,v.ids[i]);auto p=catalog::position(s,loc,0,l);double x=8+p.x*.6,y=34+p.y*.7;int r=std::max(2,int(p.r*.6));const char*col=loc.station?s.yard->tint.c_str():s.bodies[loc.index].tint.c_str();
    if(!loc.station){auto&b=s.bodies[loc.index];if(b.parent){auto q=catalog::position(s,catalog::resolve(s,*b.parent),0,l);ellipse(8+q.x*.6,34+q.y*.7,b.dist*.6,b.dist*.6*.7,"#242b3b");}disc(x,y,r,col);if(b.rings.value_or(false))ellipse(x,y,r+3,std::max(2.,r*.4),"#7893a2");if(b.fortress.value_or(false)){int q=std::max(5,r+3);ellipse(x,y,q,q,"#ff9378");for(auto d:std::array<std::pair<int,int>,4>{{{0,-q},{q,0},{0,q},{-q,0}}})map(jr(x+d.first)-1,jr(y+d.second)-1,2,2,"#ff9378");}}
    else{map(x-r,y-r,r*2+1,r*2+1,col);map(x-r-2,y,2*r+5,1,"#e4dfc9");}
    if(i==v.selected){int m=r+4;map(jr(x-m),jr(y-m),1,m*2,cyan);map(jr(x+m-1),jr(y-m),1,m*2,cyan);map(jr(x-m),jr(y-m),m*2,1,cyan);map(jr(x-m),jr(y+m-1),m*2,1,cyan);}
   }
  }else if(v.station&&!v.station->nodes.empty()){
   auto&n=v.station->nodes.at(v.room);put(es?"PLANO / NO ES UNA VISITA":"PLAN / NOT AN INTERIOR VISIT",8,56,288,gold);put(n.id+" / "+n.type,8,70,288,cyan);put((v.station->fortress?(es?"ESTACION FORTALEZA F0 APLAZADA":"FORTRESS STATION F0 DEFERRED"):(es?"S0 ORDINARIA / SOLO CONSULTA":"ORDINARY S0 / REFERENCE ONLY")),8,84,288,dim);
   double k=280./std::max(1,n.width);map(12,104,280,64,"#172c40");for(int x=12;x<292;x+=14)map(x,105,1,62,"#1e374a");map(12,167,280,2,"#7b9eab");
   for(const auto&a:n.anchors){double x=12+a.x*k,w=std::max(3.,a.w*k);map(x-w/2,167-a.h*.7,w,a.h*.7,a.kind=="npc-01"?"#e7bc7e":"#7198aa");}
   size_t row=0;for(const auto&d:n.doors){double x=12+d.x*k;map(x-4,141,9,28,"#17283b");map(x-2,143,4,25,cyan);if(row<3)put(d.to,12+int(row)*94,177,90,cyan);++row;}
   put(std::to_string(n.width)+" PX / "+std::to_string(n.doors.size())+(es?" PUERTAS / SALA ":" DOORS / ROOM ")+std::to_string(v.room+1)+"/"+std::to_string(v.station->nodes.size()),8,188,288,dim);
  }
  size_t first=v.selected>=18?v.selected-17:0;
  for(size_t i=first;i<v.ids.size();++i){int y=55+int(i-first)*9;if(y+9>219)break;auto&id=v.ids[i];auto*b=v.system->find(id);if(i==v.selected)clipped(310,y,162,9,"#244846");
   put((!v.remoteView&&v.origin&&id==v.origin->body?">":" ")+id+" "+(b?b->name:v.system->yard->name),312,y+1,158,i==v.selected?cyan:ink);
  }
  clipped(8,199,296,20,"#08131c");auto*b=v.body();
  std::string a=b?(b->id+" / "+b->type+" / "+std::to_string(b->temperature)+" C / "+std::to_string(b->width)+" T"):(es?"ASTILLERO ORDINARIO / SOLO PLANO":"ORDINARY SHIPYARD / PLAN ONLY");
  std::string detail=b?((es?"RIESGO ":"RISK ")+std::to_string(b->danger)+(b->fortress.value_or(false)?(es?" / FORTALEZA":" / FORTRESS"):"")):es?"SIN ABORDAJE DESDE ESTA CARTA":"NO BOARDING FROM THIS CHART";
  if(!v.plan&&b&&watch::eligible(*b)){auto r=v.meadowReading();detail=es?(r==watch::Reading::Yes?"VIGILIA: CONFIRMADA":r==watch::Reading::Possible?"VIGILIA: POSIBLE":"VIGILIA: AUSENCIA GUARDADA"):(r==watch::Reading::Yes?"WATCH: CONFIRMED":r==watch::Reading::Possible?"WATCH: POSSIBLE":"WATCH: SAVED ABSENCE");}
  if(!v.plan&&b&&b->kind=="planeta"&&(b->type=="scorched"||b->type=="frozen")){const char*esr[]={"NO SONDEADA","AUSENCIA GUARDADA","DORMIDA","ACTIVA","INACTIVA"};const char*enr[]={"NOT SURVEYED","SAVED ABSENCE","SLEEPING","ACTIVE","INACTIVE"};detail=(es?"SONDA: ":"PROBE: ")+std::string((es?esr:enr)[int(v.probeReading())]);}
  put(a,8,201,290,ink);put(detail,8,211,290,gold);
  for(auto c:v.controls()){if(c.command>=100)continue;std::string s;switch(c.command){case 0:s=es?"CERRAR":"CLOSE";break;case 1:s="<";break;case 2:s=">";break;case 3:s=v.plan?(es?"MAPA":"MAP"):(es?"VER PLANO":"VIEW PLAN");break;case 4:s=es?"< SALA":"< ROOM";break;case 5:s=es?"SALA >":"ROOM >";break;case 7:s=es?"G: GALAXIA":"G: GALAXY";break;case 8:s=es?"G: ATLAS":"G: ATLAS";break;}
   button(c.box,s,c.command==3&&v.plan,clipped,text);
  }
  clipped(0,245,480,25,"#04050c");put(es?"FLECHAS/RUEDA: ELEGIR  TAB/A: PLANO  G: ATLAS":"ARROWS/WHEEL: SELECT  TAB/A: PLAN  G: ATLAS",8,249,464,dim);put(es?"LB/RB: SALA  M/ESC/B: CERRAR  CONSULTA SIN VIAJE":"LB/RB: ROOM  M/ESC/B: CLOSE  REFERENCE / NO TRAVEL",8,259,464,gold);
 }
 template<class Model,class Rect,class Text>static void galaxy(const Model&v,bool es,Rect rect,Text text){
  auto controls=v.chart.controls();auto isButton=[&](double x,double y,double w,double h){for(auto b:controls)if(b.box.x==x&&b.box.y==y&&b.box.w==w&&b.box.h==h)return true;return false;};
  // Preserve shared Chart's validated projection, route and samples. No edit to
  // Chart.draw (also used by JourneyAtlas); only this console gets native labels.
  v.chart.draw(es,[&](double x,double y,double w,double h,const char*c){if(!isButton(x,y,w,h))rect(x,y,w,h,c);},[&](const std::string&s,int x,int y,const char*c){for(auto b:controls)if(x==b.box.x+5&&y==b.box.y+6)return;int width=x>=335?137:480-x;label(rect,text,s,x,y,width,c);});
  for(auto b:controls){std::string s;switch(b.command){case 0:s=es?"CERRAR":"CLOSE";break;case 8:s="G:LOCAL";break;case 1:s="<";break;case 2:s=">";break;case 4:s=es?"R/LB:S0":"R/LB:PORT";break;case 5:s=es?"V/RB:RUTA":"V/RB:ROUTE";break;case 3:s=es?"A:SISTEMA":"A:SYSTEM";break;case 9:s="C/X:COD";break;case 10:s="SOL";break;}
   if(b.command==9){label(rect,text,s,b.box.x+5,b.box.y+6,b.box.w-8,"#9db6bc");continue;} // C/X is an existing keyboard/pad hint, not a mouse copy operation.
   button(b.box,s,b.command==5&&v.chart.showRoute,rect,text);
  }
 }
};
}
