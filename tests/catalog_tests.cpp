#include "../src/catalog_json.hpp"
#include "../src/meadow_watch.hpp"
#include <iostream>
#include <sstream>
#include <functional>
#include <zlib.h>
using namespace vy;
using namespace vy::catalog;
static long checks=0;static double maxError=0;static std::string where;
static void ck(bool b,const std::string &s){++checks;if(!b)throw std::runtime_error(where+": "+s);}
static std::string text(const J &v){ck(v.type==J::String,"expected string");return web::narrow(v.string);}
static double num(const J &v){ck(v.type==J::Number,"expected number");return v.number;}
static void same(const J &a,const J &b,const std::string &path=""){
  ck(a.type==b.type,path+" type");
  if(a.type==J::Object){ck(a.keys.size()==b.keys.size(),path+" key count");for(size_t i=0;i<b.keys.size();++i){ck(a.has(b.keys[i]),path+" missing "+web::narrow(b.keys[i]));same(a.get(b.keys[i]),b.values[i],path+"/"+web::narrow(b.keys[i]));}}
  else if(a.type==J::Array){ck(a.values.size()==b.values.size(),path+" array length");for(size_t i=0;i<b.values.size();++i)same(a.values[i],b.values[i],path+"/"+std::to_string(i));}
  else if(a.type==J::String)ck(a.string==b.string,path+" text: "+web::narrow(a.string)+" != "+web::narrow(b.string));
  else if(a.type==J::Bool)ck(a.boolean==b.boolean,path+" bool");
  else if(a.type==J::Number){double d=std::abs(a.number-b.number);maxError=std::max(maxError,d);ck(std::isfinite(d)&&d<2e-8,path+" number "+std::to_string(a.number)+" != "+std::to_string(b.number));if(std::floor(b.number)==b.number)ck(a.number==b.number,path+" integer");}
}
static int rows(const char *name,const std::function<void(const J &)> &f){
  std::string path=std::string("reference/catalog-1.6.7/")+name+".jsonl.gz";
  gzFile file=gzopen(path.c_str(),"rb");ck(file,"missing "+path);char buf[32768];std::string line;int count=0;
  while(gzgets(file,buf,sizeof buf)){
    line+=buf;if(line.back()!='\n')continue;
    where=std::string(name)+" "+std::to_string(count);f(web::Parser{line}.parse());line.clear();++count;
  }
  int err=0;gzerror(file,&err);ck(err==Z_OK||err==Z_STREAM_END,"gzip read");ck(line.empty(),"truncated row");gzclose(file);return count;
}
static void graph(const Station &s){
  std::set<std::string> ids,anchors;
  ck(s.nodes.size()==s.rooms.size()+4,"node count");
  for(const auto &n:s.nodes){ck(ids.insert(n.id).second,"unique nodes");
    for(const auto &d:n.doors){auto &to=s.node(d.to);ck(d.x>=0&&d.x<n.width&&d.arrive>=0&&d.arrive<to.width,"door limits");bool reverse=false;for(const auto &r:to.doors)if(r.to==n.id&&r.x==d.arrive&&r.arrive==d.x)reverse=true;ck(reverse,"bidirectional doors");}
    for(const auto &a:n.anchors)ck(a.room==n.id&&a.floor==0&&a.x>=0&&a.x<n.width&&anchors.insert(a.id).second,"anchor identity/limits");
  }
  std::set<std::string> reached{"D0"};bool changed=true;while(changed){auto before=reached.size();for(const auto &n:s.nodes)if(reached.count(n.id))for(const auto &d:n.doors)reached.insert(d.to);changed=reached.size()!=before;}ck(reached.size()==ids.size(),"connected graph");
  for(const auto &id:s.rooms)ck(s.node(id).type=="room","room references");
  ck(s.node(recyclerRoom(s)).type=="room"&&service(s,"M-01")=="shipyard"&&service(s,"M-02")=="armory","service anchors");
}
static std::optional<Profile> fromProfile(const J &v){
  if(v.type==J::Null)return {};
  return Profile{text(v.get(u"name")),text(v.get(u"color")),num(v.get(u"inner")),num(v.get(u"outer")),v.get(u"port").boolean};
}
static std::optional<Profile> modeProfile(int mode){
  if(mode==0)return {};
  if(mode==7)return Profile{"NARROW","#abc123",.499,.501,false};
  return profile(mode==1||mode==4?"K":mode==2||mode==5?"G":"A",mode>=4);
}
int main(){try{
  long bodies=0,stations=0,fallbacks=0,watchCount=0,tiles=0;int surfaces=0;
  int systems=rows("systems",[&](const J &r){
    auto seed=uint32_t(num(r.get(u"seed")));auto s=makeSystem(seed,text(r.get(u"initial")),fromProfile(r.get(u"profile")));
    same(json(s),r.get(u"system"));same(json(visitables(s)),r.get(u"visitables"));
    for(const auto &pair:r.get(u"resolve").values){auto loc=resolve(s,text(pair.values[0]));same(json(loc.station?s.yard->id:s.bodies[loc.index].id),pair.values[1]);}
    ck(s.find(s.start)&&s.find(s.start)->danger==0&&!s.find(s.start)->fortress.value_or(false),"start policy");
    ck(!s.fortresses.empty()&&s.fortresses.size()<=2,"guaranteed forts");
    auto copy=s;ck(web::stringify(json(copy))==web::stringify(json(s)),"copy owns data, no stale pointers");
    for(const auto &b:s.bodies){++bodies;ck(b.width>=128&&b.width<=704,"body width");if(b.kind=="luna"){ck(b.parent&&s.find(*b.parent)&&b.danger==0&&!b.rings&&!b.fortress,"moon policy");if(b.ang==.67&&b.speed==1.1)++fallbacks;}}
    if(s.yard){++stations;graph(*s.yard);}
  });
  int projections=rows("maps",[&](const J &r){
    auto s=makeSystem(uint32_t(num(r.get(u"seed"))),"normal",modeProfile(int(num(r.get(u"mode")))));
    auto l=layout(s,int(num(r.get(u"w"))),int(num(r.get(u"h"))));same(json(l),r.get(u"layout"));double t=num(r.get(u"t"));
    for(const auto &p:r.get(u"positions").values){auto actual=json(position(s,resolve(s,text(p.get(u"id"))),t,l));auto expected=p;expected.keys.erase(expected.keys.begin());expected.values.erase(expected.values.begin());same(actual,expected);}
  });
  int forts=rows("forts",[&](const J &r){
    auto s=makeFortress(uint32_t(num(r.get(u"bodySeed"))),text(r.get(u"bodyId")),text(r.get(u"bodyName")),uint32_t(num(r.get(u"systemSeed"))));same(json(s),r.get(u"station"));graph(s);same(json(recyclerRoom(s)),r.get(u"recycler"));
    for(const auto &a:r.get(u"services").values)same(json(service(s,text(a.values[0]))),a.values[1]);
  });
  surfaces=rows("surfaces",[&](const J &r){
    auto s=makeSystem(uint32_t(num(r.get(u"systemSeed"))));auto id=text(r.get(u"bodyId"));auto before=web::stringify(json(s));auto b=s.find(id);ck(b,"real body");
    auto p=makeSurface(s,id);same(json(p.name),r.get(u"name"));same(json(p.options.width),r.get(u"width"));same(json(p.options.seed),r.get(u"seed"));same(json(p.options.type),r.get(u"type"));same(json(p.world.spawnX),r.get(u"spawnX"));same(json(p.world.spawnY),r.get(u"spawnY"));same(json(p.sea),r.get(u"sea"));
    auto hex=text(r.get(u"tilesHex"));ck(hex.size()==p.world.tiles.size()*2,"tile length");auto digit=[](char c){return c<='9'?c-'0':c-'a'+10;};
    for(size_t i=0;i<p.world.tiles.size();++i){ck(p.world.tiles[i]==digit(hex[2*i])*16+digit(hex[2*i+1]),"original terrain tile");++tiles;}
    for(int x=0;x<p.world.cols;++x){same(json(p.world.surface[x]),r.get(u"surface").values[x]);same(json(p.heights[x]),r.get(u"heights").values[x]);same(json(generation::biomeNames[p.biomes[x]]),r.get(u"biomes").values[x]);}
    auto q=watch::plan(*b,p);const auto &expected=r.get(u"watch");ck(bool(q)==(expected.type!=J::Null),"real-catalog watch eligibility/terrain");
    if(q){++watchCount;same(json(q->id),expected.get(u"id"));same(json(q->wheel?"wheel":"drone"),expected.get(u"kind"));same(json(q->base),expected.get(u"base"));same(json(q->floor),expected.get(u"floor"));same(json(q->phase),expected.get(u"phase"));same(json(q->siteTx),expected.get(u"siteTx"));}
    ck(web::stringify(json(s))==before,"surface factory cannot mutate catalogue");
  });
  where="invalid API/CLI";int rejected=0;
  auto bad=[&](const std::function<void()> &f){try{f();}catch(const std::exception &){++rejected;return;}throw std::runtime_error("Invalid input accepted");};
  for(const auto &args:std::vector<std::vector<std::string>>{{"--catalog-seed"},{"--catalog-seed","-1"},{"--catalog-seed","4294967296"},{"--catalog-profile","K"},{"--catalog-seed","1","--game"},{"--catalog-seed","1","--catalog-seed","2"},{"--catalog-seed","1","--catalog-profile","Q"},{"--catalog-seed","1","--catalog-port"}})bad([&]{query(args);});
  bad([&]{makeSystem(1,"invalid");});bad([&]{makeSystem(1,"normal",Profile{"x","red",.4,.6,false});});bad([&]{makeSystem(1,"normal",Profile{"x","#ffffff",.6,.4,false});});
  auto s=makeSystem(1);bad([&]{makeSurface(s,"S0");});bad([&]{layout(s,0,270);});bad([&]{position(s,{false,999},0,layout(s,480,270));});bad([&]{position(s,{},std::numeric_limits<double>::infinity(),layout(s,480,270));});
  ck(rejected==15,"invalid coverage");
  ck(systems==4096&&bodies==37888&&stations==2048&&fallbacks==40&&projections==7800&&forts==634&&surfaces>100&&watchCount>0,"complete oracle coverage");
  std::cout<<"CATALOG48_PASS systems="<<systems<<" bodies="<<bodies<<" yards="<<stations<<" fallback="<<fallbacks<<" fortressPlans="<<forts<<" maps="<<projections<<" surfaces="<<surfaces<<" tiles="<<tiles<<" realWatch="<<watchCount<<" checks="<<checks<<" maxError="<<maxError<<'\n';
 }catch(const std::exception &e){std::cerr<<"CATALOG48_FAIL "<<e.what()<<'\n';return 1;}}
