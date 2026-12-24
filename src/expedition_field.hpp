#pragma once
#include "galaxy.hpp"
#include "meadow_watch.hpp"
#include "thermoxite.hpp"
#include <numeric>
// Original fieldLayout assembly, data-only. Never installed in App or a save slot.
namespace vy::field {
struct Selene {
  double x=0,habX=0,terminalX=0;
  int tx=0,ty=0;
  bool seen=false,online=false;
};
inline Selene placeSelene(generation::Planet &p){
  const auto &w=p.world;int n=w.cols,preferred=wrapi(p.spawnTile+19+int(w.seed%17),n);
  std::set<int> plants;
  for(const auto &t:p.trees)plants.insert(int(std::floor(t.x/TILE)));
  for(const auto &t:p.plants)plants.insert(int(std::floor(t.x/TILE)));
  int col=0,west=-15;double cost=INFINITY;
  for(int i=0;i<n;++i){
    auto h=[&](int j){return p.heights[wrapi(i+j,n)];};double pos=(i+.5)*TILE,pad=0;
    for(int dx:{-7,0,7}){
      double x=pos+dx,base=ship::floor(w,x),l=ship::skid(w,x,-1),r=ship::skid(w,x,1),toe=x-76.8;
      double a=w.surfaceAt(toe-8),b=w.surfaceAt(toe),c=w.surfaceAt(toe+8);
      double lo=std::min({a,b,c}),hi=std::max({a,b,c});
      pad+=std::max(0.,std::max(l,r)-base-1)*1.5+std::abs(lo-base)*1.1+(hi-lo)*.6;
    }
    double ranges=0;
    for(int j=-5;j<5;++j)ranges+=std::abs(h(j)-h(j+1))+(plants.count(wrapi(i+j,n))?2:0);
    double best=INFINITY;int localWest=-15;
    for(int j=-19;j<=-14;++j){int lo=INT_MAX,hi=INT_MIN,occupied=0;
      for(int k=0;k<10;++k){lo=std::min(lo,int(h(j+k)));hi=std::max(hi,int(h(j+k)));if(k<9&&plants.count(wrapi(i+j+k,n)))++occupied;}
      double loc=(hi-lo)*1.7+occupied*2.4+std::abs(j+15)*.5;
      if(loc<best){best=loc;localWest=j;}
    }
    double score=pad+ranges*1.7+best+std::abs(wrapDelta(preferred,i,n))*.12;
    if(score<cost){cost=score;col=i;west=localWest;}
  }
  Selene s;s.x=(col+.5)*TILE;s.habX=wrap(s.x+west*TILE,w.width());s.terminalX=wrap(s.habX+101,w.width());
  s.tx=wrapi(col+west-2,n);
  for(int d=1;d<=6;++d){int q=wrapi(col+west-d,n);if(!plants.count(q)){s.tx=q;break;}}
  s.ty=p.heights[s.tx];p.world.tiles.at(size_t(s.ty)*n+s.tx)=13;return s;
}
inline bool richWorld(const catalog::Celestial &b){return b.kind=="planeta"&&(b.type=="scorched"||b.type=="frozen");}
inline bool natural(const catalog::Celestial &b){return b.kind=="planeta"||b.kind=="luna";}
inline int amountOfVein(const catalog::Celestial &b){return richWorld(b)||(b.kind=="luna"&&!b.type.empty()&&b.type!="barren")?4:2;}
inline std::string oreGrade(const catalog::Celestial &b){return !natural(b)?"ioNone":amountOfVein(b)>2?"ioRich":"ioTrace";}
inline int veinQuota(const catalog::System &sys,const horizons::Surface &s){
  const auto &b=s.body;if(!natural(b))return 0;int n=0;
  if(b.kind=="luna")n=amountOfVein(b)>2?3:2;
  else if(richWorld(b)){int rich=0;for(const auto &q:sys.bodies)rich+=richWorld(q);n=int(std::ceil((sys.bodies.size()*20.)/(4*std::max(1,rich))))+4;}
  else n=3+int(b.seed%3);
  return int(horizons::scaledQuota(n,s));
}
struct Vein {int tx=0,ty=0,top=0,variant=0;double x=0,y=0;};
inline std::vector<Vein> seedVeins(generation::Planet &p,const catalog::System &sys,const horizons::Surface &s,double berth,const std::optional<combat::Post> &post){
  auto &w=p.world;std::vector<Vein> out;int need=veinQuota(sys,s);if(!need)return out;
  Rng r(s.body.seed^0xa78c9321u);std::vector<int> cols(w.cols);std::iota(cols.begin(),cols.end(),0);
  for(int i=w.cols-1;i>0;--i)std::swap(cols[i],cols[int(std::floor(r.next()*(i+1)))]);
  std::set<int> used;
  for(int gap:{4,2,0})for(int tx:cols){
    if(int(out.size())>=need)return out;
    if(used.count(tx))continue;
    double x=(tx+.5)*TILE;
    if(std::abs(wrapDelta(berth,x,w.width()))<325||std::abs(wrapDelta(w.spawnX,x,w.width()))<260||(post&&std::abs(wrapDelta(post->base,x,w.width()))<75))continue;
    bool near=false;for(const auto &q:out)if(std::abs(wrapDelta(q.tx,tx,w.cols))<=gap)near=true;if(near)continue;
    int top=p.heights[tx],ty=top;bool tree=false;
    for(const auto &t:p.trees)if(!t.cut&&int(std::floor(t.x/TILE))==tx)tree=true;
    if(!richWorld(s.body)||tree)++ty;
    if(!w.at(tx,ty)||w.at(tx,ty)>=9)continue;
    w.tiles.at(size_t(ty)*w.cols+tx)=14;used.insert(tx);out.push_back({tx,ty,top,int(std::floor(r.next()*3)),x,top*TILE});
  }return out;
}
// fort_ground.js (1.8.4): cupo x5; tope 15 solo en zonas cave/surface (FORT_CAP),
// sin tope en zonas desconocidas; la base se acota abajo a 0 (JS max(0,trunc(base))).
inline int fortQuota(bool fortress,const std::string &zone,int n){
 int m=std::max(0,n);if(!fortress)return m;
 int top=(zone=="cave"||zone=="surface")?15:m*5;
 return std::min(top,m*5);
}
inline int fortQuota(bool fortress,int n){return fortQuota(fortress,"surface",n);}
inline int fortSiteBudget(bool fortress,int n){return std::max(0,n)+(fortress?2:0);}
// fortGroundLine (fort_ground.js): renglón de ficha del mundo asediado.
inline std::string fortGroundLine(bool fortress,bool en=false){
 if(!fortress)return "";
 return en?"Surface under siege: five times the sentries.":"Superficie en pie de guerra: cinco veces los centinelas.";
}
inline std::vector<combat::Robot> createRoster(const World &w,const catalog::Celestial &b,double ramp,const std::optional<combat::Post> &post){
  // patrol.js createRoster (1.8.4): la fortaleza no sale vacía ni con peligro
  // cero —guarnición exterior completa (base surface 3 ×5) y rueda de guardia
  // en superficie—; la cueva sigue la base de peligro (0/2/3) como siempre.
  bool fort=b.fortress.value_or(false);
  std::vector<combat::Robot> out;if(!b.danger&&!fort)return out;
  int caveBase=b.danger==0?0:(b.danger==1?2:3);
  int surfaceBase=fort?3:(b.danger==2?3:0);
  for(bool cave:{true,false}){
    int n=fortQuota(fort,cave?"cave":"surface",cave?caveBase:surfaceBase);
    if(fort&&!cave&&!n)n=1;
    auto spots=combat::survey(w,cave,n,cave?0x49673219u:0x10539da7u,ramp,post);int i=0;
    for(const auto &s:spots)out.emplace_back(s,std::string("D/")+(cave?"cave/":"surface/")+std::to_string(i++));
  }
  for(bool cave:{true,false}){
    if(cave&&!b.danger)continue;
    if(!cave&&b.danger!=2&&!fort)continue;
    // JS: base 2 en fortaleza; aquí danger==2 conserva base 1 (cuota legada ×5)
    // porque el snapshot histórico native29 (P0 fortaleza danger2, roster 40)
    // se valida por recomputo exacto y el tope de catálogo es 41 (283; a 2 darían 45): subir a 2
    // rompería ese fixture y los saves de esa época. Divergencia documentada.
    int base=(!cave&&fort&&b.danger<2)?2:1;
    std::vector<combat::Site> reserved;for(const auto &a:out)if(a.cave==cave)reserved.push_back(a);
    auto spots=combat::survey(w,cave,fortQuota(fort,cave?"cave":"surface",base),cave?0x06c71ab3u:0x05fe1d92u,ramp,post,reserved);int i=0;
    for(const auto &s:spots)out.emplace_back(s,std::string("R/")+(cave?"cave/":"surface/")+std::to_string(i++),true);
  }return out;
}
struct Layout {
  double shipX=0,doorFoot=0,birth=0,ramp=0;
  std::optional<Selene> site;
  std::optional<combat::Post> post;
  bool postSleeping=false;
  std::vector<combat::Robot> robots;
  std::vector<Vein> veins;
  std::vector<heat::Vein> heatVeins;
  std::optional<prairie::Life> fauna;
  std::optional<watch::Plan> watch;
};
// Deliberately fresh assembly only, before excavations/record restoration. Calling twice on
// an already edited Planet is not a load operation. Use prepare() for owned fresh geometry.
inline Layout fieldLayout(const horizons::System &sys,const std::string &id,generation::Planet &p){
  auto s=sys.body(id);const auto &b=s.body;
  if(p.options.seed!=b.seed||p.options.width!=b.width||p.options.baseWidth!=horizons::base(s)||p.options.type!=b.type)throw std::runtime_error("Surface/catalogue mismatch");
  Layout f;f.shipX=wrap(p.world.spawnX+6*TILE,p.world.width());f.doorFoot=ship::foot(p.world,f.shipX);
  if(sys.catalogue.selene&&*sys.catalogue.selene==id)f.site=placeSelene(p);
  f.birth=ship::berth(p.world,p.trees,f.shipX);f.ramp=wrap(f.birth+wrapDelta(f.shipX,f.doorFoot,p.world.width()),p.world.width());
  bool dry=b.kind=="planeta"&&(b.type=="scorched"||b.type=="frozen");
  if(dry)f.post=combat::place(p,f.ramp);
  if(f.post)f.postSleeping=b.danger!=2;
  f.robots=createRoster(p.world,b,dry?f.ramp:f.doorFoot,f.post);
  f.veins=seedVeins(p,sys.catalogue,s,f.birth,f.post);
  if(b.kind=="planeta"&&b.zone=="hot"&&b.type=="scorched"){
    std::vector<int> used;for(const auto &v:f.veins)used.push_back(v.tx);
    f.heatVeins=heat::survey(p.world,p.heights,f.birth,horizons::base(s),used);
  }
  if(b.kind=="planeta"&&b.type=="garden"){
    f.fauna.emplace();f.fauna->reset(p,f.birth);std::vector<prairie::Site> sites;
    for(const auto &g:f.fauna->groups)sites.push_back(g.site);
    f.watch=watch::plan(b,p,{f.birth,f.ramp},sites);
    if(f.watch)f.robots.push_back(watch::instantiate(*f.watch));
  }return f;
}
struct Prepared {generation::Planet planet;Layout layout;};
inline Prepared prepare(const horizons::System &sys,const std::string &id){
  auto p=horizons::makeSurface(sys,id);auto f=fieldLayout(sys,id,p);return {std::move(p),std::move(f)};
}
// Pure facet queries preserve original visibility bounds and do not mine/deliver inventory.
struct Facet {int tx=0,ty=0,tile=0;std::string item;double wx=0,wy=0;};
inline std::optional<Facet> veinFacet(const World &w,const std::vector<Vein> &veins,double wx,double wy){
  for(const auto &q:veins){if(w.at(q.tx,q.ty)!=14)continue;double top=w.surfaceAt(q.x);
    if(top<q.y||std::abs(wrapDelta(q.x,wx,w.width()))>9||wy<top-14||wy>=top+4)continue;
    return Facet{q.tx,q.ty,14,"iolite",q.x,top-5};
  }return {};
}
inline std::optional<Facet> heatFacet(const World &w,const std::vector<heat::Vein> &veins,double wx,double wy){
  for(const auto &q:veins){double x=(q.tx+.5)*TILE,y=q.ty*TILE;
    if(w.at(q.tx,q.ty)==15&&w.surfaceAt(x)==y&&std::abs(wrapDelta(x,wx,w.width()))<=9&&wy>=y-17&&wy<=y+4)return Facet{q.tx,q.ty,15,"termoxita",x,y-6};
  }return {};
}
}
