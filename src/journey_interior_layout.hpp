#pragma once
#include <cstddef>
namespace vy::expedition {
struct JourneyInteriorLayout {
 struct Rect {double x=0,y=0,w=0,h=0;};
 static constexpr Rect name{72,48,336,173},chest{65,46,350,178},locker{4,5,472,260},gateHeader{25,5,430,13},gateRack{25,198,430,68};
 static constexpr Rect nameSpace{79,198,78,18},nameDelete{159,198,78,18},nameApply{239,198,78,18},nameCancel{319,198,78,18};
 static constexpr Rect chestClose{74,196,108,21},lockerClose{402,9,68,18};
 static Rect letter(size_t i){return {79+32.*(i%10),91+18.*(i/10),30,16};}
 static Rect system(int i){return {108+90.*i,244,84,16};}
 static Rect chestCell(int slot){return {74+83.*(slot%4),91+49.*(slot/4),80,46};}
 static Rect take(int slot,bool stack){auto a=chestCell(slot);return {a.x+(stack?40:2),a.y+29,38,14};}
 static Rect lockerCell(bool eva,int slot){int column=eva?1+slot/8:0;return {9+156.*column,48+24.*(slot%8),150,22};}
 static Rect lockerAction(bool eva,int slot,int op){auto a=lockerCell(eva,slot);return {a.x+1+50.*op,a.y+10,48,12};}
 static Rect code(int i){return {29+142.*i,223,138,25};}
};
}
