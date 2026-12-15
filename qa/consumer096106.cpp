#include "../tests/return96_support.hpp"
//106 Consumer assertion adapter: physical elapsed-time service is now expected.
// Preserve all non-service fields; original106 oracle tests every changed field.
static std::string unchangedNonService106(const J88&j){auto q=web::Parser{unchanged96(j)}.parse();for(auto k:{"shield","delay","tool"})catalog::put(q,k,catalog::J{});return web::stringify(q);}

int return96_regression103(int argc,char**argv){try{
 const bool small=argc>1&&std::string(argv[1])=="--small";
 auto j=purchasedReturn96();auto history=j->returning().trajectory().retainedSurface();auto tiles=j->returning().trajectory().world().tiles;auto extra=unchangedNonService106(*j);
 auto original=j->evaStock().slots,hold=j->holdStock().slots;
 auto deny=[&]{auto b=Ar88::encode(*j);ck(!j->systems(true)&&!j->reactorChange(true,coreSlot89(*j)).changed&&!j->reactorChange(false).changed,"96 no reactor during transit/orbit/maneuvers");ck(Ar88::encode(*j)==b&&j->modal().empty(),"96 denied access exact no mutation");};
 deny();j->stepFlight(1);j->stepFlight(1);deny();ck(j->primary(),"96 real return braking");
 std::set<std::string>phases;for(int n=0;n<4000&&!j->returning().trajectory().ship().seated();++n){auto p=j->returning().trajectory().ship().phase;if(phases.insert(p).second)deny();j->stepFlight(.025);}
 for(int n=0;n<100&&!j->returning().cargoReady();++n)j->stepFlight(.025);
 ck(j->returning().cabinReady()&&j->returning().cargoReady(),"96 actual stable cabin required");
 ck(j->evaStock().slots==original&&j->holdStock().slots==hold,"96 arrival does not create spendable stock");
 int slot=coreSlot89(*j);ck(slot>=0,"96 bought core survives return uninstalled");
 for(int i:{-1,16,31,INT_MAX,1}){auto b=Ar88::encode(*j);ck(!j->reactorChange(true,i).changed&&Ar88::encode(*j)==b,"96 invalid or wrong stack no mutation");}
 ck(j->cargoChange(Op88::FavoriteEva,slot).changed&&j->installReason(slot)=="coreUnmark","96 protect actual selected core");auto b=Ar88::encode(*j);
 ck(!j->reactorChange(true,slot).changed&&Ar88::encode(*j)==b,"96 protected core not consumed");j->cargoChange(Op88::FavoriteEva,slot);
 ck(j->systems(true)&&j->modal()=="systems"&&!j->returning().cargoReady(),"96 actual cabin systems card excludes cargo");b=Ar88::encode(*j);
 ck(!j->reactorChange(true,slot).changed&&!j->cargoChange(Op88::FavoriteEva,slot).changed&&!j->primary()&&!j->context(),"96 card excludes installation, cargo, ignition and partial EVA");
 j->stepFlight(.25,1,-1);ck(Ar88::encode(*j)==b,"96 direct modal tick does not step clock/fuel");bad([&]{j->stepFlight(0);});ck(Ar88::encode(*j)==b,"96 modal still validates tick framing");
 ck(j->chargeQuote().why=="riNotFitted"&&!j->reactorChange(false).changed,"96 no recharge before installation");
 ck(j->systems(false)&&j->modal().empty(),"96 explicit close");
 auto installed=j->reactorChange(true,slot);ck(installed.changed&&installed.n==1&&j->evaStock().count(1)==0&&reserve96(*j)==0,"96 consume one bought core, install with zero free reserve");
 b=Ar88::encode(*j);ck(!j->reactorChange(true,slot).changed&&Ar88::encode(*j)==b,"96 installation cannot replay");
 ck(j->chargeQuote().why=="riAtCard"&&!j->reactorChange(false).changed,"96 charging needs systems card");
 ck(j->systems(true),"96 reopen systems");auto quote=j->chargeQuote();ck(quote.why.empty()&&quote.free==60&&quote.n==60,"96 quote excludes protected7 and hold64");
 ck(j->reactorChange(false).n==60&&reserve96(*j)==60&&j->evaStock().slots[3].favorite&&j->holdStock().slots==hold,"96 recharge consumes only current free60");conserved96(*j);
 ck(j->chargeQuote().why=="riMarked"&&!j->reactorChange(false).changed,"96 protected ore cannot be consumed");
 ck(unchangedNonService106(*j)==extra&&j->returning().trajectory().retainedSurface()==history&&j->returning().trajectory().world().tiles==tiles,"96 vitals/work/tool/storage/history/terrain unchanged");
 round96(*j);j->systems(false);ck(j->cargoChange(Op88::Withdraw,31,64).n==64,"96 explicit hold withdrawal through actual cabin");
 ck(j->systems(true)&&j->chargeQuote().n==40&&j->reactorChange(false).n==40&&reserve96(*j)==100,"96 clamp recharge to remaining40");conserved96(*j);
 b=Ar88::encode(*j);ck(j->chargeQuote().why=="riFull"&&!j->reactorChange(false).changed&&Ar88::encode(*j)==b,"96 full reserve no extra consumption");round96(*j);
 if(!small){
  auto root=fs::absolute(fs::path("qa/return96-cpu-"+std::to_string(getpid())));fs::create_directory(root);
  // Persist an actually bought but not installed return, then use typed commands.
  auto io=purchasedReturn96();land93(*io);put88(root/"journey.vyjourney",Ar88::encode(*io));auto disk=disk88(root/"journey.vyjourney");auto c=C88::resume(root.string());int ix=coreSlot89(c->journey());
  C88::Command k;k.action=A89::ReactorInstall;k.generation=c->view().generation;k.serial=c->view().lastCommand+1;k.cargoIndex=ix;arm88(*c);k.generation=c->view().generation;
  auto r=c->execute(k);ck(r.code==Code88::Applied&&r.amount==1&&c->view().dirty,"96 controller installs current selected core");ck(c->execute(k).code==Code88::InputFenced,"96 stale install command cannot replay");
  ck(cmd88(*c,A89::SystemsOpen).code==Code88::Applied,"96 controller opens returned systems");auto q=c->journey().chargeQuote();r=cmd88(*c,A89::ReactorRecharge);ck(r.code==Code88::Applied&&r.amount==q.n&&reserve96(c->journey())==60,"96 controller charges exact quoted current ore");
  auto live=Ar88::encode(c->journey());arm88(*c);ck(c->frame({c->view().generation,.25,1,-1,true,true}).code==Code88::NoEffect&&Ar88::encode(c->journey())==live,"96 controller cannot leak world input through card");
  for(auto fault:{C88::Fault::BeforeTemp,C88::Fault::MidWrite,C88::Fault::BeforeRename}){bad([&]{c->checkpoint(fault);});ck(c->view().blocked&&disk88(root/"journey.vyjourney")==disk&&Ar88::encode(c->journey())==live,"96 failed IO keeps old disk plus complete changed owner");ck(cmd88(*c,A89::ReactorRecharge).code==Code88::Refused,"96 blocked storage forbids further reactor mutation");}
  ck(c->checkpoint().durable,"96 retry saves exact live/origin/receipt together");auto resumed=C88::resume(root.string());ck(Ar88::encode(resumed->journey())==live&&reserve96(resumed->journey())==60&&resumed->journey().modal().empty(),"96 resume no spent stock revival and card not serialized");
  put88(root/"journey.vyjourney","corrupt");bad([&]{c->recover(C88::Recovery::DiscardLocal);});ck(Ar88::encode(c->journey())==live,"96 corrupt recovery cannot replace valid owner");put88(root/"journey.vyjourney",live);c->checkpoint();
  auto corrupt=live;corrupt.back()=corrupt.back()=='x'?'y':'x';auto keep=Ar88::encode(*j);bad([&]{Ar88::replace(j,corrupt);});ck(Ar88::encode(*j)==keep,"96 corrupt archive replacement preserves valid full reserve");
  fs::remove_all(root);
 }
 j->systems(false);for(int n=0;n<500&&j->returning().trajectory().ship().fuel<100;++n)j->stepFlight(.025);ck(j->returning().trajectory().ship().fuel==100,"96 ordinary landed fuel service before relaunch, no resource gift");ck(j->primary()&&!j->returning().cabinReady(),"96 ignition revokes reactor cabin authority immediately");deny();
 if(!small){
  for(int n=0;n<6000&&!j->orbit();++n)j->stepFlight(.025,0,-1);ck(bool(j->orbit()),"96 actual relaunch orbit");auto sys=catalog::makeSystem(j->orbit()->systemSeed);j->beginTransit(sys.yard->id);deny();j->stepTransit(1);j->stepTransit(1);deny();ck(j->acceptArrival(),"96 repeat arrival uses changed resources");
  ck(j->station().session().yard().state().core.installed&&j->station().reserve().charge==100&&j->evaStock().count(1)==0,"96 reentry cannot undo installation/recharge payment");
  Adapter88 a{*j};capture(a);release(a);ck(j->acceptDeparture()&&j->station().resources().state().core.charge==100,"96 physical redeparture receipt preserves returned recharge");
 }
 // Additional retained paid-upgrades fixture has ONLY protected7 current ore,
 // whereas its frozen Native still owns60. Never let history supply a recharge.
 {auto paid=load93();land93(*paid);auto historyPaid=paid->returning().trajectory().retainedSurface();auto rest=unchangedNonService106(*paid);
  ck(reserve96(*paid)==64&&paid->evaStock().count(2)==7&&paid->returning().trajectory().evaStock().count(2)==67,"96 paid fixture has current7 vs historical67");
  ck(paid->systems(true)&&paid->chargeQuote().why=="riMarked"&&!paid->reactorChange(false).changed,"96 paid protected7 cannot spend historical free60");paid->systems(false);
  ck(paid->cargoChange(Op88::FavoriteEva,3).changed&&paid->systems(true)&&paid->chargeQuote().n==7,"96 explicit unprotect quotes only current7");
  ck(paid->reactorChange(false).n==7&&reserve96(*paid)==71&&paid->evaStock().count(2)==0,"96 consume only paid current7 for reserve71, not historical60");
  ck(paid->chargeQuote().why=="riNoOre"&&!paid->reactorChange(false).changed,"96 exhausted current ore cannot be revived");
  ck(unchangedNonService106(*paid)==rest&&paid->returning().trajectory().retainedSurface()==historyPaid,"96 paid upgrades/tool/vitals/storage/history remain unchanged");round96(*paid);
 }
 std::cout<<"RETURN96_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" small="<<small<<'\n';return 0;
}catch(const std::exception&e){std::cerr<<"RETURN96_FAIL "<<e.what()<<'\n';return 1;}}
