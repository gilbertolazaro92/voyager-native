#pragma once
#include "journey_background.hpp"
#include <set>
namespace vy::expedition {
//122 Pure presentation data. Existing Strata::bake is the ONLY tile/cave raster algorithm.
class JourneyTerrain {
 struct Page {Raster image;int slot=0;uint64_t revision=0,age=0;};
 Strata art_;uint32_t seed_=0;int cols_=0,rows_=0,detail_=0;
 std::vector<float>crust_;std::vector<generation::Biome>biomes_;
 std::vector<uint8_t>original_,tiles_;std::map<std::pair<int,int>,Page>pages_;
 uint64_t serial_=0,age_=0,fieldBuilds_=0,pageBuilds_=0,invalidations_=0,selectiveErases_=0;
 static Strata assemble(const World&world,const std::vector<float>&crust,const std::vector<generation::Biome>&nativeBiomes){
    Strata out;auto&p=out.p;auto&top=out.top;auto&bound=out.bound;auto&biomes=out.biomes;auto&fields=out.fields;auto&folio=out.folio;auto&wallPalettes=out.wallPalettes;
    p = &world;
    top.assign(crust.begin(), crust.end());
    for(auto&v:top)v/=16;
    bound.resize(p->cols);
    biomes.resize(p->cols);
    constexpr uint8_t ids[] = {BIO_TEMPLATE,  BIO_DESERT,  BIO_TUNDRA,  BIO_VOLCANIC,
                               BIO_CRYSTAL,   BIO_BARREN,  BIO_PRAIRIE, BIO_HOT_WASTE,
                               BIO_ICE_WASTE, BIO_REGOLITH};
    for (int x = 0; x < p->cols; x++) {
      biomes[x] = ids[nativeBiomes[x]];
      int k = top[x];
      while (k < p->rows) {
        int t = p->original[size_t(k) * p->cols + x];
        if (t != 1 && t != 2)
          break;
        k++;
      }
      bound[x] = k * 16;
    }
    // Master ink is universal, generated once; all other fields depend on this planet.
    static const std::vector<uint8_t> master = terrain::inks();
    fields = master;
    folio = terrain::caveFolio(p->seed);
    wallPalettes.resize(size_t(p->cols) * 16 * 30);
    for (int x = 0; x < int(p->width()); x++) {
      auto m = out.mixAt(x, 5);
      int a = terrain::paletteOf(m.a), b = terrain::paletteOf(m.b), t = jr(m.t * 32);
      for (int k = 0; k < 10; k++)
        for (int c = 0; c < 3; c++) {
          int v = terrain::cavePalettes[a][k][c];
          if (a != b && m.t >= .02)
            v = jr(v + ((int(terrain::cavePalettes[b][k][c]) - v) * t) / 32.);
          wallPalettes[size_t(x) * 30 + k * 3 + c] = uint8_t(v);
        }
    }
    out.reset();out.p=nullptr;return out;
 }
 void prepare(const World&w,const std::vector<float>&crust,const std::vector<generation::Biome>&biomes,int quality,const Quality*profile=nullptr){
  if(w.cols<16||w.cols>2048||w.rows<16||w.rows>4096||size_t(w.cols)*w.rows>1000000||w.tiles.size()!=size_t(w.cols)*w.rows||w.original.size()!=w.tiles.size()||crust.size()!=size_t(w.cols)||biomes.size()!=size_t(w.cols)||quality<0||quality>5)throw std::runtime_error("Invalid terrain presentation shape");
  for(auto c:crust)if(!std::isfinite(c)||c<0||c>=w.height()||std::fmod(c,16)!=0)throw std::runtime_error("Invalid retained terrain crust");
  for(auto b:biomes)if(int(b)<0||int(b)>=10)throw std::runtime_error("Invalid terrain biome");
  if(std::any_of(w.tiles.begin(),w.tiles.end(),[](uint8_t t){return t>16;}))throw std::runtime_error("Invalid terrain tile");
  int detail=renderQuality(quality,profile).variants;
  if(cols_!=w.cols||rows_!=w.rows||seed_!=w.seed||crust_!=crust||biomes_!=biomes||original_!=w.original){
   if(std::any_of(w.original.begin(),w.original.end(),[](uint8_t t){return t>16;}))throw std::runtime_error("Invalid pristine terrain tile");
   // Stage ALL allocations before changing cached identity. Never regenerate or write a World.
   auto next=assemble(w,crust,biomes);auto c=crust;auto b=biomes;auto o=w.original;auto t=w.tiles;
   art_=std::move(next);crust_=std::move(c);biomes_=std::move(b);original_=std::move(o);tiles_=std::move(t);seed_=w.seed;cols_=w.cols;rows_=w.rows;detail_=detail;pages_.clear();++fieldBuilds_;
  }else if(tiles_!=w.tiles){
   auto t=w.tiles;auto open=art_.top;
   for(int x=0;x<w.cols;++x)while(open[x]<w.rows&&!w.at(x,open[x]))++open[x];
   art_.open=std::move(open);
   // 4.4 híbrida: la clave global de identidad sigue siendo los vectores completos (seguridad),
   // pero el vaciado de páginas pasa a ser selectivo. La huella de lectura de bake/patch es
   // [tx-11,tx+8]x[ty-11,ty+8] (x con wrap, y acotada por at()): toda página cuyo horno lee un
   // tile modificado se descarta; el resto conserva imagen y revisión. Si el diff supera 64 tiles
   // o el conjunto sucio supera 96 páginas, vaciado global como antes de la ronda-219.
   size_t changed=0;for(size_t i=0;i<t.size()&&changed<=64;++i)if(t[i]!=tiles_[i])++changed;
   bool fullClear=changed>64;
   if(!fullClear&&changed){
    const int pageCols=(w.cols+3)/4,pageRows=(w.rows+3)/4;
    auto floorDiv=[](int a,int b){return a>=0?a/b:-((-a+b-1)/b);};
    std::set<uint64_t>dirty;
    for(size_t i=0;i<t.size()&&!fullClear;++i)if(t[i]!=tiles_[i]){
     int tx=int(i%size_t(w.cols)),ty=int(i/size_t(w.cols));
     int cl0=floorDiv(tx-10,4)-1,cl1=floorDiv(tx+7,4)+1,r0=floorDiv(ty-10,4)-1,r1=floorDiv(ty+7,4)+1;
     for(int c=cl0;c<=cl1;++c){int cc=((c%pageCols)+pageCols)%pageCols;for(int r=std::max(0,r0);r<=std::min(pageRows-1,r1);++r){dirty.insert((uint64_t(uint32_t(cc))<<32)|uint32_t(r));if(dirty.size()>96){fullClear=true;break;}}if(fullClear)break;}
    }
    if(!fullClear){size_t erased=0;for(uint64_t key:dirty){erased+=pages_.erase({int(key>>32),int(key&0xffffffffu)});}selectiveErases_+=erased;if(erased)++invalidations_;}
   }
   if(fullClear){pages_.clear();++invalidations_;}
   tiles_=std::move(t);
  }
  if(detail_!=detail){pages_.clear();detail_=detail;++invalidations_;}
 }
 const Page&page(int col,int row){
  auto key=std::make_pair(col,row);auto it=pages_.find(key);
  if(it==pages_.end()){
   if(serial_==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Terrain render revision exhausted");
   Page next;next.image=art_.bake(col,row,detail_);next.revision=++serial_;
   if(pages_.size()==PAGE_LIMIT){auto old=std::min_element(pages_.begin(),pages_.end(),[](const auto&a,const auto&b){return a.second.age<b.second.age;});next.slot=old->second.slot;pages_.erase(old);}else{
    std::array<bool,PAGE_LIMIT>used{};for(const auto&p:pages_)used[p.second.slot]=true;while(used[next.slot])++next.slot;
   }
   it=pages_.emplace(key,std::move(next)).first;++pageBuilds_;
  }
  it->second.age=++age_;return it->second;
 }
 public:
 static constexpr size_t PAGE_LIMIT=128;
 struct Stats {size_t pages;uint64_t fieldBuilds,pageBuilds,invalidations;bool borrowed;uint64_t selectiveErases=0;};
 Stats stats()const{return {pages_.size(),fieldBuilds_,pageBuilds_,invalidations_,art_.p!=nullptr,selectiveErases_};}
 // Synchronous page spans. Crop in CPU before GL; callback must not retain raster references.
 template<class Quad>void draw(const World&w,const std::vector<float>&crust,const std::vector<generation::Biome>&biomes,double cx,double cy,int quality,Quad quad,const Quality*profile=nullptr){
  if(!std::isfinite(cx)||!std::isfinite(cy)||std::abs(cx)>1e12||std::abs(cy)>1e12)throw std::runtime_error("Invalid terrain camera");
  prepare(w,crust,biomes,quality,profile);
  struct Borrow {Strata&s;Borrow(Strata&s,const World&w):s(s){s.p=&w;}~Borrow(){s.p=nullptr;}}borrow(art_,w);
  int bx=jr(wrap(cx,w.width())),by=jr(clamp(cy,-10000.,w.height()+10000.));
  int first=std::max(0,int(std::floor(by/64.))),last=std::min((w.rows+3)/4-1,int(std::floor((by+444)/64.)));
  for(int x=0;x<674;){int wx=wrapi(bx+x,int(w.width())),col=wx/64,offset=wx%64,step=std::min({64-offset,674-x,int(w.width())-wx});
   for(int row=first;row<=last;++row){const auto&p=page(col,row);int top=std::max(0,by-row*64),bottom=std::min(p.image.h,by+445-row*64);if(top<bottom)quad(p.slot,p.revision,p.image,offset,top,step,bottom-top,x,row*64+top-by);}
   x+=step;
  }
 }
};
} // namespace vy::expedition
