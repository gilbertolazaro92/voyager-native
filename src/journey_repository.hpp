#pragma once
#include "journey_archive.hpp"
#include "atomic_record_repository.hpp"
#include <functional>
#include <optional>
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
 //248 Liquidación del trayecto pagado con checkpoint REAL: el candidato
 // decodificado ejecuta el libro con el checkpoint ligado a repo.save (misma
 // frontera que el resto). La primera publicación ocurre DENTRO del libro
 // (candidato pre-reset: botín aplicado, air todavía a bordo) para la
 // crash-consistency de upstream. Al confirmarse, el owner suelta el puntero
 // del sorteo y esta frontera PUBLICA el leg liquidado final, de modo que el
 // token devuelto describe siempre los bytes del vivo (contrato del
 // repositorio: guardar exige la revisión exacta). Si la publicación final
 // falla, el vivo ya refleja la liquidación aplicada y el disco conserva el
 // estado pre-reset (crash-consistent: nunca doble cobro, nunca pérdida).
 static JourneyRepository::Written settleLegInto(std::unique_ptr<Journey>&live,JourneyRepository&r,const std::string&token,const std::string&outcome,bool reduceMotion,Fault f=Fault::None,bool continueSiege=false){
  if(!live)return {false,false,{},"Missing journey owner"};
  //250 Publica el desgaste del asalto (casco/dotación) en AMBAS capas de
  //autoridad ANTES de la decodificación crash-consistent. Sin esto el gemelo
  //re-estadizado jamás ve la derrota (hull>0 recomputa result="" ⇒ hold) ni la
  //dotación seca (dryFlight=false): 'lost' y el abordaje en mitad del combate
  //serían inejecutables por la frontera. Con asalto vivo sólo; si el
  //checkpoint inyectado falla después, el disco sigue byte-idéntico (la
  //publicación es en memoria viva; nada se guarda hasta el checkpoint).
  if(live->legAir())live->syncPaidLegBack();
  auto candidate=JourneyArchive::decode(JourneyArchive::encode(*live));
  std::optional<JourneyRepository::Written>saved;
  const std::function<bool()>checkpoint=[&]{saved=r.save(*candidate,token,f);return saved->published;};
  auto verdict=candidate->settleLeg(outcome,reduceMotion,checkpoint,continueSiege); //286 oleadas encadenadas
  if(verdict!=vy::ledger::LedgerVerdict::Applied){
   if(saved)return std::move(*saved); // CheckpointFailed: published=false; el cabezal explica por qué
   return {false,false,{},"Settlement refused"};
  }
  live.swap(candidate);
  auto fin=r.save(*live,saved->token,f); // publicación final (leg liquidado, air suelto)
  return fin; // puede lanzar; el vivo ya refleja la liquidación
 }
 static JourneyRepository::Written beginBoardingInto(std::unique_ptr<Journey>&live,JourneyRepository&r,const std::string&token,Fault f=Fault::None){
  if(!live)return {false,false,{},"Missing journey owner"};
  if(live->legAir())live->syncPaidLegBack(); //250 mismo motivo: la dotación seca debe verla el gemelo re-estadizado
  auto candidate=JourneyArchive::decode(JourneyArchive::encode(*live));
  std::optional<JourneyRepository::Written>saved;
  const std::function<bool()>checkpoint=[&]{saved=r.save(*candidate,token,f);return saved->published;};
  vy::ledger::Boarding receipt;
  auto verdict=candidate->beginBoarding(checkpoint,receipt);
  if(verdict!=vy::ledger::LedgerVerdict::Applied){
   if(saved)return std::move(*saved);
   return {false,false,{},"Boarding refused"};
  }
  // El recibo queda colgado del leg en el candidato; la primera publicación
  // no lo llevaba. Se publica el estado final (board anotado) para que el
  // token devuelto coincida con los bytes del vivo.
  live.swap(candidate);
  auto fin=r.save(*live,saved->token,f); // publicación final (board anotado)
  return fin;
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
