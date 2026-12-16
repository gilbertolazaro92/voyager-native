#pragma once
#include "journey_visual.hpp"
#include "native_background.hpp"
#include "journey_sky.hpp"
#include "journey_background_cache.hpp"
#include "render_quality.hpp"
#include <type_traits>
namespace vy::expedition {
//121 Presentation cache only. No World/State pointer, resource, RNG, clock or GL owner retained.
// Exact existing sky/sun/cloud commands; existing generated horizon bands. Not final scene parity.
class JourneyBackground {
 using Key=std::tuple<uint32_t,int,int,int>;
 struct Band {landscape::Band art;uint64_t age=0;};
 std::map<Key,Band>bands_;
 uint64_t age_=0;
 JourneyBiomeContext mixContext_;JourneySkyRows skyRows_;
 atmosphere::Field atmosphere_;
 bool atmosphereReady_=false;
 uint32_t atmosphereSeed_=0;
 struct FrameKey {
  uint32_t seed=0;int cols=0,family=-1,layers=0;std::array<int,3>shifts{};
  bool operator==(const FrameKey&b)const{return seed==b.seed&&cols==b.cols&&family==b.family&&layers==b.layers&&shifts==b.shifts;}
 };
 struct Frame {FrameKey key;Raster image;RGB bottom{};};
 std::array<Frame,2>frames_;
 JourneyVisual::Sprite panorama_;
 FrameKey lastA_,lastB_;double lastMix_=-1;
 RGB panoramaBottom_{};
 uint64_t frameBuilds_=0,bandBuilds_=0,bandBytes_=0,frameBytes_=0,blendBuilds_=0,blendBytes_=0;
 //227 §5.1 paso1 (instrumentación): atribución de coste de las reconstrucciones.
 uint64_t frameNoop_=0,frameShiftOnly_=0,frameKeyRebuilds_=0,panoramaNoChange_=0,panoramaSetRebuilds_=0,panoramaSetSkips_=0,lastPanoramaRevisions_=0;
 static uint32_t rgba(RGB c,double alpha){return uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|uint32_t(jr(clamp(alpha,0.,1.)*255));}
 const landscape::Band&band(uint32_t seed,int cols,int family,int layer){
  Key key{seed,cols,family,layer};auto it=bands_.find(key);
  if(it==bands_.end()){
   auto next=landscape::horizon(seed,cols,family,layer);
   if(bands_.size()>=6){auto old=std::min_element(bands_.begin(),bands_.end(),[](const auto&a,const auto&b){return a.second.age<b.second.age;});bands_.erase(old);}
   const size_t wBytes=next.image.data.size(); // live measure before the move (band height is 160, read from the raster)
   it=bands_.emplace(key,Band{std::move(next),0}).first;++bandBuilds_;bandBytes_+=uint64_t(wBytes);
  }
  it->second.age=++age_;return it->second.art;
 }
 FrameKey frameKey(const World&w,int family,int layers,double cx){
  FrameKey key;key.seed=w.seed;key.cols=w.cols;key.family=family;key.layers=layers;
  for(int l=3-layers;l<3;++l){const auto&b=band(w.seed,w.cols,family,l);key.shifts[l]=jr((wrap(cx,w.width())/w.width())*b.cycles*b.image.w)%b.image.w;}
  return key;
 }
 void frame(size_t slot,const FrameKey&key){
  const auto&prev=frames_[slot].key;
  if(prev==key){++frameNoop_;return;}
  const bool samePlane=prev.seed==key.seed&&prev.cols==key.cols&&prev.family==key.family&&prev.layers==key.layers;
  if(samePlane&&key.layers>=1)++frameShiftOnly_;else ++frameKeyRebuilds_;
  Frame next;next.key=key;next.image=Raster(674,160);
  for(int l=3-key.layers;l<3;++l){
   const auto&b=band(key.seed,key.cols,key.family,l);next.bottom=b.bottom;
   for(int y=0;y<160;++y)for(int x=0;x<674;++x){size_t s=(size_t(y)*b.image.w+wrapi(x+key.shifts[l],b.image.w))*4,d=(size_t(y)*674+x)*4;
    if(b.image.data[s+3])std::copy_n(b.image.data.data()+s,4,next.image.data.data()+d);
   }
  }
  frames_[slot]=std::move(next);++frameBuilds_;frameBytes_+=uint64_t(next.image.data.size());
 }
 void panorama(const World&w,double cx,BiomeMix mix,const Quality&q,bool blend=true){
  const int layers=std::clamp(q.ridges,0,3);if(!layers)return;
  int a=landscape::familyOfArt(mix.a,false,""),b=landscape::familyOfArt(mix.b,false,"");
  double t=a==b||!blend?0.:mix.t;
  auto first=frameKey(w,a,layers,cx),second=t>0?frameKey(w,b,layers,cx):first;
  // Each frame has an independent slot; switching/reload/eviction never binds another world's pointer.
  frame(0,first);if(t>0)frame(1,second);
  if(first==lastA_&&second==lastB_&&t==lastMix_){++panoramaNoChange_;return;}
  Raster next=frames_[0].image;
  if(t>0){++blendBuilds_;blendBytes_+=uint64_t(next.data.size());for(size_t k=0;k<next.data.size();++k)next.data[k]=uint8_t(jr(next.data[k]+(int(frames_[1].image.data[k])-next.data[k])*t));}
  RGB bottom=t>0?colorMix(frames_[0].bottom,frames_[1].bottom,t):frames_[0].bottom;
  panorama_.set(std::move(next));
  {const uint64_t rev=panorama_.revisions;if(rev!=lastPanoramaRevisions_)++panoramaSetRebuilds_;else ++panoramaSetSkips_;lastPanoramaRevisions_=rev;}
  panoramaBottom_=bottom;lastA_=first;lastB_=second;lastMix_=t;
 }
 public:
 struct Stats {size_t bands;uint64_t bandBuilds,bandBytes,frameBuilds,frameBytes,blendBuilds,blendBytes,panoramaRevisions;size_t panoramaSpans;uint64_t mixBuilds,mixHits,skyBuilds,skyHits;
 //227 §5.1 paso1: desglose de atribución de las reconstrucciones del panorama.
 uint64_t frameNoop,frameShiftOnly,frameKeyRebuilds,panoramaNoChange,panoramaSetRebuilds,panoramaSetSkips;};
 Stats stats()const{auto m=mixContext_.stats();auto s=skyRows_.stats();return {bands_.size(),bandBuilds_,bandBytes_,frameBuilds_,frameBytes_,blendBuilds_,blendBytes_,panorama_.revisions,panorama_.spans.size(),m.builds,m.hits,s.builds,s.hits,frameNoop_,frameShiftOnly_,frameKeyRebuilds_,panoramaNoChange_,panoramaSetRebuilds_,panoramaSetSkips_};}
 static int settingsQuality(){
  const char*x=std::getenv("XDG_CONFIG_HOME"),*home=std::getenv("HOME");
  if((!x||!*x)&&(!home||!*home))return 1;
  auto root=x&&*x?std::filesystem::path(x):std::filesystem::path(home)/".config";
  return std::clamp(loadConfig(root/"voyager-native-prototype/settings.txt").quality,0,5); // read only
 }
 static BiomeMix mix(const World&w,const std::vector<generation::Biome>&biomes,double focus){
  return JourneyBiomeContext::sample(w,biomes,focus); //206 Same stable blend, no temporary Strata/heap.
 }
 //230 Fase1 §5.1 ruta GL familia única: bandas fuente y desplazamientos parallax
 //(misma fórmula que frameKey, sin componer frames ni reconstruir spans).
 const landscape::Band&glBand(const World&w,int family,int layer){return band(w.seed,w.cols,family,layer);}
 std::array<int,3>glShifts(const World&w,int family,int layers,double cx){std::array<int,3>out{};
  for(int l=3-layers;l<3;++l){const auto&b=band(w.seed,w.cols,family,l);out[l]=jr((wrap(cx,w.width())/w.width())*b.cycles*b.image.w)%b.image.w;}
  return out;}
 template<class Rect,class Clouds=std::nullptr_t,class GlPano=std::nullptr_t,class Marker=std::nullptr_t>void draw(const World&w,const std::vector<generation::Biome>&biomes,double clock,double focus,double cx,double cy,double space,int quality,Rect rect,JourneySky*celestial=nullptr,double altitude=0,double solarLight=1,Clouds cloudDraw=nullptr,const Quality*profile=nullptr,bool blend=true,GlPano glPano=nullptr,Marker marker=nullptr){
  for(double v:{clock,focus,cx,cy,space})if(!std::isfinite(v)||std::abs(v)>1e12)throw std::runtime_error("Invalid background coordinates");
  if(clock<0||space<0||space>1||quality<0||quality>5||w.rows<1||w.surface.size()!=size_t(w.cols))throw std::runtime_error("Invalid background state");
  auto m=mixContext_.get(w,biomes,focus);const auto&q=renderQuality(quality,profile);double hour=wrap(12+clock/60,24.);auto day=cycle(hour);
  if(!atmosphereReady_||atmosphereSeed_!=w.seed){
   atmosphere::Field next;next.generate(w.seed,480,270);atmosphere_=std::move(next);atmosphereSeed_=w.seed;atmosphereReady_=true;
  }
  auto emit=[&](double x,double y,double width,double height,RGB c,double a){rect(x,y,width,height,rgba(c,a));};
  skyRows_.draw(m,day.light,space,rect); //206 Exact opaque gradient; stars remain a separate uncached pass.
  atmosphere_.starRects(674,445,cy,q.stars,std::max(day.stars,space),emit);
  if(space>=1)return;
  auto fade=[&](double x,double y,double width,double height,RGB c,double a){emit(x,y,width,height,c,a*(1-space));};
  if(celestial){auto skyRect=[&](double x,double y,double ww,double hh,uint32_t c){rect(x,y,ww,hh,(c&0xffffff00u)|uint32_t(jr((c&255)*(1-space))));};celestial->draw(w,cx,altitude,hour,clock,solarLight,q.sunHalo,skyRect);}
  else background::sun(674,445,fade,cx,m,hour,q);
  if constexpr(std::is_same_v<Clouds,std::nullptr_t>)background::clouds(674,atmosphere_,fade,cx,clock,m,q);
  else cloudDraw(m); //132 between celestial bodies and ridges/terrain; Host may use a GL texture batch.
  if(q.ridges>0){
   const int layers=std::clamp(q.ridges,0,3);
   const int familyA=landscape::familyOfArt(m.a,false,""),familyB=landscape::familyOfArt(m.b,false,"");
   const double tMix=(familyA==familyB||!blend)?0.:m.t;
   double total=0;int count=0;
   for(int x=0;x<=674;x+=32){total+=w.surface[wrapi(int(std::floor(wrap(cx+x,w.width())/TILE)),w.cols)];++count;}
   int y=jr(clamp(total/count-cy,-30.,461.)-108);
   if constexpr(!std::is_same_v<Marker,std::nullptr_t>)marker(y); //230 hook de prueba (no emite destino visual)
   bool glDrawn=false;
   //230 ruta alternativa familia única (t==0): bandas como tejas GL; la ruta de
   //biomas mezclados (t>0) queda en el camino de producción intacto. space>0 (espacio)
   //conserva el camino CPU (el fade por byte exige mezclar bytes sobre el underlay).
   if constexpr(!std::is_same_v<GlPano,std::nullptr_t>){
    if(space==0 && tMix==0 && layers>0){panoramaBottom_=band(w.seed,w.cols,familyA,2).bottom;glDrawn=glPano(*this,w,layers,familyA,cx,y);}
   }
   if(!glDrawn)panorama(w,cx,m,q,blend);
   auto fadedRect=[&](double x,double yy,double width,double height,uint32_t c){uint32_t alpha=uint32_t(jr((c&255)*(1-space)));rect(x,yy,width,height,(c&0xffffff00u)|alpha);};
   if(!glDrawn)panorama_.draw(fadedRect,0,y,1);
   if(y+160<445)fade(0,y+160,674,445-y-160,panoramaBottom_,1);
  }
 }
};
} // namespace vy::expedition
