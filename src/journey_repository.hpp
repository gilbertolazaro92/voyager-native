#pragma once
#include "journey_archive.hpp"
#include "atomic_record_repository.hpp"
namespace vy::expedition {
struct JourneyCodec {
 using Value=Journey;
 static constexpr size_t MAX_BYTES=JourneyArchive::MAX_BYTES;
 static constexpr const char*FILE_NAME="journey.vyjourney";
 static constexpr const char*LOCK_NAME=".journey.lock";
 static constexpr const char*TEMP_PREFIX=".journey-";
 static std::string encode(const Value&v){return JourneyArchive::encode(v);}
 static std::unique_ptr<Value>decode(const std::string&raw){return JourneyArchive::decode(raw);}
};
using JourneyRepository=AtomicRecordRepository<JourneyCodec>;
class JourneyTransaction {
 // Private fixed-operation staging. No caller-supplied side-effect callback.
 template<class F>static JourneyRepository::Written change(
   std::unique_ptr<Journey>&live,JourneyRepository&repo,const std::string&expected,
   JourneyRepository::Fault fault,F operation){
  if(!live)return {false,false,{},"Missing journey owner"};
  auto candidate=JourneyArchive::decode(JourneyArchive::encode(*live));
  if(!operation(*candidate))return {false,false,{},"Journey transition unavailable"};
  auto result=repo.save(*candidate,expected,fault);
  if(result.published)live.swap(candidate);
  return result;
 }
public:
 using Fault=JourneyRepository::Fault;
 static JourneyRepository::Written jumpInto(std::unique_ptr<Journey>&live,JourneyRepository&r,const std::string&token,const std::string&star,Fault f=Fault::None){
  return change(live,r,token,f,[&](Journey&j){return j.jump(star);});
 }
 static JourneyRepository::Written beginTransitInto(std::unique_ptr<Journey>&live,JourneyRepository&r,const std::string&token,const std::string&destination,Fault f=Fault::None){
  return change(live,r,token,f,[&](Journey&j){j.beginTransit(destination);return true;});
 }
 static JourneyRepository::Written stepTransitInto(std::unique_ptr<Journey>&live,JourneyRepository&r,const std::string&token,double dt,bool suspended=false,Fault f=Fault::None){
  return change(live,r,token,f,[&](Journey&j){bool before=j.passage().arrived;j.stepTransit(dt,suspended);return !before&&!suspended;});
 }
 static JourneyRepository::Written cancelTransitInto(std::unique_ptr<Journey>&live,JourneyRepository&r,const std::string&token,Fault f=Fault::None){
  return change(live,r,token,f,[](Journey&j){return j.cancelTransit();});
 }
 static JourneyRepository::Written arriveInto(std::unique_ptr<Journey>&live,JourneyRepository&r,const std::string&token,Fault f=Fault::None){
  return change(live,r,token,f,[](Journey&j){return j.acceptArrival();});
 }
 static JourneyRepository::Written acceptDepartureInto(std::unique_ptr<Journey>&live,JourneyRepository&r,const std::string&token,Fault f=Fault::None){
  return change(live,r,token,f,[](Journey&j){return j.acceptDeparture();});
 }
 static JourneyRepository::Written returnInto(std::unique_ptr<Journey>&live,JourneyRepository&r,const std::string&token,Fault f=Fault::None){
  if(!live||live->phase()!=Journey::Phase::Station||!live->station().holding()||!live->station().session().yard().modal().empty())return {false,false,{},"Close station modal and accept departure before return"};
  return change(live,r,token,f,[](Journey&j){return j.beginReturn();});
 }
 static JourneyRepository::Written dockAgainInto(std::unique_ptr<Journey>&live,JourneyRepository&r,const std::string&token,Fault f=Fault::None){
  return change(live,r,token,f,[](Journey&j){return j.dockAgain();});
 }
};
} // namespace vy::expedition
