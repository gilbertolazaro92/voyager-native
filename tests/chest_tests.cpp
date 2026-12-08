#include "../src/vestige_chests.hpp"
#include <iostream>
#include <sstream>
#include <functional>
#include <zlib.h>
using namespace vy;
using namespace vy::catalog;
static long checks=0;static double maxError=0;static std::string where;
static void ck(bool b,const std::string &s){++checks;if(!b)throw std::runtime_error(where+": "+s);}
static std::string text(const J &v){ck(v.type==J::String,"expected string");return web::narrow(v.string);}
static double num(const J &v){ck(v.type==J::Number,"expected number");return v.number;}
static void same(const J &a,const J &b,const std::string &path=""){
  ck(a.type==b.type,path+" type");
  if(a.type==J::Object){ck(a.keys.size()==b.keys.size(),path+" key count");for(size_t i=0;i<b.keys.size();++i){ck(a.has(b.keys[i]),path+" missing "+web::narrow(b.keys[i]));same(a.get(b.keys[i]),b.values[i],path+"/"+web::narrow(b.keys[i]));}}
  else if(a.type==J::Array){ck(a.values.size()==b.values.size(),path+" array length");for(size_t i=0;i<b.values.size();++i)same(a.values[i],b.values[i],path+"/"+std::to_string(i));}
  else if(a.type==J::String)ck(a.string==b.string,path+" text: "+web::narrow(a.string)+" != "+web::narrow(b.string));
  else if(a.type==J::Bool)ck(a.boolean==b.boolean,path+" bool");
  else if(a.type==J::Number){double d=std::abs(a.number-b.number);maxError=std::max(maxError,d);ck(std::isfinite(d)&&d<2e-8,path+" number "+std::to_string(a.number)+" != "+std::to_string(b.number));if(std::floor(b.number)==b.number)ck(a.number==b.number,path+" integer");}
}
static int rows(const char *name,const std::function<void(const J &)> &f){
  std::string path=std::string("reference/chests-1.6.7/")+name+".jsonl.gz";
  gzFile file=gzopen(path.c_str(),"rb");ck(file,"missing "+path);char buf[32768];std::string line;int count=0;
  while(gzgets(file,buf,sizeof buf)){
    line+=buf;if(line.back()!='\n')continue;
    where=std::string(name)+" "+std::to_string(count);f(web::Parser{line}.parse());line.clear();++count;
  }
  int err=0;gzerror(file,&err);ck(err==Z_OK||err==Z_STREAM_END,"gzip read");ck(line.empty(),"truncated row");gzclose(file);return count;
}
using namespace vy::chests;
static std::vector<vestiges::Site> sites(const J &j){std::vector<vestiges::Site> out;for(const auto &a:j.values){vestiges::Site s;s.kind=text(a.get(u"kind"));s.id=text(a.get(u"id"));s.tx=int(num(a.get(u"tx")));s.ty=int(num(a.get(u"ty")));s.stored=a.get(u"stored");out.push_back(s);}return out;}
static J listJson(const std::vector<Resident> &list){auto j=array();for(const auto &r:list){auto a=object(),boxes=array();put(a,"id",json(r.site.id));put(a,"kind",json(r.site.kind));put(a,"tx",json(r.site.tx));put(a,"ty",json(r.site.ty));put(a,"guard",watchroom::json(r.guard));for(const auto &b:r.chests){auto c=object();put(c,"key",json(b.key));put(c,"cr",json(b.cr));put(c,"bag",bagJson(b.bag));boxes.values.push_back(c);}put(a,"chests",boxes);put(a,"storedDeleted",json(r.site.stored.type==J::Null));j.values.push_back(a);}return j;}
static J shapeJson(const watchroom::Shape &s){auto j=object();put(j,"x",json(s.x));put(j,"y",json(s.y));put(j,"rx",json(s.rx));put(j,"ry",json(s.ry));put(j,"scan",json(s.scan));put(j,"span",json(s.span));return j;}
static J frameJson(const watchroom::Frame &s){auto j=object();put(j,"sc",json(s.sc));put(j,"view",json(s.view));put(j,"origin",json(s.origin));put(j,"floor",json(s.floor));return j;}
static J modalJson(const Modal &d){if(!d.chest)return {};auto j=object();put(j,"kind",json("chest"));put(j,"key",json(d.key));put(j,"side",json(d.side));put(j,"index",json(d.index));if(d.presentation){put(j,"rects",array());put(j,"receipt",J{});}if(d.enemy)put(j,"enemy",json(true));return j;}
static J boxJson(const std::optional<Box> &b,const std::string &key){if(!b)return {};auto j=object();put(j,"key",json(key));put(j,"personal",json(b->personal));put(j,"cr",b->cr?json(*b->cr):J{});put(j,"bag",bagJson(*b->bag));return j;}
static J viewJson(const Context &c){auto v=chestView(c);if(!v)return {};auto j=object(),ss=array();put(j,"cash",json(v->cash));put(j,"put",json(v->put));put(j,"personal",json(v->personal));for(auto s:v->slots){J a;if(s.id!=-1){a=object();put(a,"id",json(s.id==-2?"cr":items::catalog[s.id].id));put(a,"n",json(s.n));if(s.favorite)put(a,"fav",json(true));}ss.values.push_back(a);}put(j,"slots",ss);put(j,"inv",bagJson(*v->inventory));put(j,"other",v->other?bagJson(*v->other):J{});return j;}
struct Scene {
 std::vector<Resident> ruins;Inventory bag,locker{8};double credits=0;std::optional<Inside> inside;Modal modal;
 bool paused=false,invOpen=false,yard=false,free=true,hab=true,owner=true;
 explicit Scene(const std::string &kind){vestiges::Site s;s.kind=kind=="locker"?"dome":kind;s.tx=7;s.ty=60;s.id="site";ruins=fillVestiges({s},4);inside=Inside{kind=="locker"?"":"site",kind=="locker"?"bunk":kind,kind=="locker"?186.:kind=="lab"?145.:137.};}
 Context context(){return {ruins,bag,locker,credits,inside,modal,paused,invOpen,yard,free,hab,owner};}
};
static void gate(Scene &s,int g){if(g==1)s.paused=true;if(g==2)s.invOpen=true;if(g==3)s.yard=true;if(g==4)s.free=false;if(g==5)s.hab=false;if(g==6)s.owner=false;if(g==7)s.inside->site="other";if(g==8)s.inside->room="wrong";if(g==9||g==10){s.modal.chest=true;s.modal.key="box0";s.modal.side=g==9?"bag":"box";s.modal.enemy=g==10;}if(g==11)s.inside.reset();}
static void modalFrom(Modal &d,const J &a){d={};if(a.type==J::Null)return;d.chest=a.get(u"kind").is("chest");d.key=text(a.get(u"key"));d.side=text(a.get(u"side"));d.index=num(a.get(u"index"));d.enemy=a.get(u"enemy").truth();d.presentation=a.has(u"rects");}
static long stock(const Scene &s){long n=s.bag.total()+s.locker.total();for(auto &r:s.ruins)for(auto &b:r.chests)n+=b.bag.total();return n;}
int main(){try{
 long shapeCount=0,frameCount=0,guardDrops=0,siteCount=0,savedCases=0,moves=0,transferred=0,blocked=0,cashMoves=0;
 int guards=rows("guards",[&](const J&r){
  if(r.get(u"frames").type==J::Array){for(auto &a:r.get(u"frames").values){same(frameJson(watchroom::roomFrame(num(a.get(u"height")),num(a.get(u"width")),num(a.get(u"height")),num(a.get(u"W")),num(a.get(u"x")))),a.get(u"result"));++frameCount;}return;}
  auto hp=r.get(u"hp");if(r.has(u"hpTag")){auto tag=text(r.get(u"hpTag"));if(tag!="missing")hp=json(tag=="nan"?NAN:tag=="infinity"?INFINITY:-INFINITY);}
  auto guard=watchroom::newWatch(text(r.get(u"kind")),hp,r.get(u"drop"),r.get(u"pose"),r.get(u"answer"));same(watchroom::json(guard),r.get(u"result"));guardDrops+=bool(guard.drop);
  for(const auto &a:r.get(u"shapes").values){std::optional<watchroom::RuntimeView> z;const auto &v=a.get(u"runtime");if(v.type!=J::Null)z=watchroom::RuntimeView{num(v.get(u"t")),num(v.get(u"x"))};same(shapeJson(watchroom::watchShape(guard,z)),a.get(u"result"));++shapeCount;}
 });
 int bags=rows("bags",[&](const J&r){auto input=web::stringify(r.get(u"data"));auto b=loadBag(r.get(u"data"),int(num(r.get(u"size"))));same(bagJson(b),r.get(u"result"));ck(b.valid(),"native bag valid");ck(input==web::stringify(r.get(u"data")),"bag restore immutable input");});
 int fills=rows("fills",[&](const J&r){auto input=sites(r.get(u"input"));auto original=web::stringify(r);auto list=fillVestiges(input,uint32_t(num(r.get(u"seed"))));same(listJson(list),r.get(u"result"));same(saveVestiges(uint32_t(num(r.get(u"seed"))),"P0",list),r.get(u"save"));
  for(size_t i=0;i<list.size();++i){const auto &q=list[i];ck(q.chests.size()==2&&q.chests[0].bag.valid()&&q.chests[1].bag.valid(),"two valid local containers");ck(q.site.stored.type==J::Null,"opaque stored payload consumed");ck(web::stringify(input[i].stored)==web::stringify(r.get(u"input").values[i].get(u"stored")),"input passed by value");++siteCount;}
  auto record=saveVestiges(uint32_t(num(r.get(u"seed"))),"P0",list);for(size_t i=0;i<input.size();++i)input[i].stored=record.get(u"sites").values[i];auto resumed=fillVestiges(input,uint32_t(num(r.get(u"seed"))));same(listJson(resumed),listJson(list));
  if(num(r.get(u"mode"))==15)for(auto &q:list)for(auto &b:q.chests)ck(!b.cr&&!b.bag.total(),"empty saved chest never refills");
  savedCases+=num(r.get(u"mode"))!=0;ck(original==web::stringify(r),"fill input unchanged");
 });
 int accesses=rows("access",[&](const J&r){Scene s(text(r.get(u"kind")));if(r.get(u"key").is("box1")&&!r.get(u"kind").is("locker"))s.inside->x=r.get(u"kind").is("lab")?280:258;s.inside->x+=num(r.get(u"dx"));gate(s,int(num(r.get(u"gate"))));auto c=s.context();const auto &before=r.get(u"before");modalFrom(s.modal,before.get(u"modal"));auto key=text(r.get(u"key"));same(boxJson(localBoxAt(c,key),key),r.get(u"box"));same(json(openBox(c,key)),r.get(u"opened"));same(modalJson(s.modal),r.get(u"modal"));same(viewJson(c),r.get(u"view"));});
 int sequences=rows("transactions",[&](const J&r){Scene s(text(r.get(u"kind")));auto kind=text(r.get(u"kind"));int mode=int(num(r.get(u"mode")));s.bag=loadBag(r.get(u"initial").get(u"inventory"),16);s.locker=loadBag(r.get(u"initial").get(u"locker"),8);s.credits=num(r.get(u"initial").get(u"credits"));if(mode==12&&kind=="dome")s.ruins[0].chests[0].bag.slots[0].favorite=true;auto c=s.context();ck(openBox(c,kind=="locker"?"locker":"box0"),"open local transaction fixture");int i=0;
  for(const auto &p:r.get(u"steps").values){const auto &cmd=p.get(u"cmd");s.modal.index=num(cmd.get(u"index"));if(cmd.has(u"side"))s.modal.side=text(cmd.get(u"side"));if(i==1){if(mode==6)s.paused=true;if(mode==7)s.inside->x+=26;if(mode==8)s.free=false;if(mode==9)s.hab=false;if(mode==10)s.owner=false;if(mode==11)s.invOpen=true;}auto live=s.context();long before=stock(s);double credits=s.credits;int oldCr=0;for(auto &q:s.ruins)for(auto &b:q.chests)oldCr+=b.cr;
   int n=moveBox(live,num(cmd.get(u"qty")));same(json(n),p.get(u"n"));same(viewJson(live),p.get(u"view"));same(bagJson(s.bag),p.get(u"inventory"));same(bagJson(s.locker),p.get(u"locker"));same(json(s.credits),p.get(u"credits"));same(saveVestiges(4,"P0",s.ruins),p.get(u"save"));ck(stock(s)==before,"transfer conserves physical items");int newCr=0;for(auto &q:s.ruins)for(auto &b:q.chests)newCr+=b.cr;ck(s.credits-credits==oldCr-newCr,"cash conserved, no repeated payment");ck(s.bag.valid()&&s.locker.valid(),"valid bags after transfer");++moves;transferred+=n;blocked+=!n;cashMoves+=s.credits!=credits;++i;
  }
  auto saved=saveVestiges(4,"P0",s.ruins);std::vector<vestiges::Site> input;for(size_t n=0;n<s.ruins.size();++n){auto site=s.ruins[n].site;site.stored=saved.get(u"sites").values[n];input.push_back(site);}auto resumed=fillVestiges(input,4);
  // Artificial source favorites are not persisted by original refill policy; quantities/cash must be.
  for(size_t n=0;n<resumed.size();++n)for(size_t b=0;b<resumed[n].chests.size();++b){ck(resumed[n].chests[b].cr==s.ruins[n].chests[b].cr,"cash remains depleted after resume");for(int id=0;id<int(std::size(items::catalog));++id)ck(resumed[n].chests[b].bag.count(id)==s.ruins[n].chests[b].bag.count(id),"restored chest cannot refill collected items");}
 });
 where="domain boundaries";
 ck(fillVestiges({},4).empty(),"no phantom sites");same(saveVestiges(4,"P0",{}).get(u"sites"),array());
 bool rejected=false;try{watchroom::newWatch("bad");}catch(const std::exception&){rejected=true;}ck(rejected,"unknown custodian rejected");rejected=false;try{vestiges::Site site;site.kind="bad";fillVestiges({site},0);}catch(const std::exception&){rejected=true;}ck(rejected,"unknown ruin rejected");
 for(const char *kind:{"lab","dome"}){Scene s(kind);auto c=s.context();s.inside->orbital=true;ck(!localBoxAt(c,"box0"),"orbital adapter not implemented");s.inside->orbital=false;s.modal.external=true;ck(!localBoxAt(c,"box0"),"external economy not implemented");s.modal.external=false;ck(openBox(c,"box0"),"reopen local");for(double bad:{double(NAN),double(INFINITY),double(-INFINITY),9007199254740992.}){ck(moveBox(c,bad)==0,"invalid qty fails");s.modal.index=bad;ck(moveBox(c,1)==0,"invalid index fails");s.modal.index=0;}}
 ck(guards>2000&&guardDrops>0&&bags>50&&fills>9000&&accesses==720&&sequences==42&&transferred>0&&blocked>0&&cashMoves>0,"nonempty full coverage");
 std::cout<<"CHESTS53_PASS guards="<<guards-1<<" guardDrops="<<guardDrops<<" shapes="<<shapeCount<<" frames="<<frameCount<<" bags="<<bags<<" fills="<<fills<<" siteOccurrences="<<siteCount<<" savedCases="<<savedCases<<" accesses="<<accesses<<" sequences="<<sequences<<" moves="<<moves<<" transferred="<<transferred<<" blocked="<<blocked<<" cashMoves="<<cashMoves<<" checks="<<checks<<" maxError="<<maxError<<'\n';
 }catch(const std::exception&e){std::cerr<<"CHESTS53_FAIL "<<where<<": "<<e.what()<<'\n';return 1;}}
