#pragma once
#include "beacon_record.hpp"
#include "ship_access.hpp"
#include "inventory.hpp"
namespace vy::selene201 {
using Record=field::Selene;
inline bool eligible(const catalog::Origin&o){if(!o.stellar||!o.surfaceWidth)return false;auto sys=catalog::originSystem(o);return sys.selene&&*sys.selene==o.body&&catalog::originBody(o).kind=="luna";}
inline Record canonical(const generation::Planet&p,const catalog::Origin&o){if(!eligible(o))throw std::runtime_error("Selene requires its real first-visit moon");auto copy=p;return field::placeSelene(copy);}
inline bool same(const Record&a,const Record&b){return a.x==b.x&&a.habX==b.habX&&a.terminalX==b.terminalX&&a.tx==b.tx&&a.ty==b.ty;}
inline bool same(const std::optional<Record>&a,const std::optional<Record>&b){return bool(a)==bool(b)&&(!a||same(*a,*b));}
inline void validate(const Record&r,const generation::Planet&p,const catalog::Origin&o){auto q=canonical(p,o);if(!same(q,r)||(r.online&&!r.seen))throw std::runtime_error("Invalid Selene geometry/progress");}
inline void install(World&w,const Record&r){w.tiles.at(size_t(r.ty)*w.cols+r.tx)=13;}
inline bool hasVein(const World&w,const Record&r){return w.at(r.tx,r.ty)==13;}
inline std::optional<drill::Target>facet(const World&w,const Record&r,double x,double y){double ox=(r.tx+.5)*TILE,oy=r.ty*TILE;if(hasVein(w,r)&&std::abs(wrapDelta(ox,x,w.width()))<=7&&y>=oy-12&&y<oy)return drill::Target{r.tx,r.ty,13};return {};}
inline bool reserve(const World&w,const Record&r,double x,double half){return std::abs(wrapDelta(r.x,x,w.width()))<88+half||std::abs(wrapDelta(r.habX+80,x,w.width()))<92+half||std::abs(wrapDelta((r.tx+.5)*TILE,x,w.width()))<16+half;}
inline bool survey(Record&r,const World&w,double x,double y){if(r.seen||std::abs(wrapDelta(r.terminalX,x,w.width()))>245||std::abs(y-w.surfaceAt(r.terminalX))>178)return false;r.seen=true;return true;}
inline bool at(const Record&r,const World&w,const ship::Passenger&p,bool free){return free&&p.onGround&&std::abs(wrapDelta(r.terminalX,p.x,w.width()))<=21&&std::abs(p.y-w.surfaceAt(r.terminalX))<=19&&std::abs(actorSurface(w,p.x-p.w/2,p.x+p.w/2)-p.y)<1;}
enum class Event {None,Found,Needs,Import,Lit,Already};
inline Event interact(Record&r,const World&w,ship::Passenger&p,bool free,Inventory&bag){if(!at(r,w,p,free))return Event::None;r.seen=true;if(r.online)return Event::Already;if(!bag.remove(10,1))return hasVein(w,r)?Event::Needs:Event::Import;r.online=true;return Event::Lit;}
inline const char*text(Event e){switch(e){case Event::Found:return "PUESTO SELENE DESCUBIERTO";case Event::Needs:return "FALTA 1 CRISTAL: BUSCA AL OESTE";case Event::Import:return "TRAE 1 CRISTAL DE OTRA VETA";case Event::Lit:return "SELENE: BALIZA EN LINEA";case Event::Already:return "BALIZA ACTIVA / SENAL ESTABLE";default:return "";}}
struct Delivery {Event event=Event::None;uint64_t generation=0,serial=0;};
struct Receiver {uint64_t generation=0,serial=0;bool accept(const Delivery&d){if(d.event==Event::None||!d.serial||(generation==d.generation&&d.serial<=serial))return false;generation=d.generation;serial=d.serial;return true;}};
inline void write(std::ostream&out,const Record&r,uint32_t seed){out<<"SELENE42 1 "<<seed<<' '<<r.x<<' '<<r.habX<<' '<<r.terminalX<<' '<<r.tx<<' '<<r.ty<<' '<<r.seen<<' '<<r.online<<'\n';}
inline Record read(std::istream&in,uint32_t seed){Record r;std::string tag;uint64_t saved;int version,seen,online;if(!(in>>tag>>version>>saved>>r.x>>r.habX>>r.terminalX>>r.tx>>r.ty>>seen>>online)||tag!="SELENE42"||version!=1||saved!=seed||(seen!=0&&seen!=1)||(online!=0&&online!=1))throw std::runtime_error("Invalid Selene record");r.seen=seen;r.online=online;return r;}
}
