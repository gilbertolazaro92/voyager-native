#include "../src/state.hpp"
#include "../src/catalog_console.hpp"
#include <iostream>
#include <set>
using namespace vy;
int main(){try{
 size_t checks=0;auto ck=[&](bool b,const char*m){++checks;if(!b)throw std::runtime_error(m);};
 auto bad=[&](auto f){bool caught=false;try{f();}catch(const std::exception&){caught=true;}ck(caught,"invalid origin accepted");};
 std::set<std::string>types;std::set<int>widths;
 for(uint32_t i=0;i<512;++i){uint32_t seed=i<256?i:i*0x9e3779b9u;
  auto s=catalog::makeSystem(seed);auto o=catalog::startOrigin(seed);auto b=catalog::originBody(o);auto p=catalog::originPlanet(o);auto id=identify(p);
  ck(o.systemSeed==seed&&o.body==s.start,"exact generator start");ck(b.danger==0&&!b.fortress.value_or(false),"start safe");
  ck(p.name==b.name&&p.world.seed==b.seed&&p.options.type==b.type,"name seed type");ck(p.world.cols==b.width&&p.options.baseWidth==b.width,"catalogue width without implicit horizons");types.insert(b.type);widths.insert(b.width);
  catalog::validateOrigin(o,id);auto regen=regenerate(id);ck(regen.world.original==p.world.original,"base regeneration");
  std::ostringstream out;catalog::writeOrigin(out,o,id);std::istringstream in(out.str());ck(catalog::readOrigin(in,id)==o,"origin codec exact");
  auto corrupt=id;corrupt.options.seed^=1;bad([&]{catalog::validateOrigin(o,corrupt);});corrupt=id;corrupt.options.width++;bad([&]{catalog::validateOrigin(o,corrupt);});corrupt=id;corrupt.options.baseWidth++;bad([&]{catalog::validateOrigin(o,corrupt);});corrupt=id;corrupt.options.air++;bad([&]{catalog::validateOrigin(o,corrupt);});
  auto wrong=o;wrong.body="no";bad([&]{catalog::originBody(wrong);});
  for(const auto &v:s.bodies)if(v.id!=s.start){wrong.body=v.id;bad([&]{catalog::originBody(wrong);});}
  for(auto raw:{"CATALOG25 2 0 P0","CATALOG25 1 -1 P0","CATALOG25 1 4294967296 P0","BAD 1 0 P0"})bad([&]{std::istringstream q(raw);catalog::readOrigin(q,id);});
  survey::Console c;c.show(p.world.seed,o);ck(c.origin&&*c.origin==o&&c.seed==seed&&c.body()->id==o.body,"actual system and here selected");auto base=web::stringify(catalog::json(*c.system));c.move(1);auto selected=c.selected;c.close();c.show(2,o);ck(c.selected==selected,"reopen keeps user selection");ck(web::stringify(catalog::json(*c.system))==base,"browse cannot alter catalogue");
  std::vector<std::string>labels;c.draw(true,[](auto...){},[&](std::string text,auto...){labels.push_back(text);},[](auto...){});bool here=false;for(auto&t:labels)here|=t.find("AQUI: "+o.body)!=std::string::npos;ck(here,"truthful linked label");
  c.show(seed);ck(!c.origin,"explicit local never inferred");c.reset();ck(!c.origin&&!c.system,"reset owns no stale origin");
 }
 ck(types.size()>=3&&widths.size()>=2,"varied catalogue recipes");
 auto root=std::filesystem::temp_directory_path()/("catalog60-config-"+std::to_string(getpid()));std::filesystem::create_directories(root);Config c;c.seed=4294967295u;c.catalogStart=true;c.planetType="frozen";c.planetExtra=320;saveConfig(c,root/"settings");auto loaded=loadConfig(root/"settings");ck(loaded.catalogStart&&loaded.seed==c.seed&&loaded.planetExtra==320&&loaded.planetType=="frozen","configuration roundtrip keeps unused local recipe");atomicWrite(root/"settings","catalogStart 9\ncatalogStart true\ncatalogStart 1 extra\n");ck(!loadConfig(root/"settings").catalogStart,"strict invalid config fallback");std::filesystem::remove_all(root);
 std::cout<<"ORIGIN60_CPU_PASS seeds=512 checks="<<checks<<" types="<<types.size()<<" widths="<<widths.size()<<'\n';
}catch(const std::exception&e){std::cerr<<"ORIGIN60_CPU_FAIL "<<e.what()<<'\n';return 1;}}
