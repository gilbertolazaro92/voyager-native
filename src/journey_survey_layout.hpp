#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
namespace vy::expedition {
// Original1750 supplyPanel plan header and four footer controls,480x270.
struct JourneySurveyLayout {
 struct Rect{double x=0,y=0,w=0,h=0;};
 static Rect header(double textWidth){double w=std::min(470.,std::max(215.,textWidth+15));return {std::floor((480-w)/2),4,w,31};}
 static constexpr Rect left{129,245,29,21},right{161,245,29,21},cancel{193,245,78,21},build{274,245,78,21};
 static Rect kit(size_t slot){return {4+59.*(slot%8),187+18.*(slot/8),57,16};}
 static Rect system(int i){return {4+158.*i,225,156,15};}
};
}
