#pragma once
#include "beacon_runtime.hpp"
#include "strata.hpp"
namespace vy::surface {
// Prepare independent sky values BEFORE any Return resource/frame publication.
// Only Native40 online receivers opt into the flight continuation; no new world,
// current-stock setter, renderer callback or changed legacy39 flight clock.
struct BeaconFlightSky {weather::Field weather;beacon198::Record beacon;double clock=0;};
inline std::optional<BeaconFlightSky> prepareBeaconFlightSky(const State&s,double dt,double x,double blend){
 if(!s.beacon||!s.beacon->signals||!beacon198::online(*s.beacon))return {};
 BeaconFlightSky n{s.weather,*s.beacon,s.clock+dt};Strata climate;climate.p=&s.world;constexpr uint8_t ids[]={BIO_TEMPLATE,BIO_DESERT,BIO_TUNDRA,BIO_VOLCANIC,BIO_CRYSTAL,BIO_BARREN,BIO_PRAIRIE,BIO_HOT_WASTE,BIO_ICE_WASTE,BIO_REGOLITH};for(auto b:s.vegetation->nativeBiomes)climate.biomes.push_back(ids[int(b)]);
 n.weather.step(s.world,dt,s.cameraX,s.cameraY,weather::fromVisual(climate.mixAt(x)),0);beacon199::snow(n.beacon,n.weather,true,blend);return n;
}
inline void publishBeaconFlightSky(State&s,BeaconFlightSky n)noexcept{
 static_assert(std::is_nothrow_move_assignable_v<weather::Field>);static_assert(std::is_nothrow_move_assignable_v<beacon198::Record>);
 s.weather=std::move(n.weather);*s.beacon=std::move(n.beacon);s.clock=n.clock;
}
}
