#pragma once
#include "beacon_record.hpp"
#include <iomanip>
namespace vy::notes200 {
struct Point {std::string id,kind;double x=0,door=0,anchor=0,sensor=0;};
struct Link {std::string from,to;bool read=false;};
struct Record {uint32_t seed=0;std::string star,body;std::vector<Link>links;};
inline std::vector<Point> points(const ruins::Record&r,const std::optional<beacon198::Record>&b){std::vector<Point>out;for(const auto&q:r.sites)out.push_back({q.id,q.kind,q.kind=="dome"?q.clueX.value():q.doorX,q.doorX,q.x,0});if(b)out.push_back({"B:"+std::to_string(b->site.tx),"beacon",b->site.x,b->site.x,b->site.x,b->site.ex});return out;}
inline const Point*find(const std::vector<Point>&p,const std::string&id){for(const auto&q:p)if(q.id==id)return &q;return nullptr;}
inline const Link*find(const Record&r,const std::string&id){for(const auto&q:r.links)if(q.from==id)return &q;return nullptr;}
// Original IDs contain only letters/digits/colons. JS localeCompare gives
// separators a lower primary weight than digits (lab:1:0 precedes lab:10:0),
// unlike byte ordering; numeric substrings remain lexical, never natural-sort.
inline bool idLess(const std::string&a,const std::string&b){auto fold=[](std::string s){for(auto&c:s)if(c==':')c=1;else if(c>='A'&&c<='Z')c+=32;return s;};auto x=fold(a),y=fold(b);if(x!=y)return x<y;return a>b;}
inline std::optional<Record> generate(const World&w,const catalog::Origin&o,const ruins::Record&r,const std::optional<beacon198::Record>&b,double foot){
 if(catalog::originBody(o).kind!="planeta"||!o.stellar||!o.surfaceWidth)return {};auto p=points(r,b);if(p.size()<2)return {};
 Record out{w.seed,catalog::originStar(o.systemSeed,*o.stellar).id,o.body,{}};
 auto near=[&](const Point&from,const std::string&kind,bool different)->const Point*{const Point*best=nullptr;double distance=0;for(const auto&q:p){if(q.id==from.id||(!kind.empty()&&q.kind!=kind)||(different&&q.kind==from.kind))continue;double d=std::abs(wrapDelta(from.x,q.x,w.width()));if(!best||d<distance||(d==distance&&idLess(q.id,best->id))){best=&q;distance=d;}}return best;};
 auto add=[&](const Point*from,const Point*to){if(from&&to&&from!=to&&!find(out,from->id))out.links.push_back({from->id,to->id,false});};
 const Point*center=nullptr;for(const auto&q:p)if(q.kind=="beacon"){center=&q;break;}Point ship{"","",foot};if(!center)center=near(ship,"dome",false);if(!center)center=near(ship,"",false);
 for(auto kind:{"lab","dome"})add(near(*center,kind,false),center);
 for(const auto&q:p){auto to=near(q,"",true);if(!to)to=near(q,"",false);add(&q,to);}if(out.links.empty())return {};return out;
}
inline void validate(const Record&n,const World&w,const catalog::Origin&o,const ruins::Record&r,const std::optional<beacon198::Record>&b){
 if(!o.stellar||!o.surfaceWidth||catalog::originBody(o).kind!="planeta"||n.seed!=w.seed||n.star!=catalog::originStar(o.systemSeed,*o.stellar).id||n.body!=o.body)throw std::runtime_error("Invalid field notes provenance");auto p=points(r,b);if(p.size()<2||n.links.empty()||n.links.size()>p.size()||n.links.size()>128)throw std::runtime_error("Invalid field notes count");std::set<std::string>seen;for(const auto&q:n.links)if(q.from==q.to||!find(p,q.from)||!find(p,q.to)||!seen.insert(q.from).second)throw std::runtime_error("Invalid field notes link");
}
inline void write(std::ostream&o,const Record&r){o<<"NOTES41 1 "<<r.seed<<' '<<std::quoted(r.star)<<' '<<std::quoted(r.body)<<' '<<r.links.size()<<'\n';for(const auto&q:r.links)o<<std::quoted(q.from)<<' '<<std::quoted(q.to)<<' '<<q.read<<'\n';}
inline Record read(std::istream&i){Record r;std::string tag;int rev;size_t n;uint64_t seed;if(!(i>>tag>>rev>>seed>>std::quoted(r.star)>>std::quoted(r.body)>>n)||tag!="NOTES41"||rev!=1||seed>UINT32_MAX||r.star.size()>64||r.body.size()>64||!n||n>128)throw std::runtime_error("Invalid field notes header");r.seed=uint32_t(seed);for(size_t k=0;k<n;++k){Link q;int read;if(!(i>>std::quoted(q.from)>>std::quoted(q.to)>>read)||q.from.size()>96||q.to.size()>96||(read!=0&&read!=1))throw std::runtime_error("Invalid field notes row");q.read=read;r.links.push_back(std::move(q));}return r;}
inline bool sameTopology(const std::optional<Record>&a,const std::optional<Record>&b){if(bool(a)!=bool(b))return false;if(!a)return true;if(a->seed!=b->seed||a->star!=b->star||a->body!=b->body||a->links.size()!=b->links.size())return false;for(const auto&q:a->links){auto r=find(*b,q.from);if(!r||q.to!=r->to)return false;}return true;}
inline const char*code(const std::string&k){return k=="lab"?"L-07":k=="dome"?"D-12":"B-03";}
struct Text {std::string title,stamp,heading,detail,headingKey,detailKey,dir,detailDir,target;};
inline Text text(const World&w,const std::vector<Point>&p,const Link&r){auto a=find(p,r.from),b=find(p,r.to);if(!a||!b)throw std::runtime_error("Missing field note anchor");auto dir=[&](double a,double b){return wrapDelta(a,b,w.width())<0?"oeste":"este";};Text t;t.dir=dir(a->x,b->x);t.target=code(b->kind);t.stamp=std::string(code(a->kind))+" / "+t.target;t.title=a->kind=="dome"?"Placa de sondeo":a->kind=="lab"?"Parte de campo":"Repetidor";t.headingKey=a->kind=="dome"?"trOut":a->kind=="lab"?"trDoor":"trMast";
 t.heading=a->kind=="dome"?"Desde nuestra antena de superficie, busca "+t.target+" al "+t.dir+".":a->kind=="lab"?"Al "+t.dir+" de esta esclusa dejamos el puesto "+t.target+".":"Eco de "+t.target+" al "+t.dir+" de la veleta.";
 if(b->kind=="beacon"){if(a->kind=="lab"){t.detailKey="trVaneLab";t.detail="Busca la veleta escarchada. Del mastil sale un cable azul.";}else{t.detailKey="trVane";t.detailDir=dir(b->x,b->sensor);t.detail="El racor del sensor queda al "+t.detailDir+" del mastil. Sigue el tendido azul.";}}
 else if(b->kind=="dome"){if(a->kind=="lab"){t.detailKey="trCable";t.detail="En la superficie solo asoma una antena rota. El cable baja hacia la galeria.";}else{t.detailKey="trBore";t.detailDir=dir(b->x,b->door);t.detail="El pozo cae al "+t.detailDir+" de la antena rota, bajo el extremo del cable.";}}
 else{if(a->kind=="lab"){t.detailKey="trStilts";t.detail="Veras un modulo elevado con una esclusa a ras del suelo.";}else{t.detailKey="trHatch";t.detailDir=dir(b->anchor,b->door);t.detail="Bajo las patas del modulo, la esclusa se abre al "+t.detailDir+" del casco.";}}return t;
}
}
