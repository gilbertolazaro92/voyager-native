#pragma once
#include "../src/journey_controller.hpp"
#include "station75_support.hpp"
#include <filesystem>
namespace fs=std::filesystem;
using J93=expedition::Journey;using Ar93=expedition::JourneyArchive;using C93=expedition::JourneyController;using A93=C93::Action;using Op93=cargo::Operation;
static std::string read93(const fs::path&p){std::ifstream f(p,std::ios::binary);ck(bool(f),"93 fixture exists");return {std::istreambuf_iterator<char>(f),{}};}
static void put93(const fs::path&p,const std::string&b){std::ofstream f(p,std::ios::binary);f<<b;ck(bool(f),"93 fixture write");}
static std::unique_ptr<J93> load93(){return Ar93::decode(read93("qa/sanitizers-i68690-timeout-state.vyjourney"));}
static void land93(J93&j){j.stepFlight(1);j.stepFlight(1);ck(j.primary(),"93 actual assisted landing starts");for(int n=0;n<4000&&!j.returning().trajectory().ship().seated();++n)j.stepFlight(.025);for(int n=0;n<100&&!j.returning().cargoReady();++n)j.stepFlight(.025);ck(j.returning().cargoReady(),"93 actual closed landed cabin ready");}
static auto totals93(const J93&j){std::array<int,18>q{};for(const auto*v:{&j.evaStock(),&j.holdStock()})for(const auto&s:v->slots)if(s)q[s.id]+=s.n;return q;}
static C93::Result cmd93(C93&c,A93 a,int index=0,int qty=1){if(!c.view().armed)c.frame({c.view().generation,.025});C93::Command k;k.action=a;k.generation=c.view().generation;k.serial=c.view().lastCommand+1;k.cargoIndex=index;k.cargoQty=qty;return c.execute(k);}
// Independent snapshot excluding ONLY the two inventories; compares every other
// extended resource and tool in the receipt, not a lossy list of selected fields.
static std::string nonstock93(const J93&j){auto s=j.returning().resources().state();auto q=catalog::object();catalog::put(q,"work",workshop::json(s.work));catalog::put(q,"core",reactor::json(s.core));catalog::put(q,"millCount",catalog::json(s.millCount));catalog::put(q,"toolAvailable",catalog::json(s.toolAvailable));catalog::put(q,"health",catalog::json(s.health));catalog::put(q,"shield",catalog::json(s.shield));catalog::put(q,"jetFuel",catalog::json(s.jetFuel));catalog::put(q,"delay",catalog::json(s.shieldRechargeDelay));catalog::put(q,"star",catalog::json(s.storage.star));catalog::put(q,"body",catalog::json(s.storage.body));catalog::put(q,"habitation",catalog::json(s.storage.habitation));catalog::put(q,"progress",s.storage.progress);catalog::put(q,"distant",s.storage.distant);auto a=catalog::array();for(auto&t:s.storage.locker.slots){auto z=catalog::array();z.values={catalog::json(t.id),catalog::json(t.n),catalog::json(t.favorite)};a.values.push_back(z);}catalog::put(q,"locker",a);catalog::put(q,"lockerEpoch",catalog::json(double(s.storage.locker.stockEpoch)));catalog::put(q,"fuel",catalog::json(j.returning().resources().fuel()));if(auto&t=j.returning().resources().tool()){catalog::put(q,"tool",t->save());catalog::put(q,"toolCap",catalog::json(t->cap()));}return web::stringify(q);}
