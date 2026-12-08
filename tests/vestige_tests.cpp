#include "../src/vestige_sites.hpp"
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
  std::string path=std::string("reference/vestiges-1.6.7/")+name+".jsonl.gz";
  gzFile file=gzopen(path.c_str(),"rb");ck(file,"missing "+path);char buf[32768];std::string line;int count=0;
  while(gzgets(file,buf,sizeof buf)){
    line+=buf;if(line.back()!='\n')continue;
    where=std::string(name)+" "+std::to_string(count);f(web::Parser{line}.parse());line.clear();++count;
  }
  int err=0;gzerror(file,&err);ck(err==Z_OK||err==Z_STREAM_END,"gzip read");ck(line.empty(),"truncated row");gzclose(file);return count;
}
static J hostsJson(const vestiges::Hosts &h){auto j=object();for(const auto &p:h)put(j,p.first.c_str(),json(p.second));return j;}
static vestiges::Hosts hosts(const J &j){vestiges::Hosts h;for(size_t i=0;i<j.keys.size();++i)h[web::narrow(j.keys[i])]=text(j.values[i]);return h;}
static J siteJson(const vestiges::Site &s){
  auto j=object();put(j,"x",json(s.x));put(j,"y",json(s.y));auto feet=array();for(double f:s.feet)feet.values.push_back(json(f));put(j,"feet",feet);put(j,"doorX",json(s.doorX));put(j,"door",json(s.door));
  if(s.clueX)put(j,"clueX",json(*s.clueX));
  if(s.clueY)put(j,"clueY",json(*s.clueY));
  if(s.shaftY)put(j,"shaftY",json(*s.shaftY));
  auto cut=array();for(auto c:s.cut){auto a=array();a.values={json(c[0]),json(c[1])};cut.values.push_back(a);}put(j,"cut",cut);put(j,"tx",json(s.tx));put(j,"ty",json(s.ty));put(j,"kind",json(s.kind));put(j,"id",json(s.id));put(j,"stored",s.stored);return j;
}
static J sitesJson(const std::vector<vestiges::Site> &s){auto j=array();for(const auto &v:s)j.values.push_back(siteJson(v));return j;}
int main(){try{
  long hostProbes=0,fallbacks=0,siteCount=0,cutCount=0,savedCases=0,emptySaved=0,queries=0,expandedHostProbes=0;
  int systems=rows("systems",[&](const J&r){auto atlas=galaxy::makeGalaxy(uint32_t(num(r.get(u"seed"))));auto st=atlas.find(text(r.get(u"starId")));ck(st,"star exists");auto sys=galaxy::chartedSystem(*st,text(r.get(u"kind")));
    auto preferred=vestiges::sponsors(sys);same(hostsJson(preferred),r.get(u"preferred"));
    for(size_t i:std::set<size_t>{0,sys.catalogue.bodies.size()-1,sys.catalogue.bodies.size()/2}){
      auto id=sys.catalogue.bodies[i].id;auto live=field::prepare(sys,id);auto before=live.planet.world.tiles;auto cat=web::stringify(horizons::json(sys));
      auto chosen=vestiges::homeHosts(sys,id,live);same(hostsJson(chosen),r.get(u"hosts"));ck(live.planet.world.tiles==before,"host probe leaves live terrain intact");ck(web::stringify(horizons::json(sys))==cat,"host probe leaves catalogue intact");
      ++hostProbes;expandedHostProbes+=sys.at(i).body.width>horizons::base(sys.at(i));
    }
    auto expected=hosts(r.get(u"hosts"));for(const auto &p:preferred)fallbacks+=!expected.count(p.first)||expected.at(p.first)!=p.second;
  });
  std::optional<horizons::System> cachedSys;std::optional<field::Prepared> cached;std::string key;
  int cases=rows("sites",[&](const J &r){
    auto seed=uint32_t(num(r.get(u"seed")));auto starId=text(r.get(u"starId")),kind=text(r.get(u"kind")),id=text(r.get(u"id"));auto next=std::to_string(seed)+"/"+starId+"/"+kind+"/"+id;
    if(next!=key){auto atlas=galaxy::makeGalaxy(seed);cachedSys=galaxy::chartedSystem(*atlas.find(starId),kind);cached=field::prepare(*cachedSys,id);key=next;}
    auto live=*cached;auto before=live.planet.world.tiles;auto cat=web::stringify(horizons::json(*cachedSys));auto input=web::stringify(r);vestiges::Context c{*cachedSys,id,live};auto home=hosts(r.get(u"home"));
    auto candidates=vestiges::candidateKinds(c.system.body(id).body,home);same(json(candidates),r.get(u"candidates"));
    if(r.get(u"can").type==J::Array){same(json(vestiges::canHost(c,"lab",home)),r.get(u"can").values[0]);same(json(vestiges::canHost(c,"dome",home)),r.get(u"can").values[1]);ck(live.planet.world.tiles==before,"canHost is read-only");}
    auto list=vestiges::placeVestiges(c,r.get(u"old"),r.get(u"legacy"),home);same(sitesJson(list),r.get(u"list"));
    auto edits=array();for(size_t i=0;i<before.size();++i)if(before[i]!=live.planet.world.tiles[i]){auto e=array();e.values={json(int(i)),json(int(before[i])),json(int(live.planet.world.tiles[i]))};edits.values.push_back(e);ck(live.planet.world.tiles[i]==0,"only explicit cavity air cuts");++cutCount;}same(edits,r.get(u"edits"));
    std::set<int> tx;std::set<std::string> ids;for(const auto &q:list){ck(tx.insert(q.tx).second&&ids.insert(q.id).second,"unique footprint/id");ck(q.cut.size()<=6,"bounded cavity cutting");++siteCount;}
    for(const auto &p:r.get(u"probes").values){auto q=vestiges::ruinNear(live.planet.world,list,num(p.get(u"x")),num(p.get(u"y")),true,false,true);same(q?json(q->id):J{},p.get(u"ruin"));same(json(vestiges::cableNear(live.planet.world,list,num(p.get(u"x")),num(p.get(u"y")),true)),p.get(u"cable"));++queries;}
    for(const auto &p:r.get(u"reserved").values){same(json(vestiges::reservedSurface(live.planet.world,list,num(p.get(u"x")),num(p.get(u"pad")))),p.get(u"result"));++queries;}
    for(const auto &p:r.get(u"fixed").values){same(json(vestiges::fixedFoot(live.planet.world,list,int(num(p.get(u"tx"))),int(num(p.get(u"ty"))))),p.get(u"result"));++queries;}
    int mode=int(num(r.get(u"mode")));savedCases+=mode==1||mode==2||mode==6||mode==7||mode==9;
    if(mode==2){ck(list.empty(),"saved absence overrides new site policy");++emptySaved;}if(mode==8)ck(list.empty(),"all historically edited columns excluded");
    ck(live.planet.world.surface==cached->planet.world.surface&&live.planet.heights==cached->planet.heights,"cavity cuts do not rewrite surface geometry");ck(cached->planet.world.tiles==before,"copied scene independent");ck(web::stringify(r)==input&&web::stringify(horizons::json(*cachedSys))==cat,"old/legacy/catalogue immutable");
  });
  int syntheticFallbacks=rows("fallbacks",[&](const J &r){
    auto atlas=galaxy::makeGalaxy(uint32_t(num(r.get(u"seed"))));auto sys=galaxy::chartedSystem(*atlas.find("G00"));auto id=text(r.get(u"id"));auto live=field::prepare(sys,id);live.planet.trees.clear();
    for(int tx=0;tx<live.planet.world.cols;++tx){generation::Tree t;t.x=(tx+.5)*TILE;t.kind="blocked";live.planet.trees.push_back(t);}
    auto before=live.planet.world.tiles;auto preferred=vestiges::sponsors(sys);same(hostsJson(preferred),r.get(u"preferred"));auto chosen=vestiges::homeHosts(sys,id,live);same(hostsJson(chosen),r.get(u"hosts"));
    ck(chosen.at(text(r.get(u"family")))!=id,"blocked preferred live body replaced");ck(live.planet.world.tiles==before,"fallback does not mutate live terrain");
  });
  where="boundary/domain checks";auto atlas=galaxy::makeGalaxy(4);auto sys=galaxy::chartedSystem(*atlas.find("G00"));auto id=sys.catalogue.bodies.front().id;auto live=field::prepare(sys,id);vestiges::Context c{sys,id,live};
  auto list=vestiges::placeVestiges(c);const auto &w=live.planet.world;
  ck(!vestiges::ruinNear(w,list,0,0,false,false,true)&&!vestiges::ruinNear(w,list,0,0,true,true,true)&&!vestiges::ruinNear(w,list,0,0,true,false,false),"interaction gates");ck(!vestiges::cableNear(w,list,0,0,false),"cable requires free ship");
  ck(vestiges::reservedSurface(w,{},0,0,true)&&vestiges::fixedFoot(w,{},0,0,true),"explicit beacon contribution preserved");
  catalog::Celestial station;station.kind="estacion";ck(vestiges::candidateKinds(station).empty(),"no station vestiges");
  bool reject=false;try{vestiges::kindOf("bad");}catch(const std::exception&){reject=true;}ck(reject,"unknown family rejected");
  auto old=object();put(old,"excavado",json("-1x2, +3x4, 1e99x9, wrong, "));auto edited=vestiges::oldColumns(256,old,{});ck(edited==std::set<int>({255,3,1}),"radix10 prefix/negative wrap");
  reject=false;try{vestiges::oldColumns(0,{},{});}catch(const std::exception&){reject=true;}ck(reject,"invalid column width rejected");
  ck(systems==32&&cases>3000&&siteCount>0&&cutCount>0&&expandedHostProbes>0,"full corpus including actual cuts and expanded host probes");
  std::cout<<"VESTIGES51_PASS systems="<<systems<<" hostProbes="<<hostProbes<<" expandedHostProbes="<<expandedHostProbes<<" hostFallbacks="<<fallbacks<<" syntheticFallbacks="<<syntheticFallbacks<<" cases="<<cases<<" sites="<<siteCount<<" cuts="<<cutCount<<" savedCases="<<savedCases<<" emptySaved="<<emptySaved<<" queries="<<queries<<" checks="<<checks<<" maxError="<<maxError<<'\n';
 }catch(const std::exception&e){std::cerr<<"VESTIGES51_FAIL "<<where<<": "<<e.what()<<'\n';return 1;}}
