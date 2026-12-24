#pragma once
#include "watch_runtime.hpp"
// blockade.js (1.8.4) · Bloqueo orbital de una fortaleza. Puerto puro 1:1
// (verificado por oráculo en tests/fort278_tests.cpp, ronda-278): tres fases
// —naves, satélites, cañones— en orden fijo; el plan deriva de peligro/ancho
// del cuerpo con una variación por semilla. Cableado jugable en la ronda-280:
// el trayecto emite ticket.siege con la fase pendiente (flight_route.js
// siegeOf/issueTicket), el asalto la libra (makeContact) y al vencerla se
// marca con markPhase en el registro de la partida (Journey::siege_).
namespace vy::blockade {
using catalog::J;
inline constexpr uint32_t BLOCK_SALT=0x2c9be51du;
inline constexpr int WIDE_TILES=512;
struct Phase {const char *key,*foe,*es,*en,*esLower,*enLower;};
inline constexpr Phase PHASES[]={
 {"ships","nave","Naves","Ships","naves","ships"},
 {"sats","satelite","Satélites","Satellites","satélites","satellites"},
 {"guns","canon","Cañones","Guns","cañones","guns"}};
inline constexpr int CAPS[]={5,4,3}; // ships, sats, guns
struct Counts {int ships=0,sats=0,guns=0;int at(int i)const{return i==0?ships:i==1?sats:guns;}};
inline bool finiteNumber(const J &j){return j.type==J::Number&&std::isfinite(j.number);}
inline const J &jget(const J &o,const std::string &key){static const J nullJ;return o.type==J::Object?o.get(web::u16(key)):nullJ;}
inline int dangerOf(const J &body){double d=std::trunc(chests::numberValue(jget(body,"danger")));return std::isfinite(d)?int(clamp(d,0.,2.)):0;}
inline bool wide(const J &body){const J &w=jget(body,"widthTiles");return finiteNumber(w)&&w.number>WIDE_TILES;}
inline uint32_t bodySeed(const J &body){double n=chests::numberValue(jget(body,"seed"));return std::isfinite(n)?uint32js(n):0;}
inline bool isFortress(const J &body){return body.type==J::Object&&jget(body,"fortress").truth();}
// extraPhase: una tirada por cuerpo; o no hay extra, o una fase suma exactamente uno.
inline std::optional<int> extraPhase(uint32_t seed,const J &body,const Counts &base){
 Rng r(seed^bodySeed(body)^BLOCK_SALT);
 if(r.next()<0.5)return {};
 std::vector<int> room;for(int i=0;i<3;++i)if(base.at(i)<CAPS[i])room.push_back(i);
 if(room.empty())return {};
 int pick=int(std::floor(r.next()*double(room.size())));if(pick>=int(room.size()))pick=int(room.size())-1;
 return room[size_t(pick)];
}
inline Counts phaseCounts(const J &body,uint32_t seed=0){
 int d=dangerOf(body);bool w=wide(body);
 Counts base{2+d+(w?1:0),2+(d>=2?1:0),3};
 if(auto extra=extraPhase(seed,body,base)){if(*extra==0)base.ships++;else if(*extra==1)base.sats++;else base.guns++;}
 return base;
}
struct Plan {std::string body;Counts counts;int total=0;};
inline std::optional<Plan> blockadePlan(const J &body,uint32_t systemSeed=0){
 if(!isFortress(body))return {};
 auto n=phaseCounts(body,systemSeed);
 return Plan{vestiges::stringValue(jget(body,"id")),n,n.ships+n.sats+n.guns};
}
inline std::vector<std::string> clearedPhases(const J &record,const std::string &bodyId){
 auto rec=record.type==J::Object?jget(record,bodyId):record;
 auto list=jget(rec,"cleared");
 std::vector<std::string> seen;
 if(list.type==J::Array)for(auto &v:list.values){
  if(v.type!=J::String)continue;auto k=web::narrow(v.string);
  bool ok=false;for(auto &p:PHASES)if(k==p.key)ok=true;
  if(ok&&std::find(seen.begin(),seen.end(),k)==seen.end())seen.push_back(k);
 }
 std::vector<std::string> out;for(auto &p:PHASES)if(std::find(seen.begin(),seen.end(),p.key)!=seen.end())out.push_back(p.key);
 return out;
}
inline std::optional<Phase> nextPhase(const J &record,const std::optional<Plan> &plan){
 if(!plan)return {};
 auto done=clearedPhases(record,plan->body);
 for(auto &p:PHASES)if(std::find(done.begin(),done.end(),p.key)==done.end())return p;
 return {};
}
inline J spreadJ(const J &v){
 auto j=catalog::object();
 if(v.type==J::Object)return v;
 if(v.type==J::Array)for(size_t i=0;i<v.values.size();++i)j.put(web::u16(std::to_string(i)),v.values[i]);
 if(v.type==J::String)for(size_t i=0;i<v.string.size();++i){J x;x.type=J::String;x.string=v.string.substr(i,1);j.put(web::u16(std::to_string(i)),x);}
 return j;
}
inline J markPhase(const J &record,const std::optional<Plan> &plan,const std::string &key){
 bool known=false;for(auto &p:PHASES)if(key==p.key)known=true;
 if(!plan||!known)return record.type==J::Null?catalog::object():record;
 auto next=spreadJ(record);
 auto done=clearedPhases(record,plan->body);
 if(std::find(done.begin(),done.end(),key)!=done.end())return next;
 auto merged=catalog::array();
 for(auto &p:PHASES)if(key==p.key||std::find(done.begin(),done.end(),p.key)!=done.end())merged.values.push_back(catalog::json(p.key));
 const J &praw=record.type==J::Object?jget(record,plan->body):record;
 auto prev=(praw.type==J::Object||praw.type==J::Array)?spreadJ(praw):catalog::object();
 catalog::put(prev,"cleared",merged);next.put(web::u16(plan->body),prev);return next;
}
inline bool canLand(const J &record,const std::optional<Plan> &plan){
 if(!plan)return true;return clearedPhases(record,plan->body).size()==3;
}
inline std::string blockadeLine(const J &record,const std::optional<Plan> &plan,bool en=false){
 if(!plan)return "";
 auto done=clearedPhases(record,plan->body);
 if(done.size()==3)return en?"Orbit clear: you can land.":"Órbita limpia: puedes aterrizar.";
 std::string out=en?"Defences: ":"Defensas: ";
 bool first=true;
 for(auto &p:PHASES){
  if(std::find(done.begin(),done.end(),p.key)!=done.end())continue;
  if(!first)out+=", ";first=false;out+=en?p.enLower:p.esLower;
 }
 out+=en?" pending.":" pendientes.";return out;
}
// ---------- Cableado de trayecto (flight_route.js siegeOf/makeContact, 280) ----------
// Fase concreta del plan con su cuenta: lo que el ticket del trayecto guarda
// ({body,key}) y lo que el asalto libra (foe/count del plan).
struct PhaseInfo {std::string key,foe;int count=0;};
inline int phaseIndex(const std::string &key){for(int i=0;i<3;++i)if(key==PHASES[i].key)return i;return -1;}
inline std::optional<PhaseInfo> phaseInfo(const std::optional<Plan> &plan,const std::string &key){
 if(!plan)return {};
 int i=phaseIndex(key);if(i<0)return {};
 return PhaseInfo{PHASES[i].key,PHASES[i].foe,plan->counts.at(i)};
}
// siegeOf(s, body): plan del cuerpo + su fase pendiente según el registro;
// nullopt si no es fortaleza o la órbita ya está limpia (sin fase en el ticket).
struct SiegeTicket {std::string body,key,foe;int count=0;};
inline std::optional<SiegeTicket> siegeTicket(const J &record,const J &body,uint32_t systemSeed=0){
 auto plan=blockadePlan(body,systemSeed);if(!plan)return {};
 auto ph=nextPhase(record,plan);if(!ph)return {};
 int i=phaseIndex(ph->key);
 return SiegeTicket{plan->body,ph->key,ph->foe,plan->counts.at(i)};
}
// Registro mínimo {bodyId:{cleared:[...]}} desde una lista ya saneada; lo usa
// el propietario (Journey) para consultar el puerto puro sin otro estado.
inline J recordWithCleared(const std::string &bodyId,const std::vector<std::string> &cleared){
 auto rec=catalog::object(),inner=catalog::object(),arr=catalog::array();
 for(auto &k:cleared)arr.values.push_back(catalog::json(k));
 catalog::put(inner,"cleared",std::move(arr));
 catalog::put(rec,bodyId.c_str(),std::move(inner));
 return rec;
}
// Sanea una lista de fases (válidas, sin duplicar, orden canónico del plan).
inline std::vector<std::string> canonicalCleared(const std::vector<std::string> &in){
 std::vector<std::string> seen;
 for(auto &k:in)if(phaseIndex(k)>=0&&std::find(seen.begin(),seen.end(),k)==seen.end())seen.push_back(k);
 std::vector<std::string> out;
 for(auto &p:PHASES)if(std::find(seen.begin(),seen.end(),p.key)!=seen.end())out.push_back(p.key);
 return out;
}
} // namespace vy::blockade
