#pragma once
#include <cstddef>
namespace vy::expedition {
// inv_ui.js1750 at logical480x270, independent of the historical world viewport.
// PC amount commands remain1/10/64; unsupported move/sort/exact are not offered.
struct JourneyPackLayout {
 struct Rect{double x=0,y=0,w=0,h=0;};
 static constexpr Rect panel{34,28,412,214},close{417,30,24,15},eva{43,50,43,16},hold{89,50,67,16},page{160,50,53,16};
 static Rect slot(size_t n){n%=16;return {43+double(n%4)*33,70+double(n/4)*33,31,31};}
 static Rect amount(int n){return {209+double(n)*68,98,n==2?68.:66.,18};}
 static Rect action(int n){return {185+double(n%2)*127,120+double(n/2)*20,n%2?125.:124.,18};}
 static Rect system(int n){return {43+double(n)*99,220,96,16};}
};
}
