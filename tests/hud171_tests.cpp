#include "../src/journey_panel.hpp"
#include <array>
#include <fstream>
#include <iostream>
#include <stdexcept>
using namespace vy::expedition;
static int checks=0;static void ck(bool b,const char*m){++checks;if(!b)throw std::runtime_error(m);}
int main(int argc,char**argv){try{
 ck(argc==2,"original ink oracle required");std::ifstream in(argv[1]);ck(bool(in),"oracle opened");
 for(int op=0;op<4;++op)for(int n=0;n<9;++n){std::vector<std::array<double,5>>got;auto f=[&](double x,double y,double w,double h,uint32_t c){got.push_back({x,y,w,h,double(c)});};using U=JourneyInk;
  if(op==0)U::cut(f,3,4,20+n,12+n,U::mint,n%4);if(op==1)U::plate(f,3,4,20+n,12+n);if(op==2)U::gauge(f,3,4,20+n,(n-1)/6.,U::mint,5);if(op==3)U::action(f,3,4,60+n,20+n,n%2);
  size_t count=0;in>>count;if(count!=got.size())std::cerr<<"op="<<op<<" n="<<n<<" expected="<<count<<" got="<<got.size()<<"\n";ck(count==got.size(),"original1750 operation count");for(auto v:got)for(auto a:v){double e=-1;in>>e;ck(bool(in)&&e==a,"original1750 rectangles/colors exact");}
 }
 for(int w:{480,640,641,800,960,1024,1366})for(int h:{272,360,480,540,600,768}){
  auto l=JourneyPanel::Layout::fit(w,h,0),world=l.world();ck(std::abs(world.scale/l.scale-960./674.)<1e-12,"uniform world scale");ck(std::abs(world.offsetX+674*world.scale-(l.offsetX+960*l.scale))<1e-8,"world fills right edge");
  for(double x:{0.,112.,480.,800.,959.})for(double y:{0.,110.,300.,539.}){double px=l.offsetX+x*l.scale,py=l.offsetY+y*l.scale;auto p=l.worldPoint(px,py);ck(bool(p),"world pointer accepted throughout former panel/footer");ck(std::abs(p->first*world.scale+world.offsetX-px)<1e-8&&std::abs(p->second*world.scale+world.offsetY-py)<1e-8,"world aim exactly inverse zoom");ck(p->first>=0&&p->first<674&&p->second>=0&&p->second<445,"visible aim remains inside simulation viewport");}
  ck(!l.worldPoint(l.offsetX-1,l.offsetY+10),"letterbox cannot aim");ck(!l.worldPoint(l.offsetX+10,l.offsetY-1),"letterbox top cannot aim");
 }
 std::cout<<"HUD171_CPU_PASS checks="<<checks<<" ORIGINAL_INK_RECTANGLES_EXACT=1\n";return 0;
 }catch(const std::exception&e){std::cerr<<"HUD171_CPU_FAIL "<<e.what()<<'\n';return 1;}}
