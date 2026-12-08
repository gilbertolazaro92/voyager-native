#define VY121_NO_MAIN
#include "background121_tests.cpp"
#include "../src/journey_terrain.hpp"
using Terrain122=expedition::JourneyTerrain;
static Raster terrainFrame122(Terrain122&t,const World&w,const std::vector<float>&crust,const std::vector<generation::Biome>&biomes,double cx,double cy,int quality=2){
 Raster out(674,445);t.draw(w,crust,biomes,cx,cy,quality,[&](int slot,uint64_t revision,const Raster&r,int sx,int sy,int width,int height,int dx,int dy){
  if(slot<0||slot>=128||!revision||sx<0||sy<0||width<=0||height<=0||sx+width>r.w||sy+height>r.h||dx<0||dy<0||dx+width>674||dy+height>445)throw std::runtime_error("122 page span bounds/clipping");
  for(int y=0;y<height;++y)std::copy_n(r.data.data()+(size_t(y+sy)*r.w+sx)*4,width*4,out.data.data()+(size_t(y+dy)*674+dx)*4);
 });return out;
}
static void oracle122(){
 constexpr uint8_t inverse[]={6,7,8,9,0,1,2,3,4,5};size_t compared=0,partial=0,translucent=0;
 for(auto type:{"normal","desert","barren","garden","scorched","frozen","regolith"}){
  std::ifstream in(std::string("reference/terrain122/")+type+".bin",std::ios::binary);char magic[8];in.read(magic,8);ck(bool(in)&&std::memcmp(magic,"VYT122A\n",8)==0,"122 new original114 oracle header");World w;w.seed=readU32(in);w.cols=readU32(in);w.rows=readU32(in);std::vector<float>crust(w.cols);for(auto&v:crust)v=readU32(in)*16.;std::vector<generation::Biome>biomes(w.cols);for(auto&b:biomes){int id=in.get();ck(id>=0&&id<10,"122 original biome code");b=static_cast<generation::Biome>(inverse[id]);}
  w.original.resize(size_t(w.cols)*w.rows);in.read((char*)w.original.data(),w.original.size());w.tiles.resize(w.original.size());w.surface.resize(w.cols);Terrain122 renderer;
  for(int changed=0;changed<2;++changed){in.read((char*)w.tiles.data(),w.tiles.size());for(int x=0;x<w.cols;++x)w.refresh(x);auto preserved=w.tiles;int n=readU32(in);ck(n==12,"122 twelve original pages per edit phase");
   for(int i=0;i<n;++i){int detail=readU32(in),col=readU32(in),row=readU32(in),width=readU32(in),height=readU32(in);std::vector<uint8_t>expected(size_t(width)*height*4);in.read((char*)expected.data(),expected.size());ck(bool(in),"122 original RGBA page exact read");Raster actual;renderer.draw(w,crust,biomes,col*64,row*64,detail==1?0:detail==2?2:3,[&](int,uint64_t,const Raster&r,int sx,int sy,int,int,int dx,int dy){if(dx==0&&dy==0&&sx==0&&sy==0)actual=r;});ck(actual.w==width&&actual.h==height,"122 exact native page partial dimensions");size_t bad=0;
    for(size_t k=0;k<expected.size();k+=4){if(expected[k+3]!=actual.data[k+3]){++bad;continue;}if(!expected[k+3])continue;int tolerance=expected[k+3]==255?0:std::max(2,255/int(expected[k+3]));translucent+=expected[k+3]!=255;for(int c=0;c<3;++c)if(std::abs(int(expected[k+c])-actual.data[k+c])>tolerance)++bad;}
    if(bad)throw std::runtime_error(std::string("122 independent original114 RGBA differences type=")+type+" detail="+std::to_string(detail)+" edit="+std::to_string(changed)+" col="+std::to_string(col)+" row="+std::to_string(row)+" bad="+std::to_string(bad));
    ck(w.tiles==preserved&&!renderer.stats().borrowed&&renderer.stats().pages<=128,"122 oracle draw keeps current geometry and releases borrow");++compared;partial+=width!=64||height!=64;
   }
  }ck(in.peek()==EOF,"122 exact oracle EOF");
 }
 ck(compared==168&&partial>0&&translucent>0,"122 independent168 original114 pages partial edges/transparency covered");std::cout<<"TERRAIN122_ORIGINAL_PASS pages="<<compared<<" partial="<<partial<<" translucent="<<translucent<<'\n';
}
static Raster journeyTerrain122(J88&j,Terrain122&t){const auto&f=j.phase()==J88::Phase::Return?j.returning().trajectory():j.flight();auto v=j.surface();auto camera=expedition::JourneyVisual::camera(v);return terrainFrame122(t,v.world(),v.crust(),v.vegetation().nativeBiomes,camera.x-337,camera.y);}
static void terrain122(){
 oracle122();auto j=J88::openInitialSurface(Fresh117{}.native());Terrain122 t;auto before=Ar88::encode(*j);auto a=journeyTerrain122(*j,t);auto stats=t.stats();ck(journeyTerrain122(*j,t).data==a.data&&t.stats().pageBuilds==stats.pageBuilds&&t.stats().fieldBuilds==1&&!t.stats().borrowed,"122 redraw native pages reused, no retained World pointer");ck(Ar88::encode(*j)==before,"122 initial full current archive unaffected by rendering");round120(j);ck(journeyTerrain122(*j,t).data==a.data&&t.stats().fieldBuilds==1&&Ar88::encode(*j)==before,"122 owner replacement at new address reuses value cache without world mutation");
 auto view=j->surface();World w=view.world();auto crust=view.crust();auto biomes=view.vegetation().nativeBiomes;auto original=w.original;auto nativeTiles=w.tiles;double y=crust[0]-64;auto surface=terrainFrame122(t,w,crust,biomes,0,y);int shaft=int(crust[0]/16);for(int row=shaft;row<std::min(w.rows-2,shaft+12);++row)w.mine(0,row);auto edited=w.tiles;auto image=terrainFrame122(t,w,crust,biomes,0,y);ck(image.data!=surface.data&&t.stats().invalidations>0&&w.tiles==edited&&w.original==original,"122 actual mined shaft invalidates stale raster without restoring material");
 ck(terrainFrame122(t,w,crust,biomes,w.width(),y).data==image.data,"122 full viewport cylindrical seam exact including transparent cave wall");Terrain122 restored;ck(terrainFrame122(restored,w,crust,biomes,0,y).data==image.data,"122 mined-world renderer rebuilt from retained crust equals cached edits");
 auto high=terrainFrame122(t,w,crust,biomes,0,y,5);auto quality=t.stats();ck(terrainFrame122(t,w,crust,biomes,0,y,3).data==high.data&&t.stats().pageBuilds==quality.pageBuilds,"122 same native detail across high qualities reuses pages");ck(terrainFrame122(t,w,crust,biomes,0,y,0).data!=high.data,"122 saved quality native terrain detail changes pixels");
 for(int n=0;n<24;++n)terrainFrame122(t,w,crust,biomes,n*73,y+n*64);ck(t.stats().pages<=128,"122 cache bounded while camera explores deep world");ck(terrainFrame122(t,w,crust,biomes,0,y).data==image.data,"122 evicted mined pages regenerate same presentation");
 auto reject=[&](auto call){bad(call);ck(!t.stats().borrowed&&w.tiles==edited,"122 invalid draw never leaves borrowed pointer or edits geometry");};
 reject([&]{terrainFrame122(t,w,crust,biomes,std::numeric_limits<double>::quiet_NaN(),0);});reject([&]{terrainFrame122(t,w,crust,biomes,0,0,6);});reject([&]{auto c=crust;c[0]=std::numeric_limits<float>::infinity();terrainFrame122(t,w,c,biomes,0,0);});reject([&]{auto c=crust;c.pop_back();terrainFrame122(t,w,c,biomes,0,0);});reject([&]{auto b=biomes;b[0]=static_cast<generation::Biome>(10);terrainFrame122(t,w,crust,b,0,0);});
 bool threw=false;try{t.draw(w,crust,biomes,0,y,2,[](int,uint64_t,const Raster&,int,int,int,int,int,int){throw std::runtime_error("sink abort");});}catch(...){threw=true;}ck(threw&&!t.stats().borrowed&&terrainFrame122(t,w,crust,biomes,0,y).data==image.data,"122 exception in sink releases borrow and allows exact retry");
 // Value-key changes even under same seed/dimensions, no pointer/hash aliasing.
 auto changedCrust=crust;changedCrust[0]+=16;auto count=t.stats().fieldBuilds;terrainFrame122(t,w,changedCrust,biomes,0,y);ck(t.stats().fieldBuilds==count+1,"122 retained datum participates in exact identity");auto changedBiomes=biomes;changedBiomes[0]=static_cast<generation::Biome>((int(biomes[0])+1)%10);terrainFrame122(t,w,crust,changedBiomes,0,y);ck(t.stats().fieldBuilds==count+2,"122 changed biome map with same seed invalidates fields");
 auto wide=w;wide.original[0]^=1;terrainFrame122(t,wide,crust,biomes,0,y);ck(t.stats().fieldBuilds==count+3,"122 original material identity changes invalidate fields even same seed");
 j=orbital120();land93(*j);before=Ar88::encode(*j);a=journeyTerrain122(*j,t);round120(j);ck(journeyTerrain122(*j,t).data==a.data&&Ar88::encode(*j)==before,"122 actual current paid Return landed/reloaded terrain uses same complete owner");
 for(long site:{0,1,2,8,20,100}){Terrain122 fresh;bool failed=false;alloc103::count=0;alloc103::fail=site;alloc103::track=true;try{journeyTerrain122(*j,fresh);}catch(const std::bad_alloc&){failed=true;}alloc103::track=false;alloc103::fail=-1;ck(Ar88::encode(*j)==before&&!fresh.stats().borrowed,"122 sampled field/page allocation failure leaves model valid and no dangling borrow");ck(journeyTerrain122(*j,fresh).data==a.data,"122 failed presentation retries exact no stock or terrain refill");(void)failed;}
}
#ifndef VY122_NO_MAIN
int main(){try{terrain122();background121();std::cout<<"TERRAIN122_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;}catch(const std::exception&e){alloc103::track=false;alloc103::fail=-1;std::cerr<<"TERRAIN122_FAIL "<<e.what()<<'\n';return 1;}}
#endif
