#pragma once
#include "stellar_navigation.hpp"
namespace vy::stellar {
struct Box {int x=0,y=0,w=0,h=0;bool has(double a,double b)const{return std::isfinite(a)&&std::isfinite(b)&&a>=x&&a<x+w&&b>=y&&b<y+h;}};
struct Button {int command;Box box;};
// Fixed PC viewport adaptation of galaxy_ui.renderGalaxy (480x270). No visited flags.
struct Projection {
 double x=5,y=26,w=319,h=210,scale=0,cx=0,cy=0;
 Projection(){scale=std::min((w-25)/106.,(h-17)/51.);cx=x+w/2;cy=y+h/2;}
 double ax(double a)const{return std::floor(cx+(a-49)*scale+.5);}
 double ay(double a)const{return std::floor(cy+(a-21)*scale+.5);}
};
struct Chart {
 std::optional<galaxy::Atlas> atlas;
 size_t selected=0;std::optional<size_t> here;
 bool showRoute=true;
 std::optional<Route> path;
 std::string notice;
 void bind(uint32_t seed){if(!atlas||atlas->seed!=seed){atlas=galaxy::makeGalaxy(seed);selected=0;here.reset();showRoute=true;notice.clear();rebuild();}}
 size_t from()const{return here.value_or(0);}
 void locate(size_t i){if(!atlas||i>=atlas->stars.size())throw std::runtime_error("Invalid chart origin");here=i;selected=i;rebuild();}
 void rebuild(){path=atlas?route(*atlas,from(),selected):std::nullopt;notice.clear();}
 void first(){if(atlas)if(auto i=firstLeg(*atlas,from(),selected))select(*i);}
 void select(size_t i){if(!atlas||i>=atlas->stars.size())return;selected=i;rebuild();}
 void move(int d){if(!atlas||atlas->stars.empty())return;int n=int(atlas->stars.size());select(size_t(((int(selected)+d%n)%n+n)%n));}
 const galaxy::Star* star()const{return atlas&&selected<atlas->stars.size()?&atlas->stars[selected]:nullptr;}
 void port(){if(atlas)if(auto p=nextPort(*atlas,from(),selected))select(*p);}
 std::string code()const{auto s=star();return s?galaxy::bearing(*atlas,*s):"";}
 static std::vector<Button> controls(){return {{0,{403,3,69,18}},{8,{8,3,78,18}},{1,{8,243,39,19}},{2,{51,243,39,19}},{4,{94,243,68,19}},{5,{166,243,68,19}},{3,{238,243,84,19}},{9,{326,243,70,19}},{10,{400,243,72,19}}};}
 std::optional<int> hit(double x,double y)const{
  if(!atlas||!std::isfinite(x)||!std::isfinite(y))return {};
  for(auto b:controls())if(b.box.has(x,y))return b.command;
  Projection p;if(!Box{5,26,319,210}.has(x,y))return {};
  double best=13;std::optional<int> result;
  for(size_t i=0;i<atlas->stars.size();++i){auto&s=atlas->stars[i];double d=std::hypot(x-p.ax(s.x),y-p.ay(s.y));if(d<best){best=d;result=int(2000+i);}}
  return result;
 }
 template<class Rect,class Text>void draw(bool es,Rect rect,Text text)const{
  if(!atlas||!star())return;
  auto&s=*star();Projection p;
  const char* colors[]={"#ffad7c","#ffdb8f","#addcf9"};const char* sectors[]={"LIRA","VELA","ARA","CORVO"};
  rect(0,0,480,270,"#091722");rect(0,0,480,23,"#192f3c");text(es?"ATLAS / GALAXIA":"ATLAS / GALAXY",105,8,"#8be1ce");rect(5,26,319,210,"#0c202c");rect(328,26,146,210,"#112631");
  auto pixel=[&](double x,double y,double w,double h,const char*c){double ax=std::max(x,p.x),ay=std::max(y,p.y),bx=std::min(x+w,p.x+p.w),by=std::min(y+h,p.y+p.h);if(bx>ax&&by>ay)rect(ax,ay,bx-ax,by-ay,c);};
  auto line=[&](double ax,double ay,double bx,double by,const char*c){int n=std::max(1,int(std::ceil(std::max(std::abs(bx-ax),std::abs(by-ay)))));for(int i=0;i<=n;++i){double t=double(i)/n;pixel(std::floor(ax+(bx-ax)*t+.5),std::floor(ay+(by-ay)*t+.5),1,1,c);}};
  auto ring=[&](double x,double y,double r,const char*c){int n=std::max(32,int(std::ceil(r*7)));for(int i=0;i<n;++i){double a=6.283185307179586*i/n;pixel(std::floor(x+std::cos(a)*r+.5),std::floor(y+std::sin(a)*r+.5),1,1,c);}};
  Rng dust(0x827fd31u);for(int i=0;i<190;++i){double x=5+dust.next()*319,y=26+dust.next()*210;pixel(std::floor(x+.5),std::floor(y+.5),1,1,i%5<2?"#416270":"#203b48");}
  auto&home=atlas->stars[from()];for(int i=1;i<=3;++i)ring(p.ax(home.x),p.ay(home.y),18*i*p.scale,i==1?"#517d72":i==2?"#44656c":"#36535f");
  for(int x=5;x<324;x+=5)pixel(x,p.ay(21),2,1,"#35505b");
  for(int y=26;y<236;y+=5)pixel(p.ax(49),y,1,2,"#35505b");
  for(int j=0;j<4;++j)text("0"+std::to_string(j+1),int(p.ax((j%2?56:0)+21))-6,int(p.ay(j<2?-1:41)),"#42606a");
  if(showRoute&&path)for(size_t i=1;i<path->stops.size();++i){auto&a=atlas->stars[path->stops[i-1]],&b=atlas->stars[path->stops[i]];line(p.ax(a.x),p.ay(a.y),p.ax(b.x),p.ay(b.y),"#8be1ce");}
  for(auto&b:atlas->stars){double x=p.ax(b.x),y=p.ay(b.y);pixel(x-2,y-2,5,5,"#28414c");pixel(x-2,y,5,1,colors[b.spec]);pixel(x,y-2,1,5,colors[b.spec]);pixel(x,y,1,1,"#fff2cb");if(b.port){pixel(x+3,y+4,5,1,"#ffd78b");pixel(x+3,y+2,1,3,"#ffd78b");pixel(x+7,y+2,1,3,"#ffd78b");}if(size_t(b.i)==from())ring(x,y,5,"#8be1ce");if(size_t(b.i)==selected)for(int a:{-1,1})for(int c:{-1,1}){pixel(x+a*7-(a>0?3:0),y+c*7,4,1,"#e2eee8");pixel(x+a*7,y+c*7-(c>0?3:0),1,4,"#e2eee8");}}
  auto put=[&](std::string t,int y,const char*c="#9db6bc"){text(t.substr(0,23),335,y,c);};
  put(std::string(sectors[s.sector])+" / "+s.id,32);put(s.name,47,colors[s.spec]);put(std::string("KGA").substr(s.spec,1)+" / "+(s.port?(es?"PUERTO":"PORT"):(es?"SIN PUERTO":"NO PORT")),61);
  auto cost=galaxy::fare(&home,&s);put(here?(es?"DESDE ":"FROM ")+home.id:(es?"DESDE SOL (REFERENCIA)":"FROM SOL (REFERENCE)"),79,"#ffd78b");put(cost?(es?"DIRECTO: ":"DIRECT: ")+std::to_string(*cost):(es?"FUERA DE ALCANCE DIRECTO":"BEYOND DIRECT RANGE"),93);
  put(path?(es?"RUTA: ":"ROUTE: ")+std::to_string(path->cost)+" / "+std::to_string(path->stops.size()-1)+(es?" TRAMOS":" LEGS"):(es?"SIN RUTA":"NO ROUTE"),107,"#8be1ce");
  put(here?(es?"COSTE TEORICO DE RUTA":"THEORETICAL ROUTE COST"):(es?"NO ES CARGA DISPONIBLE":"NOT AVAILABLE CHARGE"),121);put(es?"SIN SALTO NI CONSUMO":"NO JUMP OR CONSUMPTION",134,"#ffd78b");
  if(path){std::string row;int y=150;for(auto i:path->stops){auto id=atlas->stars[i].id;if(row.size()+id.size()+3>22){if(y<=190)put(row,y);y+=10;row.clear();}row+=(row.empty()?"":" > ")+id;}if(y<=190)put(row,y);}
  put(code(),198,"#e2eee8");put(es?"G: VOLVER  C/X: COPIAR":"G: BACK  C/X: COPY",211);put(notice.empty()?(es?"A/TAB: VER SISTEMA":"A/TAB: VIEW SYSTEM"):notice,224,"#8be1ce");
  for(auto b:controls()){rect(b.box.x,b.box.y,b.box.w,b.box.h,"#24404d");std::string label;switch(b.command){case 0:label=es?"CERRAR":"CLOSE";break;case 8:label=es?"G:LOCAL":"G:LOCAL";break;case 1:label="<";break;case 2:label=">";break;case 4:label=es?"LB:PUERTO":"LB:PORT";break;case 5:label=es?"RB:RUTA":"RB:ROUTE";break;case 3:label=es?"A:SISTEMA":"A:SYSTEM";break;case 9:label=es?"C/X:COD":"C/X:CODE";break;case 10:label="SOL";break;}text(label,b.box.x+5,b.box.y+6,"#e2eee8");}
 }
};
} // namespace vy::stellar
