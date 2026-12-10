#pragma once
#include "iolite_surface.hpp"
namespace vy::vesper {
inline constexpr int TILE_ID=16,YIELD=4;
struct Geode {int tx=0,ty=0,face=0,variant=0,matrix=3;double x()const{return (tx+.5)*TILE;}double y()const{return (ty+.5)*TILE;}};
inline bool operator==(const Geode&a,const Geode&b){return a.tx==b.tx&&a.ty==b.ty&&a.face==b.face&&a.variant==b.variant&&a.matrix==b.matrix;}
struct Record {std::vector<Geode> geodes;};
inline bool host(int tile){return tile==3||tile==5||tile==7||tile==8;}
// Exact original114 algorithm from guide1.6.14 seedVesperite, on native immutable
// natural+existing geology input. Never call this to mutate a restored world.
inline Record seed(World&w,const std::vector<int16_t>&heights,const catalog::Celestial&body,int baseWidth){
 Record out;if(body.kind!="planeta"&&body.kind!="luna")return out;
 if(heights.size()!=size_t(w.cols)||baseWidth<=0)throw std::runtime_error("Invalid geode recipe");
 int quota=int(horizons::scaledQuota(1,{body,baseWidth}));if(quota<0||quota>64)throw std::runtime_error("Geode quota bound");
 Rng rng(body.seed^(uint32_t(w.cols)*0x9e3779b1u)^0x6d2b79f5u);
 if(!quota||w.rows-4<=14)return out;
 constexpr int dx[]={0,0,-1,1},dy[]={-1,1,0,0};
 for(int tries=0;tries<quota*2400&&out.geodes.size()<size_t(quota);++tries){
  int tx=int(std::floor(rng.next()*w.cols)),from=std::max(int(heights[tx])+12,12),span=w.rows-4-from;if(span<1)continue;
  int ty=from+int(std::floor(rng.next()*span)),tile=w.at(tx,ty);if(!host(tile))continue;
  std::vector<int>open;for(int k=0;k<4;++k)if(w.at(tx+dx[k],ty+dy[k])==0)open.push_back(k);if(open.empty())continue;
  double x=(tx+.5)*TILE;if(std::abs(wrapDelta(w.spawnX,x,w.width()))<180)continue;
  bool close=false;for(const auto&q:out.geodes)if(std::hypot(wrapDelta(q.x(),x,w.width())/TILE,q.ty-ty)<22){close=true;break;}if(close)continue;
  Geode q{tx,ty,open[size_t(std::floor(rng.next()*open.size()))],int(std::floor(rng.next()*3)),tile};w.tiles[size_t(ty)*w.cols+tx]=TILE_ID;out.geodes.push_back(q);
 }return out;
}
inline void shape(const Record&r,const World&w){
 if(r.geodes.size()>64)throw std::runtime_error("Too many geodes");std::set<int>seen;
 for(const auto&q:r.geodes)if(q.tx<0||q.tx>=w.cols||q.ty<0||q.ty>=w.rows||q.face<0||q.face>3||q.variant<0||q.variant>2||!host(q.matrix)||!seen.insert(q.ty*w.cols+q.tx).second)throw std::runtime_error("Invalid geode shape");
}
inline Record generate(const generation::Planet&base,const catalog::Origin&o,double berth,const heat::Record&hot,const io::Record&io){
 catalog::validateOrigin(o,identify(base));if(o.recipe!=2)throw std::runtime_error("Geodes need explicit natural catalogue origin");
 heat::validate(hot,base,berth);io::validate(io,base,o,berth,hot);auto w=base.world;heat::install(w,hot);io::install(w,io);
 return seed(w,base.heights,catalog::originSurface(o).body,base.options.baseWidth?base.options.baseWidth:base.options.width);
}
inline void validate(const Record&r,const generation::Planet&base,const catalog::Origin&o,double berth,const heat::Record&hot,const io::Record&io){shape(r,base.world);if(r.geodes!=generate(base,o,berth,hot,io).geodes)throw std::runtime_error("Geode identity or placement mismatch");}
inline void install(World&w,const Record&r){shape(r,w);for(const auto&q:r.geodes)w.tiles[size_t(q.ty)*w.cols+q.tx]=TILE_ID;}
inline void write(std::ostream&out,const Record&r,int layout){out<<"GEODES30 1 "<<layout<<' '<<r.geodes.size()<<'\n';for(const auto&q:r.geodes)out<<q.tx<<' '<<q.ty<<' '<<q.face<<' '<<q.variant<<' '<<q.matrix<<'\n';}
inline Record read(std::istream&in,const World&w,int&layout){std::string tag;int revision;size_t n;Record r;if(!(in>>tag>>revision>>layout>>n)||tag!="GEODES30"||revision!=1||(layout!=27&&layout!=28&&layout!=29)||n>64)throw std::runtime_error("Invalid complete native30 geology");for(size_t i=0;i<n;++i){Geode q;if(!(in>>q.tx>>q.ty>>q.face>>q.variant>>q.matrix))throw std::runtime_error("Truncated geode");r.geodes.push_back(q);}shape(r,w);return r;}
inline std::optional<drill::Target>facet(const World&w,const Record&r,double x,double y){for(const auto&q:r.geodes)if(w.at(q.tx,q.ty)==TILE_ID&&std::abs(wrapDelta(q.x(),x,w.width()))<=10&&y>=q.y()-14&&y<=q.y()+7)return drill::Target{q.tx,q.ty,TILE_ID};return {};}
template<class Emit>void crystal(const Geode&q,double x,double y,Emit emit){
 prairie::Pen<Emit>p{emit,x,y,1,q.face==3||q.variant==1?-1:1};
 p.poly({{-8,5},{-6,2},{-2,1},{0,3},{3,1},{7,3},{9,6},{5,8},{-5,8}},"#153a40");
 p.poly({{-3,3},{-5,-3},{-2,-11},{1,-14},{4,-8},{3,2},{1,5}},"#245b60");p.poly({{-3,1},{-4,-3},{-2,-9},{0,-11},{0,1}},"#39a69a");p.line(-2,-9,0,-12,"#9bf1d6");
 p.poly({{-7,4},{-8,0},{-6,-5},{-3,-2},{-3,3}},"#205158");p.line(-7,0,-6,-4,"#58cbbb");p.poly({{3,3},{4,-2},{7,-7},{9,-5},{8,2},{6,5}},"#28716f");p.line(6,-3,8,-6,"#8ae5cc");p.dot(-1,-6,2,2,"#e8b879");p.dot(0,-6,1,1,"#fff0bd");
}
template<class Emit>int draw(const World&w,const Record&r,double cx,double cy,double width,double height,Emit emit){int n=0;for(const auto&q:r.geodes){if(w.at(q.tx,q.ty)!=TILE_ID)continue;double x=jr(wrapDelta(cx,q.x(),w.width())),y=jr(q.y()-cy);if(x< -18||x>width+18||y< -18||y>height+18)continue;crystal(q,x,y,emit);++n;}return n;}
} // namespace vy::vesper
