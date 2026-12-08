#pragma once
#include "../src/journey_suit_art.hpp"
using namespace vy;
struct Scene125{
 World w;water::Flow water,lava;
 Scene125(){w.seed=125;w.cols=w.rows=64;w.tiles.assign(4096,0);w.surface.assign(64,704);for(int y=44;y<64;++y)for(int x=0;x<64;++x)w.tiles[y*64+x]=1;w.original=w.tiles;water=water::Flow(w);lava=water::Flow(w);lava.lava=true;for(int y=39;y<44;++y)for(int x=0;x<64;++x)(x<20?water:lava).put(y*64+x,y==39?8:16);}
};
