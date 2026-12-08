#define main environment123_previous_main
#include "environment123_tests.cpp"
#undef main
#include "../src/journey_surface_fx.hpp"
using FX124=JourneySurfaceFX;
using Tile124=std::array<int,8>;
struct Paint124{
 std::vector<uint32_t>p=std::vector<uint32_t>(674*445);
 void operator()(double x,double y,double w,double h,uint32_t c){for(int yy=std::max(0,int(std::ceil(y)));yy<std::min(445,int(std::ceil(y+h)));++yy)for(int xx=std::max(0,int(std::ceil(x)));xx<std::min(674,int(std::ceil(x+w)));++xx)p[yy*674+xx]=c;}
};
static uint32_t rgba124(const char*c,double a=1){auto q=startup::rgb(c);return uint32_t(q.r)<<24|uint32_t(q.g)<<16|uint32_t(q.b)<<8|uint32_t(jr(clamp(a,0.,1.)*255));}
static std::string bytes124(const water::Flow&f){std::ostringstream s;water::write(s,f);water::writeFrost(s,f);return s.str();}
static void effects124(){
 for(int cols:{16,32,64,128})for(double cx:{-513.25,-16.,0.,234.75,960.}){
  World w=world123();w.cols=cols;w.tiles.assign(cols*w.rows,0);w.original=w.tiles;w.surface.assign(cols,320);
  water::Flow f(w);for(int x=0;x<cols;++x){f.put(10*cols+x,8+x%9);if(x%3==0)f.put(9*cols+x,16);}
  for(int x=0;x<cols;x+=4){int k=10*cols+x;f.frost.cols[x].lid=k;f.frost.cols[x].keys.insert(k);f.frost.locked.insert(k);}
  f.frost.flash=water::Frost::Flash{48,150,9};auto before=bytes124(f);double cy=35.25;
  for(double clock:{0.,.75,2.5,720.}){
   Commands a,b;FX124::water(f,cx,cy,clock,[&](double x,double y,double w,double h,uint32_t c){a.push_back({x,y,w,h,double(c)});});
   water::draw(f,cx,cy,674,445,clock,[&](double x,double y,double w,double h,const char*c,double alpha){b.push_back({x,y,w,h,double(rgba124(c,alpha))});});
   ck(a==b&&!a.empty(),"124 water exact native stream with locked lids, covered cells, wrap and phase");
   std::vector<Tile124>ta,tb;FX124::lava(f,cx,cy,clock,[&](int sx,int sy,int w,int h,int x,int y,int dw,int dh){ta.push_back({sx,sy,w,h,x,y,dw,dh});});
   lava::draw(f,cx,cy,674,445,clock,[&](int sx,int sy,int w,int h,int x,int y,int dw,int dh){tb.push_back({sx,sy,w,h,x,y,dw,dh});});
   ck(ta==tb&&!ta.empty(),"124 lava exact native atlas slices, frames and lip");
   for(double space:{0.,.5,1.}){std::vector<std::array<double,3>>ga,gb;
    FX124::glow(f,cx,cy,clock,space,[&](int x,int y,double a){ga.push_back({double(x),double(y),a});});
    lava::drawGlow(f,cx,cy,674,445,cycle(wrap(12+clock/60,24.)).light,1-space,[&](int x,int y,double a){gb.push_back({double(x),double(y),a});});
    ck(ga==gb,"124 halo native clock strength and space fade exact");
   }
  }
  Paint124 actual,expected;FX124::frost(f,cx,cy,std::ref(actual));auto frozen=f;frozen.frost.flash.reset();
  water::drawFrost(frozen,cx,cy,674,445,[&](double x,double y,double w,double h,const char*c){expected(x,y,w,h,rgba124(c));});
  // Independent explicit periodic copies: flash-only large circumference avoids
  // shortest-delta ambiguity, then unchanged native lids overlay the fragments.
  Paint124 flash;water::Flow singleton;singleton.w=2048;
  for(int n=-8;n<=8;++n){singleton.frost.flash=*f.frost.flash;singleton.frost.flash->x+=n*w.width();water::drawFrost(singleton,cx,cy,674,445,[&](double x,double y,double w,double h,const char*c){flash(x,y,w,h,rgba124(c));});}
  water::drawFrost(frozen,cx,cy,674,445,[&](double x,double y,double w,double h,const char*c){flash(x,y,w,h,rgba124(c));});
  ck(actual.p==flash.p,"124 periodic frost lids and break flash equal explicit repeated native images");
  feedback::Trail trail;trail.marks={{4,20,1,1,0,90},{cols*16-2,20,6,-1,1,190},{120,21,3,1,0,0}};trail.clock=2;auto record=trail.save();
  Paint124 tr,oracle;FX124::trail(w,trail,cx,cy,std::ref(tr));World large;large.cols=2048;
  for(int n=-8;n<=8;++n)trail.draw(large,cx-n*w.width(),cy,674,445,[&](double x,double y,double w,double h,const char*c,double a){oracle(x,y,w,h,rgba124(c,a));});
  if(tr.p!=oracle.p){for(size_t i=0;i<tr.p.size();++i)if(tr.p[i]!=oracle.p[i]){std::cerr<<"trail cols="<<cols<<" cx="<<cx<<" diff="<<i%674<<","<<i/674<<" got="<<tr.p[i]<<" want="<<oracle.p[i]<<"\n";break;}}
  ck(tr.p==oracle.p,"124 footprints periodic seam/subview clipping exact native pixels including expiry alpha");
  ck(trail.save()==record&&bytes124(f)==before&&f.other==nullptr,"124 all passes preserve flows/frost/queue and trail bytes");
 }
 water::Flow missing;int calls=0;auto no=[&](auto...){++calls;};FX124::water(missing,0,0,0,no);FX124::frost(missing,0,0,no);FX124::lava(missing,0,0,0,no);FX124::glow(missing,0,0,720,0,no);ck(!calls,"124 absent legacy volume draws nothing");
 int rejected=0;for(double v:{std::numeric_limits<double>::quiet_NaN(),-1.,1e13})try{FX124::water(missing,0,0,v,no);}catch(const std::runtime_error&){++rejected;}ck(rejected==3,"124 bad viewport/clock rejected before emission");
 auto w=world123();water::Flow bad(w);bad.rows.clear();try{FX124::frost(bad,0,0,no);}catch(const std::runtime_error&){++rejected;}ck(rejected==4&&!calls,"124 bad row dimensions rejected without emission");
 Commands longA,longB;water::Flow longFlow(w);longFlow.put(10*w.cols+1,8);
 FX124::water(longFlow,0,0,1e12,[&](double x,double y,double w,double h,uint32_t c){longA.push_back({x,y,w,h,double(c)});});
 water::draw(longFlow,0,0,674,445,std::fmod(1e12,5.5),[&](double x,double y,double w,double h,const char*c,double a){longB.push_back({x,y,w,h,double(rgba124(c,a))});});ck(longA==longB&&!longA.empty(),"124 valid long saved clock cannot overflow native int phase");
 JourneyVisual visual;water::Flow f(w);f.put(20*w.cols,16);visual.habitatImage(w,{},{},{},JourneyVisual::Camera{337,0,w.width()},no);ck(!calls,"124 vegetation pass no longer emits provisional water/lava double layers");
}
int main(){try{test123();effects124();std::cout<<"SURFACE_FX124_CPU_PASS checks="<<checks<<" NATIVE_DRAW_DIFFERENTIAL_PERIODIC_READONLY=1 ENVIRONMENT123_REGRESSION=1\n";return 0;}catch(const std::exception&e){std::cerr<<"SURFACE_FX124_CPU_FAIL "<<e.what()<<'\n';return 1;}}
