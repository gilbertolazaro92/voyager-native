#pragma once
#include "yard_archive.hpp"

namespace vy::yard {
//075 shared staging used by historical Handoff072 and the live transit receiver.
// Memory transaction only: a caller doing disk IO must still publish its entire
// candidate record before replacing its live owner (HandoffTransaction does so).
struct DepartureCommit {
 static bool into(std::unique_ptr<Session>&source,
                  std::unique_ptr<const Session::Departure>&recipient) {
  if (!source || source->settled() || recipient) return false;
  // Decode creates an independent candidate without exposing another live owner.
  // All fallible work, including allocation of the opaque delivery, precedes commit.
  auto candidate = SessionArchive::decode(SessionArchive::encode(*source));
  auto delivery = candidate->takeDeparture();
  if (!delivery) return false;
  source.swap(candidate);
  recipient = std::move(delivery); // unique_ptr move: no allocation after publication
  return true;
 }
};
} // namespace vy::yard
