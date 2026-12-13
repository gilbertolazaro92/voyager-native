#pragma once
#include "journey_hud.hpp"
#include "startup_console.hpp"
#include "lighting.hpp"
#include "journey_text.hpp"
namespace vy::startup {
// Read-only compositor for the old terrestrial App. No Journey, model copy,
// timer, authority, IO or new input path. Native legacy hotspots stay literal.
struct ClassicHUD {
 static constexpr bool recoveryLayer(bool game,bool help,bool settings){return game&&!help&&!settings;}
 using U=expedition::JourneyInk;using H=expedition::JourneyHUD;using L=expedition::JourneyHUDLayout;using C=StartupConsole;
 // Emit the same UI font as the panels, decoding UTF-8 once per line.
 // App::Ink::text is intentionally left untouched for historical views.
 template<class F>static void glyphText(F rect,const std::string&s,double x,double y,uint32_t color){
  for(auto ch:unicode(s)){auto base=expedition::JourneyText::base(ch);auto*g=glyph(base,true);
   if(g)for(int i=0;i<g->count;++i){auto z=uiSpans[g->offset+i];rect(x+z.x,y+z.y,z.w,1,color);}
   if(expedition::JourneyText::accented(ch)){auto upper=expedition::JourneyText::upper(ch);rect(x+1,y,1,1,color);if(upper==0xdc)rect(x+3,y,1,1,color);else if(upper==0xd1){rect(x+2,y,1,1,color);rect(x+3,y-1,1,1,color);}else rect(x+2,y-1,1,1,color);}x+=6;
  }
 }
 static Box pausePlate(){return {127,51,227,168};}
 static Box pauseRow(int i){return {132,71+24*i,217,23};}
 template<class F,class T>static void readout(F f,T text,int x,int y,const std::string&icon,const std::string&label,int value,uint32_t tint){
  U::sign(f,icon,x,y,tint);text(label,x+10,y,U::dim);U::gauge(f,x+49,y+1,46,value/100.,tint,5);auto s=std::to_string(value)+"%";text(s,x+122-C::width(s),y,U::type);
 }
 template<class F,class T>static void pause(bool es,int index,F rect,T text){
  rect(0,0,480,270,0x0c171dd1);auto b=pausePlate();U::plate(rect,b.x,b.y,b.w,b.h,U::caseInk,0xa7b2aaff);
  for(int y=0;y<7;++y)for(int x:{1,2,4,5})rect(b.x+9+x,b.y+7+y,1,1,U::warm);
  text(es?"PAUSA":"PAUSED",b.x+22,b.y+7,U::sun);text("VT-02",b.x+b.w-8-29,b.y+7,U::dim);
  const char*labelsEs[]={"CONTINUAR","GUARDAR","CARGAR","AJUSTES","AYUDA / MANDO","TITULO / AUTO"};
  const char*labelsEn[]={"RESUME","SAVE","LOAD","SETTINGS","HELP / GAMEPAD","TITLE / AUTO"};
  const char*ids[]={"continue","save","load","settings","controls","back"};
  for(int i=0;i<6;++i)C::action(rect,text,pauseRow(i),ids[i],es?labelsEs[i]:labelsEn[i],i==index);
 }
 struct Overlay {L::Message hint;std::optional<L::Message>notice;std::vector<L::Rect>occupied;};
 static Overlay overlays(const Inventory&bag,const std::string&hint,const std::string&notice,bool bookNotice=false){
  Overlay o;o.hint=L::hint(hint);if(bookNotice&&o.hint.h)o.hint.y=std::min(o.hint.y,217-o.hint.h);o.occupied={{4,4,132,24},{4,29,132,21},{352,4,124,24},{7,78,96,19},{4,101,102,13},{139,52,40,23},{216,22,49,21},{349,32,123,17},{8,61,464,12},{4,118,132,13},{92,219,296,24},{4,259,472,8},{162,4,156,12}};
  auto samples=H::samples(bag);if(samples.w)o.occupied.push_back({double(samples.x),50,double(samples.w),16});o.occupied.push_back({440,50,36,16});
  if(o.hint.h)o.occupied.push_back(o.hint);o.notice=L::notice(notice,o.occupied);return o;
 }
 template<class F,class T>static void draw(const surface::State&s,bool es,bool pad,double hour,const std::string&hint,const std::string&notice,double life,double fps,F f,T text){
  auto box=[&](double x,double y,double w,double h){U::plate(f,x,y,w,h,0x16262ceb);};
  auto label=[&](const std::string&t,int x,int y,int w,uint32_t c){text(C::shorten(t,w),x,y,c);};
  box(4,4,132,24);U::sign(f,"location",8,8,U::warm);label(s.planetName,19,8,75,U::sun);
  auto&biomes=s.vegetation->nativeBiomes;double bx=s.access.free()?s.player.x:s.access.x;int col=wrapi(int(std::floor(bx/TILE)),s.world.cols);label(size_t(col)<biomes.size()?H::biome(int(biomes[col])):"--",9,18,122,U::dim);
  int hh=int(wrap(hour,24.)),mm=int((wrap(hour,24.)-hh)*60);std::string clock=(hh<10?"0":"")+std::to_string(hh)+":"+(mm<10?"0":"")+std::to_string(mm);text(clock,101,8,lighting::nightSurface(hour)?U::mint:U::amber);
  box(4,29,132,21);
  int hp=int(std::round(std::clamp(s.vital.health,0.,100.))),sh=int(std::round(std::clamp(s.encounter.shield.value,0.,100.)));
  if(s.vital.enabled)readout(f,text,9,32,"heart",es?"VIDA":"LIFE",hp,hp<30?U::red:hp<60?U::amber:0xd6d6bcff);else{text(es?"VIDA":"LIFE",19,32,U::dim);text("--",119,32,U::dim);}
  if(s.encounter.enabled)readout(f,text,9,41,"shield",es?"ESCUDO":"SHIELD",sh,U::mint);else{text(es?"ESCUDO":"SHIELD",19,41,U::dim);text("--",119,41,U::dim);}
  box(352,4,124,24);bool aboard=s.access.aboard();U::sign(f,aboard?"ship":"jet",356,8,aboard?U::warm:U::mint);text(aboard?(es?"NAVE":"SHIP"):"JET",367,8,U::dim);
  int fuel=int(std::round(std::clamp(aboard?s.access.fuel:s.player.fuel,0.,100.)));auto percent=std::to_string(fuel)+"%";text(percent,471-C::width(percent),8,fuel<25?U::red:U::type);label(aboard?s.access.phase:(es?"EXTERIOR":"OUTSIDE"),357,18,64,U::type);U::gauge(f,425,19,46,fuel/100.,fuel<25?U::red:U::mint);
  box(162,4,156,12);label(fps>=0&&std::isfinite(fps)?std::to_string(int(std::round(fps)))+" FPS / F2":"CLASICO / " VY_PORT_VERSION,168,7,144,U::dim);
  auto stock=H::samples(s.inventory);if(stock.w){box(stock.x,50,stock.w,16);for(auto c:stock.chips){expedition::JourneyPack::icon(c.id,stock.x+c.x,52,f);text(std::to_string(c.count),stock.x+c.x+13,54,U::type);}if(stock.remaining){int x=stock.chips.empty()?stock.x+3:stock.x+stock.chips.back().x+stock.chips.back().w;text("+"+std::to_string(stock.remaining),x+2,54,U::warm);}}
  // I is an informational key legend, not a new inert mouse button.
  box(440,50,36,16);U::sign(f,"bag",442,54,U::warm);text("[I]",454,55,U::type);
  if(s.encounter.enabled&&s.access.free()){
   U::plate(f,7,78,96,19,U::caseInk,U::rim);U::cut(f,9,80,27,15,U::well,1);
   H::toolIcon(s.encounter.unit.fire,s.encounter.unit.appearance(),[&](double x,double y,double w,double h,uint32_t c){if(y+26+h<=97&&x+3+w<=37)f(x+3,y+26,w,h,c);});
   text(s.encounter.unit.fire?(es?"FUEGO":"FIRE"):(es?"BROCA":"DRILL"),39,81,s.encounter.unit.fire?U::warm:U::mint);text("V",91,81,U::dim);
   int bars=s.encounter.unit.bars();for(int n=0;n<8;++n)f(39+n*4,91,3,4,n<bars?(s.encounter.unit.lock?U::amber:U::warm):U::seam);
   auto v=std::to_string(bars)+"/8";text(v,99-C::width(v),90,U::dim);
  }
  environment::badge(environment::exposure(s.world,s.player,s.access),es,4,101,[&](int x,int y,int w,int h,RGB c){f(x,y,w,h,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|255);},[&](const char*t,int x,int y,RGB c){text(t,x,y,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|255);});
  text(es?"ESC PAUSA / F1 AYUDA":"ESC PAUSE / F1 HELP",4,121,U::dim);
  auto o=overlays(s.inventory,hint,life>0?notice:"",bool(s.fieldBook.message));
  if(o.hint.h){auto&r=o.hint;box(r.x,r.y,r.w,r.h);f(r.x+2,r.y+3,2,r.h-6,U::orange);for(size_t n=0;n<r.lines.size();++n)text(r.lines[n],r.x+(r.w-L::width(r.lines[n]))/2,r.y+4+9*n,U::type);}
  if(o.notice){auto&r=*o.notice;double alpha=std::clamp(life/.55,0.,1.);auto tint=[&](uint32_t c){return(c&0xffffff00)|uint32_t(std::round((c&255)*alpha));};U::cut(f,r.x,r.y,r.w,r.h,tint(0x16262ceb),1);f(r.x+1,r.y+2,2,r.h-4,tint(U::amber));for(size_t n=0;n<r.lines.size();++n)text(r.lines[n],r.x+6,r.y+3+9*n,tint(U::type));}
  // Route markers only. No invented explored fraction or visited terrain fill.
  U::cut(f,4,259,472,8,U::night,1);f(10,261,460,4,U::caseInk);for(int n=0;n<=16;++n)f(10+std::round(459.*n/16),n%4?264:263,1,n%4?1:2,U::rim);
  double a=10+std::round(459*wrap(s.player.x,s.world.width())/s.world.width()),b=10+std::round(459*wrap(s.access.x,s.world.width())/s.world.width());f(b-2,265,5,1,U::orange);f(a-2,258,5,1,U::amber);f(a,259,1,2,U::amber);
 }
};
}
