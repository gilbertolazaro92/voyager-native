#pragma once
#include "catalog_origin.hpp"
#include "meadow_watch.hpp"
#include "stellar_chart.hpp"
#include "classic_catalog_ui.hpp"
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
  if(galaxyView)ClassicCatalogUI::galaxy(*this,es,rect,text);
  else ClassicCatalogUI::local(*this,es,rect,text,line);
 }
};
} // namespace vy::survey
