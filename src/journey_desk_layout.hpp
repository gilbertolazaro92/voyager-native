#pragma once
#include "journey_pack_layout.hpp"
#include <algorithm>
#include <optional>
namespace vy::expedition {
//175 Native adaptation of SaveDesk: retain established960x540 input coordinates.
// The artwork is authored at480x270. No file/slot ownership lives here.
struct JourneyDeskLayout {
 using Rect=JourneyPackLayout::Rect;
 static Rect panel(){return {12,12,936,516};}
 static Rect row(int index){return {28,126.+(index%8)*36,904,30};}
 static Rect tool(int index){return index==0?Rect{28,102,300,20}:index==1?Rect{348,102,390,20}:Rect{780,102,152,20};}
 static std::optional<int> hit(double x,double y,int selected,int count){int first=(selected/8)*8;for(int i=first;i<std::min(count,first+8);++i){auto r=row(i);if(x>=r.x&&x<r.x+r.w&&y>=r.y&&y<r.y+r.h)return i;}return {};}
};
}
