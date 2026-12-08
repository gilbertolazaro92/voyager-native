#include "../src/catalog_console.hpp"
#include <iostream>
using namespace vy;
static long checks=0;
static void ck(bool ok,const char *s){++checks;if(!ok)throw std::runtime_error(s);}
int main(){try{
 for(uint32_t seed=0;seed<1024;++seed){
  survey::Console c;ck(!c.command(0)&&c.controls().empty()&&!c.hit(0,0),"closed console inert");c.show(seed);
  auto raw=web::stringify(catalog::json(*c.system));auto expected=catalog::makeSystem(seed);ck(raw==web::stringify(catalog::json(expected)),"actual catalogue, no substituted body");
  ck(c.ids==catalog::visitables(expected),"original order");
  for(size_t i=0;i<c.ids.size();++i){c.select(i);ck(c.selected==i&&c.room==0,"selection resets room");
   auto b=c.body();bool yard=c.system->yard&&c.ids[i]==c.system->yard->id;
   ck(bool(c.station)==(yard||(b&&b->fortress.value_or(false))),"station eligibility");
   if(c.station){auto plan=yard?*expected.yard:catalog::makeFortress(b->seed,b->id,b->name,seed);ck(web::stringify(catalog::json(*c.station))==web::stringify(catalog::json(plan)),"exact original plan generator");}
   auto list=c.controls();bool visible=false;for(auto q:list){ck(c.hit(q.box.x+.1,q.box.y+.1)==q.command,"displayed rectangle owns its click");if(q.command==int(100+i))visible=true;}
   ck(visible,"selected row always visible, including large catalogues");
   c.command(3);ck(c.plan==bool(c.station),"plan only when available");
   if(c.station){for(size_t r=0;r<c.station->nodes.size()*2;++r){c.command(5);ck(c.room<c.station->nodes.size(),"room wraps");}c.command(4);ck(c.room<c.station->nodes.size(),"reverse room wraps");for(size_t r=0;r<c.station->nodes.size();++r){c.room=r;const auto expected=c.station->nodes[r].doors;for(size_t d=0;d<expected.size();++d){c.room=r;ck(c.command(int(1000+d)),"door command accepted");ck(c.station->nodes[c.room].id==expected[d].to,"door follows true topology");}}}
   long rects=0,texts=0,lines=0;c.draw(seed%2,[&](double x,double y,double w,double h,const char *col){ck(std::isfinite(x+y+w+h)&&w>=0&&h>=0&&catalog::colorHex(col),"finite rectangle/color");++rects;},[&](const std::string&t,int x,int y,const char *col){ck(!t.empty()&&x>=0&&x<480&&y>=0&&y<270&&catalog::colorHex(col),"bounded text/color");++texts;},[&](double ax,double ay,double bx,double by,const char *col){ck(std::isfinite(ax+ay+bx+by)&&catalog::colorHex(col),"finite line");++lines;});ck(rects>0&&texts>0,"actual UI rendered");c.command(6);ck(!c.plan,"back to map");
  }
  c.move(1);auto prev=c.selected;c.move(-1);c.move(1);ck(c.selected==prev,"selection reversible");
  auto held=c.selected;c.close();ck(!c.command(1)&&c.selected==held,"closed UI cannot act");c.show(seed);ck(c.selected==held,"reopen keeps transient selection");ck(!c.hit(NAN,2)&&!c.hit(2,INFINITY)&&!c.hit(-1,-1),"bad pointers inert");
  ck(web::stringify(catalog::json(*c.system))==raw,"console never mutates catalogue");c.show(seed+1);ck(c.seed==seed+1&&c.selected==0&&!c.plan,"new seed invalidates selection and cache");c.reset();ck(!c.system&&!c.open&&c.ids.empty(),"install clears console");
 }
 std::cout<<"CONSOLE59_CPU_PASS seeds=1024 checks="<<checks<<'\n';
}catch(const std::exception&e){std::cerr<<"CONSOLE59_CPU_FAIL "<<e.what()<<'\n';return 1;}}
