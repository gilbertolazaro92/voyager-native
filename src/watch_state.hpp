#pragma once
#include "catalog_json.hpp"
#include "inventory.hpp"
// Persistent custodian initialization and pure geometry only. No interior AI/combat.
namespace vy::watchroom {
using catalog::J;
struct Definition {const char *kind,*key;int max,scrap,mount,slide;double y,cone,radius,wind,rest,slew,hit;bool rail;};
inline constexpr Definition WATCH[]={
 {"lab","wSurveyor",24,2,202,31,-42,78,16,.5,.7,73,18,true},
 {"dome","wLimpet",24,2,194,0,-25,68,23,.55,.85,0,23,false},
 {"loom","wSpindle",30,3,211,41,-42,88,19,.45,.65,84,21,true},
 {"spool","wKeeper",30,3,203,0,-28,89,22,.5,.75,0,24,false}};
inline const Definition &definition(const std::string &k){for(const auto &d:WATCH)if(k==d.kind)return d;throw std::runtime_error("Unknown room custodian");}
struct Drop {double x=0;int n=0;bool iron=false,copper=false;};
struct Guard {std::string kind,answer;int hp=0;std::optional<std::array<double,2>> pose;std::optional<Drop> drop;};
inline double roundJS(double x){double f=std::floor(x);return x-f<.5?f:f+1;}
inline bool number(const J &j){return j.type==J::Number&&std::isfinite(j.number);}
inline bool safe(const J &j){return j.type==J::Number&&safeInteger(j.number);}
inline bool one(const J &j){return j.type==J::Number&&j.number==1;}
inline Guard newWatch(const std::string &kind,const J &hp={},const J &drop={},const J &pose={},const J &answer={}){
 const auto &d=definition(kind);Guard g;g.kind=kind;g.hp=number(hp)?int(std::max(0.,std::min(double(d.max),roundJS(hp.number)))):d.max;
 if(answer.is("denied")||answer.is("cleared"))g.answer=web::narrow(answer.string);
 // Number.isFinite(pose.x+pose.y): null and bool add numerically, strings/objects do not.
 auto numeric=[](const J &v){return v.type==J::Number||v.type==J::Null||v.type==J::Bool;};
 auto value=[](const J &v){return v.type==J::Number?v.number:v.type==J::Bool?double(v.boolean):0.;};
 const auto &x=pose.get(u"x"),&y=pose.get(u"y");
 if(pose.truth()&&pose.has(u"x")&&pose.has(u"y")&&numeric(x)&&numeric(y)&&std::isfinite(value(x)+value(y)))g.pose=std::array<double,2>{std::max(32.,std::min(336.,value(x))),std::max(-47.,std::min(-14.,value(y)))};
 bool metals=(!drop.has(u"iron")||one(drop.get(u"iron")))&&(!drop.has(u"copper")||one(drop.get(u"copper")));
 const auto &n=drop.get(u"n"),&dx=drop.get(u"x");bool iron=one(drop.get(u"iron")),copper=one(drop.get(u"copper"));
 if(number(hp)&&hp.number==0&&safe(n)&&n.number>=0&&metals&&(n.number>0||iron||copper)&&n.number<=d.scrap*3&&safe(dx)&&(std::abs(dx.number-(d.mount+22))<=d.slide||(g.pose&&std::abs(dx.number-((*g.pose)[0]+22))<=1)))g.drop=Drop{dx.number,int(n.number),iron,copper};
 return g;
}
inline J poseJson(const std::array<double,2> &p){auto j=catalog::object();catalog::put(j,"x",catalog::json(p[0]));catalog::put(j,"y",catalog::json(p[1]));return j;}
inline J dropJson(const Drop &d){auto j=catalog::object();catalog::put(j,"x",catalog::json(d.x));catalog::put(j,"n",catalog::json(d.n));if(d.iron)catalog::put(j,"iron",catalog::json(1));if(d.copper)catalog::put(j,"copper",catalog::json(1));return j;}
inline J json(const Guard &g){auto j=catalog::object();catalog::put(j,"kind",catalog::json(g.kind));catalog::put(j,"hp",catalog::json(g.hp));if(!g.answer.empty())catalog::put(j,"answer",catalog::json(g.answer));if(g.pose)catalog::put(j,"pose",poseJson(*g.pose));if(g.drop)catalog::put(j,"drop",dropJson(*g.drop));return j;}
struct RuntimeView {double t=0,x=0;};
struct Shape {double x=0,y=0,rx=0,ry=0,scan=0,span=0;};
inline Shape watchShape(const Guard &g,const std::optional<RuntimeView> &z={}){
 const auto &d=definition(g.kind);double t=z?z->t:0,x=!g.hp&&g.drop?g.drop->x-22:g.pose?(*g.pose)[0]:z?z->x:d.mount;
 double y=g.hp>0?(g.pose?(*g.pose)[1]:d.y+(d.rail?2*std::cos(t*1.55):0)):d.rail?-14:-12;
 return {x,y,d.rail?16.:18.,d.rail?14.:17.,x+(d.rail?d.cone*std::sin(t*1.48):0),d.rail?22.:d.cone};
}
struct Frame {double sc=0,view=0,origin=0,floor=0;};
inline Frame roomFrame(double rendererHeight,double w,double h,double roomWidth,double playerX){
 double sc=std::max(.95,std::min(1.5,rendererHeight/185)),vw=w/sc,vh=h/sc;
 return {sc,vw,roundJS(roomWidth<vw-22?(roomWidth-vw)/2:std::max(-10.,std::min(roomWidth-vw+10,playerX-vw*.47))),roundJS(std::min(vh-22,vh*.73+5))};
}
}
