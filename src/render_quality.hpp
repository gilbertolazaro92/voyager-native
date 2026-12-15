#pragma once
#include "quality.hpp"
#include <cmath>
#include <stdexcept>
namespace vy {
//210 A presentation-only override; existing callers keep the exact preset object.
inline const Quality& renderQuality(int preset,const Quality*override=nullptr){
 if(preset<0||preset>5)throw std::runtime_error("Invalid visual preset");
 const auto&q=override?*override:qualities[preset];
 if(q.clouds<0||q.clouds>3||q.ridges<0||q.ridges>3||q.stars<0||q.stars>150||q.maxParticles<0||q.maxParticles>220||q.variants<1||q.variants>3||!std::isfinite(q.particles)||q.particles<0||q.particles>2)throw std::runtime_error("Invalid visual profile");
 return q;
}
}
