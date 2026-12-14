#pragma once
#include "core.hpp"
#include <array>
#include <optional>
namespace vy::habitat163 {
inline constexpr std::array<int,4> FEET{{-41,-25,25,42}};
inline constexpr int HATCH=-56;
struct Site {double x=0,habX=0,oreX=0;};
struct Reservation {double x=0,radius=0;bool inclusive=false;};
// Borrowed terrain with explicit current occupants. No owner, stock, RNG or IO.
struct Snapshot {
 const World&w;double playerX=0,playerY=0,playerWidth=12,shipX=0;
 bool free=true,onGround=true,hab=false,crewBlocked=false;
 std::optional<Site>site;std::optional<double>post;
 std::vector<double>trees,plants,veins;
 std::vector<Reservation>reserved;
 double ground(double x)const{return actorSurface(w,x-playerWidth/2,x+playerWidth/2);}
};
struct Plan {double x=0,y=0,door=0;std::array<double,4>feet{};std::string why;};
inline double range(double worldWidth){if(!std::isfinite(worldWidth)||worldWidth<=0)throw std::runtime_error("Invalid survey viewport");return std::max(76.,std::min(174.,worldWidth*.41));}
inline double offset(double old,double delta,double worldWidth){if(!std::isfinite(old)||!std::isfinite(delta)||std::abs(old)>1e8||std::abs(delta)>1e8)throw std::runtime_error("Invalid survey offset");return clamp(old+delta,-range(worldWidth),range(worldWidth));}
// Original1750 habitat.footprint, with its exact precedence and strict bounds.
inline Plan footprint(const Snapshot&s,double rawX){
 if(!std::isfinite(rawX)||std::abs(rawX)>1e12||s.w.cols<=0||s.w.surface.size()!=size_t(s.w.cols)||!std::isfinite(s.playerX+s.playerY+s.shipX+s.playerWidth)||s.playerWidth<=0)throw std::runtime_error("Invalid survey snapshot");
 Plan p;p.x=wrap(std::floor(rawX+.5),s.w.width());double lo=s.w.height(),hi=0;
 for(int i=-64;i<=54;i+=4){double h=s.w.surfaceAt(p.x+i);lo=std::min(lo,h);hi=std::max(hi,h);}p.y=lo-7;
 for(size_t i=0;i<FEET.size();++i){double x=p.x+FEET[i];p.feet[i]=std::min({s.w.surfaceAt(x-4),s.w.surfaceAt(x),s.w.surfaceAt(x+5)});}
 p.door=s.ground(p.x+HATCH);auto gap=[&](double x){return std::abs(wrapDelta(x,p.x,s.w.width()));};
 if(s.hab||s.crewBlocked)p.why="habExists";
 else if(!s.free||!s.onGround||std::abs(s.playerY-s.ground(s.playerX))>2)p.why="habSurface";
 else if(gap(s.shipX)<160)p.why="habShip";
 else if(gap(s.playerX)<64)p.why="habBoots";
 else if(s.site&&(gap(s.site->x)<177||(wrapDelta(s.site->habX,p.x,s.w.width())>-69&&wrapDelta(s.site->habX,p.x,s.w.width())<275)||gap(s.site->oreX)<74))p.why="habSite";
 else if(std::any_of(s.reserved.begin(),s.reserved.end(),[&](auto r){return r.inclusive?gap(r.x)<=68+r.radius:gap(r.x)<68+r.radius;}))p.why="vBlocked";
 else if(s.post&&gap(*s.post)<95)p.why="habSite";
 else if(hi-(p.y+7)>32||*std::max_element(p.feet.begin(),p.feet.end())-p.y>38||p.door-p.y>32)p.why="habSlope";
 else if(std::abs(s.w.surfaceAt(p.x-76)-p.door)>16||std::any_of(s.plants.begin(),s.plants.end(),[&](double x){return std::abs(wrapDelta(p.x+HATCH,x,s.w.width()))<17;}))p.why="habEntry";
 else if(std::any_of(FEET.begin(),FEET.end(),[&](int d){double x=p.x+d;return !s.w.at(int(std::floor(x/TILE)),int(std::floor((s.w.surfaceAt(x)+TILE+1)/TILE)));}))p.why="habFoot";
 else if(std::any_of(s.trees.begin(),s.trees.end(),[&](double x){return gap(x)<70;}))p.why="habTree";
 else if(std::any_of(s.veins.begin(),s.veins.end(),[&](double x){return gap(x)<66;}))p.why="habVein";
 return p;
}
inline const char*reason(const std::string&why){
 if(why.empty())return "Apoyos y acceso libres";if(why=="habExists")return "Este mundo ya tiene puesto";if(why=="habSurface")return "EVA debe pisar la superficie";
 if(why=="habShip")return "Despeja la rampa de Alondra";if(why=="habBoots")return "Deja espacio para EVA";if(why=="habSite")return "Instalacion en el perimetro";
 if(why=="vBlocked")return "Reserva el acceso a la estructura";if(why=="habSlope")return "Desnivel o acceso excesivo";if(why=="habEntry")return "Despeja la esclusa";
 if(why=="habFoot")return "Suelo hueco bajo un apoyo";if(why=="habTree")return "Arbol en el emplazamiento";if(why=="habVein")return "Hay un filon bajo el casco";return "Emplazamiento no valido";
}
}
