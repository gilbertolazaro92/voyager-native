// Current103 surface readback/fixtures with the EXISTING106 service-aware
// consumer adapter, not the historical pre106 assertion of a frozen tool clock.
#include "../qa/return106-support.cpp"
int main(){try{
 for(int v=25;v<=29;++v){
  auto j=fromNative103(v);surface103(*j);auto env=environment103(*j);
  j->stepFlight(1);j->stepFlight(1);ck(j->primary(),"109 native real landing");
  for(int n=0;n<4000&&!j->returning().cargoReady();++n){j->stepFlight(.025);if(n%211==0)surface103(*j);}
  surface103(*j);ck(j->returning().cargoReady()&&environment103(*j)==env,"109 complete Native25to29 environment unchanged during current captive flight");reload103(j);
 }
 auto paid=returnedSuit98();surface103(*paid);ck(paid->returning().surface().capabilities().maxJet()==120,"109 complete materialization uses current paid capabilities, not old Native");reload103(paid);
 auto j=purchasedReturn96();land93(*j);surface103(*j);auto raw=Ar88::encode(*j);auto env=environment103(*j);
 failure103(raw,[](J88&){},[](J88&j){return j.cargoChange(Op88::FavoriteEva,coreSlot89(j)).changed;});
 failure103(raw,[](J88&){},[](J88&j){return j.cargoChange(Op88::Withdraw,31,64).changed;});
 failure103(raw,[](J88&){},[](J88&j){return j.reactorChange(true,coreSlot89(j)).changed;});
 ck(j->reactorChange(true,coreSlot89(*j)).changed,"109 legitimate install");surface103(*j);raw=Ar88::encode(*j);
 failure103(raw,[](J88&j){ck(j.systems(true),"109 actual charge card");},[](J88&j){return j.reactorChange(false).changed;});
 ck(j->systems(true)&&j->reactorChange(false).n==60,"109 full joint recharge");surface103(*j);conserved96(*j);ck(environment103(*j)==env,"109 all current resource operations retain complete materialized environment");reload103(j);
 auto spent=load93();land93(*spent);surface103(*spent);ck(spent->evaStock().count(2)==7&&spent->returning().trajectory().evaStock().count(2)==67,"109 stale history never becomes current stock");
 ck(spent->cargoChange(Op88::FavoriteEva,3).changed&&spent->systems(true)&&spent->reactorChange(false).n==7,"109 only current7 can be spent");surface103(*spent);reload103(spent);ck(!spent->evaStock().count(2),"109 no history resurrection");
 std::cout<<"RETURN_SURFACE109_REGRESSION_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" NATIVE25_TO29=1 CURRENT103_WITH_EXISTING106_ADAPTER=1\n";return 0;
}catch(const std::exception&e){alloc103::track=false;std::cerr<<"RETURN_SURFACE109_REGRESSION_FAIL "<<e.what()<<'\n';return 1;}}
