#pragma once
#include "yard_archive.hpp"
#include "atomic_record_repository.hpp"
namespace vy::yard {
struct SessionRecordCodec {
 using Value=Session;
 static constexpr size_t MAX_BYTES=SessionArchive::MAX_BYTES;
 static constexpr const char*FILE_NAME="session.vysession",*LOCK_NAME=".yard-session.lock",*TEMP_PREFIX=".yard-session-";
 static std::string encode(const Session&s){return SessionArchive::encode(s);}
 static std::unique_ptr<Session>decode(const std::string&raw){return SessionArchive::decode(raw);}
};
using Repository=AtomicRecordRepository<SessionRecordCodec>;
} // namespace vy::yard
