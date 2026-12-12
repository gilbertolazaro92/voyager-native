#pragma once
#include "inventory.hpp"
#include "habitat_visit.hpp"
namespace vy::habitat166 {
// Disjoint ephemeral roomChest discriminant; 0/1 remain vestige chests.
inline constexpr int OPEN=2;
inline bool near(const habitat165::Visit*a,bool hab,bool free,bool recovering){return a&&a->bunk&&hab&&free&&!recovering&&std::abs(a->x-186)<=25;}
inline void validate(const Inventory&v){if(v.slots.size()!=8||!v.valid()||v.stockEpoch)throw std::runtime_error("Invalid per-world N01 locker");}
// 2 take, 3 put, 4 protect/unprotect locker, 5 protect/unprotect EVA.
inline int change(Inventory&bag,Inventory&locker,int operation,int slot,int qty){
 if(operation<2||operation>5||qty<1||qty>64)return -1;
 auto&from=(operation==2||operation==4)?locker:bag;
 if(!from.index(slot)||!from.slots[size_t(slot)])return -1;
 if(operation>=4){from.favorite(slot);return 1;}
 if(operation==2&&bag.stockEpoch>=9007199254740991ULL)return -1;
 int n=from.transferAt(slot,operation==2?bag:locker,qty);locker.stockEpoch=0;return n;
}
}
