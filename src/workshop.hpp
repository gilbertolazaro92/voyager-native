#pragma once
#include "catalog_json.hpp"
#include "inventory.hpp"
// eva_upgrades + env_gear pure economics/instrument1.6.11; not an App equipment owner.
namespace vy::workshop {
using J=catalog::J;
inline constexpr int64_t MAX_CREDITS=9007199254740991ll;
inline constexpr const char* BRANCHES[]={"health","shield","walk","flight","tank","charger"};
inline constexpr const char* CHANNELS[]={"cold","heat","rad"};
inline int rank(const J&j){return j.type==J::Number&&std::isfinite(j.number)&&std::floor(j.number)==j.number?int(std::clamp(j.number,0.,3.)):0;}
struct Record {int64_t credits=0;std::array<int,6>levels{};std::array<bool,3>env{};};
inline Record record(const J&raw){Record r;auto&c=raw.get(u"credits");if(c.type==J::Number&&safeInteger(c.number)&&c.number>0)r.credits=int64_t(c.number);for(int i=0;i<6;++i)r.levels[i]=rank(raw.get(u"levels").get(web::u16(BRANCHES[i])));for(int i=0;i<3;++i){auto&e=raw.get(u"env").get(web::u16(CHANNELS[i]));r.env[i]=raw.get(u"v").type==J::Number&&raw.get(u"v").number==3&&e.type==J::Bool&&e.boolean;}return r;}
inline J json(const Record&r){auto j=catalog::object(),e=catalog::object(),l=catalog::object();catalog::put(j,"v",catalog::json(3));for(int i=0;i<3;++i)catalog::put(e,CHANNELS[i],catalog::json(r.env[i]));catalog::put(j,"env",e);catalog::put(j,"credits",catalog::json(double(r.credits)));for(int i=0;i<6;++i)catalog::put(l,BRANCHES[i],catalog::json(r.levels[i]));catalog::put(j,"levels",l);return j;}
inline int branch(const std::string&id){for(int i=0;i<6;++i)if(id==BRANCHES[i])return i;return -1;}
inline int channel(const std::string&id){for(int i=0;i<3;++i)if(id==CHANNELS[i])return i;return -1;}
inline int stepSize(const std::string&id){return id=="walk"||id=="flight"?10:id=="charger"?2:20;}
inline int statusValue(const std::string&id,int n){return (id=="charger"?8:100)+stepSize(id)*std::clamp(n,0,3);}
struct Stats {int maxHealth=100,maxShield=100,maxJet=100;double walkFactor=1,flightFactor=1;};
inline Stats suitStats(const Record&r){return {statusValue("health",r.levels[0]),statusValue("shield",r.levels[1]),statusValue("tank",r.levels[4]),statusValue("walk",r.levels[2])/100.,statusValue("flight",r.levels[3])/100.};}
inline J json(const Stats&s){auto j=catalog::object();catalog::put(j,"maxHealth",catalog::json(s.maxHealth));catalog::put(j,"maxShield",catalog::json(s.maxShield));catalog::put(j,"maxJet",catalog::json(s.maxJet));catalog::put(j,"walkFactor",catalog::json(s.walkFactor));catalog::put(j,"flightFactor",catalog::json(s.flightFactor));return j;}
inline int shotLimit(const Record&r){return statusValue("charger",r.levels[5]);}
struct Upgrade {int n=0;std::optional<int>price;int from=0,to=0;std::string why;};
inline std::optional<Upgrade> upgradeQuote(const Record&r,const std::string&id){int i=branch(id);if(i<0)return {};int n=std::clamp(r.levels[i],0,3);std::optional<int>price=n<3?std::optional<int>{(n+1)*3}:std::nullopt;return Upgrade{n,price,statusValue(id,n),statusValue(id,std::min(3,n+1)),!price?"evaDone":r.credits<*price?"evaShort":""};}
struct Liner {bool fitted=false;int price=0;std::string why;};
inline std::optional<Liner>linerQuote(const Record&r,const std::string&id){int i=channel(id);if(i<0)return {};int price=6+i*3;return Liner{r.env[i],price,r.env[i]?"eqAlready":r.credits<price||r.credits>MAX_CREDITS?"evaShort":""};}
inline J exposureSample(const std::string&profile,const std::string&cover,const J&weather,const std::array<bool,3>&env){bool storm=cover=="exposed"&&weather.get(u"activo").type==J::Bool&&weather.get(u"activo").boolean;auto&type=weather.get(u"tipo");auto kind=type.type==J::String?web::narrow(type.string):"";std::array<int,3>raw{{storm&&profile=="envCold"&&kind=="nieve"?100:0,storm&&(profile=="envHot"||profile=="envRad")&&(kind=="arena"||kind=="ceniza")?100:0,profile=="envRad"&&cover!="sealed"?100:0}};auto j=catalog::object();for(int i=0;i<3;++i){auto c=catalog::object();catalog::put(c,"outside",catalog::json(raw[i]));catalog::put(c,"inside",catalog::json(raw[i]*(env[i]?.25:1)));catalog::put(j,CHANNELS[i],c);}return j;}
} // namespace vy::workshop
