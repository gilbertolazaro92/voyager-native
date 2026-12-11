#pragma once
#include "vestige_surface.hpp"
#include "watch_state.hpp"
#include "recovery.hpp"
#include "vestige_chests.hpp"
namespace vy::rooms {
// Native32 extends explicit Native31; Native33 adds opt-in D12 remainders.
// Neither inhabitants nor chest stock are synthesised on historical load.
struct Visit {int site=0,direction=1;double x=42,phase=0,walk=0,flash=.18;};
inline void walk(Visit&a,double W,double factor,double dt,double drive){double old=a.x;a.flash=std::max(0.,a.flash-dt);a.x=clamp(a.x+drive*100*factor*dt,14.,W-14);double d=a.x-old;a.phase+=std::abs(d)*.27;if(std::abs(d)>.01)a.direction=d>0?1:-1;a.walk+=(std::min(1.,std::abs(d)/(dt*85))-a.walk)*std::min(1.,dt*14);}
struct Locator {uint64_t id=0;int site=0;double x=0;};
struct Record {std::vector<watchroom::Guard> guards;std::optional<Visit> inside;std::vector<Locator> loads;std::optional<std::vector<std::array<Inventory,2>>> boxes;std::optional<std::vector<std::array<int,2>>> cash;};
inline double width(const std::string&kind){return kind=="lab"?340:322;}
inline Record fresh(const ruins::Record&r){Record a;for(auto&q:r.sites)a.guards.push_back(watchroom::newWatch(q.kind));return a;}
inline const Locator* locator(const Record*r,uint64_t id){if(r)for(auto&q:r->loads)if(q.id==id)return &q;return nullptr;}
inline std::vector<std::array<Inventory,2>> freshBoxes(const ruins::Record&ex,uint32_t seed){
 auto list=ex.sites;for(auto&q:list)q.stored={};auto generated=chests::fillVestiges(std::move(list),seed);std::vector<std::array<Inventory,2>> out;
 for(auto&q:generated){std::array<Inventory,2> row{Inventory(8),Inventory(8)};if(q.site.kind=="dome")for(int k=0;k<2;++k){row[k]=std::move(q.chests[k].bag);row[k].stockEpoch=0;}out.push_back(std::move(row));}return out;
}
inline constexpr int64_t CREDIT_LIMIT=9007199254740991LL;
inline int takeCash(int64_t&balance,int&remainder,int qty){
 if(balance<0||balance>CREDIT_LIMIT||remainder<0||remainder>3||qty<1||qty>64)return 0;
 int n=std::min(remainder,qty);if(balance>CREDIT_LIMIT-n)return 0;balance+=n;remainder-=n;return n;
}
inline std::vector<std::array<int,2>> freshCash(const ruins::Record&ex,uint32_t seed){
 auto list=ex.sites;for(auto&q:list)q.stored={};auto generated=chests::fillVestiges(std::move(list),seed);std::vector<std::array<int,2>> out;
 for(auto&q:generated)out.push_back({q.chests[0].cr,q.chests[1].cr});return out;
}
// Portable account and stationary remainders are distinct authorities. Only
// opted-in Native34 can carry these; historical reads never create either.
inline void validateCash(std::optional<int64_t>credits,const Record*r,const ruins::Record*ex,std::optional<uint32_t>seed={}){
 if(credits&&(*credits<0||*credits>CREDIT_LIMIT))throw std::runtime_error("Invalid portable credits");
 if(r&&r->cash){
  if(!credits||!ex||!seed||r->cash->size()!=ex->sites.size())throw std::runtime_error("Unowned L07 remainders");
  auto original=freshCash(*ex,*seed);
  for(size_t i=0;i<original.size();++i)for(int k=0;k<2;++k)if((*r->cash)[i][k]<0||(*r->cash)[i][k]>original[i][k])throw std::runtime_error("L07 exceeds original remainder");
 }
}
inline void validate(const Record&r,const ruins::Record&ex,const recovery::State*rescue=nullptr,std::optional<uint32_t>seed={}){
 if(rescue&&!rescue->enabled)throw std::runtime_error("Rooms require active rescue");
 if(r.guards.size()!=ex.sites.size()||r.loads.size()>4096)throw std::runtime_error("Room/site count mismatch");
 if(r.boxes){if(r.boxes->size()!=ex.sites.size())throw std::runtime_error("Chest/site count mismatch");
  auto fresh=seed?freshBoxes(ex,*seed):std::vector<std::array<Inventory,2>>{};
  for(size_t i=0;i<r.boxes->size();++i)for(int k=0;k<2;++k){const auto&bag=(*r.boxes)[i][k];if(!bag.valid()||bag.slots.size()!=8||bag.stockEpoch)throw std::runtime_error("Invalid chest bag");
   for(size_t n=0;n<8;++n){const auto&a=bag.slots[n];if(a&&(a.favorite||ex.sites[i].kind!="dome"||n>1||a.n>4))throw std::runtime_error("Invalid chest stack");if(seed&&a){const auto&b=fresh[i][k].slots[n];if(!b||a.id!=b.id||a.n>b.n)throw std::runtime_error("Chest exceeds original remainder");}}
  }
 }
 auto site=[&](int k){if(k<0||size_t(k)>=ex.sites.size())throw std::runtime_error("Invalid interior site");return width(ex.sites[size_t(k)].kind);};
 for(size_t i=0;i<r.guards.size();++i){const auto&g=r.guards[i];const auto&d=watchroom::definition(ex.sites[i].kind);
  if(g.kind!=d.kind||g.hp<0||g.hp>d.max||(!g.answer.empty()&&g.answer!="denied"&&g.answer!="cleared"))throw std::runtime_error("Invalid room guard");
  if(g.pose&&(!std::isfinite((*g.pose)[0]+(*g.pose)[1])||(*g.pose)[0]<32||(*g.pose)[0]>336||(*g.pose)[1]<-47||(*g.pose)[1]>-14))throw std::runtime_error("Invalid guard pose");
  if(g.drop){auto&q=*g.drop;if(g.hp||!std::isfinite(q.x)||std::floor(q.x)!=q.x||q.n<0||q.n>d.scrap*3||(!q.n&&!q.iron&&!q.copper)||(!(std::abs(q.x-(d.mount+22))<=d.slide)&&!(g.pose&&std::abs(q.x-((*g.pose)[0]+22))<=1)))throw std::runtime_error("Invalid guard drop");}
 }
 if(r.inside){auto&a=*r.inside;double w=site(a.site);if((a.direction!=1&&a.direction!=-1)||!std::isfinite(a.x+a.phase+a.walk+a.flash)||a.x<14||a.x>w-14||a.phase<0||a.phase>1e12||a.walk<0||a.walk>1||a.flash<0||a.flash>.24)throw std::runtime_error("Invalid room visit");}
 std::set<uint64_t>ids;for(auto&q:r.loads){double w=site(q.site);if(!q.id||q.id>=9007199254740991ULL||!ids.insert(q.id).second||!std::isfinite(q.x)||q.x<14||q.x>w-14||(rescue&&!rescue->get(q.id)))throw std::runtime_error("Invalid interior recovery locator");if(rescue){auto*row=rescue->get(q.id);const auto&exterior=ex.sites[size_t(q.site)];if(row->fall.x!=exterior.doorX||row->fall.y!=exterior.door)throw std::runtime_error("Interior recovery proxy mismatch");}}
}
inline void write(std::ostream&o,const Record&r){
 o<<"ROOMS32 1 "<<r.guards.size()<<' '<<bool(r.inside)<<' '<<r.loads.size()<<'\n';
 for(auto&g:r.guards){o<<g.kind<<' '<<g.hp<<' '<<(g.answer.empty()?"-":g.answer)<<' '<<bool(g.pose)<<' '<<(g.pose?(*g.pose)[0]:0)<<' '<<(g.pose?(*g.pose)[1]:0)<<' '<<bool(g.drop)<<' '<<(g.drop?g.drop->x:0)<<' '<<(g.drop?g.drop->n:0)<<' '<<(g.drop?g.drop->iron:false)<<' '<<(g.drop?g.drop->copper:false)<<'\n';}
 if(r.inside){auto&a=*r.inside;o<<a.site<<' '<<a.direction<<' '<<a.x<<' '<<a.phase<<' '<<a.walk<<' '<<a.flash<<'\n';}for(auto&a:r.loads)o<<a.id<<' '<<a.site<<' '<<a.x<<'\n';
 if(r.boxes){o<<"CHESTS33 1 "<<r.boxes->size()<<'\n';for(auto&row:*r.boxes)for(auto&bag:row){for(auto&a:bag.slots)o<<a.id<<' '<<a.n<<' '<<a.favorite<<' ';o<<'\n';}}
}
inline Record read(std::istream&in,const ruins::Record&ex){
 Record r;std::string tag;int rev,inside;size_t n,loads;if(!(in>>tag>>rev>>n>>inside>>loads)||tag!="ROOMS32"||rev!=1||n!=ex.sites.size()||(inside!=0&&inside!=1)||loads>4096)throw std::runtime_error("Invalid interior header");
 for(size_t k=0;k<n;++k){watchroom::Guard g;int pose,drop,iron,copper;double x,y,dx;int dn;if(!(in>>g.kind>>g.hp>>g.answer>>pose>>x>>y>>drop>>dx>>dn>>iron>>copper)||(pose!=0&&pose!=1)||(drop!=0&&drop!=1)||(iron!=0&&iron!=1)||(copper!=0&&copper!=1))throw std::runtime_error("Invalid interior guard row");if(g.answer=="-")g.answer.clear();if(pose)g.pose=std::array<double,2>{x,y};else if(x||y)throw std::runtime_error("Noncanonical guard pose");if(drop)g.drop=watchroom::Drop{dx,dn,bool(iron),bool(copper)};else if(dx||dn||iron||copper)throw std::runtime_error("Noncanonical guard drop");r.guards.push_back(std::move(g));}
 if(inside){Visit a;if(!(in>>a.site>>a.direction>>a.x>>a.phase>>a.walk>>a.flash))throw std::runtime_error("Missing room visit");r.inside=a;}
 for(size_t k=0;k<loads;++k){Locator a;if(!(in>>a.id>>a.site>>a.x))throw std::runtime_error("Missing recovery locator");r.loads.push_back(a);}validate(r,ex);return r;
}
inline void readBoxes(std::istream&in,Record&r,const ruins::Record&ex){
 std::string tag;int rev;size_t n;if(!(in>>tag>>rev>>n)||tag!="CHESTS33"||rev!=1||n!=ex.sites.size())throw std::runtime_error("Invalid chest header");
 r.boxes.emplace();for(size_t i=0;i<n;++i){std::array<Inventory,2> row{Inventory(8),Inventory(8)};for(auto&bag:row)for(auto&a:bag.slots){int favorite;if(!(in>>a.id>>a.n>>favorite)||favorite!=0)throw std::runtime_error("Invalid chest row");a.favorite=false;}r.boxes->push_back(std::move(row));}validate(r,ex);
}
}
