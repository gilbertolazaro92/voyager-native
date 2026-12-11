#pragma once
#include "ground_surface_view.hpp"
#include "combat_art.hpp"
#include "startup_canvas.hpp"
#include "return_ui.hpp"
#include "tool_art.hpp"
namespace vy::expedition {
// GL1.4-compatible immediate spans. Mechanical coordinates/frame shared with
// watch_pc; no browser canvas, world transform, mutable RNG or cached owner.
struct JourneyRoomArt {
 template<class Rect,class Text>static void draw(const GroundSurfaceView&v,bool lamp,Rect rect,Text text){
  const auto&r=*v.rooms();const auto&a=*r.inside;const auto&q=v.ruins()->sites.at(size_t(a.site));const auto&g=r.guards.at(size_t(a.site));bool lab=q.kind=="lab";double W=rooms::width(q.kind);auto fr=watchroom::roomFrame(445,674,445,W,a.x);
  rect(0,0,674,445,lab?0x13242bff:0x1b222aff);
  auto R=[&](double x,double y,double w,double h,uint32_t c){rect((x-fr.origin)*fr.sc,(y+fr.floor)*fr.sc,w*fr.sc,h*fr.sc,c);};
  R(-5,-127,W+10,145,0x0c161fff);R(0,-123,W,119,lab?0x344b50ff:0x4c4946ff);R(4,-119,W-8,110,lab?0x20353cff:0x2e3239ff);
  for(int k=0;k<6;++k){double x=8+k*(W-16)/6;R(x,-114,3,106,0x526264ff);R(x+5,-110,(W-30)/6,1,0x43555aff);}
  R(-5,-3,W+10,5,0xb1b5a0ff);R(-5,2,W+10,14,0x2d3b41ff);for(int k=0;k<W;k+=16)R(k,6,12,2,0x566361ff);
  double door=lab?34:36;R(door-14,-65,28,62,0x78928eff);R(door-11,-61,22,58,0x102630ff);R(door-3,-58,2,53,0x5c7e7dff);R(door+6,-32,3,4,0xe1c389ff);
  auto name=lab?"L-07 / ARCHIVO":"D-12 / CAMARA";text(name,(W/2-fr.origin)*fr.sc-60,(fr.floor-106)*fr.sc,0xa8d8c9ff);
  // Physical chests: L07 credits and D12 materials share the same range gate.
  for(double x:lab?std::array<double,2>{145,280}:std::array<double,2>{137,258}){R(x-12,-18,24,15,0x4b5657ff);R(x-12,-18,24,2,0x92a79aff);R(x-2,-16,4,7,0xa29574ff);text(lab?"E / CR":"E / COFRE",(x-fr.origin)*fr.sc-15,(fr.floor+20)*fr.sc,0x9aa5a3ff);}
  const watchroom::Runtime*z=v.roomRuntime()?&*v.roomRuntime():nullptr;auto b=watchroom::watchShape(g,z?std::optional<watchroom::RuntimeView>{{z->t,z->x}}:std::nullopt);const auto&def=watchroom::definition(q.kind);
  if(def.rail){R(def.mount-47,-66,96,4,0x101c26ff);R(def.mount-45,-66,92,1,0x95b5aaff);R(b.x-3,-62,6,b.y+53,0x657f7aff);}
  uint32_t eye=g.hp?(z&&z->glow>0?0xffffffff:z&&z->mode=="wind"?0xffc180ff:0x92e0cbff):0x756954ff;
  R(b.x-(def.rail?16:18),b.y-10,def.rail?32:36,19,g.hp?0x58756fff:0x3e4746ff);R(b.x-10,b.y-12,20,3,0xa6b4a0ff);R(b.x-7,b.y-4,14,5,eye);R(b.x-4,b.y+2,8,6,0x172931ff);
  if(g.hp<def.max&&g.hp){R(b.x-10,b.y-19,21,3,0x0c1924ff);R(b.x-9,b.y-18,std::ceil(19.*g.hp/def.max),1,0xf1ca89ff);}
  if(z&&(z->mode=="wind"||z->pulse||z->stung>0)){for(int side:{-1,1}){R(z->mark+side*def.radius-1,-8,2,7,0xffa77bff);}R(z->mark-def.radius,-3,def.radius*2,1,0xffd59cff);}
  auto line=[&](double x,double y,double xx,double yy,uint32_t c){int n=int(std::ceil(std::max(std::abs(xx-x),std::abs(yy-y))));for(int k=0;k<=n;++k){double t=n?double(k)/n:0;R(x+(xx-x)*t,y+(yy-y)*t,1.5,1.5,c);}};
  if(z){if(z->pulse){auto&p=*z->pulse;line(p.x-(p.toX-p.fromX)*.07,p.y-(p.toY-p.fromY)*.07,p.x,p.y,0xffd299ff);}for(auto&p:z->bolts)line(p.x-p.vx*.024,p.y-p.vy*.024,p.x,p.y,0xb2f3eeff);if(z->shot)R(z->shot->x-3,z->shot->y-3,6,6,0xffffffff);}
  if(g.drop){R(g.drop->x-8,-7,17,5,0x9e8970ff);if(g.drop->iron)R(g.drop->x-5,-10,5,4,0xbbbbb5ff);if(g.drop->copper)R(g.drop->x+2,-10,5,4,0xcf956fff);}
  for(auto&l:r.loads)if(l.site==a.site){auto emit=[&](double x,double y,double w,double h,const char*c){auto rgb=startup::rgb(c);R(x,y,w,h,uint32_t(rgb.r)<<24|uint32_t(rgb.g)<<16|uint32_t(rgb.b)<<8|255);};recovery::caseArt(l.x,0,emit);text("#"+std::to_string(l.id),(l.x-fr.origin)*fr.sc-5,(fr.floor-26)*fr.sc,0xffd79aff);}
  watchroom::pc::Deck deck{a.x,v.clock(),a.phase,a.walk,a.direction,true,false,lamp};auto pose=watchroom::pc::deckPose(deck,v.tool().fire);auto image=eva::scaled(pose,.74);
  auto rgba=[&](double x,double y,double w,double h,RGB c,double alpha){R(x,y,w,h,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|uint32_t(alpha*255));};combat::rgba(image.data.data(),image.w,image.h,watchroom::roundJS(a.x)-watchroom::roundJS(42*.74),-watchroom::roundJS(73*.74),1,rgba);
  if(v.tool().fire){auto hand=eva::grip(pose,watchroom::roundJS(a.x),0,.74);auto&frame=tool::weapon(v.tool().angle,v.tool().appearance(v.capabilities()));combat::rgba(frame.image.data.data(),frame.image.w,frame.image.h,watchroom::roundJS(hand[0])-24*a.direction,watchroom::roundJS(hand[1])-26,a.direction,rgba);}
  text("HP "+std::to_string(int(v.vital().health))+"  ESC "+std::to_string(int(v.shield().value))+"  "+(v.tool().fire?"ARMA":"TALADRO"),18,104,0xe7e1c7ff);
  if(v.recovery().phase){rect(140,174,390,45,0x0c1829ee);text("SENAL PERDIDA / RESCATE EN CURSO",155,190,0xffcf9aff);}
 }
};
}
