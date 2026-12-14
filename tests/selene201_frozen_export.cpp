// Compile ONLY against extracted ronda-200, not current sources.
#define NOTES200_NO_MAIN
#include "notes200_tests.cpp"
static void put201(const fs::path&root,const std::string&name,const surface::State&s){auto raw=s.save(true,1);std::ofstream(root/(name+".native"))<<raw;std::ofstream(root/(name+".journey"))<<Ar88::encode(*J88::openInitialSurface(raw));}
int main(int argc,char**argv){try{ck(argc==2,"201 frozen scratch");fs::path root=argv[1];auto s=fixture199();put201(root,"notes41",s);auto in=room200("dome");ck(surface::beaconContext(in),"201 prior read");put201(root,"notes41read",in);auto star=galaxy::makeGalaxy(4).stars[0];auto sys=catalog::originSystem(star.seed,Star151{4,0});ck(bool(sys.selene),"201 prior real moon");surface::FreshOrigin f{star.seed,*sys.selene,Star151{4,0},true,true};auto moon=surface::State::open(f.native());put201(root,"moon31",moon);std::cout<<"SELENE201_FROZEN200_PASS\n";return 0;}catch(std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
