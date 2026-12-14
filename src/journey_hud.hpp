#pragma once
#include "journey_panel.hpp"
#include "journey_visual.hpp"
#include "journey_pack.hpp"
#include "tool_art.hpp"
#include <sstream>
#include "exposure.hpp"
#include "journey_hud_messages.hpp"
#include "fps_hud.hpp"
namespace vy::expedition {
// hud.js/panel_ink.js 1.7.50, adapted to existing PC actions. All coordinates
// below are the original logical480x270 visor, independent of world zoom.
struct JourneyHUD {
 using U=JourneyInk;
 struct Chip {int id=0,count=0,x=0,w=0;};
 struct Samples {int x=0,w=0,remaining=0;std::vector<Chip>chips;};
 static Samples samples(const Inventory&bag){
  Samples out;std::vector<std::pair<int,int>>rows;
  // Original ITEM_IDS order; vesperita is appended18 only in the native stable IDs.
  constexpr int order[]={0,1,2,18,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17};for(int id:order)if(bag.count(id))rows.push_back({id,bag.count(id)});
  if(rows.empty())return out;int width=6;out.remaining=int(rows.size());
  for(auto [id,n]:rows){int ww=17+int(std::to_string(n).size())*6,reserve=out.remaining>1?int(std::to_string(out.remaining-1).size()+1)*6+5:0;if(width+ww+reserve>148)break;out.chips.push_back({id,n,width-3,ww});width+=ww;--out.remaining;}
  if(out.remaining)width+=int(std::to_string(out.remaining).size()+1)*6+5;
  out.w=width;out.x=438-width;return out;
 }
 static std::string worldName(const catalog::Origin&o){
  // A single value cache avoids regenerating a star system every rendered frame.
  static std::optional<catalog::Origin>key;static std::string name;
  if(!key||!(*key==o)){auto value=catalog::originBody(o).name;key=o;name=std::move(value);}return name;
 }
 static const char*biome(int b){static const char*names[]={"BOSQUE TEMPLADO","DESIERTO","TUNDRA","VOLCANICO","CRISTALINO","YERMO","PRADERA","YERMO ARDIENTE","YERMO GLACIAL","REGOLITO"};return b>=0&&b<10?names[b]:"--";}
 static std::string biomeAt(const GroundSurfaceView&v){auto&b=v.vegetation().nativeBiomes;if(b.empty())return "--";double x=v.access().free()?v.passenger().x:v.access().x;int col=wrapi(int(std::floor(x/TILE)),v.world().cols);return size_t(col)<b.size()?biome(int(b[col])):"--";}
 template<class F>static void toolIcon(bool fire,double heat,F f){
  static const std::array<tool::Frame,4>frames={tool::frame(0,0),tool::frame(0,0,0),tool::frame(0,0,5),tool::frame(0,0,8)};
  const auto&im=frames[fire?(heat>=8?3:heat>=5?2:1):0].image;
  // Original toolIcon:29x21 canvas, grip at(6,12); source grip(24,26).
  for(int y=0;y<21;++y)for(int x=0;x<29;++x){size_t k=(size_t(y+14)*im.w+x+18)*4;if(im.data[k+3])f(7+x,53+y,1,1,uint32_t(im.data[k])<<24|uint32_t(im.data[k+1])<<16|uint32_t(im.data[k+2])<<8|im.data[k+3]);}
 }
 static std::vector<std::string>noticeLines(const std::string&s){
  std::istringstream in(s);std::vector<std::string>out;std::string word,line;
  while(in>>word){if(!line.empty()&&JourneyVisual::codepoints(line+" "+word).size()>76){out.push_back(line);line.clear();if(out.size()==2){out.back()+=" ...";return out;}}if(!line.empty())line+=' ';line+=word;}if(!line.empty()&&out.size()<2)out.push_back(line);return out;
 }
 using L=JourneyHUDLayout;
 struct Card {L::Message rect;JourneyHUDMessages::Toast toast;};
 struct Overlays {L::Message hint;std::optional<L::Rect>badge;std::optional<environment::Cover>cover;std::vector<L::Rect>occupied;std::vector<Card>cards;};
 static std::optional<environment::Cover>cover(const Journey&j){
  if(j.phase()==Journey::Phase::Station)return environment::Sealed;
  if(j.surfaceActive()){auto v=j.surface();if(v.habitatVisit())return environment::Sealed;if(v.interior())return environment::Covered;return environment::exposure(v.world(),v.passenger(),v.access());}
  const auto*f=j.phase()==Journey::Phase::Flight?&j.flight():j.phase()==Journey::Phase::Return?&j.returning().trajectory():nullptr;
  if(f)return environment::exposure(f->world(),f->passenger(),f->ship());return {};
 }
 static Overlays overlays(const Journey&j,const JourneyPanel&p,const JourneyHUDMessages&messages,const std::string*hint202=nullptr){
  Overlays out;out.hint=L::hint(hint202?*hint202:JourneyVisual::guidance(j,p));out.cover=cover(j);
  out.occupied={{4,4,132,24},{4,29,132,21},{352,4,124,24},{440,30,36,16},{352,50,60,16},{416,50,60,16},{4,256,472,11}};
  auto fps=FpsHUD::bounds();out.occupied.push_back({fps.x,fps.y,fps.w,fps.h});
  auto stock=samples(j.evaStock());out.occupied.push_back(stock.w?L::Rect{double(stock.x),30,double(stock.w),16}:L::Rect{352,30,86,16});
  if(j.surfaceActive()){out.occupied.push_back({4,52,132,23});out.occupied.push_back({352,69,124,13});if(!j.surface().recovery().rows.empty())out.occupied.push_back({4,116,472,16});}
  if(out.hint.h)out.occupied.push_back(out.hint);
  if(out.cover){double w=environment::badgeWidth(*out.cover,true);std::array<L::Rect,5>spots={L::Rect{4,j.surfaceActive()?77.:52.,w,13},L::Rect{139,31,w,13},L::Rect{476-w,77,w,13},L::Rect{139,77,w,13},L::Rect{std::floor((480-w)/2),32,w,13}};
   for(auto r:spots)if(r.x>=0&&r.x+r.w<=480&&r.y+r.h<=270&&std::none_of(out.occupied.begin(),out.occupied.end(),[&](auto b){return L::overlaps(r,b);})){out.badge=r;out.occupied.push_back(r);break;}
  }
  for(size_t n=messages.count;n>0;--n){const auto&t=messages.items[n-1];if(auto r=L::notice(t.text,out.occupied)){out.cards.push_back({*r,t});out.occupied.push_back(*r);}}
  return out;
 }
 template<class F,class T>static void draw(const Journey&j,const JourneyPanel&p,bool lamp,bool muted,bool available,const std::string&notice,F f,T text,const JourneyHUDMessages*messages=nullptr,const std::string&fps="FPS --",const std::string*hint202=nullptr){
  auto box=[&](double x,double y,double w,double h){U::plate(f,x,y,w,h,0x16262ceb);};
  auto label=[&](std::string s,double x,double y,uint32_t c,int cols){auto v=JourneyVisual::codepoints(s);if(int(v.size())>cols){v.resize(std::max(0,cols-3));v.insert(v.end(),{'.','.','.'});}std::string out;for(auto ch:v){if(ch<128)out+=char(ch);else if(ch<2048){out+=char(0xc0|(ch>>6));out+=char(0x80|(ch&63));}else if(ch<65536){out+=char(0xe0|(ch>>12));out+=char(0x80|((ch>>6)&63));out+=char(0x80|(ch&63));}else out+='?';}text(out,x,y,c);};
  std::string location=p.location;
  if(j.surfaceActive()&&!p.roomInterior){const auto&origin=j.phase()==Journey::Phase::Return?j.returning().trajectory().retainedMeta().origin:j.flight().retainedMeta().origin;if(origin)location=worldName(*origin);}
  FpsHUD::draw(fps,f,text);
  box(4,4,132,24);U::sign(f,"location",8,8,U::warm);label(location,19,8,U::sun,12);
  if(j.surfaceActive()){
   double hour=wrap(12+j.surface().clock()/60,24.);int hh=int(hour),mm=int((hour-hh)*60);
   std::string clock=(hh<10?"0":"")+std::to_string(hh)+":"+(mm<10?"0":"")+std::to_string(mm);
   uint32_t ink=hour>=6&&hour<18?U::amber:U::mint;f(95,9,5,3,ink);f(96,8,3,5,ink);text(clock,101,8,ink);
  }
  label(j.surfaceActive()?(p.roomInterior?p.location:biomeAt(j.surface())):j.phase()==Journey::Phase::Station?"ESTACION":"NAVEGACION",9,18,U::dim,20);
  box(4,29,132,21);
  auto readout=[&](const char*name,double value,double cap,int y,uint32_t tint){U::sign(f,std::string(name)=="VIDA"?"heart":"shield",9,y,tint);label(name,19,y,U::dim,6);U::gauge(f,58,y+1,cap==100?46:29,cap>0?value/cap:0,tint,5);auto s=cap==100?std::to_string(int(std::round(value)))+"%":std::to_string(int(std::round(value)))+"/"+std::to_string(int(cap));text(s,131-int(s.size())*6,y,U::type);};
  readout("VIDA",p.health.value_or(0),p.capabilities.maxHealth(),33,p.health.value_or(0)<.3*p.capabilities.maxHealth()?U::red:p.health.value_or(0)<.6*p.capabilities.maxHealth()?U::amber:0xd6d6bcff);readout("ESCUDO",p.shield.value_or(0),p.capabilities.maxShield(),42,U::mint);
  box(352,4,124,24);
  const ship::Flight*flight=j.phase()==Journey::Phase::Return?&j.returning().trajectory().ship():j.phase()==Journey::Phase::Flight?&j.flight().ship():nullptr;
  bool surface=j.surfaceActive();bool aboard=!surface||!j.surface().access().free();
  U::sign(f,aboard?"ship":"jet",356,8,aboard?U::warm:U::mint);label(aboard?"ALTITUD":"JET",367,8,U::dim,8);
  std::string value=aboard?(surface?JourneyVisual::integer(flight->altitude)+"M":"--"):std::to_string(int(std::round(100*p.jetFuel/p.capabilities.maxJet())))+"%";
  text(value,471-int(value.size())*6,8,U::type);
  label(aboard?(surface?flight->phase:p.title):"EXTERIOR",357,18,U::type,aboard?12:10);
  if(aboard){auto fuel=std::to_string(int(p.shipFuel))+"%";U::sign(f,"gas",436,18,p.shipFuel<15?U::red:U::warm);text(fuel,471-int(fuel.size())*6,18,p.shipFuel<15?U::red:U::warm);}
  else U::gauge(f,425,19,46,p.jetFuel/p.capabilities.maxJet(),p.jetFuel<.25*p.capabilities.maxJet()?U::red:U::mint);
  if(surface&&!aboard){
   const auto&u=j.surface().tool();U::plate(f,4,52,132,23,U::caseInk,U::rim);U::cut(f,6,54,29,19,U::well,1);f(6,55,2,17,u.fire?U::warm:U::mint);
   // Existing original-derived raster; finite CPU cache, no HUD texture allocation.
   toolIcon(u.fire,u.appearance(p.capabilities),f);
   label(u.fire?"FUEGO":"BROCA",39,56,u.fire?U::warm:U::mint,10);text("Q/B",112,56,U::dim);
   int cap=p.capabilities.shots(),cell=std::max(2,std::min(4,71/std::max(1,cap))),gap=cell>2?cell:cell+1;
   for(int n=0;n<cap&&39+gap*n<112;++n){f(39+gap*n,66,cell-1,5,n<u.bars(p.capabilities)?(u.lock>0?U::amber:U::warm):U::seam);if(n<u.bars(p.capabilities))f(39+gap*n,66,cell-1,1,U::sun);}
   label(u.lock>0?"ENFRIA":std::to_string(u.bars(p.capabilities))+"/"+std::to_string(cap),105,65,U::dim,5);
  }
  auto stock=samples(j.evaStock());
  if(stock.w){box(stock.x,30,stock.w,16);for(const auto&c:stock.chips){JourneyPack::icon(c.id,stock.x+c.x,32,f);text(std::to_string(c.count),stock.x+c.x+13,34,U::type);}if(stock.remaining){int x=stock.chips.empty()?stock.x+3:stock.x+stock.chips.back().x+stock.chips.back().w; text("+"+std::to_string(stock.remaining),x+2,34,U::warm);}}
  else {box(352,30,86,16);label(p.credits?std::to_string(*p.credits)+" CR":"CARGA VACIA",357,35,0xd6d6bcff,13);}
  U::action(f,440,30,36,16,false);U::sign(f,"bag",444,34,U::warm);text("[I]",454,35,U::type);
  U::action(f,352,50,60,16,false);text("PAUSA ESC",357,55,U::type);
  U::action(f,416,50,60,16,false);text(!available?"SIN AUDIO":muted?"AUDIO OFF":"AUDIO ON",420,55,U::dim);
  if(surface){U::action(f,352,69,124,13,false);text(lamp?"LUZ AUTO / L-LB":"LUZ OFF / L-LB",357,72,U::mint);}
  if(surface&&j.surface().recovery().rows.size()){box(4,116,472,16);label(p.recoveryDetail,9,121,U::warm,76);}
  JourneyHUDMessages fallback;if(!messages){fallback.push(notice);messages=&fallback;}auto overlay=overlays(j,p,*messages,hint202);
  if(overlay.badge){auto r=*overlay.badge;environment::badge(*overlay.cover,true,int(r.x),int(r.y),[&](int x,int y,int w,int h,RGB c){f(x,y,w,h,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|255);},[&](const char*s,int x,int y,RGB c){text(s,x,y,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|255);});}
  if(overlay.hint.h){const auto&r=overlay.hint;U::plate(f,r.x,r.y,r.w,r.h,0x16262ceb);f(r.x+2,r.y+3,2,r.h-6,U::orange);for(size_t n=0;n<r.lines.size();++n)text(r.lines[n],r.x+r.w/2+1-L::width(r.lines[n])/2,r.y+4+9*n,U::type);}
  for(const auto&card:overlay.cards){const auto&r=card.rect;double alpha=JourneyHUDMessages::alpha(card.toast);auto tint=[&](uint32_t c){return (c&0xffffff00u)|uint32_t(jr((c&255)*alpha));};U::cut(f,r.x,r.y,r.w,r.h,tint(0x16262ceb),1);f(r.x+1,r.y+2,2,r.h-4,tint(card.toast.color));for(size_t n=0;n<r.lines.size();++n)text(r.lines[n],r.x+6,r.y+3+9*n,tint(U::type));}
  U::cut(f,4,259,472,8,U::night,1);f(10,261,460,4,U::caseInk);
  for(int n=0;n<=16;++n)f(10+std::round(459.*n/16),n%4?264:263,1,n%4?1:2,U::rim);
  if(surface){auto v=j.surface();auto at=[&](double x){return 10+std::round(459*wrap(x,v.world().width())/v.world().width());};double a=at(v.passenger().x),b=at(v.access().x);f(b-2,265,5,1,U::orange);f(b-1,264,3,1,U::warm);f(a-2,258,5,1,U::amber);f(a-1,259,3,1,U::amber);f(a,260,1,2,U::amber);}
 }
};
}
