#pragma once
namespace vy::expedition {
// gear_panel1750 index at480x270; PC detail expands to preserve all native
// twelve-line pages verbatim. Field library keeps cabinet_ui's original frame.
struct JourneyNotebooksLayout {
 struct Rect {double x=0,y=0,w=0,h=0;};
 static constexpr Rect close{4,5,22,18},gearClose{442,11,18,17};
 static Rect frame(bool detail){return detail?Rect{12,6,456,258}:Rect{48,33,384,203};}
 static Rect row(int i){return i<7?Rect{56.,71.+i*19,182,17}:Rect{242,71.+(i-7)*31,182,29};}
 static Rect back(bool detail){auto b=frame(detail);return {b.x+8,b.y+b.h-26,76,20};}
 static Rect previous(){return {347,238,30,20};}
 static Rect next(){return {426,238,34,20};}
};
}
