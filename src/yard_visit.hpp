#pragma once
#include "catalog_json.hpp"
// yard_visit.js1.6.11 ordinary station mechanical visit, not an App scene or disk codec.
// Definitions are generated and owned by value. Fortresses deliberately have no constructor.
namespace vy::yard {
using J=catalog::J;
inline double good(const J&v,double lo,double hi,double fallback){return v.type==J::Number&&std::isfinite(v.number)?std::clamp(v.number,lo,hi):fallback;}
inline double ease(double v){v=std::clamp(v,0.,1.);return v*v*(3-2*v);}
inline double duration(const std::string&s){return s=="capture"?3.4:s=="exit"||s=="board"?1.55:s=="release"?2.8:0;}
struct Service {std::string target,panel,use;};
inline Service service(const catalog::Station&d,const std::string&node){
 auto p=catalog::service(d,node);
 if(p=="shop")return {"drum",p,"shopUse"};
 if(p=="workbench")return {"bench",p,"benchUse"};
 if(p=="shipyard")return {"coreCradle",p,"coreDesk"};
 if(p=="armory")return {"magazine",p,"acCounter"};
 return p=="mineralMill"?Service{"millHopper",p,"millUse"}:Service{};
}
struct Eva {double maxHealth=100,maxShield=100,maxJet=100,walkFactor=1,flightFactor=1,x=0,y=0,walk=0,phase=0,health=100,shield=100,jetFuel=100,shieldRechargeDelay=0;int facing=1;};
struct Near {std::string to,id;double x=0;std::optional<int> arrive;};
struct Action {std::string key,label,to;};
class Visit {
 catalog::Station def_;
 bool roomExists(const std::string&s)const{for(auto&n:def_.nodes)if(n.id==s)return true;return false;}
 void see(const std::string&s){if(std::find(seen.begin(),seen.end(),s)==seen.end())seen.push_back(s);}
 static int rank(const J&v){return v.type==J::Number&&std::isfinite(v.number)&&std::floor(v.number)==v.number?int(std::clamp(v.number,0.,3.)):0;}
public:
 std::string stage="hold",node="D0";
 double timer=0,clock=0,doorFlash=0,saleTime=0,millTime=0,fuel=100;
 Eva eva;
 std::vector<std::string>seen;
 explicit Visit(uint32_t systemSeed,const J&crew={},const J&visited={},const J&levels={}):def_(catalog::makeYard(systemSeed)){
  if(visited.type==J::Array)for(auto&v:visited.values)if(v.type==J::String&&roomExists(web::narrow(v.string)))see(web::narrow(v.string));
  fuel=good(crew.get(u"fuel"),0,100,100);eva.x=doorFoot();
  eva.maxHealth=100+20*rank(levels.get(u"health"));eva.maxShield=100+20*rank(levels.get(u"shield"));eva.maxJet=100+20*rank(levels.get(u"tank"));
  eva.walkFactor=(100+10*rank(levels.get(u"walk")))/100.;eva.flightFactor=(100+10*rank(levels.get(u"flight")))/100.;
  eva.health=good(crew.get(u"health"),0,eva.maxHealth,eva.maxHealth);eva.shield=good(crew.get(u"shield"),0,eva.maxShield,eva.maxShield);eva.jetFuel=good(crew.get(u"jetFuel"),0,eva.maxJet,eva.maxJet);eva.shieldRechargeDelay=good(crew.get(u"shieldRechargeDelay"),0,99,0);
 }
 const catalog::Station&def()const{return def_;}
 const catalog::Node&cell()const{return def_.node(node);}
 bool walk()const{return stage=="walk";}
 bool aboard()const{return stage=="hold"||stage=="capture"||stage=="berth"||stage=="release";}
 bool canNavigate()const{return stage=="hold"&&fuel>0;}
 std::string shipPhase()const{return stage=="hold"?"flight":stage=="capture"?"landing":stage=="berth"?"landed":stage=="exit"?"disembark":stage=="walk"?"outside":stage=="board"?"boarding":"ascent";}
 double doorFoot()const{return def_.shipX+(-96)*.7;}
 double progress()const{return std::clamp(timer/(duration(stage)>0?duration(stage):1),0.,1.);}
 int roomCount()const{int n=0;for(auto&id:def_.rooms)if(std::find(seen.begin(),seen.end(),id)!=seen.end())++n;return n;}
 void go(const std::string&s){stage=s;timer=0;eva.walk=0;}
 std::optional<Near> near()const{
  if(!walk())return {};
  if(node=="D0"&&std::abs(eva.x-doorFoot())<=25)return Near{"ship","",doorFoot(),{}};
  auto s=yard::service(def_,node);if(!s.target.empty())for(auto&a:cell().anchors)if(a.kind=="fixture-01"&&std::abs(a.x-eva.x)<=30)return Near{s.target,"",double(a.x),{}};
  for(auto&d:cell().doors)if(std::abs(d.x-eva.x)<=25)return Near{d.to,d.id,double(d.x),d.arrive};
  return {};
 }
 std::vector<Action> actions()const{
  if(stage=="hold")return {{"A","yardConfirm",""}};
  if(stage=="berth")return {{"B","yardExit",""},{"A","yardLaunch",""}};
  auto n=near();if(!n)return {};
  auto s=yard::service(def_,node);if(!s.target.empty()&&n->to==s.target)return s.panel=="shop"&&saleTime>0?std::vector<Action>{}:std::vector<Action>{{"B",s.use,""}};
  return {{"B",n->to=="ship"?"yardBoard":"yardEnter",n->to}};
 }
 // Native input boundary: reject invalid/zero dt and nonfinite movement before any change.
 // Valid original ticks are intentionally NOT subdivided; overshoot never traverses two stages.
 std::string step(double dt,double move,bool a,bool b){
  if(!std::isfinite(dt)||dt<=0||dt>3600||!std::isfinite(move))throw std::runtime_error("Invalid yard tick");
  auto&p=eva;clock+=dt;millTime=std::max(0.,millTime-dt);saleTime=std::max(0.,saleTime-dt);timer+=dt;doorFlash=std::max(0.,doorFlash-dt);
  if(stage=="hold"){if(a)go("capture");return "";}
  if(stage=="berth"){if(b)go("exit");else if(a)go("release");return "";}
  if(walk()){
   double origin=p.x;p.x=std::clamp(p.x+std::clamp(move,-1.,1.)*100*p.walkFactor*dt,15.,double(cell().width-15));p.y=0;double d=p.x-origin;
   if(std::abs(d)>.02)p.facing=d<0?-1:1;
   p.phase+=std::abs(d)*.28;p.walk+=(std::min(1.,std::abs(d)/(dt*85))-p.walk)*std::min(1.,dt*14);
   auto n=near();if(b&&n&&doorFlash<=0){auto s=yard::service(def_,node);if(!s.target.empty()&&n->to==s.target)return s.panel=="shop"&&saleTime>0?"":s.panel;
    if(n->to=="ship"){p.x=doorFoot();go("board");}
    else{node=n->to;see(node);p.x=*n->arrive;p.walk=0;doorFlash=.26;}
   }return "";
  }
  if(stage=="board"||stage=="exit"){
   double along=stage=="exit"?progress():1-progress(),q=ease((along-.35)/.59);
   double start=def_.shipX+(-38)*.7;p.x=start+(doorFoot()-start)*q;p.y=-24*.7+(0-(-24*.7))*q;p.facing=stage=="exit"?-1:1;p.walk=q>0&&q<1?.72:0;p.phase=q*12;
  }
  if(timer+1e-9>=duration(stage)){auto s=stage;go(s=="capture"||s=="board"?"berth":s=="exit"?"walk":"hold");if(stage=="berth"||walk())see("D0");p.x=doorFoot();p.y=0;p.facing=1;}
  return "";
 }
 J snapshot()const{
  auto j=catalog::object();auto put=[&](const char*k,J v){catalog::put(j,k,std::move(v));};
  put("schema",catalog::json(1));put("seed",catalog::json(def_.seed));put("stage",catalog::json(stage));put("node",catalog::json(node));put("x",catalog::json(eva.x));put("y",catalog::json(eva.y));put("facing",catalog::json(eva.facing));put("timer",catalog::json(timer));put("clock",catalog::json(clock));if(saleTime>0)put("saleTime",catalog::json(saleTime));put("seen",catalog::json(seen));return j;
 }
 // Original tolerant visit restore; this is NOT sufficient validation for a future disk save.
 bool restore(const J&r){
  auto&s=r.get(u"seed"),&v=r.get(u"schema");if(s.type!=J::Number||s.number!=def_.seed||v.type!=J::Number||v.number!=1)return false;
  const auto&st=r.get(u"stage");auto stageIn=st.type==J::String?web::narrow(st.string):"";bool found=false;for(auto*k:{"hold","capture","berth","exit","walk","board","release"})if(stageIn==k)found=true;go(found?stageIn:"hold");
  const auto&n=r.get(u"node");auto nodeIn=n.type==J::String?web::narrow(n.string):"";node=walk()&&roomExists(nodeIn)?nodeIn:"D0";
  eva.x=good(r.get(u"x"),15,cell().width-15,doorFoot());eva.y=walk()?0:good(r.get(u"y"),-24,0,0);eva.facing=r.get(u"facing").type==J::Number&&r.get(u"facing").number==-1?-1:1;
  timer=good(r.get(u"timer"),0,duration(stage)>0?duration(stage):1e9,0);saleTime=node=="A-01"?good(r.get(u"saleTime"),0,2.1,0):0;clock=good(r.get(u"clock"),0,1e10,0);
  auto&rows=r.get(u"seen");if(rows.type==J::Array)for(auto&x:rows.values)if(x.type==J::String&&roomExists(web::narrow(x.string)))see(web::narrow(x.string));if(walk())see(node);return true;
 }
 J pose()const{
  bool dock=stage=="berth"||stage=="walk"||stage=="board"||stage=="exit";double f=progress(),open=walk()?1:stage=="exit"?ease(f/.4):stage=="board"?ease((1-f)/.4):0;
  auto j=catalog::object();auto p=[&](const char*k,double v){catalog::put(j,k,catalog::json(v));};p("time",clock);p("gear",dock?1:stage=="capture"?ease((f-.48)/.4):stage=="release"?1-ease(f/.4):0);p("pilot",aboard()?1:0);p("hatch",open);p("ramp",open);p("compression",dock?.45:0);p("engine",dock?0:.32);p("altitude",dock?0:65);p("scale",.7);return j;
 }
};
} // namespace vy::yard
