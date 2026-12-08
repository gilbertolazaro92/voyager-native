#pragma once
#include "watch_runtime.hpp"
// guardian_gate.js + watch_room.guardOf mechanical PC boundary. No App, panel raster,
// SDL sampling, audio playback, touch, multiplayer, scene travel or save IO.
namespace vy::gate {
using watchroom::Guard;
using watchroom::Runtime;
using watchroom::Tool;
using watchroom::Events;
struct Codes {std::array<std::string,3> labels;int right=0;};
inline Codes gateCodes(uint32_t seed,const std::u16string &id){
 uint32_t h=seed^0x6a3ed279u;
 // JS for-of iterates code points, but charCodeAt(0) hashes only the first UTF16 unit.
 for(size_t i=0;i<id.size();++i){uint32_t ch=id[i];h=(h^ch)*16777619u;
  if(ch>=0xd800&&ch<=0xdbff&&i+1<id.size()&&id[i+1]>=0xdc00&&id[i+1]<=0xdfff)++i;
 }
 std::array<std::string,12> words{"UMBRA","NIVAL","VANTA","HELIX","LUMEN","ORIEL","ZENIT","VEGA","LIRA","VESTA","NAOS","ARIEL"};
 Rng rand(h);
 for(int i=11;i>0;--i){int j=int(std::floor(rand.next()*(i+1)));std::swap(words[size_t(i)],words[size_t(j)]);}
 Codes out;for(size_t i=0;i<3;++i)out.labels[i]=words[i]+"-"+std::to_string(10+int(std::floor(rand.next()*90)));
 out.right=int(std::floor(rand.next()*3));return out;
}
// Runtime belongs to this specific open interior, not just to its model/kind.
struct Inside {
 std::string site,orbital,room,moor;
 double x=0;
 std::optional<Runtime> watch;
};
// Borrowed orbital state only; does not generate/restore wrecks or implement their visits.
struct Wreck {std::string id;std::map<std::string,Guard> guards;};
inline Guard *guardOf(std::optional<Inside> &inside,std::vector<chests::Resident> &ruins,Wreck *wreck=nullptr){
 if(!inside||!inside->moor.empty())return nullptr;
 auto &a=*inside;
 if(!a.orbital.empty()){
  if(!wreck||a.orbital!=wreck->id)return nullptr;
  auto it=wreck->guards.find(a.room);return it==wreck->guards.end()?nullptr:&it->second;
 }
 if(!a.site.empty())for(auto &q:ruins)if(q.site.id==a.site&&q.site.kind==a.room)return &q.guard;
 return nullptr;
}
struct Identity {uint32_t seed=0;std::u16string star,body;};
inline std::u16string key(const Identity &id,const Inside &a){return id.star+u"/"+id.body+u"/"+web::u16(a.site.empty()?a.orbital:a.site)+u"/"+web::u16(a.room);}
enum class Motion {Auto,Reduce,Full};
inline bool softMotion(Motion preference,bool systemReduced){return preference==Motion::Reduce||(preference!=Motion::Full&&systemReduced);}
struct Flags {
 bool otherModal=false,paused=false,invOpen=false,returning=false,travel=false,mapOpen=false,worldVisible=true;
 Motion motion=Motion::Auto;
 bool systemReduced=false;
};
struct Modal {
 double age=0;
 int focus=-1;
 bool armed=false,hold=false,soft=false;
 std::string result,model;
 Codes codes;
};
struct State {std::optional<Modal> modal;bool consoleHeld=false;};
struct Effects {Events audio;bool entered=false,closed=false,requireRelease=false;};
struct Context {
 std::optional<Inside> &inside;
 std::vector<chests::Resident> &ruins;
 Tool &tool;
 State &state;
 Wreck *wreck=nullptr;
};
inline double readyAt(const Modal &d){return d.soft?.24:1.6;}
inline double closeAt(const Modal &d){return d.soft?.38:.9;}
inline void clearAudio(Effects &e){watchroom::Event a;a.type="clear";e.audio.push_back(a);}
inline Effects gateEnter(Context &s,const Identity &id,const Flags &f){
 Effects e;auto *g=guardOf(s.inside,s.ruins,s.wreck);
 if(!g||!g->hp||!g->answer.empty()||s.state.modal||f.otherModal||f.paused||f.invOpen||f.returning||f.travel||f.mapOpen||!f.worldVisible)return e;
 Modal d;d.codes=gateCodes(id.seed,key(id,*s.inside));d.soft=softMotion(f.motion,f.systemReduced);d.model=g->kind;
 s.state.modal=std::move(d);s.tool.interrupt();e.entered=true;
 if(!s.state.modal->soft)watchroom::play(e.audio,"gateWake",.69,-.12);
 return e;
}
enum class Nav {None,Left,Right,Up,Down};
struct Input {
 bool lost=false,menu=false,back=false,confirm=false;
 bool keyHeld=false,padSouthHeld=false,padWestHeld=false,mouseDown=false;
 Nav nav=Nav::None;
 std::array<bool,4> arrows{}; // left,right,up,down, in original priority order.
 std::array<bool,3> digits{}; // 1,2,3; original priority, not a bitset selection.
 std::u16string hit;
};
inline bool held(const Input &c){return c.keyHeld||c.padSouthHeld||c.padWestHeld||c.mouseDown;}
inline int selection(const Modal &d,const Input &c){
 for(int i=0;i<3;++i)if(c.digits[size_t(i)])return i;
 if(c.hit.size()>=4&&c.hit.substr(0,4)==u"code"){
  if(c.hit.size()==4)return -1;
  char16_t ch=c.hit[4];return ch>=u'0'&&ch<=u'9'?int(ch-u'0'):chests::white(ch)?0:-1;
 }
 return c.confirm?d.focus:-1;
}
inline Effects gateStep(Context &s,const Flags &f,double dt,const Input &c){
 Effects e;
 if(!s.state.modal||!f.worldVisible)return e;
 auto *g=guardOf(s.inside,s.ruins,s.wreck);
 if(!g){s.state.modal.reset();e.closed=true;return e;}
 if(!std::isfinite(dt)||dt<0||dt>1)throw std::runtime_error("Gate dt must be finite in [0,1]");
 auto &d=*s.state.modal;
 if(c.lost){d.hold=true;d.armed=false;clearAudio(e);return e;}
 if(c.menu||c.back||c.hit==u"pause"){d.hold=!d.hold;d.armed=false;clearAudio(e);return e;}
 if(d.hold){if(c.hit==u"resume"||c.confirm){d.hold=false;d.armed=false;}return e;}
 double prev=d.age;d.age+=dt;
 if(d.result.empty()&&prev<readyAt(d)&&d.age>=readyAt(d))watchroom::play(e.audio,"relayReady",.48);
 if(!d.result.empty()){
  auto &z=s.inside->watch;if(z&&z->burst){z->burst->t+=dt;if(z->burst->t>=.43)z->burst.reset();}
  if(d.age>closeAt(d)){s.state.modal.reset();s.state.consoleHeld=true;e.closed=e.requireRelease=true;}
  return e;
 }
 if(d.age<readyAt(d))return e;
 if(!d.armed){if(!held(c))d.armed=true;return e;}
 Nav nav=c.nav;
 if(nav==Nav::None)for(size_t i=0;i<4;++i)if(c.arrows[i]){nav=Nav(int(i)+1);break;}
 if(nav!=Nav::None)d.focus=d.focus<0?0:(d.focus+(nav==Nav::Left||nav==Nav::Up?2:1))%3;
 int k=selection(d,c);if(k<0||k>2||!g->answer.empty())return e;
 d.focus=k;g->answer=d.result=k==d.codes.right?"cleared":"denied";d.age=0;d.armed=false;
 auto &z=watchroom::runtime(s.inside->watch,g->kind);auto b=watchroom::watchShape(*g,watchroom::RuntimeView{z.t,z.x});
 if(g->answer=="cleared"){
  watchroom::play(e.audio,"passAccept",.68);watchroom::breakWatch(*g,z,b,e.audio,true);
 }else{
  watchroom::play(e.audio,"passReject",.73);int face=watchroom::sign(s.inside->x-b.x);z.facing=face?face:1;
 }
 return e;
}
} // namespace vy::gate
