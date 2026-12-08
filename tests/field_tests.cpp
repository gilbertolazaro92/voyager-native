#include "../src/expedition_field.hpp"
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
  std::string path=std::string("reference/field-1.6.7/")+name+".jsonl.gz";
  gzFile file=gzopen(path.c_str(),"rb");ck(file,"missing "+path);char buf[32768];std::string line;int count=0;
  while(gzgets(file,buf,sizeof buf)){
    line+=buf;if(line.back()!='\n')continue;
    where=std::string(name)+" "+std::to_string(count);f(web::Parser{line}.parse());line.clear();++count;
  }
  int err=0;gzerror(file,&err);ck(err==Z_OK||err==Z_STREAM_END,"gzip read");ck(line.empty(),"truncated row");gzclose(file);return count;
}
#include "field_json.hpp"
int main(){try{
  long tiles=0,selene=0,posts=0,sleeping=0,fortresses=0,robots=0,watches=0,veins=0,heatVeins=0,groups=0,expanded=0,facets=0;
  int bodies=rows("fields",[&](const J &r){
    auto atlas=galaxy::makeGalaxy(uint32_t(num(r.get(u"seed"))));auto st=atlas.find(text(r.get(u"starId")));ck(st,"real star");
    auto sys=galaxy::chartedSystem(*st,text(r.get(u"kind")));auto id=text(r.get(u"id"));auto before=web::stringify(horizons::json(sys));
    auto body=sys.body(id);auto raw=horizons::makeSurface(sys,id);auto out=field::prepare(sys,id);auto &p=out.planet;auto &f=out.layout;
    same(fieldtest::json(f),r.get(u"result"));same(json(field::oreGrade(body.body)),r.get(u"grade"));same(json(field::amountOfVein(body.body)),r.get(u"amount"));same(json(field::veinQuota(sys.catalogue,body)),r.get(u"quota"));
    auto hex=text(r.get(u"tilesHex"));ck(hex.size()==p.world.tiles.size()*2,"tile size");auto digit=[](char c){return c<='9'?c-'0':c-'a'+10;};auto edits=array();
    for(size_t i=0;i<p.world.tiles.size();++i){ck(p.world.tiles[i]==digit(hex[2*i])*16+digit(hex[2*i+1]),"final original tile");if(p.world.tiles[i]!=raw.world.tiles[i]){auto e=array();e.values={json(int(i)),json(int(raw.world.tiles[i])),json(int(p.world.tiles[i]))};edits.values.push_back(e);}++tiles;}
    same(edits,r.get(u"edits"));ck(p.heights==raw.heights&&p.world.surface==raw.world.surface&&p.biomes==raw.biomes,"no terrain geometry rewrite");
    std::set<int> used;for(const auto &v:f.veins){ck(used.insert(v.tx).second,"unique iolite column");ck(p.world.at(v.tx,v.ty)==14,"iolite installed");}
    for(const auto &v:f.heatVeins){ck(used.insert(v.tx).second,"heat respects existing iolite columns");ck(p.world.at(v.tx,v.ty)==15&&v.prior>0&&v.prior<9,"heat prior/installation");}
    std::set<std::string> ids;for(const auto &a:f.robots)ck(ids.insert(a.id).second,"unique actor ids");
    if(!body.body.fortress.value_or(false)){
      auto normal=combat::createRoster(raw.world,body.body.danger,body.body.kind=="planeta"&&(body.body.type=="scorched"||body.body.type=="frozen")?f.ramp:f.doorFoot,f.post);
      ck(normal.size()+(f.watch?1:0)==f.robots.size(),"ordinary quota unchanged");
    }
    for(const auto &q:r.get(u"facets").values){auto mined=q.get(u"mined");int tx=0,ty=0,old=0;
      if(mined.type==J::Array){tx=int(num(mined.values[0]));ty=int(num(mined.values[1]));old=p.world.at(tx,ty);p.world.tiles.at(size_t(ty)*p.world.cols+tx)=0;}
      auto actual=q.get(u"type").is("iolite")?field::veinFacet(p.world,f.veins,num(q.get(u"wx")),num(q.get(u"wy"))):field::heatFacet(p.world,f.heatVeins,num(q.get(u"wx")),num(q.get(u"wy")));
      same(fieldtest::json(actual),q.get(u"result"));if(mined.type==J::Array)p.world.tiles.at(size_t(ty)*p.world.cols+tx)=uint8_t(old);++facets;
    }
    ck(web::stringify(horizons::json(sys))==before,"catalogue immutable");
    // Re-entry here means NEW fresh assembly, not a loaded visit; destroyed guards must not
    // be claimed persistent, and the existing prototype can be copied/moved independently.
    if(body.body.fortress.value_or(false)||f.site){auto again=field::prepare(sys,id);same(fieldtest::json(again.layout),fieldtest::json(f));ck(again.planet.world.tiles==p.world.tiles,"fresh regeneration deterministic");}
    selene+=bool(f.site);posts+=bool(f.post);sleeping+=f.postSleeping;fortresses+=body.body.fortress.value_or(false);robots+=f.robots.size();watches+=bool(f.watch);veins+=f.veins.size();heatVeins+=f.heatVeins.size();if(f.fauna)groups+=f.fauna->groups.size();expanded+=body.body.width>body.baseWidth;
  });
  where="domain guards";auto atlas=galaxy::makeGalaxy(4);auto sys=galaxy::chartedSystem(*atlas.find("G00"));int rejects=0;
  try{field::prepare(sys,"S0");}catch(const std::exception&){++rejects;}
  try{field::prepare(sys,"missing");}catch(const std::exception&){++rejects;}
  auto id=sys.catalogue.bodies.front().id;auto p=horizons::makeSurface(sys,id);p.options.seed^=1;
  try{field::fieldLayout(sys,id,p);}catch(const std::exception&){++rejects;}ck(rejects==3,"reject station/unknown/mismatched planet");
  ck(field::fortQuota(true,3)==15&&field::fortQuota(true,1)==5&&field::fortQuota(false,3)==3&&field::fortQuota(true,0)==0,"fort zones cap");
  catalog::Celestial station;station.kind="estacion";ck(field::oreGrade(station)=="ioNone"&&field::veinQuota(sys.catalogue,{station,0})==0,"no station deposits");
  ck(bodies>300&&selene==24&&fortresses>40&&watches>0&&heatVeins>0&&expanded>0,"real catalogue coverage");
  std::cout<<"FIELD50_PASS bodies="<<bodies<<" tiles="<<tiles<<" selene="<<selene<<" posts="<<posts<<" sleeping="<<sleeping<<" fortresses="<<fortresses<<" robots="<<robots<<" watches="<<watches<<" veins="<<veins<<" heatVeins="<<heatVeins<<" groups="<<groups<<" expanded="<<expanded<<" facets="<<facets<<" checks="<<checks<<" maxError="<<maxError<<'\n';
 }catch(const std::exception&e){std::cerr<<"FIELD50_FAIL "<<where<<": "<<e.what()<<'\n';return 1;}}
