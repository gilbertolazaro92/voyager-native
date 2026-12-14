#pragma once
#include "catalog_origin.hpp"
#include "recovery.hpp"
#include "vestige_rooms.hpp"
namespace vy::expedition::signals {
// A key names a LOCAL Native crate unambiguously. Never a second copy of its
// sealed load, nor a Web-global id or permission to collect on another world.
struct Key {uint32_t seed=0;std::optional<catalog::StellarOrigin>stellar;std::string body;uint64_t id=0;};
inline bool operator==(const Key&a,const Key&b){return a.seed==b.seed&&a.stellar==b.stellar&&a.body==b.body&&a.id==b.id;}
inline Key key(const catalog::Origin&o,uint64_t id){return {o.systemSeed,o.stellar,o.body,id};}
inline bool sameWorld(const Key&k,const catalog::Origin&o){return k.seed==o.systemSeed&&k.stellar==o.stellar&&k.body==o.body;}
struct Signal {Key key;std::string world,kind;int width=0,amount=0,slots=0,favorites=0;double depth=0;recovery::Point fall;std::optional<recovery::Point>anchor;bool current=false,selected=false;};
inline std::string place(const Key&k){return (k.stellar?"G"+(k.stellar->star<10?std::string("0"):std::string())+std::to_string(k.stellar->star):"SISTEMA "+std::to_string(k.seed))+" / "+k.body;}
inline Signal summary(const catalog::Origin&o,int width,const recovery::Row&r,bool current,uint64_t selected,const std::string&world){
 Signal s;s.key=key(o,r.id);s.width=width;s.world=world;s.kind=r.kind;s.depth=r.depth;s.fall=r.fall;s.anchor=r.anchor;s.current=current;s.selected=current&&selected==r.id;
 for(const auto&a:r.load)if(a){s.amount+=a.n;++s.slots;s.favorites+=a.favorite;}return s;
}
// Only private, ALREADY validated inert Native archives enter here. Parse the
// two provenance/recovery sections, not parsePrototype (which regenerates worlds).
// Stack values live on the parser stack only, reduced immediately to counts.
inline void interior(Signal&s,const rooms::Record*r){if(auto*l=rooms::locator(r,s.key.id)){s.kind="interior "+r->guards.at(size_t(l->site)).kind+" / camara "+std::to_string(l->site);s.depth=0;s.anchor.reset();}}
inline std::vector<Signal> inert(const std::string&raw){
 size_t at=raw.find("\nRETURN19 ");if(at==std::string::npos)return {};
 auto baseAt=raw.rfind("VOYAGER-NATIVE-PROTOTYPE ");if(baseAt==std::string::npos)throw std::runtime_error("Recovery index missing Native header");
 auto first=raw.find('\n',baseAt);std::istringstream header(raw.substr(baseAt,raw.find('\n',first+1)-baseAt));std::string tag;int native=0,width=0,height=0;uint32_t seed=0;header>>tag>>native>>seed>>width>>height;
 size_t c=raw.find("\nCATALOG26 ");if(c==std::string::npos)c=raw.find("\nCATALOG25 ");if(c==std::string::npos)throw std::runtime_error("Recovery index lacks origin");
 std::istringstream provenance(raw.substr(c+1,raw.find('\n',c+1)-c-1));catalog::Origin o;int rev=0;provenance>>tag>>rev>>o.systemSeed>>o.body;o.recipe=tag=="CATALOG26"?2:1;
 if(rev>=3){catalog::StellarOrigin star;provenance>>star.galaxySeed>>star.star;o.stellar=star;}if(rev==4){int v=0,w=0;uint32_t s=0;provenance>>v>>s>>w;o.surfaceWidth=w;}
 if(!header||!provenance)throw std::runtime_error("Invalid recovery index provenance");
 std::istringstream in(raw.substr(at+1));int enabled=0,count=0,phase=0;uint64_t serial=0,selected=0;double time=0;in>>tag>>enabled>>serial>>selected>>count>>phase>>time;
 if(!in||tag!="RETURN19"||count<0||count>4096)throw std::runtime_error("Invalid recovery index count");
 int vital=0;double health=0,grace=0,fall=0;in>>tag>>vital>>health>>grace>>fall;if(!in||tag!="VITAL19")throw std::runtime_error("Invalid recovery index vitality");
 std::vector<Signal> out;out.reserve(size_t(count));auto name=catalog::originBody(o).name;
 for(int i=0;i<count;++i){Signal s;s.key=key(o,0);s.width=width;s.world=name;int anchor=0;recovery::Point p;in>>s.key.id>>s.fall.x>>s.fall.y>>s.depth>>s.kind>>anchor>>p.x>>p.y;if(anchor)s.anchor=p;
  for(int slot=0;slot<16;++slot){int id=0,n=0,fav=0;in>>id>>n>>fav;if(n){s.amount+=n;++s.slots;s.favorites+=fav;}}
  if(!in)throw std::runtime_error("Truncated recovery index");out.push_back(std::move(s));
 }
 size_t room=raw.find("\nROOMS32 ");if(room!=std::string::npos){std::istringstream ri(raw.substr(room+1));int rev=0,visit=0;size_t guards=0,loads=0;ri>>tag>>rev>>guards>>visit>>loads;if(!ri||rev!=1||guards>8||loads>4096||(visit!=0&&visit!=1))throw std::runtime_error("Invalid room index");std::vector<std::string>kinds;std::string line;std::getline(ri,line);for(size_t k=0;k<guards;++k){std::getline(ri,line);std::istringstream row(line);std::string kind;row>>kind;kinds.push_back(kind);}if(visit)std::getline(ri,line);for(size_t k=0;k<loads;++k){uint64_t id;int site;double x;ri>>id>>site>>x;if(!ri||site<0||size_t(site)>=kinds.size())throw std::runtime_error("Invalid room load index");for(auto&s:out)if(s.key.id==id){s.kind="interior "+kinds[size_t(site)]+" / camara "+std::to_string(site);s.depth=0;s.anchor.reset();}}}
 return out;
}
}
