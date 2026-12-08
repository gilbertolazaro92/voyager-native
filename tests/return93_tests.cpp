#include "return93_support.hpp"
int main(int argc,char**argv){try{
 const bool small=argc>1&&std::string(argv[1])=="--small";
 auto j=load93();auto totals=totals93(*j);auto extra=nonstock93(*j);auto history=j->returning().trajectory().retainedSurface();auto tiles=j->returning().trajectory().world().tiles;
 auto e=j->evaStock().slots,h=j->holdStock().slots;ck(e[3]&&e[3].n==7&&e[3].favorite,"93 original paid-upgrades fixture retains only protected7; oldNative has more");
 auto untouched=[&]{ck(j->evaStock().slots==e&&j->holdStock().slots==h,"93 refusal preserves both inventories");};
 for(auto op:{Op93::Send,Op93::Withdraw,Op93::Match,Op93::FavoriteEva,Op93::FavoriteHold}){ck(!j->cargoReason(op,0).empty()&&!j->cargoChange(op,0).changed,"93 transit denies every cargo operation");}untouched();ck(!cargo::link(j->cargoContext()).withdraw&&!cargo::link(j->cargoContext()).deposit,"93 transit has no cargo link");
 j->stepFlight(1);j->stepFlight(1);ck(!j->returning().cargoReady()&&!j->cargoChange(Op93::FavoriteEva,0).changed,"93 actual orbit does not grant cabinstock authority");untouched();ck(j->primary(),"93 real return descent");
 std::set<std::string>phases;
 for(int n=0;n<4000&&!j->returning().trajectory().ship().seated();++n){auto p=j->returning().trajectory().ship().phase;if(phases.insert(p).second){ck(!j->cargoChange(Op93::Send,0,10).changed&&!j->cargoChange(Op93::FavoriteHold,0).changed,"93 maneuvers deny transfers and favorites");}j->stepFlight(.025);}
 for(int n=0;n<100&&!j->returning().cargoReady();++n)j->stepFlight(.025);
 ck(j->returning().cargoReady()&&cargo::link(j->cargoContext()).kind=="cabin","93 only actual stable closed landing gives cabin link");untouched();
 for(auto args:{std::pair{-1,1},std::pair{32,1},std::pair{0,2}})ck(!j->cargoChange(Op93::Send,args.first,args.second).changed,"93 invalid index and quantity rejected");ck(!j->cargoChange(static_cast<Op93>(99),0).changed,"93 forged operation rejected");
 ck(!j->cargoChange(Op93::Send,3,10).changed,"93 initial protected ore cannot move");ck(j->cargoChange(Op93::FavoriteEva,3).changed,"93 explicit unprotect actual stock");
 const int id=e[3].id;auto moved=j->cargoChange(Op93::Send,3,10);ck(moved.changed&&moved.n==7&&!j->evaStock().slots[3],"93 independent qty10 clamps to actual7 not historical60");ck(j->holdStock().count(id)==[&]{int n=0;for(auto&s:h)if(s&&s.id==id)n+=s.n;return n;}()+7,"93 independent exact hold increment7");
 ck(totals93(*j)==totals&&nonstock93(*j)==extra,"93 first transfer conserves all materials and noninventory resources");
 int target=-1;for(size_t i=0;i<j->holdStock().slots.size();++i)if(j->holdStock().slots[i]&&j->holdStock().slots[i].id==id&&!j->holdStock().slots[i].favorite){target=int(i);break;}ck(target>=0,"93 sent stack has actual destination");
 ck(j->cargoChange(Op93::FavoriteHold,target).changed&&!j->cargoChange(Op93::Withdraw,target,1).changed,"93 held favorites protect returned stock");ck(j->cargoChange(Op93::FavoriteHold,target).changed&&j->cargoChange(Op93::Withdraw,target,64).n==7,"93 unprotect then qty64 clamps7");
 ck(j->cargoChange(Op93::FavoriteEva,0).changed&&!j->cargoChange(Op93::Send,0,1).changed,"93 EVA favorite protects source");ck(j->cargoChange(Op93::FavoriteEva,0).changed,"93 unprotect actual EVA pile");
 ck(j->cargoChange(Op93::Send,0,1).n==1,"93 quantity1");ck(j->cargoChange(Op93::Match,0).changed,"93 coincident free stacks use current bags");
 ck(totals93(*j)==totals&&nonstock93(*j)==extra,"93 all operations conserve every item/nonstock field");ck(j->returning().trajectory().retainedSurface()==history&&j->returning().trajectory().world().tiles==tiles,"93 native stock anchor and excavated terrain immutable history");
 auto currentEva=j->evaStock().slots,currentHold=j->holdStock().slots;
 ck(currentEva!=j->returning().trajectory().evaStock().slots||currentHold!=j->returning().trajectory().holdStock().slots,"93 current stock distinct from historical geometry");
 ck(!j->context(),"93 no partial EVA exposed");bad([&]{j->resetFlight();});bad([&]{j->dockAgain();});ck(!j->beginReturn(),"93 departure cannot replay");
 if(!small){
  auto b=Ar93::encode(*j);auto re=Ar93::decode(b);ck(Ar93::encode(*re)==b&&re->evaStock().slots==currentEva&&re->holdStock().slots==currentHold,"93 landed Journey2 exact roundtrip of new held/live/origin stock");
  auto root=fs::absolute(fs::path("qa/return93-cpu-"+std::to_string(getpid())));fs::create_directory(root);put93(root/"journey.vyjourney",b);auto c=C93::resume(root.string());
  int slot=-1;for(size_t i=0;i<c->journey().holdStock().slots.size();++i)if(c->journey().holdStock().slots[i]&&!c->journey().holdStock().slots[i].favorite){slot=int(i);break;}ck(slot>=0,"93 actual free held slot");
  auto r=cmd93(*c,A93::CargoWithdraw,slot,64);ck(r.code==C93::Code::Applied&&r.amount>0&&c->view().dirty,"93 controller applies qty64 current return cargo and marks dirty");auto live=Ar93::encode(c->journey());
  auto fail=C93::Fault::BeforeRename;bad([&]{c->checkpoint(fail);});ck(c->view().blocked&&read93(root/"journey.vyjourney")==b&&Ar93::encode(c->journey())==live,"93 prepublication failure preserves old disk and changed current owner");ck(cmd93(*c,A93::CargoFavoriteEva).code==C93::Code::Refused,"93 blocked writer cannot mutate cargo");ck(c->checkpoint().durable,"93 retry persists exact new resources");
  auto resumed=C93::resume(root.string());ck(Ar93::encode(resumed->journey())==live,"93 disk resume exact current stock no duplication/revival");
  put93(root/"journey.vyjourney","corrupt");bad([&]{c->recover(C93::Recovery::DiscardLocal);});ck(Ar93::encode(c->journey())==live,"93 corrupt reload cannot replace landed stock");fs::remove_all(root);
 }
 ck(j->primary()&&!j->returning().cargoReady(),"93 launch immediately revokes resource permission");ck(!j->cargoChange(Op93::Withdraw,0).changed&&!j->cargoChange(Op93::FavoriteEva,0).changed&&j->evaStock().slots==currentEva&&j->holdStock().slots==currentHold,"93 relaunch cannot transfer nor restore history");
 std::cout<<"RETURN93_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" small="<<small<<'\n';return 0;
}catch(const std::exception&e){std::cerr<<"RETURN93_FAIL "<<e.what()<<'\n';return 1;}}
