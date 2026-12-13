#pragma once
namespace vy::expedition {
// Original1750 galaxy_ui + atlas_chart, 480x270; native safety actions retained.
struct JourneyNavigationLayout {
 struct Rect {double x=0,y=0,w=0,h=0;};
 static constexpr Rect system{49,42,382,185},natural{50,31,380,207};
 static constexpr Rect close{403,3,69,18},previous{8,243,39,19},next{51,243,39,19};
 static constexpr Rect port{94,243,68,19},route{166,243,68,19},inspect{238,243,84,19},code{326,243,70,19},sol{400,243,72,19};
 // Native-only origin/first-leg operations stay consultative, inside sidecard.
 static constexpr Rect origin{335,215,64,18},first{403,215,64,18};
 static constexpr Rect back{57,200,65,21},prepare{198,200,84,21};
 static constexpr Rect bodyPrevious{428,240,20,21},bodyNext{453,240,20,21};
 static constexpr Rect jumpCancel{57,200,130,21},jumpConfirm{293,200,130,21};
 static constexpr Rect naturalCancel{59,214,174,19},naturalConfirm{247,214,174,19};
};
}
