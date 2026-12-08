#pragma once
#include "station_archive.hpp"
#include "atomic_record_repository.hpp"

namespace vy::expedition {
//076 separate experimental record; never native slot paths or expedition.vyhandoff.
struct StationCodec {
 using Value=StationExpedition;
 static constexpr size_t MAX_BYTES=StationArchive::MAX_BYTES;
 static constexpr const char*FILE_NAME="station-expedition.vystation";
 static constexpr const char*LOCK_NAME=".station-expedition.lock";
 static constexpr const char*TEMP_PREFIX=".station-expedition-";
 static std::string encode(const Value&v){return StationArchive::encode(v);}
 static std::unique_ptr<Value>decode(const std::string&s){return StationArchive::decode(s);}
};
using StationRepository=AtomicRecordRepository<StationCodec>;
struct StationTransaction {
 //077 First disk boundary: preserve the exact CURRENT arrived session, without
 // forcing a departure/revisit or exposing a mutable session outside its owner.
 // Create-only deliberately has no expected-token overwrite parameter. Loading
 // an existing station record is recovery, not permission to ingest transit again.
 static StationRepository::Written arriveInto(
   std::unique_ptr<StationExpedition>&live,std::unique_ptr<YardTransit>&source,
   StationRepository&repository,StationRepository::Fault fault=StationRepository::Fault::None) {
  if(live||!source)return {false,false,{},"Arrival requires an empty station owner and a live transit"};
  auto candidate=StationArchive::stageArrival(*source);
  if(!candidate)return {false,false,{},"No unconsumed arrived station visit"};
  auto result=repository.save(*candidate,{},fault);
  // No allocations, serialization or callbacks after rename. DirectorySync is
  // still published: consume source exactly as for a fully durable publication.
  if(result.published){live.swap(candidate);source.reset();}
  return result;
 }
 // One candidate, one file, and only a no-throw pointer swap after publication.
 // A directory fsync failure is PUBLISHED but durability uncertain; do not retry
 // with the old token or leave memory on the pre-rename state.
 static StationRepository::Written acceptDepartureInto(
   std::unique_ptr<StationExpedition>&live,StationRepository&repository,
   const std::string&expected,StationRepository::Fault fault=StationRepository::Fault::None) {
  if(!live||live->holding())return {false,false,{},"No pending station departure"};
  auto candidate=StationArchive::decode(StationArchive::encode(*live));
  if(!candidate->acceptDeparture())return {false,false,{},"Physical station departure incomplete"};
  auto result=repository.save(*candidate,expected,fault);
  if(result.published)live.swap(candidate);
  return result;
 }
 static StationRepository::Written dockAgainInto(
   std::unique_ptr<StationExpedition>&live,StationRepository&repository,
   const std::string&expected,StationRepository::Fault fault=StationRepository::Fault::None) {
  if(!live||!live->holding())return {false,false,{},"Station owner is already visiting or missing"};
  auto candidate=StationArchive::decode(StationArchive::encode(*live));
  if(!candidate->dockAgain())return {false,false,{},"Cannot start repeat visit"};
  auto result=repository.save(*candidate,expected,fault);
  if(result.published)live.swap(candidate);
  return result;
 }
};
} // namespace vy::expedition
