#pragma once
#include <array>
#include <stdexcept>
//098 Derived immutable mechanics, never a second equipment/resource owner.
// No arbitrary caller-supplied maxima, serialized profile, or stat setters.
namespace vy::suit {
class Capabilities {
 std::array<int,6> ranks_{};
 explicit Capabilities(const std::array<int,6>&r):ranks_(r){}
public:
 Capabilities()=default;
 static Capabilities fromLevels(const std::array<int,6>&r){
  for(int n:r)if(n<0||n>3)throw std::runtime_error("Invalid EVA capability rank");
  return Capabilities(r);
 }
 const std::array<int,6>&levels()const{return ranks_;}
 int maxHealth()const{return 100+20*ranks_[0];}
 int maxShield()const{return 100+20*ranks_[1];}
 double walkFactor()const{return (100+10*ranks_[2])/100.;}
 double flightFactor()const{return (100+10*ranks_[3])/100.;}
 int maxJet()const{return 100+20*ranks_[4];}
 int shots()const{return 8+2*ranks_[5];}
};
} // namespace vy::suit
