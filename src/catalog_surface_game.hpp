#pragma once
#include "catalog_origin.hpp"
#include "expedition_field.hpp"
namespace vy::catalog {
// Native26 surface recipe: original field roster quotas/risk, not complete fieldLayout.
// No probes (sleeping-state policy not yet installed), no garden watch or terrain stamping.
inline std::vector<combat::Robot> surfaceRoster(const generation::Planet&p,double landing,const Origin&o){
 auto b=originBody(o);validateOrigin(o,identify(p));
 if(o.recipe==1)return {};
 return field::createRoster(p.world,b,ship::foot(p.world,landing),std::nullopt);
}
}
