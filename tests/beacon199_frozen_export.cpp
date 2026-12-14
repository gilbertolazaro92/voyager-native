// Compile ONLY against an extracted ronda-198 tree, not current sources.
#define main exportLegacy198
#include "home197_frozen_export.cpp"
#undef main
int main(int argc,char**argv){try{if(exportLegacy198(argc,argv))return 1;fs::path root=argv[1];for(auto g:{0u,4u}){int index=g?0:28;auto star=galaxy::makeGalaxy(g).stars[index];surface::FreshOrigin f{star.seed,"P3",catalog::StellarOrigin{g,index},true,true};auto s=surface::State::open(f.native());if(!s.beacon)throw std::runtime_error("Frozen198 no beacon");auto&q=s.beacon->site;put197(root,"beacon"+std::to_string(g)+"field39",s);s.world.mine(q.end,q.row-1);s.world.mine(q.end,q.row);q.stage="carried";put197(root,"beacon"+std::to_string(g)+"carried39",s);q.stage="online";s.weather.active=false;s.weather.t=7;s.weather.next=25;s.weather.intensity=.2;put197(root,"beacon"+std::to_string(g)+"online39",s);}std::cout<<"BEACON199_FROZEN198_PASS\n";return 0;}catch(std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
