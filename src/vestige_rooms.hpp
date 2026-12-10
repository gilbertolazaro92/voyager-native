#pragma once
#include "vestige_surface.hpp"
#include "watch_state.hpp"
#include "recovery.hpp"
namespace vy::rooms {
// Native32 extends explicit Native31; never synthesised on historical load.
struct Visit {int site=0,direction=1;double x=42,phase=0,walk=0,flash=.18;};
inline void walk(Visit&a,double W,double factor,double dt,double drive){double old=a.x;a.flash=std::max(0.,a.flash-dt);a.x=clamp(a.x+drive*100*factor*dt,14.,W-14);double d=a.x-old;a.phase+=std::abs(d)*.27;if(std::abs(d)>.01)a.direction=d>0?1:-1;a.walk+=(std::min(1.,std::abs(d)/(dt*85))-a.walk)*std::min(1.,dt*14);}
struct Locator {uint64_t id=0;int site=0;double x=0;};
struct Record {std::vector<watchroom::Guard> guards;std::optional<Visit> inside;std::vector<Locator> loads;};
inline double width(const std::string&kind){return kind=="lab"?340:322;}
inline Record fresh(const ruins::Record&r){Record a;for(auto&q:r.sites)a.guards.push_back(watchroom::newWatch(q.kind));return a;}
inline const Locator* locator(const Record*r,uint64_t id){if(r)for(auto&q:r->loads)if(q.id==id)return &q;return nullptr;}
inline void validate(const Record&r,const ruins::Record&ex,const recovery::State*rescue=nullptr){
 if(rescue&&!rescue->enabled)throw std::runtime_error("Rooms require active rescue");
 if(r.guards.size()!=ex.sites.size()||r.loads.size()>4096)throw std::runtime_error("Room/site count mismatch");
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
}
inline Record read(std::istream&in,const ruins::Record&ex){
 Record r;std::string tag;int rev,inside;size_t n,loads;if(!(in>>tag>>rev>>n>>inside>>loads)||tag!="ROOMS32"||rev!=1||n!=ex.sites.size()||(inside!=0&&inside!=1)||loads>4096)throw std::runtime_error("Invalid interior header");
 for(size_t k=0;k<n;++k){watchroom::Guard g;int pose,drop,iron,copper;double x,y,dx;int dn;if(!(in>>g.kind>>g.hp>>g.answer>>pose>>x>>y>>drop>>dx>>dn>>iron>>copper)||(pose!=0&&pose!=1)||(drop!=0&&drop!=1)||(iron!=0&&iron!=1)||(copper!=0&&copper!=1))throw std::runtime_error("Invalid interior guard row");if(g.answer=="-")g.answer.clear();if(pose)g.pose=std::array<double,2>{x,y};else if(x||y)throw std::runtime_error("Noncanonical guard pose");if(drop)g.drop=watchroom::Drop{dx,dn,bool(iron),bool(copper)};else if(dx||dn||iron||copper)throw std::runtime_error("Noncanonical guard drop");r.guards.push_back(std::move(g));}
 if(inside){Visit a;if(!(in>>a.site>>a.direction>>a.x>>a.phase>>a.walk>>a.flash))throw std::runtime_error("Missing room visit");r.inside=a;}
 for(size_t k=0;k<loads;++k){Locator a;if(!(in>>a.id>>a.site>>a.x))throw std::runtime_error("Missing recovery locator");r.loads.push_back(a);}validate(r,ex);return r;
}
}
