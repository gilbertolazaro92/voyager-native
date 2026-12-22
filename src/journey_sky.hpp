#pragma once
#include "journey_visual.hpp"
namespace vy::expedition {
//131 PRIVATE visual137. Catalogue/orbits are borrowed read-only to create owned
// descriptors. No World/owner pointers, commands, saves, simulation RNG or IO.
struct JourneySky {
 static double radius(const catalog::Celestial*b,const catalog::Band*band,const std::string&type="G"){
  if(!b||!band||!std::isfinite(b->dist)||b->dist<=0)return 7;
  return clamp(7*(type=="A"?1.35:type=="K"?.82:1)*std::max(1.,(band->inner+band->outer)/2)/b->dist,1.3,14.);
 }
 //274 Ítem 1: pose orbital de drawMoon (drawSpace 1.8.4). La luna orbita el
 //arco planetario; moonPose es la del cielo diurno y no sirve aquí.
 //Devuelve {x,y,radio} o nada si cae fuera del margen ±60 de la vista.
 static std::optional<std::array<double,3>>moonOrbitPose(const catalog::Celestial&m,double time,double parentR,int R,int topY){
  double sp=m.speed!=0&&std::isfinite(m.speed)?m.speed:1.;
  double ang=m.ang+time*sp*0.025;
  double orbit=clamp((m.dist-parentR)/25,.55,1.);
  double orbitR=R*1.25*orbit;
  double x=337+std::cos(ang)*orbitR,y=topY+R*.55+std::sin(ang)*orbitR*.42;
  if(x<-60||x>674+60||y<-60||y>445+60)return{};
  return std::array<double,3>{x,y,clamp(4+m.r*.55,5.,7.)};
 }
 static std::optional<std::pair<double,double>>moonPose(const catalog::Celestial&m,double hour,double time,int w=674,int h=445){
  if(!std::isfinite(m.ang))return {};double rate=(std::isfinite(m.speed)?m.speed:1.3)/1.3;
  double phase=m.ang*24/(2*3.141592653589793)+time*(2*3.141592653589793/(27.3*24*60))*rate*24/(2*3.141592653589793),local=wrap(hour+phase,24.);
  if(local<6||local>18)return {};double t=(local-6)/12;return std::pair<double,double>{jr(w*(.10+.80*t)),jr(h*.46-std::sin(t*3.141592653589793)*h*.30)};
 }
 template<class Rect>static void sun(double r,RGB tint,double cx,double altitude,double hour,bool halo,Rect rect){
  double h=wrap(hour,24.);if(h<5.5||h>18.5)return;double t=clamp((h-6)/12,0.,1.),arc=std::sin(t*3.141592653589793);if(arc<.02)return;
  int x=jr(wrap(674*(.10+.80*t)-cx*.015,674.)),y=jr(445*.46-arc*445*.30+clamp(altitude/900,0.,1.)*26),vr=std::max(1,jr(r));
  RGB body=colorMix(tint,{255,241,214},.36),core{255,253,242};auto disk=[&](int rr,double a){for(int dy=-rr;dy<=rr;++dy){int hw=jr(std::sqrt(std::max(0,rr*rr-dy*dy)));if(hw>0)rect(x-hw,y+dy,hw*2,1,tint,a);}};
  if(halo&&vr>=4){disk(vr+5,.07);disk(vr+3,.13);}
  for(int dy=-vr;dy<=vr;++dy){int hw=jr(std::sqrt(std::max(0,vr*vr-dy*dy)));if(hw>0)rect(x-hw,y+dy,hw*2,1,dy< -vr*.4?core:dy>vr*.35?tint:body,1.);}
  if(halo&&vr>=4){rect(x,y-vr-3,1,2,tint,1.);rect(x,y+vr+2,1,2,tint,1.);rect(x-vr-3,y,2,1,tint,1.);rect(x+vr+2,y,2,1,tint,1.);}
 }
 static Raster raster(const catalog::Celestial&b){
  if(!catalog::colorHex(b.tint))throw std::runtime_error("Invalid celestial visual tint");Raster out(141,141);Rng rng(b.seed^0x89173u);double phase=rng.next()*6.28,tilt=b.ringTilt?b.ringTilt:-.23,co=std::cos(tilt),si=std::sin(tilt);auto base=startup::rgb(b.tint.c_str()),ringBase=colorMix(base,{228,201,153},.63);std::array<double,16>bands;for(auto&v:bands)v=rng.next()*.26-.12;
  auto swatch=[](RGB c,double light,double warm){return RGB{uint8_t(jr(clamp(c.r*light+(light>1?35*(light-1):0)+warm,0.,255.))),uint8_t(jr(clamp(c.g*light+(light>1?35*(light-1):0),0.,255.))),uint8_t(jr(clamp(c.b*light+(light>1?35*(light-1):0)-warm,0.,255.)))};};
  std::array<RGB,46>palette;std::array<RGB,30>ringPalette;for(size_t i=0;i<palette.size();++i)palette[i]=swatch(base,.29+i*.028,0);for(size_t i=0;i<ringPalette.size();++i)ringPalette[i]=swatch(ringBase,.49+i*.028,3);
  const int B[]={0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5};bool rings=b.rings.value_or(false);
  for(int yy=-37;yy<=37;++yy)for(int xx=-70;xx<=70;++xx){double nx=xx/33.,ny=yy/33.,sp=nx*nx+ny*ny,u=nx*co+ny*si,v=-nx*si+ny*co,q=std::sqrt(u*u+v*v/.051),d=B[wrapi(xx,4)+4*wrapi(yy,4)]/16.-.5;std::optional<RGB>color;
   bool ring=rings&&q>1.23&&q<1.97&&!(q>1.52&&q<1.62)&&!(q>1.85&&q<1.88);
   if(sp<=1){double nz=std::sqrt(1-sp),lat=ny+.145*nx+.09*std::sin(nx*3.5+phase)*nz;int band=int(std::floor(15+lat*10.1+.24*std::sin(lat*16+phase+nx*5)));double pattern=b.kind=="luna"?.06*std::sin(phase+nx*14)*std::cos(ny*11):bands[wrapi(band,16)],light=.48+.73*clamp(-.54*nx-.56*ny+.65*nz,0.,1.)+pattern;
    if(sp>.9&&nz-.7*nx-.6*ny>.56)light+=.13;double shadow=std::hypot(u,(v-.1)/.225);if(rings&&v>0&&shadow>1.26&&shadow<1.85)light-=.21;color=palette[std::clamp(jr((light-.29)/.028+d*.88),0,45)];
   }
   if(ring&&(sp>1||v>=0)){double k=q<1.39?20:q<1.5?13:q<1.75?23:q<1.86?16:11;if(v<0)k-=4;if(u>.6&&u<1.38&&std::abs(v)<.11)k-=5;color=ringPalette[std::clamp(jr(k+d*2),0,29)];}
   if(color){size_t k=(size_t(70+yy)*141+70+xx)*4;out.data[k]=color->r;out.data[k+1]=color->g;out.data[k+2]=color->b;out.data[k+3]=255;}
  }return out;
 }
 bool ready=false,known=false,bodyAtmosphere=true,bodyMoon=false,fortress=false;uint32_t seed=0;std::string id;std::optional<catalog::StellarOrigin>stellar;catalog::Band band;std::optional<catalog::Celestial>solar,parent;std::vector<catalog::Celestial>moons;uint64_t resolves=0,builds=0,age=0,suns=0,parents=0,moonDraws=0;double lastRadius=7,lastAltitude=0;
 // Legacy keeps its literal G/tint.151 derives spectrum/tint ONLY from the
 // explicit saved stellar provenance, never from atlas inspection or terrain.
 RGB tint{255,219,143};std::string type="G";
 using Key=std::tuple<std::string,uint32_t,std::string,bool,double,int>;
 struct Image{JourneyVisual::Sprite sprite;uint64_t age=0;};std::map<Key,Image>images;
 void resolve(uint32_t sysSeed,const std::string&body,const std::optional<catalog::StellarOrigin>&profile={}){
  if(ready&&seed==sysSeed&&id==body&&stellar==profile)return;
  auto system=catalog::originSystem(sysSeed,profile);auto*b=system.find(body);std::optional<catalog::Celestial>nextSolar,nextParent;std::vector<catalog::Celestial>nextMoons;
  if(b){nextSolar=*b;if(b->kind=="luna"&&b->parent){if(auto*p=system.find(*b->parent)){nextSolar=*p;nextParent=*p;}}else if(b->kind=="planeta")for(const auto&m:b->moons)if(auto*p=system.find(m))nextMoons.push_back(*p);}
  type=profile?std::string(1,"KGA"[catalog::originStar(sysSeed,*profile).spec]):"G";tint=profile?startup::rgb(system.starTint.c_str()):RGB{255,219,143};
  seed=sysSeed;id=body;stellar=profile;known=bool(b);bodyMoon=b&&b->kind=="luna";bodyAtmosphere=!bodyMoon;fortress=b&&b->fortress.value_or(false);band=system.band;solar=std::move(nextSolar);parent=std::move(nextParent);moons.swap(nextMoons);ready=true;++resolves;
 }
 template<class Rect>void body(const catalog::Celestial&b,double x,double y,double r,double alpha,Rect rect){
  if(r<1)return;int size=std::max(3,jr(r*141/33));if(size>512)throw std::runtime_error("Celestial visual bounds");Key key{b.kind,b.seed,b.tint,b.rings.value_or(false),b.ringTilt,size};auto it=images.find(key);
  if(it==images.end()){auto raw=raster(b);Raster scaled(size,size);for(int yy=0;yy<size;++yy)for(int xx=0;xx<size;++xx){size_t a=(size_t(std::min(140,int((yy+.5)*141/size)))*141+std::min(140,int((xx+.5)*141/size)))*4,z=(size_t(yy)*size+xx)*4;std::copy_n(raw.data.data()+a,4,scaled.data.data()+z);}
   Image next;next.sprite.set(std::move(scaled));if(images.size()>=24){auto old=std::min_element(images.begin(),images.end(),[](const auto&a,const auto&b){return a.second.age<b.second.age;});images.erase(old);}it=images.emplace(key,std::move(next)).first;++builds;
  }it->second.age=++age;auto emit=[&](double xx,double yy,double w,double h,uint32_t c){rect(xx,yy,w,h,(c&0xffffff00u)|uint32_t(jr((c&255)*alpha)));};it->second.sprite.draw(emit,jr(x-size/2.),jr(y-size/2.),1);
 }
 static std::array<double,3>parentPose(const catalog::Celestial&p,uint32_t terrainSeed,double width,double cx,double altitude){double longitude=2*3.141592653589793*cx/width+(terrainSeed%421)*.1;return {674*(.60+.088*std::cos(longitude)),445*(.235+.042*std::sin(longitude))+clamp(altitude/1000,0.,1.)*8,clamp(445*.096,13.,32.)*(.85+p.r/46.)};}
 template<class Rect>void draw(const World&w,double cx,double altitude,double hour,double time,double light,bool halo,Rect rect){
  lastAltitude=altitude;
  auto rgb=[&](double x,double y,double ww,double hh,RGB c,double a){rect(x,y,ww,hh,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|uint32_t(jr(a*255)));};
  lastRadius=radius(solar?&*solar:nullptr,&band,type);sun(lastRadius,tint,cx,altitude,hour,halo,rgb);++suns;
  if(parent){auto p=parentPose(*parent,w.seed,w.width(),cx,altitude);body(*parent,p[0],p[1],p[2],1,rect);++parents;}
  else for(const auto&m:moons)if(auto p=moonPose(m,hour,time)){double h=wrap(hour,24.),a=h>=7.5&&h<17?clamp(.38-std::max(0.,light-1)*.14,.18,.4):.96;body(m,wrap(p->first-cx*.008,674.),p->second+clamp(altitude/900,0.,1.)*20,clamp(3.5+(m.r-3)*.35,3.5,4.2),a,rect);++moonDraws;}
 }
};
} // namespace vy::expedition
