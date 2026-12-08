//108 Focused i686 regression of the latest stock/current-resource consumer.
// The independent114 oracle is reused unchanged, not regenerated.
#define VY107_NO_MAIN
#include "reference107_tests.cpp"
int main(int argc,char**argv){try{
 oracle107();book107();economic107();
 char name[]="consumer108",small[]="--small";char*args[]={name,small};ck(return96_regression103(2,args)==0,"108 immediate096consumer");
 if(argc>1){
  auto d=fs::absolute(argv[1]);fs::create_directories(d);
  auto station=Ar88::decode(disk88("qa/evidence107/native/sdl-evidence/final.vyjourney"));
  auto original=Ar88::encode(*station);ck(station->evaStock().count(items::VESPERITA)==10,"108 station demo from tested107F5fixture");put88(d/"estacion.vyjourney",original);
  Adapter88 a{*station};a.close();release(a);ck(station->acceptDeparture()&&station->beginReturn(),"108 fixture departslegitimately");station->stepFlight(1);station->stepFlight(1);land93(*station);
  auto returned=Ar88::encode(*station);ck(Ar88::encode(*Ar88::decode(returned))==returned,"108 currentreturn demoreloads");put88(d/"regreso.vyjourney",returned);put88(d/"origen.native",native107());put88(d/"journey.vyjourney",Ar88::encode(*J88::open(native107())));
 }
 std::cout<<"HARDWARE108_REGRESSION_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" ORIGINAL114_CASES=5120 NO_NEW_GEOLOGY_EVA=1\n";return 0;
}catch(const std::exception&e){alloc103::track=false;std::cerr<<e.what()<<'\n';return 1;}}
