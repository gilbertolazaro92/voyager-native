#pragma once
// 1.8.1 src/game/grotto_field.js — inventario de roca de las grutas.
// Carga par, no copia literal: el mundo base del port tampoco es byte-idéntico con 1.8.1.
// El plan corre UNA vez por cuerpo nativo en prepareFresh, después de instalar las cubetas
// de agua y ANTES de que el cuerpo se serialice. El registro viaja en meta.grotto (wrapper
// v43) y NUNCA se replantea en carga: sólo se reinstala el labio STONE built (restoreGrottoRim)
// y se valida. Módulo CPU-puro: sin SDL/GL/audio.
#include "world_generation.hpp"
#include "water.hpp"
#include <optional>
#include <vector>
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <memory>
#include <map>
#include <limits>
namespace vy::grotto {

inline constexpr int TILE_ = 16;               // 1.8.1 TILE
inline constexpr int STONE = 3, SANDSTONE = 5, ICE = 7, BEDROCK = 9;
inline constexpr double WATER_LIP = 11, WATER_FULL = 16;

inline bool stone(int t) { return t > 0 && t < BEDROCK; }
inline int wrapR(double x, int w) {
  int i = int(std::floor(x));
  return (i % w + w) % w;
}
inline double wrapD(double a, double b, double size) {
  double d = std::fmod(std::fmod(b - a, size) + size, size);
  return d > size / 2 ? d - size : d;
}
inline double roll2(double x, double y, uint32_t seed) { return hash2(x, y, double(seed)); }

enum Form : uint8_t { Tooth, Spire, Pillar, Fold, Drip, Roots, Bubbles, Tube, Fossil, Staff };
constexpr Form kKinds[] = {Tooth, Spire, Pillar, Fold, Drip, Roots, Bubbles, Tube, Fossil, Staff};
constexpr const char *kNames[] = {"tooth", "spire", "pillar", "fold", "drip",
                                  "roots", "bubbles", "tube", "fossil", "staff"};
inline Form parseKind(const std::string &s) {
  for (int i = 0; i < 10; i++)
    if (s == kNames[i])
      return kKinds[i];
  return Tooth;
}

struct Formation {
  Form kind = Tooth;
  int x = 0, a = 0, b = 0, v = 0; // v ∈ [0,240)
  int depth = 0;                  // sólo roots ∈ [4,8]
  int d = 0, step = 0;            // sólo fold (d ∈ {±1}, step ∈ {±1})
};
struct Bed { int x = 0, y = 0, n = 0; };      // columnas 2..13
struct Lip { int x = 0, y = 0; bool built = false; };
struct Record {
  int v = 1; // paridad con grotto_field.js (el wrapper v43 versiona el formato)
  uint32_t seed = 0;
  int w = 0, h = 0;
  int t = 0; // 0..1439 (fase del reloj de goteo; 1440 periodos por ciclo)
  std::vector<Bed> beds;
  std::vector<Formation> forms;
  std::vector<Lip> lips; // ≤1 (built lip)
};

// Todas las entradas del plan van explícitas (1.8.1 leía la superficie global).
struct Env {
  generation::Planet &planet; // terreno natural (base, sin editar)
  std::vector<float> crust;   // px por columna; múltiplo exacto de TILE
  World &edited;              // mundo que se está montando (mutado si hay labio built)
  Env(generation::Planet &pplanet, World &wedited) : planet(pplanet), edited(wedited) {}
  water::Flow *water = nullptr;
  double spawnX = 0, shipX = 0, doorFoot = 0;
  // Keep-outs opcionales (px; índices de columna con wrap).
  const std::vector<double> *veins = nullptr;
  const std::vector<double> *heatVeins = nullptr;
  const std::vector<double> *ruinsX = nullptr;
  const std::vector<double> *ruinsDoor = nullptr;
  const std::vector<double> *ruinsClue = nullptr;
  const std::vector<double> *faunaX = nullptr;
  const std::vector<double> *robotsX = nullptr;
  const double *habX = nullptr, *postBase = nullptr, *siteX = nullptr, *siteHab = nullptr;
  // x0,lead en px/media tile: radio de protección del mástil de baliza.
  const std::array<double, 2> *beaconKeep = nullptr;
};

namespace detail {

struct Cycle { int x = 0, a = 0, b = 0; };
struct Pool {
  int x = 0, y = 0, n = 0;
  std::vector<Cycle> runs;
  double rank = 0;
};
struct Pair { Pool u, l; int gx = 0, gy = 0; bool built = false; double score = 0; };

struct Planner {
  const Env &e;
  const std::vector<generation::Biome> &biomes;
  int w, h;
  std::vector<uint8_t> cut;
  std::vector<std::vector<Cycle>> cols;
  std::vector<Cycle> all;
  std::vector<Bed> beds;
  std::vector<Formation> forms;
  std::vector<Lip> lips;

  Planner(const Env &e_, const std::vector<generation::Biome> &b)
      : e(e_), biomes(b), w(e.planet.world.cols), h(e.planet.world.rows),
        cut(size_t(w), 0), cols(size_t(w)) {}

  inline int ground(int x) const {
    int c = int(std::floor(e.crust[size_t(wrapCol(x))] / TILE_));
    return std::max(0, c);
  }
  inline int wrapCol(int x) const {
    return (x % w + w) % w;
  }
  // 1.8.1 lee el terreno VIVO; en prepareFresh el mundo vivo es `edited`
  // (el natural con heat/iolite/ruins ya instalados). En las pruebas y en el
  // harness diferencial `edited` es una copia del natural.
  inline uint8_t tileAt(int x, int y) const { return e.edited.at(x, y); }
  inline double dx(double x, double y) const { return wrapD(x, y, double(w) * TILE_); }
  inline int idOf(int col, int row) const { return row * w + wrapCol(col); }

  void keepPx(double px, int r) {
    if (!std::isfinite(px))
      return;
    int c = int(std::floor(px / TILE_));
    for (int j = -r; j <= r; j++)
      cut[size_t(wrapCol(c + j))] = 1;
  }
  void clearances() {
    keepPx(e.spawnX, 4);
    keepPx(e.shipX, 8);
    keepPx(e.doorFoot, 3);
    auto put = [&](const std::vector<double> *v, int r) {
      if (!v)
        return;
      for (double x : *v)
        keepPx(x, r);
    };
    put(e.ruinsX, 6);
    put(e.ruinsDoor, 3);
    put(e.ruinsClue, 3);
    put(e.veins, 2);
    put(e.heatVeins, 2);
    put(e.faunaX, 5);
    put(e.robotsX, 2);
    if (e.habX) keepPx(*e.habX, 7);
    if (e.postBase) keepPx(*e.postBase, 6);
    if (e.siteX) keepPx(*e.siteX, 7);
    if (e.siteHab) keepPx(*e.siteHab + 92.0, 8); // 1.8.1: habX + 92
    if (e.beaconKeep)
      keepPx(e.beaconKeep->at(0) + e.beaconKeep->at(1) * TILE_ / 2.,
             int(std::ceil(std::fabs(e.beaconKeep->at(1)) / 2)) + 3);
  }
  void collect() {
    for (int x = 0; x < w; x++) {
      if (cut[size_t(x)])
        continue;
      for (int y = ground(x) + 4; y < h - 3;) {
        if (tileAt(x, y)) {
          y++;
          continue;
        }
        int a = y;
        while (y < h - 2 && !tileAt(x, y))
          y++;
        if (int(y) - int(a) < 2 || !stone(tileAt(x, a - 1)) || !stone(tileAt(x, y)))
          continue;
        cols[size_t(x)].push_back({x, a, y});
        all.push_back({x, a, y});
      }
    }
  }
  const Cycle *by(int x, int yval) const {
    for (const auto &r : cols[size_t(wrapCol(x))])
      if (r.a <= yval && yval < r.b)
        return &r;
    return nullptr;
  }
  bool humid(const Cycle &r) const {
    if (e.planet.options.type != "garden")
      return false;
    auto b = biomes[size_t(wrapCol(r.x))];
    return b == generation::Template || b == generation::Prairie;
  }
  double footTiles() const { return e.doorFoot / TILE_; }
  inline double srank(const Cycle &r, int k) const {
    return roll2(r.x, r.a, e.planet.world.seed ^ uint32_t(k)) * 18. + 0.16 * (r.a - ground(r.x))
         + 0.034 * std::fabs(wrapD(footTiles(), double(r.x), double(w)));
  }

  // Formaciones: invariante de coláz (§ select) y quota (§ quota).
  void save(Formation f) { forms.push_back(f); }
  bool used(const Cycle &r, int rad, Form kind) const {
    for (const Lip &g : lips)
      if (g.x == r.x && g.y == r.b)
        return true;
    for (const Formation &f : forms) {
      if (kind == Fold && f.kind == Staff && r.b - r.a >= 5)
        continue;
      if (std::fabs(wrapD(double(f.x) * TILE_, double(r.x) * TILE_, double(w) * TILE_)) <= double(rad * TILE_)
          && std::min(r.b, f.b) > std::max(r.a, f.a))
        return true;
    }
    return false;
  }
  bool nearBed(const Cycle &r, int reach) const {
    for (const Bed &q : beds) {
      // 1.8.1 opera en TILES con Math.round (hacia +Inf en empates).
      double delta = wrapD(double(q.x) + (q.n - 1) / 2.0, double(r.x), double(w));
      if (std::fabs(delta) > q.n / 2.0 + reach || r.a > q.y || r.b < q.y - 3)
        continue;
      int otherIdx = std::max(0, std::min(q.n - 1, int(std::floor(delta + (q.n - 1) / 2.0 + 0.5))));
      int ocol = wrapCol(q.x + otherIdx);
      const Cycle *other = by(ocol, q.y);
      if (!other)
        continue; // esta cubeta no sirve; probar la siguiente (1.8.1 some())
      int step = (wrapD(double(other->x) * TILE_, double(r.x) * TILE_, double(w) * TILE_) >= 0) ? 1 : -1;
      // la 1.8.1 camina de cubeta a candidato sin cruzar paredes verticales ni emparedar.
      const Cycle *cur = other;
      bool walkOk = true;
      int guard = reach + 1;
      while (walkOk && guard-- > 0 && cur->x != r.x) {
        int nx = wrapCol(cur->x + step);
        const Cycle *bestN = nullptr;
        for (const Cycle &t : cols[size_t(nx)])
          if (std::min(t.b, cur->b) - std::max(t.a, cur->a) >= 2) {
            bestN = &t;
            break;
          }
        if (!bestN) {
          walkOk = false;
          break;
        }
        cur = bestN;
      }
      if (walkOk && cur->x == r.x && cur->a == r.a && cur->b == r.b)
        return true; // esta cubeta llega: 1.8.1 some() → true
      // si no, probar la siguiente cubeta
    }
    return false;
  }
  void select(Form kind, int n, const std::function<bool(const Cycle &)> &pred, int spacing = 9) {
    std::vector<std::pair<double, Cycle>> list;
    list.reserve(all.size());
    for (const Cycle &r : all)
      if (pred(r))
        list.emplace_back(srank(r, int(kind) + 940), r);
    std::stable_sort(list.begin(), list.end(),
                     [](const auto &a, const auto &b) { return a.first < b.first; });
    int added = 0;
    for (const auto &pr : list) {
      if (added >= n)
        break;
      const Cycle &r = pr.second;
      if (used(r, 1, kind))
        continue;
      bool clash = false;
      for (const Formation &f : forms)
        if (f.kind == kind && std::fabs(wrapD(double(f.x) * TILE_, double(r.x) * TILE_, double(w) * TILE_)) < double(spacing * TILE_)) {
          clash = true;
          break;
        }
      if (clash)
        continue;
      Formation f;
      f.kind = kind;
      f.x = r.x;
      f.a = r.a;
      f.b = r.b;
      f.v = int(std::floor(roll2(r.x, r.a, e.planet.world.seed ^ 4283u) * 240.));
      if (kind == Roots)
        f.depth = r.a - ground(r.x);
      if (kind == Fold) {
        for (int d : {1, -1}) {
          int nx = wrapCol(r.x + d);
          for (const Cycle &t : cols[size_t(nx)])
            if (std::abs(t.a - r.a) == 1 && t.b > r.a + 2) {
              f.d = d;
              f.step = t.a - r.a;
              break;
            }
          if (f.step)
            break;
        }
      }
      forms.push_back(f);
      added++;
    }
  }


  // ---- pares de cubetas ----
  std::optional<Cycle> findRun(int col,int y)const{
    for(const Cycle&r:cols[size_t(wrapCol(col))])if(r.a<=y&&y<r.b)return r;
    return std::nullopt;
  }
  std::vector<Pool> computePools(){
    std::vector<Pool> out;
    if(e.planet.options.type!="garden")return out;
    for(const Cycle&lc:all){
      if(!humid(lc))continue;
      int x=lc.x;
      for(int y=lc.b-1;y>=std::max(lc.a+1,lc.b-3);y--){
        if(!stone(tileAt(x-1,y)))continue;
        int j=0,maxd=0;bool ok=true;std::vector<Cycle> runs;
        for(;j<=13;j++){
          if(tileAt(x+j,y))break;
          int col=wrapCol(x+j);
          auto rc=findRun(col,y);
          if(!rc||!humid(*rc)||rc->b-y>3){ok=false;break;}
          if(e.water&&e.water->at(idOf(col,y))){ok=false;break;}
          for(int z=y;z<rc->b&&ok;z++)for(int d:{-1,1}){
            int ncol=wrapCol(col+d);int wall=tileAt(ncol,z);
            if(cut[size_t(ncol)]||wall>=BEDROCK)ok=false;
            else if(!wall){auto zn=findRun(ncol,z);if(tileAt(ncol,y)||!zn||zn->a>y)ok=false;}
            if(!ok)break;
          }
          if(!ok)break;
          maxd=std::max(maxd,y-rc->a);runs.push_back(*rc);
        }
        if(!ok||j<2||j>13||maxd<2||!stone(tileAt(x+j,y)))continue;
        Pool q;q.x=x;q.y=y;q.n=j;q.runs=std::move(runs);
        q.rank=roll2(x,y,e.planet.world.seed^231u)*12.+std::fabs(wrapD(footTiles(),x+j/2.,double(w)))*0.095+0.52*(y-ground(x))-0.35*j+0.9*std::max(0,maxd-12);
        out.push_back(std::move(q));
      }
    }
    std::stable_sort(out.begin(),out.end(),[](const Pool&a,const Pool&b){if(a.rank!=b.rank)return a.rank<b.rank;if(a.x!=b.x)return a.x<b.x;return a.y<b.y;});
    return out;
  }
  std::optional<Pair> bestPair(const std::vector<Pool>&pools)const{
    std::map<int,std::vector<int>> at;
    for(size_t i=0;i<pools.size();i++)for(const Cycle&r:pools[i].runs)at[r.x].push_back(int(i));
    std::vector<Pair> pairs;
    pairs.reserve(16);
    for(const Pool&u:pools){
      for(int d:{-1,1}){
        int ed=d<0?0:u.n-1;const Cycle&edge=u.runs[size_t(ed)];
        for(int salty=0;salty<2;salty++){
          bool bottom=salty!=0;
          int gx=bottom?edge.x:wrapCol(edge.x+d);
          int gy=bottom?edge.b:u.y;
          int fall=bottom?gx:wrapCol(gx+d);
          int first=bottom?gy+1:gy;
          if(!stone(tileAt(gx,gy))||cut[size_t(wrapCol(gx))])continue;
          if(!bottom&&(tileAt(gx,gy-1)||tileAt(fall,gy)))continue;
          auto it=at.find(wrapCol(fall));if(it==at.end())continue;
          for(int li:it->second){
            const Pool&l=pools[size_t(li)];
            if(l.y<gy+1||l.y>gy+9)continue;
            if(!bottom){int idx=wrapCol(fall-l.x);if(idx>=l.n)continue;const Cycle&el=l.runs[size_t(idx)];if(el.a>gy)continue;}
            bool okc=true;
            for(int y=first;y<=l.y;y++)if(tileAt(fall,y)){okc=false;break;}
            if(!okc)continue;
            Pair pr;pr.u=u;pr.l=l;pr.gx=gx;pr.gy=gy;pr.built=false;pr.score=u.rank+l.rank*0.45+(bottom?4.:0.);
            pairs.push_back(std::move(pr));
          }
        }
      }
    }
    if(pairs.empty()){
      for(const Pool&l:pools){
        for(int d:{-1,1}){
          int receiver=d>0?l.x:wrapCol(l.x+l.n-1);
          int lip=wrapCol(receiver-d);
          for(int setback=0;setback<=3;setback++){
            int gx=wrapCol(lip-d*setback);
            for(int gy=l.y-1;gy>=l.y-4;gy--){
              auto g=findRun(gx,gy);
              if(!g||!humid(*g)||g->b!=gy+1||gy-g->a<4)continue;
              bool path=true;int last=g->b;
              for(int i=1;i<=setback+1;i++){
                auto z=findRun(gx+d*i,gy);
                if(!z||!humid(*z)||z->b<last||z->a>gy-2){path=false;break;}
                last=z->b;
              }
              if(!path)continue;
              std::vector<Cycle> rr;bool okb=true;
              for(int i=1;i<=14;i++){
                int x=wrapCol(gx-i*d);int t=tileAt(x,gy);
                if(t){if(!stone(t)||cut[size_t(x)])okb=false;break;}
                auto r=findRun(x,gy);
                if(!r||!humid(*r)||gy-r->a<2||r->b-gy>3||(e.water&&e.water->at(idOf(x,gy)))){okb=false;break;}
                for(int z=gy;z<r->b&&okb;z++)for(int j:{-1,1}){
                  int nx=wrapCol(x+j);int wall=tileAt(nx,z);
                  if(cut[size_t(nx)]||wall>=BEDROCK||(!wall&&tileAt(nx,gy)))okb=false;
                }
                if(!okb)break;
                rr.push_back(*r);
              }
              if(!okb||rr.size()<2||rr.size()>13)continue;
              if(d>0)std::reverse(rr.begin(),rr.end());
              Pool u;u.x=rr.front().x;u.y=gy;u.n=int(rr.size());u.runs=std::move(rr);
              Pair pr;pr.u=std::move(u);pr.l=l;pr.gx=gx;pr.gy=gy;pr.built=true;pr.score=l.rank+setback*2.-std::min(6,int(pr.u.runs.size()))*0.4;
              pairs.push_back(std::move(pr));
            }
          }
        }
      }
    }
    if(pairs.empty())return std::nullopt;
    // V8 sort estable: empatar score ⇒ gana el primero empujado (orden de iteración d={-1,1}).
    std::stable_sort(pairs.begin(),pairs.end(),[](const Pair&a,const Pair&b){return a.score<b.score;});
    return std::optional<Pair>(std::move(pairs.front()));
  }
  void installPool(const Pool&q){
    water::Flow&f=*e.water;
    for(const Cycle&r:q.runs)for(int z=q.y;z<r.b;z++)f.put(idOf(r.x,z),z==q.y?int(WATER_LIP):int(WATER_FULL));
    Bed b;b.x=q.x;b.y=q.y;b.n=q.n;beds.push_back(b);
    const Cycle*mid=nullptr;double best=1e18;
    for(const Cycle&r:q.runs){if(q.y-r.a<2)continue;double dd=std::fabs(dx(r.x*TILE_,(q.x+(q.n-1)/2.)*TILE_));if(dd<best){best=dd;mid=&r;}}
    if(mid){
      Formation f2;f2.kind=Drip;f2.x=mid->x;f2.a=mid->a;f2.b=mid->b;
      f2.v=int(std::floor(roll2(mid->x,mid->a,e.planet.world.seed^4283u)*240.));
      forms.push_back(f2);
    }
  }

  double wrapDTILES(double a,double b)const{
    double d=std::fmod(std::fmod(b-a,double(w))+double(w),double(w));
    return d>double(w)/2?d-double(w):d;
  }
  // 1.8.1 descontaba la punta y escribía la celda STONE en el MISMO objeto que
  // cols/all comparten; en C++ ambas listas guardan copias: actualizar las dos.
  void buildRim(const Pair &t,std::vector<Lip> &lref){
    int gx=t.gx,gy=t.gy;
    for(Cycle&r:cols[size_t(wrapCol(gx))])if(r.a<=gy&&gy<r.b){r.b=gy;break;}
    for(Cycle&r:all)if(r.x==gx&&r.a<=gy&&gy<r.b){r.b=gy;break;}
    lref.push_back({gx,gy,true});
  }
};

} // namespace detail
struct Output {
  std::optional<Record> record;                        // nullopt ⇒ cuerpo sin gruta
  std::unique_ptr<water::Flow> createdWater;           // jardín sin Flow: adoptar en meta.water
};

// El plan completo (algoritmo espejo de grotto_field.js).
// Precondiciones: el terreno natural está en planet.world; crust en px enteros;
// biomes alineadas con columnas (planet.biomes). Sólo corre si el tipo es
// garden/frozen/scorched. La semilla del record es planet.world.seed.
inline int groundOf(const Env &e, int x) {
  int w = e.planet.world.cols;
  int c = int(std::floor(e.crust[size_t((x % w + w) % w)] / TILE_));
  return std::max(0, c);
}

inline Output plan(Env &e) {
  const std::string &type = e.planet.options.type;
  if (type != "garden" && type != "frozen" && type != "scorched")
    return {};
  detail::Planner p(e, e.planet.biomes);
  p.clearances();
  p.collect();
  Output out;
  std::vector<detail::Pool> pools = p.computePools();
  std::vector<detail::Pool> installed;
  // water demand: jardín sin Flow en meta → crear uno y marcarlo para adopción
  if (!pools.empty() && e.water == nullptr) {
    out.createdWater = std::make_unique<water::Flow>(e.edited, true);
    e.water = out.createdWater.get();
  }
  if (!pools.empty()) {
    if (auto bp = p.bestPair(pools)) {
      const detail::Pair &t = *bp;
      if (t.built) {
        p.buildRim(t, p.lips);
        size_t k = size_t(t.gy) * size_t(p.w) + size_t(p.wrapCol(t.gx));
        e.edited.tiles[k] = uint8_t(STONE);
      } else {
        p.lips.push_back({t.gx, t.gy, false});
      }
      p.installPool(t.u);
      p.installPool(t.l);
      installed.push_back(t.u);
      installed.push_back(t.l);
    }
    int quota = std::min(4, 1 + (p.w + 219) / 220);
    for (const auto &q : pools) {
      if (int(installed.size()) >= quota)
        break;
      bool near = false;
      for (const auto &a : installed)
        if (std::fabs(p.wrapDTILES(q.x + q.n / 2., a.x + a.n / 2.)) < (q.n + a.n) / 2. + 14) {
          near = true;
          break;
        }
      if (near)
        continue;
      p.installPool(q);
      installed.push_back(q);
    }
  }
  int groups = std::min(5, 1 + p.w / 110);
  using C = detail::Cycle;
  if (type == "garden") {
    if (!installed.empty() && roll2(2, 7, e.planet.world.seed ^ 465u) < 0.28) {
      p.select(Staff, 1, [&](const C &r) {
        if (!p.humid(r) || r.b - r.a < 3)
          return false;
        for (const Lip &g : p.lips)
          if (g.x == r.x)
            return false;
        for (const Bed &q : p.beds) {
          if (r.b > q.y || q.y - r.b > 2)
            continue;
          if (std::fabs(p.wrapDTILES(q.x + (q.n - 1) / 2., r.x)) <= (q.n - 1) / 2. + 3)
            return p.nearBed(r, 4);
        }
        return false;
      });
    }
    auto foldable = [&](const C &r) {
      if (!p.humid(r) || r.b - r.a < 5)
        return false;
      if (!p.nearBed(r, 6))
        return false;
      for (int d : {1, -1})
        for (const C &z : p.cols[size_t(p.wrapCol(r.x + d))])
          if (std::abs(z.a - r.a) == 1 && z.b > r.a + 2)
            return true;
      return false;
    };
    p.select(Fold, groups, foldable);
    p.select(Pillar, std::max(1, groups - 2),
             [&](const C &r) { return p.humid(r) && r.b - r.a >= 4 && r.b - r.a <= 12 && p.nearBed(r, 7); },
             16);
    p.select(Spire, groups + 1,
             [&](const C &r) { return p.humid(r) && r.b - r.a >= 3 && p.nearBed(r, 6); }, 6);
    p.select(Tooth, groups + 1,
             [&](const C &r) {
               return p.humid(r) && r.b - r.a >= 3
                   && (p.nearBed(r, 7) || roll2(r.x, r.a, e.planet.world.seed ^ 848u) < 0.05);
             },
             8);
    p.select(Roots, groups + 1,
             [&](const C &r) { return p.humid(r) && r.a - groundOf(e, r.x) <= 8 && r.b - r.a >= 2; },
             12);
    if (roll2(9, 2, e.planet.world.seed ^ 725u) < 0.24)
      p.select(Fossil, 1, [&](const C &r) { return p.tileAt(r.x, r.b) == SANDSTONE; });
  } else if (type == "frozen") {
    p.select(Bubbles, groups * 2,
             [&](const C &r) { return p.tileAt(r.x, r.b) == ICE; }, 8);
  } else if (type == "scorched") {
    p.select(Tube, groups,
             [&](const C &r) {
               if (r.b - r.a < 3)
                 return false;
               for (const C &z : p.cols[size_t(p.wrapCol(r.x + 1))])
                 if (z.b == r.b && z.b - z.a >= 3)
                   return true;
               return false;
             },
             14);
  }
  // Cubetas vivas e instalaciones: tope de seguridad del formato (48 formas / 4 camas).
  if (p.forms.size() > 48)
    p.forms.resize(48);
  if (p.beds.size() > 4)
    p.beds.resize(4);
  if (p.forms.empty() && p.beds.empty())
    return {};
  Record rec;
  rec.seed = e.planet.world.seed;
  rec.w = p.w;
  rec.h = p.h;
  rec.t = 0;
  rec.beds = std::move(p.beds);
  rec.forms = std::move(p.forms);
  rec.lips = std::move(p.lips);
  out.record = std::move(rec);
  return out;
}

// Reinstala el labio STONE built antes de las roturas y antes de leer la capa de
// agua (orden 1.8.1). Devuelve true si reinstaló.
inline bool installRim(World &w, const Record &g) {
  if (g.lips.empty() || !g.lips[0].built)
    return false;
  const Lip &q = g.lips[0];
  const int gw = g.w;
  if (q.y < 0 || q.y >= g.h || q.x < 0 || q.x >= g.w)
    return false;
  // 1.8.1: el labio built es honesto solo si enlaza con la primera cubeta del registro.
  if (g.beds.empty())
    return false;
  const Bed &u = g.beds[0];
  int uw = (u.x % gw + gw) % gw;
  if (q.y != u.y)
    return false;
  int left = (uw - 1 + gw) % gw, right = (uw + u.n) % gw;
  if (q.x != left && q.x != right)
    return false;
  if (q.y >= w.rows || gw != w.cols || g.h != w.rows)
    return false;
  int wcol = (q.x % w.cols + w.cols) % w.cols;
  size_t k = size_t(q.y) * size_t(w.cols) + size_t(wcol);
  if (w.tiles[k] != 0)
    return false; // ya hay bloque (la broca dejó otra roca o el save es distinto)
  if (!stone(w.at(wcol, q.y + 1)))
    return false;
  w.tiles[k] = uint8_t(STONE);
  return true;
}

// ---- goteo (1.8.1 grotto_drip.js) ----
constexpr int kPeriod[4] = {96, 120, 144, 180};
inline int dripPeriod(const Formation &q) { return kPeriod[q.v % 4]; }
inline int dripPhase(const Formation &q, int t) { return (t + q.v * 7) % dripPeriod(q); }
inline int tipLength(const Formation &q) { return std::min({26, (q.b - q.a) * 6, 13 + q.v % 13}); }
inline int beadX(const Formation &q) { return 7 + q.v % 3; }

inline bool alive(const World &p, const water::Flow *flow, const Formation &q) {
  // espejo de formationAlive(): instancias vivas respecto al estado ACTUAL del terreno
  auto tile = [&](int x, int y) -> int { return p.at(x, y); };
  bool roof = stone(tile(q.x, q.a - 1)) && !tile(q.x, q.a);
  bool floorOk = stone(tile(q.x, q.b)) && !tile(q.x, q.b - 1);
  switch (q.kind) {
    case Drip:
    case Roots:
    case Tooth:
      return roof;
    case Fold: {
      if (!roof)
        return false;
      int x = q.x + q.d;
      return stone(tile(x, q.a + q.step - 1)) && !tile(x, q.a + q.step);
    }
    case Pillar:
      return roof && floorOk;
    case Bubbles:
      return floorOk && tile(q.x, q.b) == ICE;
    case Fossil:
      return floorOk && tile(q.x, q.b) == SANDSTONE;
    case Tube:
      return floorOk && stone(tile(q.x + 1, q.b)) && !tile(q.x + 1, q.b - 1);
    default:
      return floorOk;
  }
}
struct DripFrame {
  double x = 0, start = 0, y = 0;
  double wet = 0;   // 0 = seco; >0 = cantidad de agua en la celda de impacto
  double drop = -1; // -1 = sin gota en vuelo este tick
  bool bead = false, ring = false;
};
// Espejo de dripFrame(); devuelve nullopt cuando no hay gota visible este tick.
inline std::optional<DripFrame> dripFrame(const World &p, const water::Flow *w, const Formation &q, int t) {
  if (!alive(p, w, q))
    return std::nullopt;
  const int T = TILE_;
  int start = q.a * T + tipLength(q);
  double x = q.x * T + beadX(q), y = start;
  double wet = 0;
  int stop = std::min(p.rows - 1, q.b + 16);
  int cols = p.cols;
  int lastY = y;
  double lastWet = 0;
  for (int j = start / T; j <= stop; j++) {
    int k = j * cols + ((q.x % cols) + cols) % cols;
    int n = w ? w->at(k) : 0;
    if (p.at(q.x, j)) {
      y = j * T;
      break;
    }
    if (n) {
      wet = n;
      y = (j + 1) * T - n;
      break;
    }
    y = (j + 1) * T;
    lastY = y;
    lastWet = wet;
    (void)lastY; (void)lastWet;
  }
  if (y <= start + 2 || y > double(stop) * T)
    return std::nullopt;
  double fall = std::max(8., std::min(62., std::round(3. * std::sqrt(y - start))));
  int phase = dripPhase(q, t);
  int left = dripPeriod(q) - phase;
  DripFrame f;
  f.x = x;
  f.start = start;
  f.y = y;
  f.wet = wet;
  if (left <= int(fall))
    f.drop = start + (y - start) * std::pow((left == 0 ? .0001 : 1 - double(left) / fall), 2);
  f.bead = left > fall && left < fall + 30;
  f.ring = wet > 0 && phase < 24;
  return f;
}

} // namespace vy::grotto
