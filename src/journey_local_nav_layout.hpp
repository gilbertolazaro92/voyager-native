#pragma once
namespace vy::expedition {
// Original1750 starmap_ui and return_panel geometry at480x270. No travel data.
struct JourneyLocalNavLayout {
 struct Rect {double x=0,y=0,w=0,h=0;};
 static constexpr Rect mapClose{6,245,67,21},mapPrevious{76,245,24,21},mapNext{103,245,24,21},mapTravel{385,245,89,21};
 static constexpr Rect signalPanel{52,39,376,192},signalPrevious{62,184,26,18},signalNext{392,184,26,18};
 static constexpr Rect signalGuide{62,207,116,19},signalCollect{182,207,116,19},signalClose{302,207,116,19};
 // Native per-star index adds two read-only links below the original card.
 static constexpr Rect signalAtlas{52,240,184,20},signalOrbit{244,240,184,20};
};
}
