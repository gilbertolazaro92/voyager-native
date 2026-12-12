#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
namespace vy::expedition {
// hud.renderPause and slots_ui.renderSlotConfirm 1.7.50. Logical 480x270.
// Ten native operations per page; operation indices/order never change.
// Pause uses the original at height236, reserving34px for PC feedback below.
struct JourneyPauseLayout {
 struct Rect {double x=0,y=0,w=0,h=0;};
 static constexpr size_t rows=10;
 size_t first=0,count=0;int stride=24;Rect plate;
 static JourneyPauseLayout fit(size_t total,size_t selected,bool disabled){
  JourneyPauseLayout l;l.first=(selected/rows)*rows;l.count=std::min(rows,total>l.first?total-l.first:0);
  l.stride=l.count?std::min(disabled?30:24,int(198/l.count)):24;
  double ph=l.count*l.stride+24;l.plate={127,std::floor((236-ph)/2),227,ph};return l;
 }
 Rect row(size_t index)const{if(index<first||index>=first+count)return {};return {plate.x+5,plate.y+20+(index-first)*stride,217,double(stride-1)};}
 static constexpr Rect confirmPlate{130,95,220,80};
 // Native index0 is destructive, index1 cancel; original places cancel on left.
 static Rect confirm(size_t index){return {index==1?152.:244.,149,84,18};}
};
}
