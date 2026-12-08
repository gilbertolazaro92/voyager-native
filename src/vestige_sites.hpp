#pragma once
#include "expedition_field.hpp"
// Original vestige_sites + homeHosts, data-only. No App/save IO/rendering/interiors.
namespace vy::vestiges {
using catalog::J;
struct Kind {const char *name;uint32_t salt;double chance;bool lab;};
inline constexpr Kind KINDS[]={{"lab",0x6173b431u,.27,true},{"dome",0x5c104ac3u,.32,false}};
inline const Kind &kindOf(const std::string &name){for(const auto &k:KINDS)if(name==k.name)return k;throw std::runtime_error("Unknown vestige kind");}
using Hosts=std::map<std::string,std::string>;
struct Site {
  double x=0,y=0,doorX=0,door=0;
  std::optional<double> clueX,clueY,shaftY;
  std::vector<double> feet;
  std::vector<std::array<int,2>> cut;
  int tx=0,ty=0;
  std::string kind,id;
  J stored;
};
struct Context {const horizons::System &system;std::string id;field::Prepared &live;};
inline double px(int tx){return (tx+.5)*TILE;}
inline double gap(const World &w,double a,double b){return std::abs(wrapDelta(a,b,w.width()));}
inline Hosts sponsors(const horizons::System &sys){
  auto rank=[&](size_t i,const Kind &k){auto b=sys.at(i);Rng r(b.body.seed^k.salt);return r.next()+horizons::base(b)/704.;};
  auto choose=[&](const Kind &k,bool moon,bool avoidSelene){std::optional<size_t> best;
    for(size_t i=0;i<sys.catalogue.bodies.size();++i){const auto &b=sys.catalogue.bodies[i];
      if((moon?b.kind!="luna":b.kind!="planeta")||(avoidSelene&&sys.catalogue.selene&&b.id==*sys.catalogue.selene))continue;
      if(!best||rank(i,k)>rank(*best,k)||(rank(i,k)==rank(*best,k)&&b.id<sys.catalogue.bodies[*best].id))best=i;
    }return best;
  };
  Hosts out;auto lab=choose(KINDS[0],true,true);if(!lab)lab=choose(KINDS[0],true,false);
  auto dome=choose(KINDS[1],false,false);if(lab)out["lab"]=sys.catalogue.bodies[*lab].id;if(dome)out["dome"]=sys.catalogue.bodies[*dome].id;return out;
}
inline std::vector<std::string> candidateKinds(const catalog::Celestial &b,const Hosts &home={}){
  std::vector<std::string> out;if(b.kind=="estacion")return out;
  for(const auto &k:KINDS){auto it=home.find(k.name);Rng r(b.seed^k.salt^0x273a2957u);if((it!=home.end()&&it->second==b.id)||r.next()<k.chance)out.push_back(k.name);}return out;
}
inline std::optional<Site> labShape(const generation::Planet &p,int tx){
  const auto &w=p.world;double x=px(tx);std::vector<double> heights;
  for(int d=-4;d<=3;++d)heights.push_back(w.surfaceAt(x+d*TILE));
  auto mm=std::minmax_element(heights.begin(),heights.end());Site s;s.x=x;s.y=*mm.first-7;s.doorX=wrap(x-3*TILE,w.width());s.door=w.surfaceAt(s.doorX);
  for(int d:{-32,-16,16,32})s.feet.push_back(w.surfaceAt(x+d));
  if(*mm.second-*mm.first>2*TILE||std::abs(heights[0]-s.door)>TILE||s.door-*mm.first>2*TILE)return {};
  int i=0;for(int d:{-32,-16,16,32}){double y=s.feet[i++]+TILE+1;if(!w.at(int(std::floor((x+d)/TILE)),int(std::floor(y/TILE))))return {};}
  s.tx=tx;s.ty=p.heights.at(tx);return s;
}
inline std::optional<Site> domeShape(const generation::Planet &p,int tx,int ty){
  const auto &w=p.world;int roof=ty-4;if(ty-p.heights.at(tx)<8||ty>w.rows-4)return {};
  for(int j:{-2,-1,0,2})if(!w.at(tx+j,ty)||!w.at(tx+j,ty+1))return {};
  Site s;s.x=px(tx);s.y=ty*TILE;s.tx=tx;s.ty=ty;
  for(int j=-2;j<=2;++j){if(roof-p.heights[wrapi(tx+j,w.cols)]<3)return {};
    for(int k=roof;k<ty;++k){int v=w.at(tx+j,k);if(!v)continue;if(v>=9||s.cut.size()==6)return {};s.cut.push_back({wrapi(tx+j,w.cols),k});}
  }
  bool sealed=true;for(int j:{-3,3})for(int d:{1,2,3,4})if(!w.at(tx+j,ty-d))sealed=false;
  if(sealed)return {};
  s.doorX=wrap(s.x-TILE,w.width());s.door=ty*TILE;s.clueX=wrap(s.doorX+2*TILE,w.width());s.clueY=w.surfaceAt(s.doorX+2*TILE);s.shaftY=w.surfaceAt(s.doorX);return s;
}
// String() and parseInt(radix10) for JSON legacy edit columns; no code evaluation.
inline std::string stringValue(const J &j){
  if(j.type==J::String)return web::narrow(j.string);
  if(j.type==J::Object)return "[object Object]";
  if(j.type!=J::Array)return web::stringify(j);
  std::string out;for(size_t i=0;i<j.values.size();++i){if(i)out+=",";if(j.values[i].type!=J::Null)out+=stringValue(j.values[i]);}return out;
}
inline std::set<int> oldColumns(int n,const J &old,const J &legacy){
  if(n<=0)throw std::runtime_error("Legacy columns require positive world width");
  std::set<int> out;
  for(const auto *o:{&old,&legacy})for(const auto &name:{"excavado","plantados"}){
    const auto &v=o->get(web::u16(name));std::string text=v.truth()?stringValue(v):"";size_t from=0;
    while(from<=text.size()){
      size_t end=text.find(',',from);if(end==std::string::npos)end=text.size();auto token=web::u16(text.substr(from,end-from));
      size_t i=0;auto white=[](char16_t c){return c==9||c==10||c==11||c==12||c==13||c==32||c==160||c==0x1680||(c>=0x2000&&c<=0x200a)||c==0x2028||c==0x2029||c==0x202f||c==0x205f||c==0x3000||c==0xfeff;};
      while(i<token.size()&&white(token[i]))++i;
      bool neg=false;if(i<token.size()&&(token[i]=='-'||token[i]=='+')){neg=token[i]=='-';++i;}
      size_t start=i;std::string digits;while(i<token.size()&&token[i]>='0'&&token[i]<='9')digits+=char(token[i++]);
      if(i>start){double value=std::strtod(digits.c_str(),nullptr);if(neg)value=-value;if(std::isfinite(value))out.insert(int(wrap(value,n)));}
      if(end==text.size())break;
      from=end+1;
    }
  }return out;
}
using Zones=std::vector<std::array<double,2>>;
inline Zones boundaries(const Context &s,const J &old={},const J &legacy={}){
  const auto &p=s.live.planet;const auto &f=s.live.layout;const auto &w=p.world;Zones z{{w.spawnX,233},{ship::berth(w,p.trees,f.shipX),250}};
  auto add=[&](const J &v,double r){if(v.type==J::Number&&std::isfinite(v.number))z.push_back({v.number,r});};
  add(legacy.get(u"ship").get(u"x"),180);add(legacy.get(u"player").get(u"x"),68);add(old.get(u"hab").get(u"x"),160);
  if(f.site){z.push_back({f.site->x,172});z.push_back({wrap(f.site->habX+93,w.width()),192});z.push_back({px(f.site->tx),76});}
  if(f.post)z.push_back({f.post->base,115});
  if(f.fauna)for(const auto &g:f.fauna->groups)z.push_back({g.site.x,145});
  for(const auto &v:f.robots)z.push_back({v.base,v.cave?69.:105.});
  return z;
}
inline bool allowed(const Context &s,int tx,const Kind &kind,const Zones &zones,const std::set<int> &edited,const std::vector<Site> &list){
  const auto &p=s.live.planet;const auto &f=s.live.layout;const auto &w=p.world;double x=px(tx);
  for(auto z:zones)if(gap(w,z[0],x)<z[1])return false;
  for(const auto &q:list)if(gap(w,q.x,x)<275)return false;
  for(int j=-4;j<=4;++j)if(edited.count(wrapi(tx+j,w.cols)))return false;
  for(const auto &a:p.trees)if(gap(w,x,a.x)<(kind.lab?71:45))return false;
  for(const auto &a:p.plants)if(gap(w,x,a.x)<(kind.lab?56:39))return false;
  for(const auto &q:f.veins)if(gap(w,x,q.x)<(kind.lab?61:39))return false;
  for(const auto &q:f.heatVeins)if(gap(w,x,px(q.tx))<(kind.lab?61:39))return false;
  return true;
}
inline std::optional<Site> findSite(const Context &s,const std::string &kind,const Zones &zones,const std::set<int> &edited,const std::vector<Site> &list,std::optional<double> target={}){
  const auto &k=kindOf(kind);const auto &p=s.live.planet;const auto &w=p.world;Rng r(w.seed^k.salt);std::vector<int> cols(w.cols);std::iota(cols.begin(),cols.end(),0);
  for(int i=w.cols-1;i>0;--i)std::swap(cols[i],cols[int(std::floor(r.next()*(i+1)))]);
  if(target)std::stable_sort(cols.begin(),cols.end(),[&](int a,int b){return std::floor(gap(w,px(a),*target)/(12*TILE))<std::floor(gap(w,px(b),*target)/(12*TILE));});
  std::optional<Site> best;
  for(int tx:cols){if(!allowed(s,tx,k,zones,edited,list))continue;if(k.lab){if(auto q=labShape(p,tx))return q;continue;}
    for(int d=9;d<=35;++d){auto q=domeShape(p,tx,p.heights[tx]+d);if(!q)continue;if(q->cut.empty())return q;if(!best||q->cut.size()<best->cut.size())best=q;}
  }return best;
}
inline bool canHost(const Context &s,const std::string &kind,const Hosts &hosts={}){
  kindOf(kind);auto z=boundaries(s);std::vector<Site> list;
  auto candidates=candidateKinds(s.system.body(s.id).body,hosts);
  if(kind=="dome"&&std::find(candidates.begin(),candidates.end(),"lab")!=candidates.end())if(auto q=findSite(s,"lab",z,{},list))list.push_back(*q);
  return bool(findSite(s,kind,z,{},list));
}
// Pure host selection, no global mutable cache. Caller can retain the result for a system.
// Base-width terrain is used even if the live/selected body has expanded horizons.
inline Hosts homeHosts(const horizons::System &sys,const std::string &id,field::Prepared &live){
  sys.body(id);Hosts preferred=sponsors(sys),chosen;std::map<std::string,field::Prepared> staged;
  auto terrain=[&](size_t i)->field::Prepared&{
    auto b=sys.at(i);if(b.body.id==id&&b.body.width==horizons::base(b))return live;
    auto it=staged.find(b.body.id);if(it!=staged.end())return it->second;
    auto baseSys=sys;baseSys.catalogue.bodies[i].width=horizons::base(b);auto p=field::prepare(baseSys,b.body.id);
    return staged.emplace(b.body.id,std::move(p)).first->second;
  };
  for(const auto &k:KINDS){std::vector<size_t> order;auto it=preferred.find(k.name);
    if(it!=preferred.end())for(size_t i=0;i<sys.catalogue.bodies.size();++i)if(sys.catalogue.bodies[i].id==it->second)order.push_back(i);
    for(size_t i=0;i<sys.catalogue.bodies.size();++i)if(order.empty()||i!=order.front())order.push_back(i);
    for(size_t i:order){auto &p=terrain(i);Context c{sys,sys.catalogue.bodies[i].id,p};if(canHost(c,k.name,chosen)){chosen[k.name]=c.id;break;}}
  }return chosen;
}
inline std::vector<Site> placeVestiges(const Context &s,const J &old={},const J &legacy={},const Hosts &hosts={}){
  const auto &b=s.system.body(s.id);auto &p=s.live.planet;auto &w=p.world;const auto &record=old.get(u"vestiges");std::vector<Site> list;
  bool saved=horizons::equalNumber(record.get(u"v"),1)&&horizons::equalNumber(record.get(u"seed"),s.system.catalogue.seed)&&record.get(u"body").is(s.id.c_str())&&record.get(u"sites").type==J::Array;
  auto z=saved?Zones{}:boundaries(s,old,legacy);auto edited=saved?std::set<int>{}:oldColumns(w.cols,old,legacy);
  auto add=[&](const std::string &kind,std::optional<Site> q,const J &entry=J{}){if(!q)return false;
    for(auto xy:q->cut)w.tiles.at(size_t(xy[1])*w.cols+xy[0])=0;
    q->kind=kind;q->id=kind+":"+std::to_string(q->tx)+":"+std::to_string(q->ty);q->stored=entry;list.push_back(*q);return true;};
  bool fort=b.body.fortress.value_or(false);
  if(saved){int cap=field::fortSiteBudget(fort,horizons::vestigeBudget(b)+(b.body.kind=="luna"?1:2));const auto &entries=record.get(u"sites").values;
    for(size_t i=0;i<std::min(entries.size(),size_t(cap));++i){const auto &e=entries[i];const auto &x=e.get(u"tx"),&y=e.get(u"ty"),&k=e.get(u"kind");
      if((!k.is("lab")&&!k.is("dome"))||x.type!=J::Number||y.type!=J::Number||!std::isfinite(x.number)||!std::isfinite(y.number)||std::floor(x.number)!=x.number||std::floor(y.number)!=y.number||x.number<0||x.number>=w.cols)continue;
      // Bounds before int conversion; outside height no original shape can survive.
      if(y.number<0||y.number>=w.rows)continue;
      int tx=int(x.number),ty=int(y.number);bool duplicate=false;for(const auto &q:list)if(q.tx==tx)duplicate=true;if(duplicate)continue;
      auto q=k.is("lab")?(ty==p.heights[tx]?labShape(p,tx):std::optional<Site>{}):domeShape(p,tx,ty);add(web::narrow(k.string),q,e);
    }return list;
  }
  for(const auto &kind:candidateKinds(b.body,hosts))add(kind,findSite(s,kind,z,edited,list));
  int count=field::fortSiteBudget(fort,horizons::vestigeBudget(b)+(b.body.kind=="luna"?1:0));
  if(count){Rng r(w.seed^0x683f370du);int dir=r.next()<.5?-1:1;std::string first=r.next()<.5?"lab":"dome";double offset=(32+std::floor(r.next()*22))*TILE;
    const auto &f=s.live.layout;double foot=ship::berth(w,p.trees,f.shipX)+wrapDelta(f.shipX,f.doorFoot,w.width())-18;
    for(int i=0;i<count;++i){double target=wrap(foot+dir*(offset+i*w.width()/count),w.width());std::string k=i%2?(first=="lab"?"dome":"lab"):first;
      for(const auto &kind:{k,k=="lab"?std::string("dome"):std::string("lab")})if(add(kind,findSite(s,kind,z,edited,list,target)))break;}
  }return list;
}
// Read-only interaction/protection geometry; never changes player/mining/ship state.
inline const Site *ruinNear(const World &w,const std::vector<Site> &ruins,double x,double y,bool free,bool inside,bool onGround){
  if(!free||inside||!onGround)return nullptr;
  for(const auto &q:ruins)if(gap(w,q.doorX,x)<22&&std::abs(q.door-y)<18)return &q;
  return nullptr;
}
inline bool cableNear(const World &w,const std::vector<Site> &ruins,double x,double y,bool free){
  if(free)for(const auto &q:ruins)if(q.clueX&&q.shaftY&&gap(w,q.doorX,x)<54&&std::abs(y-*q.shaftY)<49)return true;
  return false;
}
// Beacon contribution is supplied explicitly: this round does not generate/install a beacon.
inline bool reservedSurface(const World &w,const std::vector<Site> &ruins,double x,double padding=0,bool beaconReserved=false){
  if(beaconReserved)return true;
  for(const auto &q:ruins)if(gap(w,q.x,x)<padding+(kindOf(q.kind).lab?61:40))return true;
  return false;
}
inline bool fixedFoot(const World &w,const std::vector<Site> &ruins,int tx,int ty,bool beaconFixed=false){
  if(beaconFixed)return true;
  double x=px(wrapi(tx,w.cols)),y=ty*TILE;
  for(const auto &q:ruins){if(kindOf(q.kind).lab){bool foot=gap(w,x,q.doorX)<25;for(int d:{-32,-16,16,32})if(gap(w,x,q.x+d)<9)foot=true;double top=q.door;for(double f:q.feet)top=std::max(top,f);if(foot&&y>=w.surfaceAt(x)&&y<=top+TILE)return true;}
    else if((gap(w,x,q.x)<=2*TILE&&y>=q.y&&y<=q.y+TILE)||(q.clueX&&q.clueY&&gap(w,x,*q.clueX)<8&&y==*q.clueY))return true;
  }return false;
}
}
