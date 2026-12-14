#pragma once
#include <array>
#include <cmath>
#include <cstdint>
namespace vy::expedition {
// Per draw, presentation only. Uniform deck fade used to round every rectangle.
// Preserve floor(alpha * opacity + .5) exactly, including alpha zero.
class JourneyRectAlpha {
 bool identity_=true;
 std::array<uint8_t,256> alpha_;
public:
 // Caller supplies the existing deckAlpha in [0,1]; no new clamp/semantics.
 void set(double opacity){
  identity_=opacity==1.;
  if(!identity_)for(unsigned i=0;i<256;++i)alpha_[i]=uint8_t(std::floor(i*opacity+.5));
 }
 uint32_t apply(uint32_t rgba)const{
  return identity_?rgba:(rgba&0xffffff00u)|alpha_[rgba&255];
 }
};
} // namespace vy::expedition
