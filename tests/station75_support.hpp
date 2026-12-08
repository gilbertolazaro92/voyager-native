#pragma once
//076 lexical extraction of the uncompiled075 test traversal, unchanged behavior.
#include "../src/station_expedition.hpp"
#include "../src/expedition_handoff.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <type_traits>
using namespace vy;
using Flight=expedition::SurfaceFlight;
using Transit=expedition::YardTransit;
using Owner=expedition::StationExpedition;
static long checks=0;
static void ck(bool b,const char*s){++checks;if(!b)throw std::runtime_error(s);}
template<class F>static void bad(F fn){bool hit=false;try{fn();}catch(const std::exception&){hit=true;}ck(hit,"expected rejection");}
static std::string native(int version){
 std::ifstream f("reference/handoff-native-072/native"+std::to_string(version)+".vyn",std::ios::binary);
 ck(bool(f),"fixture present");return {std::istreambuf_iterator<char>(f),{}};
}
static std::string doorstep(const std::string&bytes){
 auto r=parsePrototype(bytes);auto p=planetForRecord(r);Player e;e.spawn(p.world);SaveMeta m;int bag[5]{};
 applyPrototype(r,p.world,e,bag,&m);auto passenger=m.access->passenger(e);
 passenger.putOnSurface(p.world,ship::foot(p.world,m.access->access.x));
 m.access=ship::AccessState::capture(m.access->access,passenger);
 return serializePrototype(p.world,passenger,bag,&m);
}
static void ascend(Flight&f){
 ck(f.context(),"physical boarding");for(int n=0;n<1000&&!f.ship().seated();++n)f.step(.025);
 ck(f.ship().seated()&&f.primary(),"physical ignition");
 for(int n=0;n<2000&&!f.ship().canNavigate();++n)f.step(.025,0,-1);
 ck(bool(f.orbit()),"linked physical orbit");
}
template<class S>static const yard::Visit&visit(const S&s){return s.session().yard().visit();}
// Generic physical traversal through actual graph/fixtures, no state setters.
template<class S>static void goX(S&s,double x){
 for(int n=0;n<1000&&std::abs(visit(s).eva.x-x)>1e-6;++n){
  double d=x-visit(s).eva.x;
  s.step(std::min(.05,std::abs(d)/(100*visit(s).eva.walkFactor)),d<0?-1:1,false,false);
 }
 ck(std::abs(visit(s).eva.x-x)<1e-6,"physical walk target");
}
// Adapter only for the existing mutable074 API before adoption; never retained
// across accept(), which invalidates borrowed transit/session views.
struct Arrival {
 Transit&t;
 const yard::Session&session()const{return t.yard();}
 void close(){t.yard().close();}
 std::string step(double dt,double move,bool a,bool b){return t.yard().step(dt,move,a,b);}
};
template<class S>static void enter(S&s,const std::string&room){
 s.close();std::map<std::string,std::string>prev;
 std::vector<std::string>todo{visit(s).node};prev[todo[0]]="";
 for(size_t i=0;i<todo.size()&&!prev.count(room);++i)
  for(auto&d:visit(s).def().node(todo[i]).doors)
   if(!prev.count(d.to)){prev[d.to]=todo[i];todo.push_back(d.to);}
 ck(bool(prev.count(room)),"connected station graph");std::vector<std::string>path;
 for(auto id=room;id!=visit(s).node;id=prev[id])path.push_back(id);
 std::reverse(path.begin(),path.end());
 for(auto&id:path){
  auto doors=visit(s).cell().doors;
  auto d=std::find_if(doors.begin(),doors.end(),[&](auto&a){return a.to==id;});
  ck(d!=doors.end(),"real door");goX(s,d->x);s.step(.3,0,false,false);s.step(.016,0,false,true);
  ck(visit(s).node==id,"actual room transition");
 }
 s.step(.3,0,false,false);if(room=="D0")return;
 auto anchors=visit(s).cell().anchors;
 auto a=std::find_if(anchors.begin(),anchors.end(),[](auto&a){return a.kind=="fixture-01";});
 ck(a!=anchors.end(),"service fixture");goX(s,a->x);s.step(.016,0,false,true);
 ck(!s.session().yard().modal().empty(),"actual service permission");
}
template<class S>static void capture(S&s){
 s.step(.016,0,true,false);s.step(3.4,0,false,false);
 s.step(.016,0,false,true);s.step(1.55,0,false,false);ck(visit(s).walk(),"physical exit to deck");
}
template<class S>static void release(S&s){
 enter(s,"D0");goX(s,visit(s).doorFoot());s.step(.016,0,false,true);
 s.step(1.55,0,false,false);s.step(.016,0,true,false);s.step(2.8,0,false,false);
 ck(visit(s).stage=="hold","physical release complete");
}
static std::string state(const yard::Session&s){return web::stringify(yard::SessionArchive::payload(s).get(u"live").get(u"state"));}
static std::string tool(const yard::Session&s){return web::stringify(yard::SessionArchive::payload(s).get(u"live").get(u"tool"));}
