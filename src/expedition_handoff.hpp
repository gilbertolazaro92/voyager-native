#pragma once
#include "state.hpp"
#include "yard_departure_commit.hpp"
#include "atomic_record_repository.hpp"
//072 join a real native surface snapshot to its yard resource owner in ONE record.
// Not an arrival permission, active world loader, Native30, or gameplay scene.
namespace vy::expedition {
struct HandoffTransaction;
class Handoff {
 friend struct HandoffTransaction;
 std::string surface_;
 std::unique_ptr<yard::Session>yard_;
 bool accepted_=false;
 using J=catalog::J;
 static void need(bool b){if(!b)throw std::runtime_error("Invalid expedition handoff");}
 static bool equal(const J&a,const J&b){return web::stringify(a)==web::stringify(b);}
 static J inv(const Inventory&i){auto a=catalog::array();for(auto&s:i.slots){if(!s){a.values.push_back({});continue;}auto q=catalog::object();catalog::put(q,"id",catalog::json(items::catalog[s.id].id));catalog::put(q,"n",catalog::json(s.n));catalog::put(q,"favorite",catalog::json(s.favorite));a.values.push_back(q);}return a;}
 static void bind(const std::string&raw,const yard::Session&s){
  // parse/apply reuse the native recipe and broken-cell ledger; NEVER fresh fieldLayout.
  auto r=parsePrototype(raw);need(r.version>=25&&r.version<=43&&r.meta.origin&&r.meta.inventory&&r.meta.cargoHold&&r.meta.access&&r.meta.returns&&r.meta.combat);
  auto p=planetForRecord(r);Player e;e.spawn(p.world);int bag[5]{};SaveMeta restored;applyPrototype(r,p.world,e,bag,&restored);
  auto payload=yard::SessionArchive::payload(s);need(payload.get(u"systemSeed").number==r.meta.origin->systemSeed);auto&o=payload.get(u"origin");auto&st=o.get(u"state");need(equal(inv(*r.meta.inventory),st.get(u"eva").get(u"slots"))&&equal(inv(*r.meta.cargoHold),st.get(u"cargo").get(u"slots")));
  auto&v=st.get(u"vitals");need(v.get(u"health").number==r.meta.returns->second.health&&v.get(u"shield").number==r.meta.combat->shield.value&&v.get(u"shieldRechargeDelay").number==r.meta.combat->shield.delay&&v.get(u"jetFuel").number==r.fuel);
  need(o.get(u"visit").get(u"fuel").number==r.meta.access->access.fuel);auto&t=o.get(u"tool");need(st.get(u"toolAvailable").type==J::Bool&&st.get(u"toolAvailable").boolean);need(t.get(u"cap").number==8&&t.get(u"heat").number==r.meta.combat->unit.heat&&t.get(u"lock").number==r.meta.combat->unit.lock&&t.get(u"delay").number==r.meta.combat->unit.delay&&t.get(u"mode").is(r.meta.combat->unit.fire?"fuego":"broca"));
  auto&w=st.get(u"work");for(auto&n:w.get(u"levels").values)need(n.type==J::Number&&n.number==0); // Existing surface codecs represent only base suit/tool capacities.
  auto&sources=st.get(u"sources");need(sources.get(u"body").is(r.meta.origin->body.c_str()));
  // These codecs have no account/equipment/reactor/remote-store owner. Only the
  // representable base state can enter; never launder extra caller-supplied stock.
  auto work=workshop::Record{};work.credits=r.meta.credits.value_or(0);need(equal(w,workshop::json(work))&&equal(st.get(u"core"),reactor::json(reactor::Record{}))&&equal(st.get(u"alcaudon"),alcaudon::json(alcaudon::Record{}))&&st.get(u"millCount").number==0);
  auto label="native-system-seed:"+std::to_string(r.meta.origin->systemSeed);
  need(sources.get(u"star").is(label.c_str())&&!sources.get(u"habitation").boolean&&sources.get(u"progress").keys.empty()&&sources.get(u"distant").keys.empty());
  need(equal(sources.get(u"locker").get(u"slots"),inv(Inventory(8))));
 }
 void pending()const{if(accepted_)throw std::runtime_error("Handoff already accepted");}
 Handoff(std::string raw,std::unique_ptr<yard::Session>s,bool accepted):surface_(std::move(raw)),yard_(std::move(s)),accepted_(accepted){need(bool(yard_)&&yard_->settled()==accepted_);bind(surface_,*yard_);}
public:
 Handoff(const Handoff&)=delete;Handoff&operator=(const Handoff&)=delete;
 static std::unique_ptr<Handoff>prepare(const std::string&nativeSurface,std::unique_ptr<yard::Session>&source){
  need(bool(source)&&!source->settled());auto candidate=yard::SessionArchive::decode(yard::SessionArchive::encode(*source));
  auto out=std::unique_ptr<Handoff>(new Handoff(nativeSurface,std::move(candidate),false));
  source.reset();return out; // Transfer only after validation; no second live resource owner.
 }
 const std::string&retainedSurface()const{return surface_;}const yard::Session&yard()const{return *yard_;}bool accepted()const{return accepted_;}
 void close(){pending();yard_->close();}bool exchange(bool open){pending();return yard_->exchange(open);}bool environment(bool open){pending();return yard_->environment(open);}
 std::string step(double dt,double move,bool a,bool b){pending();return yard_->step(dt,move,a,b);}
 std::string vendKit(){pending();return yard_->vendKit();}int recycle(const std::string&id="scrap",const std::string&batch="all"){pending();return yard_->recycle(id,batch);}
 std::string upgrade(const std::string&id){pending();return yard_->upgrade(id);}std::string liner(const std::string&id){pending();return yard_->liner(id);}supply::MillResult mill(const J&want={}){pending();return yard_->mill(want);}std::string buyCore(){pending();return yard_->buyCore();}
 // Complete the transfer in a candidate. Its settled resource owner IS the receiver,
 // so no independent receiver file or callback exists in the publication transaction.
private:
 bool accept(){
  if(accepted_)return false;
  std::unique_ptr<const yard::Session::Departure>recipient;
  if(!yard::DepartureCommit::into(yard_,recipient))return false;
  accepted_=true;return true; // Existing072 receiver remains the settled session in this record.
 }
public:
 std::optional<supply::State>recipient()const{
  if(!accepted_)return {};
  auto s=yard_->yard().state();s.ctx={};s.fitRequests.clear();const auto&e=yard_->yard().visit().eva;s.health=e.health;s.shield=e.shield;s.jetFuel=e.jetFuel;s.shieldRechargeDelay=e.shieldRechargeDelay;return s;
 }
 static constexpr size_t MAX_BYTES=8*1024*1024;
 static std::string encode(const Handoff&r){auto j=catalog::object();catalog::put(j,"format",catalog::json("VoyagerExpeditionHandoff"));catalog::put(j,"version",catalog::json(1));catalog::put(j,"phase",catalog::json(r.accepted_?"accepted":"pending"));catalog::put(j,"surfaceRole",catalog::json("retained-history-not-current-stock"));catalog::put(j,"surface",catalog::json(r.surface_));catalog::put(j,"yard",catalog::json(yard::SessionArchive::encode(*r.yard_)));auto body=web::stringify(j);need(body.size()<MAX_BYTES-96);auto crc=::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size()));return "VY-EXPEDITION-HANDOFF-1\n"+std::to_string(body.size())+"\n"+std::to_string(crc)+"\n"+body;}
 static std::unique_ptr<Handoff>decode(const std::string&raw){
  const std::string header="VY-EXPEDITION-HANDOFF-1\n";need(raw.size()<=MAX_BYTES&&raw.rfind(header,0)==0);auto a=raw.find('\n',header.size()),b=a==std::string::npos?a:raw.find('\n',a+1);need(a!=std::string::npos&&b!=std::string::npos&&a-header.size()<=7&&b-a<=11);auto body=raw.substr(b+1);need(std::to_string(body.size())==raw.substr(header.size(),a-header.size())&&std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(body.data()),uInt(body.size())))==raw.substr(a+1,b-a-1));web::Parser p{body};p.maxDepth=4;p.maxNodes=32;auto j=p.parse();need(web::stringify(j)==body&&j.type==J::Object&&j.keys.size()==6);for(auto k:{u"format",u"version",u"phase",u"surfaceRole",u"surface",u"yard"})need(j.has(k));need(j.get(u"format").is("VoyagerExpeditionHandoff")&&j.get(u"version").type==J::Number&&j.get(u"version").number==1&&j.get(u"surfaceRole").is("retained-history-not-current-stock")&&j.get(u"surface").type==J::String&&j.get(u"yard").type==J::String);auto&phase=j.get(u"phase");need(phase.is("pending")||phase.is("accepted"));auto native=web::narrow(j.get(u"surface").string);need(native.size()<=4*1024*1024);auto session=yard::SessionArchive::decode(web::narrow(j.get(u"yard").string));return std::unique_ptr<Handoff>(new Handoff(std::move(native),std::move(session),phase.is("accepted")));
 }
};
struct HandoffCodec {
 using Value=Handoff;
 static constexpr size_t MAX_BYTES=Handoff::MAX_BYTES;
 static constexpr const char*FILE_NAME="expedition.vyhandoff",*LOCK_NAME=".expedition-handoff.lock",*TEMP_PREFIX=".expedition-handoff-";
 static std::string encode(const Value&v){return Value::encode(v);}static std::unique_ptr<Value>decode(const std::string&s){return Value::decode(s);}
};
using HandoffRepository=AtomicRecordRepository<HandoffCodec>;
struct HandoffTransaction {
 static HandoffRepository::Written acceptInto(std::unique_ptr<Handoff>&live,HandoffRepository&repository,const std::string&expected,HandoffRepository::Fault fault=HandoffRepository::Fault::None){
  if(!live||live->accepted())return {false,false,{},"Handoff already accepted or missing"};
  auto candidate=Handoff::decode(Handoff::encode(*live));if(!candidate->accept())return {false,false,{},"Physical yard departure incomplete"};
  auto result=repository.save(*candidate,expected,fault);if(result.published)live.swap(candidate);return result;
 }
};
} // namespace vy::expedition
