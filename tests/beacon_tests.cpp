#include "../src/ice_beacon.hpp"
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
  std::string path=std::string("reference/beacon-1.6.7/")+name+".jsonl.gz";
  gzFile file=gzopen(path.c_str(),"rb");ck(file,"missing "+path);char buf[32768];std::string line;int count=0;
  while(gzgets(file,buf,sizeof buf)){
    line+=buf;if(line.back()!='\n')continue;
    where=std::string(name)+" "+std::to_string(count);f(web::Parser{line}.parse());line.clear();++count;
  }
  int err=0;gzerror(file,&err);ck(err==Z_OK||err==Z_STREAM_END,"gzip read");ck(line.empty(),"truncated row");gzclose(file);return count;
}
static J bj(const std::optional<beacon::Beacon> &q){if(!q)return {};auto j=object();put(j,"tx",json(q->tx));put(j,"lead",json(q->lead));put(j,"x",json(q->x));put(j,"end",json(q->end));put(j,"ex",json(q->ex));put(j,"y",json(q->y));put(j,"row",json(q->row));put(j,"stage",json(q->stage));put(j,"lab",q->lab?json(*q->lab):J{});put(j,"said",json(q->said));return j;}
static J opt(const std::optional<std::string> &v){return v?json(*v):J{};}
static J sky(const weather::Field &w){auto j=object();put(j,"wet",json(w.active));put(j,"at",json(w.t));put(j,"next",json(w.next));put(j,"light",json(w.intensity));put(j,"type",json(w.kind==weather::Snow?"nieve":"lluvia"));return j;}
struct Scene {
 horizons::System sys;
 horizons::Surface body;
 field::Prepared live;
 std::vector<double> crust;
 std::vector<vestiges::Site> ruins;
 double shipX=0,door=0;
 std::set<int> wet;
 std::optional<double> hab;
 Scene(uint32_t seed,const std::string &star,const std::string &id):Scene(galaxy::chartedSystem(*galaxy::makeGalaxy(seed).find(star)),id){}
 Scene(horizons::System system,const std::string &id):sys(std::move(system)),body(sys.body(id)),live(field::prepare(sys,id)){
  for(auto h:live.planet.heights)crust.push_back(h*TILE);
  vestiges::Context ctx{sys,id,live};ruins=vestiges::placeVestiges(ctx);
  ship::Reservations r;for(auto &q:ruins)r.ruins.push_back({q.x,q.kind=="lab"});
  shipX=ship::berth(live.planet.world,live.planet.trees,live.layout.shipX,r);door=ship::foot(live.planet.world,shipX);
 }
 beacon::Snapshot snapshot(const std::string &star)const{return {live.planet,body,star,live.layout,ruins,crust,wet,shipX,door,hab};}
 void dig(int tx,int ty){live.planet.world.tiles.at(size_t(ty)*live.planet.world.cols+wrapi(tx,live.planet.world.cols))=0;}
};
static Scene scene(const J &r){return Scene(uint32_t(num(r.get(u"seed"))),text(r.get(u"starId")),text(r.get(u"id")));}
static std::optional<beacon::Beacon> parseQ(const J &j){if(j.type==J::Null)return {};beacon::Beacon q;q.tx=int(num(j.get(u"tx")));q.lead=int(num(j.get(u"lead")));q.x=num(j.get(u"x"));q.end=int(num(j.get(u"end")));q.ex=num(j.get(u"ex"));q.y=num(j.get(u"y"));q.row=int(num(j.get(u"row")));q.stage=text(j.get(u"stage"));if(j.get(u"lab").type!=J::Null)q.lab=text(j.get(u"lab"));q.said=j.get(u"said").boolean;return q;}
int main(){try{
 long positive=0,knownPositive=0,syntheticCrowd=0,sparseCrowd=0,wetCrowd=0,bearings=0,geometryQueries=0,actionSteps=0,weatherSteps=0,records=0;
 std::optional<Scene> cached;std::string key;
 int placements=rows("placements",[&](const J&r){auto star=text(r.get(u"starId")),next=std::to_string(uint32_t(num(r.get(u"seed"))))+"/"+star+"/"+text(r.get(u"id"));
  if(next!=key){cached=scene(r);key=next;}auto s=*cached;int mode=int(num(r.get(u"mode"))),n=s.live.planet.world.cols;
  if(mode==16||mode==22||mode==31)for(int k=0;k<n;++k)s.wet.insert(k);
  if(mode==19)for(int k=0;k<n;k+=5)s.wet.insert(k);
  auto q0=beacon::placeBeacon(s.snapshot(star));
  if(mode==17)s.hab=q0?q0->x:s.shipX;
  if(mode==18||mode==30||mode==31){s.live.layout.robots.clear();for(int k=0;k<n;k+=mode==30?2:1){combat::Robot bot;bot.base=(k+.5)*TILE;s.live.layout.robots.push_back(bot);}}
  const auto &own=r.get(u"own"),&a=own.get(u"iceBeacon");if(mode==23&&a.type==J::Object){int end=wrapi(int(num(a.get(u"tx")))+int(num(a.get(u"lead"))),n),row=int(num(a.get(u"row")));s.dig(end,row-1);s.dig(end,row);}
  auto before=s.live.planet.world.tiles;auto input=web::stringify(r);auto snapshot=s.snapshot(star);
  auto q=beacon::placeBeacon(snapshot,own,r.get(u"loading"),r.get(u"known").boolean);same(bj(q),r.get(u"result"));
  ck(before==s.live.planet.world.tiles,"placement never edits terrain");ck(input==web::stringify(r),"record immutable");
  positive+=bool(q);knownPositive+=q&&r.get(u"known").boolean;syntheticCrowd+=mode==18&&bool(q);sparseCrowd+=mode==30&&bool(q);wetCrowd+=mode==31&&bool(q);
  weather::Field w;w.active=false;w.t=7;w.next=50;w.intensity=.4;
  auto rec=beacon::beaconRecord(snapshot,q,w);same(rec,r.get(u"record"));
  if(q){auto stored=object();put(stored,"iceBeacon",rec);same(bj(beacon::placeBeacon(snapshot,stored,{},true)),bj(q));++records;}
  else ck(rec.type==J::Null,"absent record null");
 });
 int geometry=rows("geometry",[&](const J&r){auto s=scene(r);auto q=parseQ(r.get(u"q"));auto star=text(r.get(u"starId"));auto snap=s.snapshot(star);const auto &w=s.live.planet.world;
  for(auto &p:r.get(u"reserves").values){q->stage=text(p.get(u"stage"));same(json(beacon::beaconReserve(w,q,num(p.get(u"x")),num(p.get(u"padding")))),p.get(u"result"));++geometryQueries;}
  for(auto &p:r.get(u"feet").values){q->stage=text(p.get(u"stage"));same(json(beacon::beaconFoot(snap,q,int(num(p.get(u"tx"))),int(num(p.get(u"ty"))))),p.get(u"result"));++geometryQueries;}
  for(auto &p:r.get(u"near").values){q->stage=text(p.get(u"stage"));int gate=int(num(p.get(u"gate")));beacon::Access e{num(p.get(u"x")),num(p.get(u"y")),gate!=1,gate==2,gate==3};same(opt(beacon::beaconNear(w,q,e)),p.get(u"result"));++geometryQueries;}
  q->stage="field";ck(!beacon::uncovered(w,q),"sensor naturally buried");
  ck(!beacon::beaconReserve(w,{},q->x)&&!beacon::beaconFoot(snap,{},q->tx,q->row)&&!beacon::uncovered(w,{}),"absent geometry");
 });
 int actions=rows("actions",[&](const J&r){auto s=scene(r);auto q=parseQ(r.get(u"q"));auto &w=s.live.planet.world;
  for(auto &p:r.get(u"steps").values){int dig=int(num(p.get(u"dig")));if(dig>=1)s.dig(q->end,q->row-1);if(dig>=2)s.dig(q->end,q->row);beacon::Access e=text(p.get(u"where"))=="mast"?beacon::Access{q->x,q->y}:beacon::Access{q->ex,q->row*TILE};
   same(opt(beacon::beaconNear(w,q,e)),p.get(u"near"));auto event=beacon::useBeacon(w,q,e,text(p.get(u"at")));same(json(bool(event)),p.get(u"ok"));same(json(q->stage),p.get(u"stage"));same(json(beacon::uncovered(w,q)),p.get(u"uncovered"));
   const auto &fx=p.get(u"effects");ck(fx.values.size()==(event?2u:0u),"effect count");if(event){same(json(event->toast),fx.values[0].get(u"toast"));same(json(event->tone),fx.values[1].get(u"hz"));same(json(event->color),fx.values[0].get(u"color"));same(json(event->toastSeconds),fx.values[0].get(u"seconds"));same(json(event->wave),fx.values[1].get(u"wave"));same(json(event->channel),fx.values[1].get(u"channel"));same(json(event->toneSeconds),fx.values[1].get(u"seconds"));same(json(event->gain),fx.values[1].get(u"gain"));}++actionSteps;
  }
  for(auto &p:r.get(u"bearings").values){same(opt(beacon::logBearing(w,q,s.ruins,text(p.get(u"site")),text(p.get(u"room")))),p.get(u"result"));bearings+=p.get(u"result").type==J::String;}
  ck(!beacon::logBearing(w,q,s.ruins,"missing","lab"),"wrong lab absent");
 });
 int weatherCases=rows("weather",[&](const J&r){std::optional<beacon::Beacon>q=beacon::Beacon{};q->stage=text(r.get(u"stage"));q->said=true;weather::Field w;w.active=false;w.t=1;w.next=25;w.intensity=.1;w.kind=weather::Rain;
  beacon::resumeBeaconSky(q,w,r.get(u"rec"));same(sky(w),r.get(u"resumed").get(u"weather"));same(json(q->said),r.get(u"resumed").get(u"said"));
  for(auto &p:r.get(u"sequence").values){w.active=p.get(u"wet").boolean;w.kind=p.get(u"type").is("nieve")?weather::Snow:weather::Rain;w.t=num(p.get(u"at"));w.next=num(p.get(u"next"));same(json(beacon::snowNotice(q,w,p.get(u"visible").boolean,num(p.get(u"blend")))),p.get(u"result"));same(json(q->said),p.get(u"said"));++weatherSteps;}
 });
 where="domain/boundary guards";
 ck(cached.has_value(),"nonempty scenes");auto s=*cached;
 auto unknown=s.body;unknown.body.kind="estacion";ck(!beacon::beaconWorld(unknown),"station rejected");unknown=s.body;unknown.body.type="garden";ck(!beacon::beaconWorld(unknown),"garden rejected");unknown=s.body;unknown.baseWidth=unknown.body.width;ck(!beacon::beaconWorld(unknown),"unexpanded rejected");
 // Explicit helper fixtures: nearest-lab tie and seam reservations, no new natural worlds.
 auto profile=s.crust;auto snap=s.snapshot("G00");auto q=beacon::fit(snap,0,5,"online");
 vestiges::Site left,right;left.kind=right.kind="lab";left.id="L";right.id="R";left.tx=9;right.tx=3;left.doorX=q.x-48;right.doorX=q.x+48;s.ruins={left,right};
 q=beacon::fit(s.snapshot("G00"),0,5,"online");ck(q.lab==std::optional<std::string>{"R"},"equal lab distance uses lowest tx");
 std::optional<beacon::Beacon> beacon=q;const auto &w=s.live.planet.world;double edge=q.x+q.lead*TILE+TILE;
 ck(beacon::beaconReserve(w,beacon,edge)&&!beacon::beaconReserve(w,beacon,edge+.001),"reservation inclusive endpoint");ck(beacon::beaconReserve(w,beacon,q.x+w.width()),"wrap seam");
 weather::Field frozen;frozen.active=true;frozen.t=20;frozen.next=40;frozen.intensity=.7;
 for(double invalid:{std::numeric_limits<double>::quiet_NaN(),std::numeric_limits<double>::infinity()}){
  auto good=beacon::beaconRecord(s.snapshot("G00"),beacon,frozen);for(const char*field:{"at","next","light"}){auto bad=good;auto sky=bad.get(u"sky");put(sky,field,json(invalid));put(bad,"sky",sky);auto before=sky;auto test=frozen;beacon::resumeBeaconSky(beacon,test,bad);ck(test.t==frozen.t&&test.next==frozen.next&&test.intensity==frozen.intensity&&test.active==frozen.active,"nonfinite sky rejected atomically");(void)before;}
 }
 s.crust.pop_back();bool reject=false;try{beacon::placeBeacon(s.snapshot("G00"));}catch(const std::exception&){reject=true;}ck(reject,"missing original crust rejected");
 std::optional<beacon::Beacon> absent;s.crust=profile;s.crust[0]+=.5;reject=false;try{beacon::placeBeacon(s.snapshot("G00"));}catch(const std::exception&){reject=true;}ck(reject,"fractional crust rejected");
 ck(!beacon::snowNotice(absent,weather::Field{},true,0),"absent snow latch");
 ck(placements>1000&&positive>0&&knownPositive>0&&syntheticCrowd>0&&sparseCrowd>0&&wetCrowd==0&&geometry>0&&actions>0&&weatherCases==16,"full coverage positive branches");
 std::cout<<"BEACON52_PASS placements="<<placements<<" positive="<<positive<<" knownPositive="<<knownPositive<<" syntheticCrowd="<<syntheticCrowd<<" sparseCrowd="<<sparseCrowd<<" wetCrowd="<<wetCrowd<<" bearings="<<bearings<<" geometryBodies="<<geometry<<" geometryQueries="<<geometryQueries<<" actionSequences="<<actions<<" actionSteps="<<actionSteps<<" weatherCases="<<weatherCases<<" weatherSteps="<<weatherSteps<<" records="<<records<<" checks="<<checks<<" maxError="<<maxError<<'\n';
 }catch(const std::exception&e){std::cerr<<"BEACON52_FAIL "<<where<<": "<<e.what()<<'\n';return 1;}}
