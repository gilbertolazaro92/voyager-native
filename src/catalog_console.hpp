#pragma once
#include "catalog_origin.hpp"
#include "meadow_watch.hpp"
#include "stellar_chart.hpp"
// In-game PC reference console; deliberately cannot travel, install a body or write a save.
namespace vy::survey {
struct Rect {int x=0,y=0,w=0,h=0;bool contains(double a,double b)const{return std::isfinite(a)&&std::isfinite(b)&&a>=x&&a<x+w&&b>=y&&b<y+h;}};
enum class ProbeReading { Unknown, Absent, Sleeping, Active, Inactive };
struct Control {int command=0;Rect box;};
struct Console {
 bool open=false,plan=false;
 // Galaxy/remote views are transient reference snapshots, never a second expedition.
 bool galaxyView=false,remoteView=false;
 stellar::Chart chart;
 struct LocalView {std::optional<catalog::System> system;std::vector<std::string> ids;std::optional<catalog::Station> station;size_t selected=0,room=0;bool plan=false;};
 std::optional<LocalView> localView;
 void restoreLocal(bool finish){if(localView){system=localView->system;ids=localView->ids;station=localView->station;selected=localView->selected;room=localView->room;plan=localView->plan;}galaxyView=remoteView=false;if(finish)localView.reset();}
 void atlasView(){if(!open||!system)return;if(!localView)localView=LocalView{system,ids,station,selected,room,plan};else restoreLocal(false);chart.bind(seed);galaxyView=true;remoteView=false;}
 void inspectStar(){if(!galaxyView||!chart.star())return;auto next=galaxy::systemFor(*chart.star());auto list=catalog::visitables(next);if(list.empty())throw std::runtime_error("Empty stellar reference");system=std::move(next);ids=std::move(list);selected=room=0;plan=false;station.reset();galaxyView=false;remoteView=true;select(0);}
 std::string bearingCode()const{return (galaxyView||remoteView)?chart.code():"";}
 void copyResult(bool success,bool es){chart.notice=success?(es?"CODIGO COPIADO":"CODE COPIED"):(es?"NO SE PUDO COPIAR":"COPY FAILED");}

 size_t selected=0,room=0;
 uint32_t seed=0;
 std::optional<catalog::Origin> origin;
 std::optional<std::vector<std::string>> liveUnits;
 ProbeReading liveProbe=ProbeReading::Unknown;
 std::optional<catalog::System> system;
 std::vector<std::string> ids;
 std::optional<catalog::Station> station;
 static Rect hud(){return {349,32,123,17};}
 const catalog::Celestial *body()const{return !galaxyView&&system&&!ids.empty()?system->find(ids.at(selected)):nullptr;}
 void select(size_t i){
  if(!system||i>=ids.size())return;
  std::optional<catalog::Station> next;const auto &id=ids[i];
  if(system->yard&&id==system->yard->id)next=system->yard;
  else if(auto b=system->find(id);b&&b->fortress.value_or(false))next=catalog::makeFortress(b->seed,b->id,b->name,system->seed);
  selected=i;room=0;station=std::move(next);if(!station)plan=false;
 }
 void show(uint32_t localSeed,const std::optional<catalog::Origin>&where=std::nullopt,const std::optional<std::vector<std::string>>&units=std::nullopt,ProbeReading probe=ProbeReading::Unknown){
  if(localView)restoreLocal(true);
  if(where){catalog::originBody(*where);localSeed=where->systemSeed;}
  bool changed=bool(origin)!=bool(where)||(origin&&where&&!(*origin==*where));
  if(!system||seed!=localSeed){auto next=catalog::makeSystem(localSeed);auto list=catalog::visitables(next);if(list.empty())throw std::runtime_error("Empty reference catalogue");system=std::move(next);ids=std::move(list);seed=localSeed;selected=0;plan=false;select(0);}
  origin=where;liveUnits=where?units:std::nullopt;liveProbe=where?probe:ProbeReading::Unknown;
  if(changed&&origin){auto it=std::find(ids.begin(),ids.end(),origin->body);if(it!=ids.end())select(size_t(it-ids.begin()));plan=false;}
  open=true;
 }
 void close(){open=false;}
 void reset(){*this=Console{};}
 void move(int d){if(ids.empty())return;auto n=int(ids.size());select(size_t(((int(selected)+d%n)%n+n)%n));}
 void moveRoom(int d){if(!station||station->nodes.empty())return;int n=int(station->nodes.size());room=size_t(((int(room)+d%n)%n+n)%n);}
 // Stable commands: close0, previous1,next2,plan3, room-4/room+5, map6; body selection100+i.
 bool command(int c){
  if(!open)return false;
  if(c==0){close();return true;}
  if(c==7){atlasView();return true;}
  if(c==8){if(remoteView)atlasView();else if(galaxyView)restoreLocal(true);else return false;return true;}
  if(galaxyView){if(c==1)chart.move(-1);else if(c==2)chart.move(1);else if(c==3)inspectStar();else if(c==4)chart.port();else if(c==5)chart.showRoute=!chart.showRoute;else if(c==10)chart.select(0);else if(c>=2000&&size_t(c-2000)<chart.atlas->stars.size())chart.select(size_t(c-2000));else return false;return true;}

  if(c==1)move(-1);else if(c==2)move(1);
  else if(c==3){if(station)plan=!plan;}
  else if(c==4)moveRoom(-1);else if(c==5)moveRoom(1);else if(c==6)plan=false;
  else if(c>=1000&&plan&&station&&room<station->nodes.size()){
   const auto &doors=station->nodes[room].doors;size_t i=size_t(c-1000);if(i>=doors.size())return false;
   auto to=doors[i].to;auto it=std::find_if(station->nodes.begin(),station->nodes.end(),[&](const auto &n){return n.id==to;});
   if(it==station->nodes.end())return false;
   room=size_t(it-station->nodes.begin());
  }
  else if(c>=100&&size_t(c-100)<ids.size())select(size_t(c-100));else return false;
  return true;
 }
 std::vector<Control> controls()const{
  if(!open||!system)return {};
  if(galaxyView){std::vector<Control> v;for(auto b:stellar::Chart::controls())v.push_back({b.command,{b.box.x,b.box.y,b.box.w,b.box.h}});return v;}
  std::vector<Control> v{{remoteView?8:7,{263,7,134,18}},{0,{403,7,69,18}},{1,{8,224,62,18}},{2,{74,224,62,18}}};
  if(station)v.push_back({3,{140,224,116,18}});
  if(plan&&station){v.push_back({4,{260,224,65,18}});v.push_back({5,{329,224,65,18}});}
  if(plan&&station&&!station->nodes.empty()){const auto &n=station->nodes.at(room);double k=280./std::max(1,n.width);for(size_t i=0;i<n.doors.size();++i)v.push_back({int(1000+i),{int(std::floor(12+n.doors[i].x*k))-4,141,9,28}});}
  size_t first=selected>=18?selected-17:0;
  for(size_t i=first;i<ids.size();++i){int y=55+int(i-first)*9;if(y+9<=219)v.push_back({int(100+i),{310,y,162,9}});}
  return v;
 }
 std::optional<int> hit(double x,double y)const{
  if(!open||!system)return {};
  if(galaxyView)return chart.hit(x,y);
  for(auto c:controls())if(c.box.contains(x,y))return c.command;
  // Exact same t=0 projection and transform as drawing. Prefer closest centre, then catalogue order.
  if(!plan&&Rect{8,53,296,166}.contains(x,y)){
   auto l=catalog::layout(*system,480,270);double best=INFINITY;std::optional<int> result;
   for(size_t i=0;i<ids.size();++i){auto p=catalog::position(*system,catalog::resolve(*system,ids[i]),0,l);double px=8+p.x*.6,py=34+p.y*.7,dx=x-px,dy=y-py,d=dx*dx+dy*dy,r=std::max(5.,p.r*.6+3);if(d<=r*r&&d<best){best=d;result=int(100+i);}}
   return result;
  }return {};
 }
 ProbeReading probeReading()const{auto b=body();return b&&!remoteView&&origin&&origin->body==b->id?liveProbe:ProbeReading::Unknown;}
 watch::Reading meadowReading()const{
  auto b=body();if(!b)return watch::Reading::None;
  watch::Survey s(*b);return s.reading(!remoteView&&origin&&origin->body==b->id?liveUnits:std::nullopt);
 }
 template<class Line>static void ellipse(double x,double y,double rx,double ry,const char *col,Line line){
  constexpr double tau=6.283185307179586;double ax=x+rx,ay=y;for(int i=1;i<=64;++i){double a=tau*i/64,bx=x+std::cos(a)*rx,by=y+std::sin(a)*ry;line(ax,ay,bx,by,col);ax=bx;ay=by;}
 }
 template<class RectFn>static void disc(double x,double y,int r,const char *col,RectFn rect){
  for(int j=-r;j<=r;++j){int dx=int(std::floor(std::sqrt(std::max(0.,double(r*r-j*j)))));rect(std::floor(x)-dx,std::floor(y)+j,2*dx+1,1,col);}
 }
 template<class RectFn,class TextFn,class Line>void draw(bool es,RectFn rect,TextFn text,Line line)const{
  if(!open||!system)return;
  if(galaxyView){chart.draw(es,rect,text);return;}
  rect(0,0,480,270,"#081722");rect(0,0,480,29,"#142d3a");
  text(remoteView?(es?"SISTEMA / CONSULTA":"SYSTEM / REFERENCE"):(es?"CATALOGO / CONSULTA":"CATALOGUE / REFERENCE"),8,10,"#a5f6d9");
  text(remoteView?(chart.star()->id+" / "+chart.star()->name+(es?" / REFERENCIA CRUDA - SIN VIAJE":" / RAW REFERENCE - NO TRAVEL")):origin?((es?"AQUI: ":"HERE: ")+origin->body+(es?" / SUPERFICIE VINCULADA - SIN VIAJE":" / LINKED SURFACE - NO TRAVEL")):(es?"NO VINCULADO A ESTA SUPERFICIE - SIN VIAJE":"NOT BOUND TO THIS SURFACE - NO TRAVEL"),8,35,"#f0c47a");
  if(remoteView)text(chart.notice.empty()?chart.code():chart.notice,8,45,"#a5f6d9");
  rect(306,51,1,168,"#2d4c5b");
  text((es?"SEMILLA ":"SEED ")+std::to_string(system->seed),8,202,"#91aebc");
  if(!plan){
   auto l=catalog::layout(*system,480,270);
   for(const auto &b:system->bodies)if(b.kind=="planeta")ellipse(8+l.cx*.6,34+l.cy*.7,(l.gap+b.dist*l.scale)*.6,(l.gap+b.dist*l.scale*l.flatten)*.7,"#203848",line);
   disc(8+l.cx*.6,34+l.cy*.7,5,system->starTint.c_str(),rect);
   for(size_t i=0;i<ids.size();++i){auto loc=catalog::resolve(*system,ids[i]);auto p=catalog::position(*system,loc,0,l);double x=8+p.x*.6,y=34+p.y*.7;const char *col=loc.station?system->yard->tint.c_str():system->bodies[loc.index].tint.c_str();int r=std::max(2,int(p.r*.6));if(loc.station)rect(x-r,y-r,r*2+1,r*2+1,col);else{disc(x,y,r,col,rect);if(system->bodies[loc.index].rings.value_or(false))ellipse(x,y,r+3,std::max(2.,r*.4),"#7893a2",line);}if(i==selected){rect(x-r-3,y-r-3,r*2+7,1,"#a5f6d9");rect(x-r-3,y+r+3,r*2+7,1,"#a5f6d9");text(ids[i],int(x)+r+3,int(y)-2,"#a5f6d9");}}
  }else if(station&&!station->nodes.empty()){
   const auto &n=station->nodes.at(room);text(es?"PLANO / NO ES UNA VISITA":"PLAN / NOT AN INTERIOR VISIT",8,56,"#f0c47a");
   text(n.id+" / "+n.type,8,70,"#a5f6d9");
   // Width-correct schematic, not replacement station artwork. Doors link to actual node ids.
   double k=280./std::max(1,n.width);rect(12,104,280,64,"#19313d");rect(12,167,280,2,"#7b9eab");
   for(const auto &a:n.anchors){double x=12+a.x*k,w=std::max(3.,a.w*k);rect(x-w/2,167-a.h*.7,w,a.h*.7,a.kind=="npc-01"?"#e7bc7e":"#7198aa");}
   int row=0;for(const auto &d:n.doors){double x=12+d.x*k;rect(x-2,143,4,25,"#a5f6d9");text(d.to,12+row*92,177,"#a5f6d9");++row;}
   text(std::to_string(n.width)+" PX / "+std::to_string(n.doors.size())+(es?" PUERTAS":" DOORS"),8,188,"#91aebc");
  }
  size_t first=selected>=18?selected-17:0;
  for(size_t i=first;i<ids.size();++i){int y=55+int(i-first)*9;if(y+9>219)break;if(i==selected)rect(310,y,162,9,"#244856");const auto &id=ids[i];auto b=system->find(id);std::string name=b?b->name:system->yard->name;text(((!remoteView&&origin&&id==origin->body?">":" ")+id+" "+name).substr(0,26),312,y+1,i==selected?"#a5f6d9":"#b2c7ce");}
  auto b=body();std::string detail;
  if(b)detail=b->id+" / "+b->type+" / "+std::to_string(b->temperature)+" C / "+std::to_string(b->width)+" T / "+(es?"RIESGO ":"RISK ")+std::to_string(b->danger)+(b->fortress.value_or(false)?" / FORT":"");
  else detail=es?"ASTILLERO / PLANO DISPONIBLE / NO ABORDAJE":"SHIPYARD / PLAN AVAILABLE / NO BOARDING";
  text(detail,8,212,"#e0ded0");
  if(b&&watch::eligible(*b)){auto r=meadowReading();std::string label=r==watch::Reading::Yes?(es?"VIGILIA PRADERA: CONFIRMADA":"MEADOW WATCH: CONFIRMED"):r==watch::Reading::Possible?(es?"VIGILIA PRADERA: POSIBLE":"MEADOW WATCH: POSSIBLE"):(es?"VIGILIA PRADERA: AUSENTE GUARDADA":"MEADOW WATCH: SAVED ABSENCE");rect(8,190,292,10,"#081722");text(label,8,192,"#f0c47a");}
  if(b&&b->kind=="planeta"&&(b->type=="scorched"||b->type=="frozen")){auto r=probeReading();std::string label=r==ProbeReading::Sleeping?(es?"SONDA: DORMIDA":"PROBE: SLEEPING"):r==ProbeReading::Active?(es?"SONDA: ACTIVA":"PROBE: ACTIVE"):r==ProbeReading::Inactive?(es?"SONDA: INACTIVA":"PROBE: INACTIVE"):r==ProbeReading::Absent?(es?"SONDA: AUSENCIA GUARDADA":"PROBE: SAVED ABSENCE"):(es?"SONDA: NO SONDEADA":"PROBE: NOT SURVEYED");rect(8,190,292,10,"#081722");text(label,8,192,"#f0c47a");}
  for(auto c:controls()){if(c.command>=100)continue;rect(c.box.x,c.box.y,c.box.w,c.box.h,"#24404d");std::string label;
   switch(c.command){case 7:label=es?"G: GALAXIA":"G: GALAXY";break;case 8:label=es?"G: VOLVER ATLAS":"G: BACK TO ATLAS";break;case 0:label=es?"CERRAR":"CLOSE";break;case 1:label=es?"ANTERIOR":"PREVIOUS";break;case 2:label=es?"SIGUIENTE":"NEXT";break;case 3:label=plan?(es?"VOLVER AL MAPA":"BACK TO MAP"):(es?"VER PLANO":"VIEW PLAN");break;case 4:label="< SALA";if(!es)label="< ROOM";break;case 5:label=es?"SALA >":"ROOM >";break;}
   text(label,c.box.x+4,c.box.y+6,"#e0ded0");}
  text(es?"FLECHAS: ELEGIR  TAB: PLANO  G: ATLAS  ESC: CERRAR":"ARROWS: SELECT  TAB: PLAN  G: ATLAS  ESC: CLOSE",8,249,"#91aebc");
  text(es?"MANDO: X ATLAS  A PLANO  B CERRAR  LB/RB SALA":"PAD: X ATLAS  A PLAN  B CLOSE  LB/RB ROOM",8,259,"#91aebc");
 }
};
} // namespace vy::survey
