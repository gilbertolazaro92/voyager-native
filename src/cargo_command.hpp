#pragma once
#include "cargo.hpp"
namespace vy::cargo {
//088 Typed vocabulary shared by two actual owners; not a stock owner or permission token.
enum class Operation {Send,Withdraw,Match,FavoriteEva,FavoriteHold};
struct Change {int n=0;std::string why;bool changed=false;};
inline std::string commandReason(const Inventory&e,const Inventory&h,const Context&c,Operation op,int index,int qty){
 if(op!=Operation::Send&&op!=Operation::Withdraw&&op!=Operation::Match&&op!=Operation::FavoriteEva&&op!=Operation::FavoriteHold)return "unknown";
 if(qty!=1&&qty!=10&&qty!=64)return "amount";
 const auto&v=op==Operation::Withdraw||op==Operation::FavoriteHold?h:e;
 if(op!=Operation::Match&&(!v.index(index)||!v.slots[size_t(index)]))return "empty";
 auto l=link(c);
 if(op==Operation::FavoriteEva)return c.free||c.aboard?"":"ramp";
 if(op==Operation::FavoriteHold)return l.withdraw?"":"cabin";
 return reason(e,h,op==Operation::Send?"send":op==Operation::Withdraw?"withdraw":"match",index,l);
}
inline Change change(Inventory&e,Inventory&h,const Context&c,Operation op,int index,int qty){
 Change r;r.why=commandReason(e,h,c,op,index,qty);if(!r.why.empty())return r;
 if(op==Operation::FavoriteEva||op==Operation::FavoriteHold){(op==Operation::FavoriteEva?e:h).favorite(index);r.changed=true;}
 else{auto moved=execute(e,h,c,op==Operation::Send?"send":op==Operation::Withdraw?"withdraw":"match",index,qty);r.n=moved.n;r.why=std::move(moved.why);r.changed=r.n>0;}
 return r;
}
} // namespace vy::cargo
