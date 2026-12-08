#include "../src/journey_slots.hpp"
#include "station75_support.hpp"
#include <filesystem>
namespace fs=std::filesystem;
using Slots92=expedition::JourneySlots;using Ar92=expedition::JourneyArchive;
static std::string read92(const fs::path&p){std::ifstream f(p,std::ios::binary);ck(bool(f),"92 fixture read");return {std::istreambuf_iterator<char>(f),{}};}
static void put92(const fs::path&p,const std::string&b){std::ofstream f(p,std::ios::binary);f<<b;ck(bool(f),"92 fixture write");}
int main(int argc,char**argv){try{
 const bool smoke=argc>1&&std::string(argv[1])=="--smoke";
 auto root=fs::absolute(fs::path("qa/journeycopy92-"+std::to_string(getpid())));ck(fs::create_directory(root),"92 unique root");auto out=root/"exports";ck(fs::create_directory(out),"92 output directory");Slots92 slots((root/"slots").string());
 ck(fs::create_directory(root/"slots/slot-01"),"92 fixture slot");auto file=root/"slots/slot-01/journey.vyjourney";
 auto raw=read92("qa/sanitizers-i68690-timeout-state.vyjourney");put92(file,raw);auto preview=slots.exportPreview(0);ck(preview.slot==0&&preview.bytes==raw&&preview.summary.find("REGRESO")!=std::string::npos,"92 realJourney2 export preview retains phase and exact all resources");
 auto copied=slots.exportCopy(preview,out.string());auto source=out/copied.filename;ck(copied.published&&copied.durable&&read92(source)==raw&&read92(file)==raw,"92 full snapshot exported exact, source untouched");
 auto imported=Slots92::preview(source.string());ck(imported.kind==Slots92::SourceKind::Journey&&imported.version==2&&imported.bytes==raw,"92 inspector distinguishes completeJourney from Native");
 auto done=slots.import(1,imported);ck(done.published&&done.durable&&read92(root/"slots/slot-02/journey.vyjourney")==raw,"92 import preserves entireReturn/frame/elapsed/resources/terrain exact");
 bad([&]{slots.import(1,imported);});ck(read92(root/"slots/slot-02/journey.vyjourney")==raw,"92 occupied import never overwrites");
 // Mutating imported branch's file cannot change original slot/exported file.
 put92(root/"slots/slot-02/journey.vyjourney","branch-marker");ck(read92(source)==raw&&read92(file)==raw,"92 independent copies have no file aliasing/shared mutable state");
 if(!smoke){
  auto nativePath=root/"origin.native";auto nativeBytes=doorstep(native(29));put92(nativePath,nativeBytes);auto n=Slots92::preview(nativePath.string());ck(n.kind==Slots92::SourceKind::Native&&n.version==29,"92 Native import backwards compatible");
  auto record=parsePrototype(nativeBytes);auto bank=root/"origin.vnbank";put92(bank,encodeBank({{nativeBytes,record.meta.timestamp,0}},true));
  auto bundle=Slots92::inspect(bank.string());ck(bundle.bank&&bundle.rows.size()==1,"92 native bank selection still explicit");auto entry=Slots92::select(bundle,0);ck(entry.kind==Slots92::SourceKind::Native&&entry.bytes==nativeBytes,"92 bank row remains Native not Journey");
  auto flight=Ar92::encode(*expedition::Journey::open(nativeBytes));put92(file,flight);bad([&]{slots.exportCopy(preview,out.string());});ck(read92(file)==flight,"92 changed valid source detected before export");
  auto fp=slots.exportPreview(0);auto written=slots.exportCopy(fp,out.string(),expedition::RecordCopy::Fault::DirectorySync);ck(written.published&&!written.durable&&read92(out/written.filename)==flight,"92 explicit publication uncertainty with filename");
  auto fpre=Slots92::preview((out/written.filename).string());ck(fpre.kind==Slots92::SourceKind::Journey&&fpre.version==1,"92 Journey1 import remains distinguishable from Native");
  bad([&]{slots.import(2,fpre,Slots92::Fault::RecordMidWrite);});ck(!fs::exists(root/"slots/slot-03"),"92 partial newJourney staging never publishes slot");
  auto spoof=fpre;spoof.kind=Slots92::SourceKind::Native;bad([&]{slots.import(2,spoof);});ck(!fs::exists(root/"slots/slot-03"),"92 mismatched preview kind cannot launder record as Native");
  put92(out/written.filename,raw);bad([&]{slots.import(2,fpre);});ck(!fs::exists(root/"slots/slot-03"),"92 valid source replacement after preview refused");
  fs::create_symlink(source,root/"link.vyjourney");bad([&]{Slots92::preview((root/"link.vyjourney").string());});
  fs::create_hard_link(source,root/"hard.vyjourney");bad([&]{Slots92::preview(source.string());});fs::remove(root/"hard.vyjourney");
  put92(root/"corrupt.vyjourney",raw.substr(0,raw.size()-2));bad([&]{Slots92::preview((root/"corrupt.vyjourney").string());});
  put92(root/"future.vyjourney","VY-JOURNEY-3\n");bad([&]{Slots92::preview((root/"future.vyjourney").string());});
  auto badCanonical=raw+" ";put92(root/"noncanonical.vyjourney",badCanonical);bad([&]{Slots92::preview((root/"noncanonical.vyjourney").string());});
  bad([&]{slots.exportPreview(-1);});bad([&]{slots.exportPreview(6);});bad([&]{slots.exportPreview(5);});
 }
 ck(read92(source)==raw,"92 export original retained");fs::remove_all(root);std::cout<<"JOURNEY_COPY92_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
