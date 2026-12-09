#pragma once
#include <array>
#include <stdexcept>
//098 Derived immutable mechanics, never a second equipment/resource owner.
// No arbitrary caller-supplied maxima, serialized profile, or stat setters.
namespace vy::suit {
class Capabilities {
 std::array<int,6> ranks_{};int mine_=0;
 explicit Capabilities(const std::array<int,6>&r,int mine):ranks_(r),mine_(mine){}
public:
 Capabilities()=default;
 static Capabilities fromLevels(const std::array<int,6>&r,int mine=0){
  for(int n:r)if(n<0||n>3)throw std::runtime_error("Invalid EVA capability rank");
  if(mine<0||mine>2)throw std::runtime_error("Invalid mining capability rank");
  return Capabilities(r,mine);
 }
 const std::array<int,6>&levels()const{return ranks_;}
 int maxHealth()const{return 100+20*ranks_[0];}
 int maxShield()const{return 100+20*ranks_[1];}
 double walkFactor()const{return (100+10*ranks_[2])/100.;}
 double flightFactor()const{return (100+10*ranks_[3])/100.;}
 int maxJet()const{return 100+20*ranks_[4];}
 double miningFactor()const{return 1+.25*mine_;}
 int miningLevel()const{return mine_;}
 int shots()const{return 8+2*ranks_[5];}
};
} // namespace vy::suit
