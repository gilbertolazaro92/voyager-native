//219 Fase1/§4.4: invalidación selectiva híbrida del atril de terreno.
// Oráculo byte a byte contra HEAD (d76f383, 0.218.0) con namespace renombrado en QA219.
#include "../src/journey_terrain.hpp"
#include "reference219-terrain.hpp"
#include <iostream>
#include <set>
#include <string>
using namespace vy;
namespace R219=vy::expedition::reference219expedition;
size_t checks219=0;
void ck219(bool ok,const char*why){++checks219;if(!ok)throw std::runtime_error(why);}

static World world219(){
 World w;w.seed=217;w.cols=64;w.rows=64;w.tiles.assign(size_t(w.cols)*w.rows,0);
 for(int y=0;y<w.rows;++y)for(int x=0;x<w.cols;++x)w.tiles[size_t(y)*w.cols+x]=y<31?((x*7+y*13)%3?1:5):((x+y)%4?2:4);
 w.original=w.tiles;w.surface.assign(w.cols,496);return w;
}
static std::vector<float>crust219(){return std::vector<float>(64,496.f);}
static std::vector<generation::Biome>biomes219(){std::vector<generation::Biome>b(64);for(int x=0;x<64;++x)b[x]=static_cast<generation::Biome>(x%10);return b;}
static Raster frame219(expedition::JourneyTerrain&t,const World&w,const std::vector<float>&crust,const std::vector<generation::Biome>&biomes,double cx,double cy,int quality){
 Raster out(674,445);
 t.draw(w,crust,biomes,cx,cy,quality,[&](int slot,uint64_t revision,const Raster&r,int sx,int sy,int width,int height,int dx,int dy){
  if(slot<0||slot>=128||!revision||sx<0||sy<0||width<=0||height<=0||sx+width>r.w||sy+height>r.h||dx<0||dy<0||dx+width>674||dy+height>445)throw std::runtime_error("219 page span bounds/clipping");
  for(int y=0;y<height;++y)std::copy_n(r.data.data()+(size_t(y+sy)*r.w+sx)*4,width*4,out.data.data()+(size_t(y+dy)*674+dx)*4);
 });return out;
}
static Raster frame219ref(R219::JourneyTerrain&t,const World&w,const std::vector<float>&crust,const std::vector<generation::Biome>&biomes,double cx,double cy,int quality){
 Raster out(674,445);
 t.draw(w,crust,biomes,cx,cy,quality,[&](int slot,uint64_t revision,const Raster&r,int sx,int sy,int width,int height,int dx,int dy){
  if(slot<0||slot>=128||!revision||sx<0||sy<0||width<=0||height<=0||sx+width>r.w||sy+height>r.h||dx<0||dy<0||dx+width>674||dy+height>445)throw std::runtime_error("219 ref page span bounds/clipping");
  for(int y=0;y<height;++y)std::copy_n(r.data.data()+(size_t(y+sy)*r.w+sx)*4,width*4,out.data.data()+(size_t(y+dy)*674+dx)*4);
 });return out;
}
struct Pair219{expedition::JourneyTerrain cur;R219::JourneyTerrain ref;World w=world219();std::vector<float>crust=crust219();std::vector<generation::Biome>biomes=biomes219();};
static void compareFrames219(Pair219&p,double cx,double cy,int quality,const char*why){
 Raster a=frame219(p.cur,p.w,p.crust,p.biomes,cx,cy,quality);
 Raster b=frame219ref(p.ref,p.w,p.crust,p.biomes,cx,cy,quality);
 ck219(a.data==b.data,why);
 ck219(p.cur.stats().pages<=128&&p.ref.stats().pages<=128,"219 bounded cache both paths");
 ck219(p.cur.stats().pageBuilds<=p.ref.stats().pageBuilds,"219 selective build count never exceeds global");
}
int main(){
 try{
  // 1) Construcción completa: mismo frame, mismas páginas horneadas, ninguna invalidación.
  {Pair219 p;compareFrames219(p,0,200,2,"219 initial frame byte-exact");
   ck219(p.cur.stats().fieldBuilds==1&&p.ref.stats().fieldBuilds==1,"219 initial fields built once");
   ck219(p.cur.stats().invalidations==0&&p.cur.stats().selectiveErases==0,"219 initial no invalidations");
   compareFrames219(p,p.w.width(),200,2,"219 seam wrap frame byte-exact"); // cx=width() envuelve
   compareFrames219(p,-17.25,200,2,"219 negative camera wrap byte-exact");
   compareFrames219(p,0,200,5,"219 quality5 frame byte-exact");
   compareFrames219(p,0,200,0,"219 quality0 frame byte-exact");}
  // 2) Túnel minería (12 tiles en columna 0): selectiva, no global.
  {Pair219 p;compareFrames219(p,0,200,2,"219 pre-mine frame");
   for(int row=31;row<43;++row){p.w.tiles[size_t(row)*p.w.cols+0]=0;}
   compareFrames219(p,0,200,2,"219 mined frame byte-exact");
   ck219(p.cur.stats().selectiveErases>0,"219 mine triggers selective erases");
   ck219(p.cur.stats().invalidations>=1,"219 mine counts as invalidation event");
   ck219(p.cur.stats().pageBuilds<p.ref.stats().pageBuilds,"219 mine rebuilds strictly fewer pages than global clear");
   size_t builds=p.cur.stats().pageBuilds;compareFrames219(p,0,200,2,"219 mined frame stable on redraw");
   ck219(p.cur.stats().pageBuilds==builds,"219 redraw reuses selective cache");}
  // 3) Tile aislado en borde de página y junção en el sello circular (tx=0/tx=63).
  {Pair219 p;compareFrames219(p,0,200,2,"219 pre-edge frame");
   p.w.tiles[size_t(20)*p.w.cols+63]^=3;p.w.tiles[size_t(20)*p.w.cols+0]^=3;
   compareFrames219(p,0,200,2,"219 edge tile frame byte-exact");
   ck219(p.cur.stats().selectiveErases<p.ref.stats().pageBuilds,"219 at most small footprint erased");
   compareFrames219(p,p.w.width()-8,200,2,"219 edge seam wrap byte-exact");}
  // 4) Diff grande (>64 tiles): vaciado global como antes, byte-exact igualmente.
  {Pair219 p;compareFrames219(p,0,200,2,"219 pre-bulk frame");
   for(int y=40;y<54;++y)for(int x=8;x<20;++x)p.w.tiles[size_t(y)*p.w.cols+x]=0;
   compareFrames219(p,0,200,2,"219 bulk frame byte-exact");
   ck219(p.cur.stats().invalidations>=1,"219 bulk counts invalidation");
   ck219(p.cur.stats().pageBuilds>=p.ref.stats().pageBuilds/2,"219 bulk rebuilt a sane number of pages");}
  // 5) Identidad de planeta: crust/bioma/original siguen invalidando todo (sin selectividad).
  {Pair219 p;compareFrames219(p,0,200,2,"219 pre-identity frame");
   auto c=p.crust;c[0]+=16;
   Raster a=frame219(p.cur,p.w,c,p.biomes,0,200,2);Raster b=frame219ref(p.ref,p.w,c,p.biomes,0,200,2);ck219(a.data==b.data,"219 changed crust frame byte-exact");
   ck219(p.cur.stats().fieldBuilds==2&&p.ref.stats().fieldBuilds==2,"219 changed crust rebuilds fields");
   auto bb=p.biomes;bb[0]=static_cast<generation::Biome>((int(bb[0])+1)%10);a=frame219(p.cur,p.w,p.crust,bb,0,200,2);b=frame219ref(p.ref,p.w,p.crust,bb,0,200,2);ck219(a.data==b.data,"219 changed biome frame byte-exact");
   auto o=p.w.original;o[0]^=1;World w2=p.w;w2.original=o;a=frame219(p.cur,w2,p.crust,p.biomes,0,200,2);b=frame219ref(p.ref,w2,p.crust,p.biomes,0,200,2);ck219(a.data==b.data,"219 changed original frame byte-exact");}
  // 6) Limite de cache: 24 camaras, sigue acotado a 128 y byte-exact por posicion.
  {Pair219 p;for(int n=0;n<24;++n){compareFrames219(p,n*73.,200+n*64.,2,"219 explore frame byte-exact");}
   ck219(p.cur.stats().pages<=128,"219 exploration bounded");
   compareFrames219(p,0,200,2,"219 evicted pages regenerate byte-exact");}
  std::cout<<"TERRAIN219_CPU_PASS checks="<<checks219<<" BYTE_EXACT_VS_PRE219_TERRAIN=1\n";
  return 0;
 }catch(const std::exception&e){std::cerr<<"TERRAIN219_CPU_FAIL "<<e.what()<<'\n';return 1;}
}
