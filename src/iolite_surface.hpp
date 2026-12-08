#pragma once
#include "thermoxite.hpp"
#include "prairie_art.hpp"
#include "catalog_origin.hpp"
#include "expedition_field.hpp"
namespace vy::io {
// Native27 overlay: reuse field050 veins AFTER existing native heat16 reservation.
// Revision1 terrain identity and all pre27 worlds remain untouched.
struct Record {std::vector<field::Vein> veins;};
inline Record generate(const generation::Planet&base,const catalog::Origin&origin,double berth,const heat::Record&hot){
 catalog::validateOrigin(origin,identify(base));if(origin.recipe!=2)throw std::runtime_error("Iolite needs explicitly selected catalogue body");
 heat::validate(hot,base,berth);auto p=base;heat::install(p.world,hot);auto sys=catalog::makeSystem(origin.systemSeed);auto b=catalog::originBody(origin);
 return {field::seedVeins(p,sys,horizons::Surface{b,b.width},berth,std::nullopt)};
}
inline void shape(const Record&r,const World&w){
 if(r.veins.size()>256)throw std::runtime_error("Iolite count exceeds native27 bound");
 std::set<int>cols;
 for(auto&q:r.veins)if(q.tx<0||q.tx>=w.cols||q.ty<0||q.ty>=w.rows||q.top<0||q.top>=w.rows||q.ty<q.top||q.ty>q.top+1||q.variant<0||q.variant>2||q.x!=(q.tx+.5)*TILE||q.y!=q.top*TILE||!cols.insert(q.tx).second)throw std::runtime_error("Invalid iolite deposit shape");
}
inline void validate(const Record&r,const generation::Planet&base,const catalog::Origin&o,double berth,const heat::Record&hot){
 shape(r,base.world);auto expected=generate(base,o,berth,hot);
 if(expected.veins.size()!=r.veins.size())throw std::runtime_error("Iolite deposit count mismatch");
 for(size_t i=0;i<r.veins.size();++i){auto a=r.veins[i],b=expected.veins[i];if(a.tx!=b.tx||a.ty!=b.ty||a.top!=b.top||a.variant!=b.variant)throw std::runtime_error("Iolite placement mismatch");}
}
inline void install(World&w,const Record&r){shape(r,w);for(auto&q:r.veins)w.tiles.at(size_t(q.ty)*w.cols+q.tx)=14;}
inline void write(std::ostream&out,const Record&r){out<<"IOLITE27 1 "<<r.veins.size()<<'\n';for(auto&q:r.veins)out<<q.tx<<' '<<q.ty<<' '<<q.top<<' '<<q.variant<<'\n';}
inline Record read(std::istream&in,const World&w){
 std::string tag;int revision;size_t n;Record r;if(!(in>>tag>>revision>>n)||tag!="IOLITE27"||revision!=1||n>256)throw std::runtime_error("Invalid iolite record");
 for(size_t i=0;i<n;++i){field::Vein q;if(!(in>>q.tx>>q.ty>>q.top>>q.variant))throw std::runtime_error("Truncated iolite deposit");q.x=(q.tx+.5)*TILE;q.y=double(q.top)*TILE;r.veins.push_back(q);}shape(r,w);return r;
}
inline std::optional<drill::Target> facet(const World&w,const Record&r,double x,double y){auto f=field::veinFacet(w,r.veins,x,y);return f?std::optional<drill::Target>{{f->tx,f->ty,14}}:std::nullopt;}
// Original supply_art.oreArt fan geode, using the existing CPU pixel pen.
template<class Emit>void crystal(int variant,double x,double y,Emit emit){
 prairie::Pen<Emit> p{emit,x,y,1,variant==1?-1:1};p.poly({{-11,1},{-8,-4},{-1,-5},{7,-3},{10,1}},"#493c52");
 for(auto q:std::array<std::array<int,3>,3>{{{-7,-8,0},{3,-14+variant,1},{9,-8,2}}}){double u=q[0],v=q[1],b=q[2]==0?-3:0;p.poly({{b,-1},{u-3,v+2},{u+1,v-2},{u+4,v+1},{b+3,-1}},"#4c246c");p.poly({{b,-1},{u-2,v+2},{u+1,v-1},{u+2,v+1}},"#aa54e1");p.line(u-2,v+2,u+1,v-1,"#f3c6ff");p.line(u-1,v+4,u+3,v+2,"#d78af0");}
 p.dot(-6,0,11,2,"#704a76");p.dot(0,-3,4,2,"#b37bd2");
}
template<class Emit>int draw(const World&w,const Record&r,double cx,double cy,double width,double height,Emit emit){
 int count=0;for(auto&q:r.veins){if(w.at(q.tx,q.ty)!=14)continue;double x=jr(wrapDelta(cx,q.x,w.width())),y=jr(w.surfaceAt(q.x)-cy);if(x< -13||x>width+13||y< -4||y>height+17)continue;crystal(q.variant,x,y,emit);++count;}return count;
}
}
