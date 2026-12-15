#pragma once
#include "world_generation.hpp"
#include <cstdint>
#include <new>
namespace vy {
//216 Ephemeral occupancy for a batch, NOT a retained model cache. Callers build
// from their current collection and publish neither this mask nor model pointers.
// Native planting truncates x/TILE; native berth floors x/16. Preserve BOTH,
// including out-of-range raw columns: never wrap an external tree coordinate.
class FloraColumns216 {
 public:
 enum class Rule {Plant, Berth};
 static constexpr int maxColumns=1048576;
 private:
 std::vector<uint64_t> bits_;
 int columns_=0;
 public:
 FloraColumns216(int columns,const std::vector<generation::Tree>&trees,Rule rule) {
  // Geometry outside the optional memory budget uses the exact allocation-free
  // fallback. Empty masks are useful too: staged garden append fills them live.
  if(columns<=0||columns>maxColumns)return;
  try{bits_.assign((size_t(columns)+63)/64,0);}
  catch(const std::bad_alloc&){return;}
  columns_=columns;
  for(const auto&t:trees)if(!t.cut)
   mark(rule==Rule::Plant?int(t.x/TILE):int(std::floor(t.x/16.)));
 }
 bool ready()const{return columns_>0;}
 size_t bytes()const{return bits_.size()*sizeof(uint64_t);}
 bool contains(int column)const {
  return column>=0&&column<columns_&&(bits_[size_t(column)/64]&(uint64_t(1)<<(column%64)));
 }
 void mark(int column) {
  if(column>=0&&column<columns_)bits_[size_t(column)/64]|=uint64_t(1)<<(column%64);
 }
};
} // namespace vy
