#define VY115_NO_MAIN
#include "geodes115_tests.cpp"
#include "../src/journey_slots.hpp"
#include <sys/wait.h>
using Slots116=expedition::JourneySlots;
static BankEntry entry116(const std::string&raw){auto r=parsePrototype(raw);return {raw,r.meta.timestamp,0};}
static void imports116(bool small){
 auto root=fs::absolute("qa/import116-cpu-"+std::to_string(getpid()));ck(fs::create_directory(root),"116 exclusive CPU test root");
 for(int v=24;v<=30;++v){
  auto raw=v==30?cave115(geodeNative115(29)):native(v);auto file=root/("source-"+std::to_string(v)+".native");put88(file,raw);
  auto before=J88::open(raw);auto frame=web::stringify(Ar88::payload(*before).get(u"state").get(u"frame"));auto baseline=surface::State::open(raw);
  auto storeRoot=root/("slots-"+std::to_string(v));Slots116 slots(storeRoot.string());auto preview=Slots116::preview(file.string());
  ck(preview.version==v&&preview.kind==Slots116::SourceKind::Native&&preview.summary.find("EVA COMPLETA")!=std::string::npos,"116 Native24-30 explicit full initial preview");
  if(v==30)ck(!before->flight().ship().canBoard(before->flight().world(),before->flight().passenger()),"116 natural cave fixture truly beyond boarding reach; no doorstep requirement");
  if(v==30){for(auto f:{Slots116::Fault::BeforeStage,Slots116::Fault::RecordMidWrite,Slots116::Fault::AfterRecord,Slots116::Fault::BeforePublish}){
   bad([&]{slots.import(0,preview,f);});ck(slots.scan()[0].status==Slots116::Status::Empty&&disk88(file)==raw,"116 failed full native staging leaves slot empty and source exact");
   for(auto&p:fs::directory_iterator(storeRoot))ck(p.path().filename()==".slots.lock","116 no abandoned owned import staging after fault");
  }}
  auto written=slots.import(0,preview);ck(written.published&&written.durable,"116 first publication is durable complete initial state");auto path=storeRoot/"slot-01/journey.vyjourney";auto bytes=disk88(path);auto j=Ar88::decode(bytes);
  ck(bytes.rfind("VY-JOURNEY-5\n",0)==0&&j->surfaceActive()&&Ar88::encode(*j)==bytes,"116 full initial5 active in FIRST on-disk record; no dirty followup activation");
  ck(frame==web::stringify(Ar88::payload(*j).get(u"state").get(u"frame")),"116 exact decoded source ship/EVA frame preserved, no teleport");
  auto current=j->surface();ck(current.world().tiles==baseline.world.tiles&&current.world().original==baseline.world.original&&current.evaStock().slots==baseline.inventory.slots&&current.holdStock().slots==baseline.cargoHold.slots,"116 full terrain/identity/current inventories preserve edited source");
  ck(bool(current.geodes())==bool(baseline.geodes)&&bool(current.meadow())==bool(baseline.meadowWatch),"116 optional geology/ecology presence not reseeded or lost");
  auto scene=slots.resume(0);ck(scene->controller().journey().surfaceActive()&&!scene->controller().view().dirty&&Ar88::encode(scene->controller().journey())==bytes,"116 resume immediately full and clean from durable copied record");scene.reset();
  auto exp=slots.exportPreview(0);fs::create_directory(root/("out-"+std::to_string(v)));auto out=slots.exportCopy(exp,(root/("out-"+std::to_string(v))).string());auto copy=Slots116::preview((root/("out-"+std::to_string(v))/out.filename).string());
  ck(copy.kind==Slots116::SourceKind::Journey&&copy.version==5&&copy.summary.find("Journey5")!=std::string::npos,"116 Journey5 actual schema shown, not mislabeled Journey1");
  slots.import(1,copy);ck(disk88(storeRoot/"slot-02/journey.vyjourney")==bytes,"116 Journey5 export/import is exact copy not reactivation/new Native stock");
  bad([&]{slots.import(0,preview);});ck(disk88(path)==bytes&&disk88(file)==raw,"116 no overwrite, old slot and Native unchanged");
  if(v==30){
   auto q=j->surface().geodes()->geodes.front();surface::TickInput i;i.dt=.05;i.pointer=true;i.toolHeld=true;i.toolX=q.x();i.toolY=q.y()-12;
   for(int n=0;n<100&&j->evaStock().count(18)==0;++n)j->stepSurface(i);
   ck(j->evaStock().count(18)==4&&j->surface().world().at(q.tx,q.ty)==0,"116 imported distant EVA mines natural geode without boarding/activation/stock injection");
   expedition::JourneyRepository repo((storeRoot/"slot-01").string());auto save=repo.save(*j,bytes);ck(save.durable,"116 complete mined state durable");auto loaded=repo.load();ck(loaded.session->evaStock().count(18)==4&&loaded.session->surface().world().at(q.tx,q.ty)==0,"116 resume cannot restore extracted ore or duplicate yield");
   auto uncertain=slots.import(2,preview,Slots116::Fault::DirectorySync);ck(uncertain.published&&!uncertain.durable&&slots.scan()[2].status==Slots116::Status::Valid,"116 full initial published-uncertain visible, not repeated as empty");bad([&]{slots.import(2,preview);});
   put88(file,raw+" ");bad([&]{slots.import(3,preview);});ck(slots.scan()[3].status==Slots116::Status::Empty,"116 stale source token refuses publication");put88(file,raw);
   fs::create_symlink(file,root/"linked.native");bad([&]{Slots116::preview((root/"linked.native").string());});
   int child[2];for(int k=0;k<2;++k){child[k]=fork();ck(child[k]>=0,"116 fork cooperative publication race");if(!child[k]){try{Slots116 other(storeRoot.string());other.import(3,Slots116::preview(file.string()));_exit(17);}catch(...){_exit(18);}}}
   int winners=0;for(int pid:child){int status=0;ck(waitpid(pid,&status,0)==pid&&WIFEXITED(status),"116 racer controlled completion");int code=WEXITSTATUS(status);ck(code==17||code==18,"116 no unexpected race outcome");winners+=code==17;}ck(winners==1&&slots.scan()[3].status==Slots116::Status::Valid,"116 full ground atomic slot publication exactly one winner");
  }
 }
 // Existing Journey copies must not implicitly adopt the new creation policy.
 std::vector<std::string>old;old.push_back(Ar88::encode(*J88::open(doorstep(native(25)))));
 auto r=returnedSuit98();auto returned=Ar88::encode(*r);old.push_back(returned);
 ck(r->surfaceContext(),"116 activate paid returned full environment");ground110(*r);old.push_back(Ar88::encode(*r));
 auto outward=Ar88::decode(returned);for(int n=0;n<500&&outward->returning().trajectory().ship().fuel<100;++n)outward->stepFlight(.025);ck(outward->primary(),"116 legacy paid return physically relaunches");for(int n=0;n<2500&&!outward->orbit();++n)outward->stepFlight(.025,1,-1);ck(bool(outward->orbit()),"116 legacy repeat orbit reached");auto system=catalog::makeSystem(outward->orbit()->systemSeed);outward->beginTransit(system.yard->id);old.push_back(Ar88::encode(*outward));
 for(size_t k=0;k<old.size();++k){auto f=root/("journey-"+std::to_string(k));put88(f,old[k]);auto p=Slots116::preview(f.string());int version=int(Ar88::payload(*Ar88::decode(old[k])).get(u"version").number);ck(p.version==version,"116 exact Journey1/2/3/4 preview schema");Slots116 store((root/("legacy-"+std::to_string(k))).string());store.import(0,p);ck(disk88(root/("legacy-"+std::to_string(k))/"slot-01/journey.vyjourney")==old[k],"116 existing initial legacy/paid current return copied byte-exact");}
 // A private bank keeps indexes, rejects empty rows and invalidates the WHOLE
 // source snapshot even when an unselected entry was replaced.
 auto firstNative=native(25),secondNative=cave115(geodeNative115(29));auto bankFile=root/"bank.vnbank";
 auto bank=encodeBank({entry116(firstNative),BankEntry{},entry116(secondNative)},false);put88(bankFile,bank);auto bundle=Slots116::inspect(bankFile.string());ck(bundle.rows.size()==3&&bundle.rows[1].error.size()&&!bundle.rows[2].error.size(),"116 bank preserves empty slot index AND accepts distant valid full row");bad([&]{Slots116::select(bundle,1);});auto chosen=Slots116::select(bundle,2);Slots116 bankSlots((root/"bank-slots").string());
 put88(bankFile,encodeBank({entry116(native(26)),BankEntry{},entry116(secondNative)},false));bad([&]{bankSlots.import(0,chosen);});ck(bankSlots.scan()[0].status==Slots116::Status::Empty,"116 unselected bank mutation rejects entire confirmation");put88(bankFile,bank);bankSlots.import(0,chosen);ck(Ar88::decode(disk88(root/"bank-slots/slot-01/journey.vyjourney"))->surface().geodes().has_value(),"116 selected bank Native30 materializes complete ground not row0");
 auto malformed=bank;malformed[malformed.size()-7]^=1;put88(bankFile,malformed);bad([&]{Slots116::inspect(bankFile.string());});put88(bankFile,bank+"trailing");bad([&]{Slots116::inspect(bankFile.string());});
 // Standalone Native has base capabilities; no workshop or Session is invented.
 auto local=J88::openInitialSurface(native(24));ck(!local->orbit()&&local->capabilities().maxHealth()==100,"116 Native24 remains unlinked/base, not fabricated travel authority");
 if(!small){auto raw=cave115(geodeNative115(29));alloc103::count=0;alloc103::track=true;auto dry=J88::openInitialSurface(raw);alloc103::track=false;long total=alloc103::count;auto expected=Ar88::encode(*dry);std::set<long>points;for(long n=0;n<5;++n)points.insert(n);for(long n=1;n<13;++n)points.insert(total*n/13);for(long n=std::max(0L,total-5);n<total;++n)points.insert(n);int rejected=0;
  for(auto n:points){alloc103::count=0;alloc103::fail=n;alloc103::track=true;std::unique_ptr<J88>j;try{j=J88::openInitialSurface(raw);}catch(const std::exception&){++rejected;}alloc103::track=false;alloc103::fail=-1;if(j)ck(Ar88::encode(*j)==expected,"116 optional absorbed allocation yields complete result only");else ck(!j,"116 rejected initial allocation exposes no partial owner");}
  ck(rejected>0,"116 actual allocation failures exercised");std::cout<<"OOM116 full-initial-import sites="<<total<<" sampled="<<points.size()<<" rejected="<<rejected<<'\n';
 }
 fs::remove_all(root);
}
#ifndef VY116_NO_MAIN
int main(int argc,char**argv){try{imports116(argc>1&&std::string(argv[1])=="--small");std::cout<<"INITIAL_IMPORT116_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" FULL_FIRST_RECORD_FAR_EVA_NO_TELEPORT_NATIVE24TO30_JOURNEY1TO5_IO_RACE=1\n";return 0;}catch(const std::exception&e){alloc103::track=false;alloc103::fail=-1;std::cerr<<"INITIAL_IMPORT116_FAIL "<<e.what()<<'\n';return 1;}}
#endif
