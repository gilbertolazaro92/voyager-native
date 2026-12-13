#pragma once
#include "field_book_ui.hpp"
#include "recovery.hpp"
#include "classic_return_layout.hpp"
#include "journey_local_nav_art178.hpp"
namespace vy::recovery {
template <class R> void caseArt(double x, double y, R rect) {
  x = std::floor(x + .5);
  y = std::floor(y + .5);
  auto r = [&](int a, int b, int w, int h, const char *c) { rect(x + a, y + b, w, h, c); };
  auto cut = [&](int a, int b, int w, int h, const char *c, int n) {
    r(a + n, b, w - 2 * n, h, c);
    r(a, b + n, n, h - 2 * n, c);
    r(a + w - n, b + n, n, h - 2 * n, c);
    for (int k = 1; k < n; ++k) {
      r(a + n - k, b + k, 1, h - 2 * k, c);
      r(a + w - n + k - 1, b + k, 1, h - 2 * k, c);
    }
  };
  r(-10, -1, 21, 2, "#102026");
  r(-8, -2, 4, 2, "#41565d");
  r(4, -2, 4, 2, "#41565d");
  cut(-10, -13, 21, 12, "#102026", 2);
  r(-9, -11, 19, 8, "#41565d");
  r(-7, -16, 15, 2, "#102026");
  r(-8, -14, 17, 3, "#819193");
  r(-7, -13, 15, 2, "#5d7175");
  r(-9, -10, 19, 2, "#22363c");
  r(-4, -7, 9, 4, "#22363c");
  r(-2, -6, 5, 2, "#ae8755");
  r(-1, -6, 3, 1, "#f1e6c8");
  for (int dx : {-7, 6}) {
    r(dx - 1, -13, 3, 10, "#102026");
    r(dx, -13, 2, 5, "#c6bda0");
    r(dx, -8, 2, 2, "#92694a");
    r(dx, -4, 2, 2, "#102026");
    r(dx, -4, 1, 1, "#819193");
  }
  r(-3, -16, 7, 2, "#644c35");
  r(-2, -16, 5, 1, "#ffc56d");
  r(-1, -16, 3, 1, "#f1e6c8");
}
struct UI {
  bool open = false, box = false, fromPack = false;
  uint64_t id = 0;
  int focus = 0, notice = 0;
  std::vector<std::pair<int, startup::Box>> buttons;
  void show(const State &s, bool physical, const std::vector<uint64_t> &near = {}) {
    open = true;
    box = physical;
    focus = notice = 0;
    id = s.selected;
    if (physical) {
      if (std::find(near.begin(), near.end(), id) == near.end())
        id = near.empty() ? 0 : near.back();
    } else if (!s.get(id))
      id = s.rows.empty() ? 0 : s.rows.back().id;
  }
  std::vector<uint64_t> ids(const State &s, const Context &c, const Player &p,
                            bool free = true) const {
    std::vector<uint64_t> a;
    for (auto i = s.rows.rbegin(); i != s.rows.rend(); ++i)
      if (!box || c.reachable(p, *i, free))
        a.push_back(i->id);
    return a;
  }
  void nav(const State &s, const Context &c, const Player &p, int axis) {
    auto a = ids(s, c, p);
    if (a.empty()) {
      open = false;
      return;
    }
    if (std::abs(axis) == 1) {
      auto i = std::find(a.begin(), a.end(), id);
      int n = i == a.end() ? 0 : int(i - a.begin());
      id = a[(n + (axis < 0 ? -1 : 1) + a.size()) % a.size()];
      notice = 0;
    } else if (axis)
      focus = (focus + (axis < 0 ? -1 : 1) + (box ? 2 : 3)) % (box ? 2 : 3);
  }
  startup::Canvas render(const State &s, const Context &c, const Player &p, const Inventory &bag,
                         bool es) {
    startup::Canvas out(480, 270);
    auto r = ids(s, c, p);
    auto q = s.get(id);
    if (!q && !r.empty())
      q = s.get(id = r[0]);
    if (!q) {
      open = false;
      return out;
    }
    using U=startup::BookUI;using L=startup::ClassicReturnLayout;
    auto text=[&](const std::string&t,int x,int y,int w,const char*col="#b4c4bf",int align=0){L::text(out,t,x,y,w,col,align);};
    U::plate(out,L::frame,"#12232c","#50656b");out.R(54,41,372,18,"#263b42");out.R(55,42,3,15,box?"#ffd08b":"#a6e2d9");
    text(box?(es?"CAJA DE RECUPERACIÓN":"RECOVERY CASE"):(es?"LLAVES DE RETORNO":"RETURN KEYS"),63,47,286,"#f2e7ce");
    auto found=std::find(r.begin(),r.end(),q->id);int index=found==r.end()?0:int(found-r.begin());text(std::to_string(index+1)+" / "+std::to_string(r.size()),418,47,60,"#b4c4bf",2);
    U::cut(out,L::portrait,"#263b42");
    if(box)caseArt(0,0,[&](double x,double y,double w,double h,const char*col){out.R(jr(84+x*1.6),jr(97+y*1.6),std::max(1,jr(w*1.6)),std::max(1,jr(h*1.6)),col);});
    else for(const auto&a:expedition::localnav178art::key){char col[8];std::snprintf(col,sizeof(col),"#%06x",unsigned(a.color>>8));out.R(64+a.x,65+a.y,a.w,a.h,col);}

    text("LR-"+std::to_string(q->id),114,65,202,"#ffd08b");text(s.selected==q->id?(es?"GUIANDO":"GUIDING"):(es?"GUARDADA":"STORED"),418,65,96,"#a6e2d9",2);
    text(es?"SUPERFICIE ACTUAL":"CURRENT SURFACE",114,78,304,"#f2e7ce");text(es?"REGISTRO NATIVO / LOCAL":"NATIVE RECORD / LOCAL",114,90,304);
    int used=0,total=0;const ItemStack*first=nullptr;for(const auto&a:q->load)if(a){++used;total+=a.n;if(!first)first=&a;}
    text(std::to_string(used)+(es?" PILAS / ":" STACKS / ")+std::to_string(total),114,102,304);
    out.R(62,118,356,1,"#50656b");
    auto column=[&](double x){return std::string(es?"COL ":"COL ")+std::to_string(int(std::floor(x/TILE)));};
    auto depth=[&](double n){return std::string(es?"PROF ":"DEPTH ")+std::to_string(int(n));};
    text(es?"CAÍDA":"FALL",64,124,50,"#9cb9b6");text(std::string(L::fall(q->kind,es))+" / "+column(q->fall.x)+" / "+depth(q->depth),117,124,301,"#f2e7ce");
    text(es?"APOYO":"ANCHOR",64,137,50,"#9cb9b6");text(q->anchor?column(q->anchor->x)+" / "+depth(c.depth(*q->anchor)):(es?"BUSCANDO APOYO":"SEEKING SUPPORT"),117,137,301,"#f2e7ce");
    int missing=box?plan(bag,*q).missing:0;
    if(missing||notice>0)text((es?"FALTAN HUECOS: ":"MISSING SLOTS: ")+std::to_string(std::max(missing,notice)),240,173,350,"#ffd08b",1);
    else text(box?(es?"RECOGIDA LOCAL / CARGA SELLADA":"LOCAL COLLECTION / SEALED LOAD"):(es?"GUIAR NO RECOGE / NO VIAJA":"GUIDE DOES NOT COLLECT / NO TRAVEL"),240,173,350,"#b4c4bf",1);
    if(!missing&&!notice&&r.size()==1&&first){text(es?"CARGA":"CARGO",64,188,50,"#9cb9b6");auto&it=items::catalog[first->id];text(std::string(es?it.es:it.en)+" x"+std::to_string(first->n)+(used>1?" / +"+std::to_string(used-1):""),117,188,301,"#f2e7ce");}
    buttons.clear();
    if(r.size()>1){auto a=L::previous(),b=L::next();L::button(out,a,"<",false);L::button(out,b,">",false);buttons.push_back({-1,a});buttons.push_back({-2,b});text(es?"CAMBIAR FICHA / NO VIAJA":"CHANGE RECORD / NO TRAVEL",240,190,282,"#b4c4bf",1);}
    for(int i=0;i<(box?2:3);++i){auto b=L::action(box,i);L::button(out,b,box?(i?(es?"VOLVER":"BACK"):(es?"RECOGER":"COLLECT")):(i==0?(es?"GUIAR":"GUIDE"):i==1?(es?"APAGAR":"OFF"):(es?"VOLVER":"BACK")),i==focus);buttons.push_back({i,b});}

    return out;
  }
};
} // namespace vy::recovery
