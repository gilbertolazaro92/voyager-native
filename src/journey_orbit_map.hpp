#pragma once
#include "journey.hpp"
#include "journey_book.hpp"
#include "journey_destination_scope.hpp"
namespace vy::expedition {
//149 Transient orbital UI, not an atlas, travel authority or surface owner.
// Geometry at fixed epoch0. Never ticks the world, reveals a random result or
// retains pointers into Journey. Actual actions are copied from live Panel offers.
struct JourneyOrbitMap {
 struct Snapshot {catalog::System system;std::vector<std::string>ids;std::string origin;};
 std::shared_ptr<const Snapshot>data;size_t selected=0;
 bool open()const{return bool(data);}
 static bool available(const Journey&j){return (j.phase()==Journey::Phase::Flight||j.phase()==Journey::Phase::Return)&&j.modal().empty()&&bool(j.orbit());}
 void close(){data.reset();selected=0;}
 bool show(const Journey&j){if(!available(j))return false;auto at=*j.orbit();auto next=std::make_shared<Snapshot>();next->system=catalog::originSystem(at.systemSeed,at.stellar);next->ids=catalog::visitables(next->system);next->origin=at.body;auto i=std::find(next->ids.begin(),next->ids.end(),at.body);if(i==next->ids.end())return false;selected=size_t(i-next->ids.begin());data=std::move(next);return true;}
 void move(int delta){if(!open()||data->ids.empty())return;int n=int(data->ids.size());selected=size_t((int(selected)+delta%n+n)%n);}
 void select(size_t n){if(open()&&n<data->ids.size())selected=n;}
 std::string target()const{return open()&&selected<data->ids.size()?data->ids[selected]:"";}
 static catalog::Layout layout(const catalog::System&s){auto l=catalog::layout(s,480,220);l.cy+=20;return l;}
 catalog::Position point(size_t n)const{if(!open()||n>=data->ids.size())throw std::runtime_error("Invalid orbital UI index");return catalog::position(data->system,catalog::resolve(data->system,data->ids[n]),0,layout(data->system));}
 std::optional<size_t>hit(double x,double y)const{
  if(!open()||!std::isfinite(x)||!std::isfinite(y))return {};x/=JourneyBook::scale;y=(y-JourneyBook::top)/JourneyBook::scale;
  if(x<0||x>=480||y<26||y>=216)return {};
  // Closest centre inside hit radius; stable catalogue order breaks overlaps.
  std::optional<size_t>best;double score=1e100;
  for(size_t i=0;i<data->ids.size();++i){auto p=point(i);double d=(x-p.x)*(x-p.x)+(y-p.y)*(y-p.y),r=std::max(8,p.r+3);if(d<=r*r&&d<score){best=i;score=d;}}
  return best;
 }
 startup::Canvas render(const Journey&j,const std::string&notice)const{
  startup::Canvas c(480,270);c.R(0,0,480,270,"#091722");if(!open())return c;
  auto text=[&](const std::string&s,int x,int y,const char*color="#d9e5ef"){startup::uiText(c,s,x,y,color);};
  auto&s=data->system;auto l=layout(s);text("CARTA ORBITAL LOCAL / ORIGEN "+data->origin,9,7,"#8be1ce");text("Epoca fija 0 / seleccionar NO inicia viaje",9,19,"#9db6bc");
  // Thin ellipse polylines and parent moon orbits, no textures/shaders/FBO.
  auto orbit=[&](double x,double y,double rx,double ry,const char*col){for(int k=0;k<96;++k){double a=k*catalog::TAU/96,b=(k+1)*catalog::TAU/96;c.L(x+std::cos(a)*rx,y+std::sin(a)*ry,x+std::cos(b)*rx,y+std::sin(b)*ry,col);}};
  for(size_t i=0;i<data->ids.size();++i){auto loc=catalog::resolve(s,data->ids[i]);if(!loc.station){auto&b=s.bodies[loc.index];if(b.parent){auto p=catalog::position(s,catalog::resolve(s,*b.parent),0,l);orbit(p.x,p.y,b.dist,b.dist*.6,"#182d3e");}else orbit(l.cx,l.cy,l.gap+b.dist*l.scale,l.gap+b.dist*l.scale*l.flatten,"#223849");}}
  c.O(l.cx,l.cy,l.solarR,l.solarR,"#ffdb8f");text("SOL",int(l.cx)-8,int(l.cy)-3,"#593621");
  for(size_t i=0;i<data->ids.size();++i){auto p=point(i);auto id=data->ids[i];auto*b=s.find(id);bool deferred=b&&JourneyDestinationScope::fortress(*b),hostile=b&&b->danger;
   const char*col=deferred?"#eab26c":hostile?"#d77671":b?b->tint.c_str():"#8be1ce";
   if(i==selected){orbit(p.x,p.y,p.r+5,p.r+5,"#f5e7ab");c.L(p.x-4,p.y-p.r-8,p.x+4,p.y-p.r-8,"#f5e7ab");}
   if(b)c.O(p.x,p.y,p.r,p.r,col);else c.R(p.x-5,p.y-5,10,10,col);
   if(id==data->origin)c.R(p.x-2,p.y-2,4,4,"#ffffff");
   text(id+(id==data->origin?" *":""),int(p.x)-8,int(p.y)+p.r+3,deferred?"#eab26c":"#d9e5ef");
  }
  // Opaque status footer masks orbits, not the controls. Buttons remain in side panel.
  c.R(0,216,480,54,"#102433");auto id=target();auto*b=s.find(id);
  text(id+(id==data->origin?" / ACTUAL":j.visitedBody(id)?" / VISITADO":" / nuevo")+(b?" / "+b->name+" / "+std::to_string(b->temperature)+" C "+b->zone:" / Astillero ordinario"),9,220,"#f5e7ab");
  text(notice,9,234,"#8be1ce");text("Flechas / rueda: elegir | Enter/A: accion | Esc/B: cerrar",9,251,"#9db6bc");return c;
 }
};
}
