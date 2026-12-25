#pragma once
#include "core.hpp"
#include <array>
#include <set>
namespace vy::catalog {
struct Door { std::string id; int x = 0; std::string to; int arrive = 0; };
struct Anchor {
  std::string id, kind, room;
  int x = 0, floor = 0, w = 0, h = 0;
};
struct Node {
  std::string id, type; int width = 0; std::string code;
  std::vector<Door> doors; std::vector<Anchor> anchors;
  int height = 0, skin = 0, rib = 0, windowSeed = 0, lamp = 0;
};
struct Station {
  std::string id = "S0", kind = "estacion";
  std::optional<std::string> parent;
  bool fortress = false;
  uint32_t seed = 0;
  std::string name;
  double dist = 0, ang = 0, speed = 0;
  int r = 5; std::string tint = "#e7a16a"; int schema = 1;
  std::vector<Node> nodes;
  std::vector<std::string> rooms;
  std::array<std::vector<std::string>,2> wings;
  int shipX = 0;
  std::array<int,6> hull{}; // mast, crane, tanks, solar, bridge, sun
  std::string serial;
  const Node &node(const std::string &key) const {
    for (const auto &n : nodes) if (n.id == key) return n;
    throw std::runtime_error("Unknown station node");
  }
};
// Original yard_plan.makeYard, including both annexes AFTER the historical draws.
// Geometry/data only: no station scene, services, guards or travel are activated.
inline Station makeYard(uint32_t systemSeed, bool fortress = false,
                        std::optional<std::string> parent = {}) {
  Station s; s.seed = systemSeed ^ 0xaef35197u; s.fortress = fortress; s.parent = parent;
  if (fortress) { s.id = "F0"; s.tint = "#c8563f"; }
  Rng rng(s.seed);
  auto integer = [&](int a, int b) { return a + int(std::floor(rng.next() * (b - a + 1))); };
  constexpr const char *names[] = {"NADIR","AMURA","BRIDA","MERIDIAN","TALUD","DRIZA","ARGON","VELA","ALBA","COBRE","SENDA","CENIT"};
  auto name = std::string(names[integer(0,11)]); // Sequence points are explicit for every RNG draw.
  s.name = name + "-" + std::to_string(integer(12,96));
  s.dist = integer(38,53); s.ang = rng.next() * 3.141592653589793 * 2;
  s.speed = .097 + rng.next() * .055; s.shipX = integer(157,194);
  const int limits[6][2] = {{22,43},{30,49},{2,4},{3,6},{0,2},{0,2}};
  for (int i=0;i<6;++i) s.hull[i]=integer(limits[i][0],limits[i][1]);
  s.serial="SY / "+std::to_string(integer(100,999));
  auto node = [&](std::string id, std::string type, int width) {
    Node n; n.id=id; n.type=type; n.width=width; n.code=id;
    n.height=integer(91,114); n.skin=integer(0,3); n.rib=integer(44,64);
    n.windowSeed=integer(1,99999); n.lamp=integer(0,4);
    s.nodes.push_back(n); return s.nodes.size()-1;
  };
  auto link = [&](size_t a,int ax,size_t b,int bx) {
    auto &aa=s.nodes[a]; auto &bb=s.nodes[b];
    aa.doors.push_back({aa.id+"/"+bb.id,ax,bb.id,bx});
    bb.doors.push_back({bb.id+"/"+aa.id,bx,aa.id,ax});
  };
  size_t dock=node("D0","dock",integer(480,555));
  size_t hub=node("H0","hub",integer(355,410));
  link(dock,s.nodes[dock].width-65,hub,s.nodes[hub].width/2);
  int count=integer(4,6), west=integer(std::max(1,count-4),std::min(4,count-1));
  for (int side=0;side<2;++side) {
    const std::string label=side==0?"A":"B";
    int n=side==0?west:count-west, step=integer(88,113);
    size_t hall=node(label,"wing",112+n*step);
    auto mirror=[&](int x) { return side==0?s.nodes[hall].width-x:x; };
    link(hub,side==0?52:s.nodes[hub].width-52,hall,mirror(44));
    for (int j=0;j<n;++j) {
      std::string id=label+"-0"+std::to_string(j+1);
      size_t room=node(id,"room",integer(270,416));
      bool rev=rng.next()<.5;
      int from=rev?s.nodes[room].width-41:41;
      link(hall,mirror(125+j*step),room,from);
      s.rooms.push_back(id); s.wings[side].push_back(id);
      auto anchor=[&](std::string key,double x,int w,int h) {
        return Anchor{s.id+"/"+id+"/"+key,key,id,int(std::floor(x+.5)),0,w,h};
      };
      s.nodes[room].anchors={anchor("npc-01",s.nodes[room].width*(rev?.62:.38),38,52),
                             anchor("fixture-01",s.nodes[room].width*(rev?.25:.75),58,42)};
    }
  }
  size_t m=node("M-01","room",326); link(dock,s.nodes[dock].width-167,m,42); s.rooms.push_back("M-01");
  s.nodes[m].anchors={{s.id+"/M-01/npc-01","npc-01","M-01",118,0,38,52},
                       {s.id+"/M-01/fixture-01","fixture-01","M-01",224,0,70,46}};
  size_t arm=node("M-02","room",334); link(dock,38,arm,40); s.rooms.push_back("M-02");
  s.nodes[arm].anchors={{s.id+"/M-02/npc-01","npc-01","M-02",116,0,38,52},
                         {s.id+"/M-02/fixture-01","fixture-01","M-02",226,0,68,42}};
  return s;
}
inline Station makeFortress(uint32_t bodySeed,const std::string &bodyId,
                             const std::string &bodyName,uint32_t systemSeed) {
  auto s=makeYard(systemSeed ^ 0x7c1a5e3bu ^ ((bodySeed+1u)*0x9e3779b1u),true,bodyId);
  // Generated catalogue names are ASCII and <16 characters, so JS slice(0,16) is exact.
  if (!bodyName.empty()) s.name=bodyName.substr(0,16)+" · "+s.name;
  return s;
}
inline std::string recyclerRoom(const Station &s) {
  for (const auto &n:s.nodes) if(n.id=="A-02") return "A-02";
  return "B-02";
}
inline std::string service(const Station &s,const std::string &room) {
  if(s.fortress) return ""; //285 yard_plan.js yardService: F0 no ofrece comercio; sus módulos son zonas de combate
  if(room==recyclerRoom(s)) return "mineralMill";
  if(room=="A-01") return "shop";
  if(room=="B-01") return "workbench";
  if(room=="M-01") return "shipyard";
  if(room=="M-02") return "armory";
  return "";
}
} // namespace vy::catalog
