#pragma once
#include "journey.hpp"
namespace vy::expedition {
//155 Read-only per-star historical/proposed widths. No terrain, resources or
// discovery mutation. Presence without a stamp locks the raw historical width.
inline catalog::System surfaceChart(uint32_t seed,const std::optional<catalog::StellarOrigin>&star,const std::vector<catalog::Origin>&origins){
 auto system=catalog::originSystem(seed,star);if(!star)return system;auto records=catalog::object();
 for(const auto&o:origins)if(o.systemSeed==seed&&o.stellar==star){auto entry=catalog::object();if(o.surfaceWidth)catalog::put(entry,"surface",horizons::surfaceStamp(catalog::originSurface(o)));catalog::put(records,o.body.c_str(),entry);}
 return horizons::resolveSurfaces(std::move(system),records).catalogue;
}
inline catalog::System surfaceChart(const Journey&j,uint32_t seed,const std::optional<catalog::StellarOrigin>&star){return surfaceChart(seed,star,j.surfaceOrigins());}
}
