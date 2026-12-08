#include "../src/galaxy.hpp"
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
  std::string path=std::string("reference/galaxy-1.6.7/")+name+".jsonl.gz";
  gzFile file=gzopen(path.c_str(),"rb");ck(file,"missing "+path);char buf[32768];std::string line;int count=0;
  while(gzgets(file,buf,sizeof buf)){
    line+=buf;if(line.back()!='\n')continue;
    where=std::string(name)+" "+std::to_string(count);f(web::Parser{line}.parse());line.clear();++count;
  }
  int err=0;gzerror(file,&err);ck(err==Z_OK||err==Z_STREAM_END,"gzip read");ck(line.empty(),"truncated row");gzclose(file);return count;
}
static galaxy::Star star(const J &v){
  return {text(v.get(u"id")),text(v.get(u"name")),int(num(v.get(u"i"))),int(num(v.get(u"sector"))),int(num(v.get(u"x"))),int(num(v.get(u"y"))),int(num(v.get(u"spec"))),uint32_t(num(v.get(u"seed"))),v.get(u"port").boolean};
}
static J describe(const horizons::System &s){
  auto a=array();for(size_t i=0;i<s.catalogue.bodies.size();++i){auto b=s.at(i);auto o=object();
    put(o,"id",json(b.body.id));put(o,"baseWidth",json(b.baseWidth));put(o,"width",json(b.body.width));put(o,"proposed",json(horizons::proposedWidth(s.catalogue.seed,b)));put(o,"stamp",horizons::surfaceStamp(b));put(o,"added",json(horizons::addedSpan(b)));put(o,"field",json(horizons::fieldBudget(b)));put(o,"vestige",json(horizons::vestigeBudget(b)));
    auto q=array();for(double n:{0.,1.,2.,7.,19.,31.5,-3.})q.values.push_back(json(horizons::scaledQuota(n,b)));put(o,"quotas",q);a.values.push_back(o);
  }return a;
}
int main(){try{
  long stars=0,pairs=0,expanded=0,locks=0,tiles=0;
  int atlases=rows("atlas",[&](const J &r){
    auto seed=uint32_t(num(r.get(u"seed")));const auto &count=r.get(u"count");
    auto a=galaxy::makeGalaxy(seed,count.type==J::Number?count.number:std::numeric_limits<double>::quiet_NaN());same(galaxy::json(a),r.get(u"atlas"));
    ck(a.find("G00")&&a.stars.size()>=32&&a.stars.size()<=96,"bounded home atlas");ck(!a.find("constructor")&&!a.find("__proto__")&&!a.find("G99"),"no inherited/unknown ids");
    auto prefix=galaxy::makeGalaxy(seed,12);for(size_t i=0;i<a.stars.size();++i)same(galaxy::json(a.stars[i]),galaxy::json(prefix.stars[i]));
    int ports=0;for(size_t i=0;i<a.stars.size();++i){const auto &s=a.stars[i];ports+=s.port;int perSector=0;for(const auto &t:a.stars)if(t.sector==s.sector)perSector+=t.port;ck(perSector==1,"one port per sector");
      same(json(galaxy::bearing(a,s)),r.get(u"bearings").values[i]);
      for(size_t j=0;j<a.stars.size();++j){auto c=galaxy::fare(&s,&a.stars[j]);same(c?json(*c):J{},r.get(u"costs").values[i].values[j]);ck(c==galaxy::fare(&a.stars[j],&s),"symmetric fare");++pairs;}
    }ck(ports==int(a.stars.size()/8),"port count");stars+=a.stars.size();
    auto moved=std::move(a);auto copied=moved;ck(copied.find("G00")!=moved.find("G00"),"no pointers into another atlas");same(galaxy::json(copied),galaxy::json(moved));
  });
  int systems=rows("systems",[&](const J &r){auto st=star(r.get(u"star"));auto s=galaxy::systemFor(st,text(r.get(u"kind")));same(json(s),r.get(u"raw"));
    auto resolved=galaxy::chartedSystem(st,text(r.get(u"kind")));same(horizons::json(resolved),r.get(u"charted"));
    ck(s.bodies.front().width==galaxy::systemFor(st,text(r.get(u"kind"))).bodies.front().width,"raw catalogue unchanged");
  });
  int surfaces=rows("surfaces",[&](const J &r){auto st=star(r.get(u"star"));auto kind=text(r.get(u"kind"));const auto &records=r.get(u"records"),&loading=r.get(u"loading");
    auto before=web::stringify(r);auto s=galaxy::chartedSystem(st,kind,records,loading);same(describe(s),r.get(u"result"));
    auto raw=galaxy::systemFor(st,kind);std::string current;
    if(loading.truth()){auto v=loading.get(u"cuerpo");auto loc=resolve(raw,v.type==J::String?text(v):"");current=loc.station?raw.yard->id:raw.bodies[loc.index].id;}
    auto twice=horizons::resolveSurfaces(s,records,loading,current);same(describe(twice),r.get(u"again"));same(describe(twice),describe(s));
    for(size_t i=0;i<s.bases.size();++i){auto b=s.at(i);expanded+=horizons::addedSpan(b)>0;ck(b.body.width>=b.baseWidth&&b.body.width<=1024,"width bounds");if(b.body.kind=="luna")ck(b.body.width==b.baseWidth&&horizons::vestigeBudget(b)==1,"moons do not expand, get one vestige");}
    locks+=records.keys.size();ck(web::stringify(r)==before,"input records/loading not modified");
  });
  int restores=rows("restores",[&](const J &r){auto before=web::stringify(r);auto s=galaxy::restoreChart(uint32_t(num(r.get(u"seed"))),r.get(u"save"));same(galaxy::json(s),r.get(u"result"));same(galaxy::chartState(s.here,s.away,r.get(u"mark")),r.get(u"state"));
    ck(!s.away.has(web::u16(s.here)),"active state not duplicated in away");for(auto &key:s.away.keys)ck(s.atlas.find(web::narrow(key))!=nullptr,"only this atlas inactive systems");ck(web::stringify(r)==before,"save input unchanged");
    auto j=galaxy::chartState(s.here,s.away);auto wrapper=object();put(wrapper,"galaxy",j);auto roundtrip=galaxy::restoreChart(s.atlas.seed,wrapper);same(galaxy::json(roundtrip),galaxy::json(s));
  });
  int terrain=rows("terrain",[&](const J &r){auto s=galaxy::chartedSystem(star(r.get(u"star")),text(r.get(u"kind")));auto before=web::stringify(horizons::json(s));auto p=horizons::makeSurface(s,text(r.get(u"id")));
    same(json(p.name),r.get(u"name"));same(json(p.options.width),r.get(u"width"));same(json(p.options.baseWidth),r.get(u"base"));same(json(p.options.seed),r.get(u"seed"));same(json(p.options.type),r.get(u"type"));same(json(p.world.spawnX),r.get(u"spawnX"));same(json(p.world.spawnY),r.get(u"spawnY"));same(json(p.sea),r.get(u"sea"));
    auto hex=text(r.get(u"tilesHex"));ck(hex.size()==p.world.tiles.size()*2,"tile length");auto digit=[](char c){return c<='9'?c-'0':c-'a'+10;};
    for(size_t i=0;i<p.world.tiles.size();++i){ck(p.world.tiles[i]==digit(hex[2*i])*16+digit(hex[2*i+1]),"expanded original tile");++tiles;}
    for(int x=0;x<p.world.cols;++x){same(json(p.world.surface[x]),r.get(u"surface").values[x]);same(json(p.heights[x]),r.get(u"heights").values[x]);same(json(generation::biomeNames[p.biomes[x]]),r.get(u"biomes").values[x]);}
    ck(web::stringify(horizons::json(s))==before,"surface construction leaves resolved catalogue unchanged");
  });
  where="boundaries";galaxy::Star a,b;for(int d:{0,1,18,19,36,37,54,55}){b.x=d;auto c=galaxy::fare(&a,&b);ck(c==(d==0?std::optional<int>(0):d<=18?std::optional<int>(20):d<=36?std::optional<int>(40):d<=54?std::optional<int>(60):std::optional<int>{}),"inclusive fare bands");}
  ck(!galaxy::fare(nullptr,&b)&&!galaxy::fare(&a,nullptr),"missing endpoints");a.x=std::numeric_limits<int>::min();b.x=std::numeric_limits<int>::max();ck(!galaxy::fare(&a,&b),"fare avoids signed overflow");
  auto g=galaxy::makeGalaxy(4);auto home=*g.find("G00");same(json(galaxy::systemFor(home,"garden")),json(makeSystem(home.seed,"garden")));
  bool caught=false;try{galaxy::chartedSystem(home,"normal",J{});}catch(const std::exception &){caught=true;}ck(caught,"reject records from unsupported domain");
  auto s=galaxy::chartedSystem(home);caught=false;try{horizons::makeSurface(s,"S0");}catch(const std::exception &){caught=true;}ck(caught,"no station as terrain");
  auto raw=galaxy::systemFor(home);auto noBodies=raw;noBodies.bodies.clear();ck(horizons::resolveSurfaces(noBodies,object()).bases.empty(),"empty policy input");
  horizons::Surface fake;fake.body.kind="station";fake.body.width=256;ck(horizons::vestigeBudget(fake)==0,"only natural vestiges");
  ck(atlases==512&&systems==256&&surfaces==5120&&restores==1024&&terrain==24&&expanded>0,"complete corpus");
  std::cout<<"GALAXY49_PASS atlases="<<atlases<<" stars="<<stars<<" farePairs="<<pairs<<" systems="<<systems<<" horizonCases="<<surfaces<<" expandedOccurrences="<<expanded<<" locks="<<locks<<" restores="<<restores<<" terrain="<<terrain<<" tiles="<<tiles<<" checks="<<checks<<" maxError="<<maxError<<'\n';
 }catch(const std::exception &e){std::cerr<<"GALAXY49_FAIL "<<e.what()<<'\n';return 1;}}
