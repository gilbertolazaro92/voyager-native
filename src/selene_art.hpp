#pragma once
#include "selene_record.hpp"
namespace vy::selene201 {
// Desktop adaptation: independent legs and pad segments follow the real terrain.
// No collision/terrain edits and no synthetic second habitat/interior authority.
template<class Emit>void draw(const World&w,const Record&o,double cx,double cy,double width,double height,Emit emit){
 auto X=[&](double x){return jr(wrapDelta(cx,x,w.width()));};auto Y=[&](double x){return jr(w.surfaceAt(x)-cy);};double hx=X(o.habX);if(hx> -200&&hx<width+200){
 const int starts[]={0,13,58,100},sizes[]={13,45,42,60};double previous=0;
 for(int k=0;k<4;++k){double left=o.habX+starts[k],right=left+sizes[k]-6,base=std::min(Y(left+5),Y(right))-2,top=base-49;prairie::Pen<Emit>p{emit,hx+starts[k],top,1,1};
  for(double wx:{left+5,right}){double x=X(wx),y=Y(wx);emit(x-1,base-8,4,std::max(9.,y-base+10),"#414959");emit(x,base-7,1,std::max(8.,y-base+8),"#a59a8e");emit(x-3,y-2,9,3,"#484c59");}
  if(k==0){p.line(5,4,5,42,"#515568",3);p.poly({{0,1},{4,3},{12,12},{7,15},{1,10}},"#b5aaba");p.dot(7,-6,3,3,o.online?"#b9f4d6":"#5c6670");}
  else if(k==3){p.line(10,23,6,48,"#515568",3);p.line(44,20,40,46,"#515568",3);p.poly({{0,23},{40,18},{57,27},{10,33}},"#41495e");p.poly({{3,24},{39,20},{51,27},{11,30}},"#636f8b");for(int i=0;i<6;++i)p.line(7+i*7,23-i*.5,14+i*7,30-i*.5,"#929ab2");}
  else{p.poly({{0,24},{7,15},{sizes[k]-12.,15},{sizes[k]-3.,23},{sizes[k]-2.,42},{0,42}},"#515568");p.dot(3,24,sizes[k]-9,16,"#8e8a9b");for(int i=5;i<sizes[k]-4;i+=10)p.dot(i,23,2,20,"#515568");p.dot(12,29,9,5,o.online?"#ffd598":"#89999d");p.dot(0,42,sizes[k],4,"#41495e");}
  if(k)p.line(-3,previous-top+40,1,41,"#73748a",3);previous=top;
 }
 }
 double pad=X(o.x);if(pad> -100&&pad<width+100)for(int c=int(std::floor((o.x-88)/TILE));c<=int(std::floor((o.x+87)/TILE));++c){double start=std::max(o.x-88,c*TILE),end=std::min(o.x+88,(c+1)*TILE),y=Y((c+.5)*TILE);emit(X(start),y-3,end-start,3,"#878496");emit(X(start),y, end-start,3,"#515369");if(o.online)emit(X(start)+3,y-4,3,1,"#9df3d5");}
 double x=X(o.terminalX),y=Y(o.terminalX);if(x> -25&&x<width+25&&y> -10&&y<height+40){prairie::Pen<Emit>p{emit,x,y,1,1};p.dot(-10,-3,21,3,"#444852");p.dot(-3,-19,6,16,"#5a6067");p.dot(-8,-23,16,8,"#273341");p.dot(-6,-21,12,4,o.online?"#97f4d5":"#eac181");p.dot(-1,-11,3,2,"#d9af8c");}
 if(hasVein(w,o)){double ox=X((o.tx+.5)*TILE),oy=jr(o.ty*TILE-cy);if(ox> -16&&ox<width+16&&oy> -5&&oy<height+20){prairie::Pen<Emit>p{emit,ox,oy,1,1};p.poly({{-7,0},{-5,-7},{-1,-12},{2,-6},{6,-9},{7,0}},"#b58ad8");p.line(-5,-6,-1,-11,"#f2dcff");p.line(2,-5,5,-8,"#d8b4f4");}}
}
}
