#include "../src/yard_reactor.hpp"
#include <iostream>
#include <sstream>
#include <zlib.h>
using namespace vy;using J=catalog::J;
static long checks=0;static double maxError=0;static std::string where;
static void ck(bool b,const std::string&m){++checks;if(!b)throw std::runtime_error(where+": "+m);}
static std::string text(const J&j){ck(j.type==J::String,"string");return web::narrow(j.string);}
static double number(const J&j){ck(j.type==J::Number,"number");return j.number;}
static bool boolean(const J&j){return j.type==J::Bool&&j.boolean;}
static void same(const J&a,const J&b,const std::string&path=""){
 ck(a.type==b.type,path+" type");if(a.type==J::Object){ck(a.keys.size()==b.keys.size(),path+" keys");for(size_t i=0;i<b.keys.size();++i){ck(a.has(b.keys[i]),path+" missing "+web::narrow(b.keys[i]));same(a.get(b.keys[i]),b.values[i],path+"/"+web::narrow(b.keys[i]));}}
 else if(a.type==J::Array){ck(a.values.size()==b.values.size(),path+" array length");for(size_t i=0;i<b.values.size();++i)same(a.values[i],b.values[i],path+"/"+std::to_string(i));}
 else if(a.type==J::String)ck(a.string==b.string,path+" string "+web::narrow(a.string)+" != "+web::narrow(b.string));else if(a.type==J::Number){double error=std::abs(a.number-b.number);maxError=std::max(error,maxError);ck(error<=2e-12*std::max({1.,std::abs(a.number),std::abs(b.number)}),path+" numeric tolerance");}else if(a.type==J::Bool)ck(a.boolean==b.boolean,path+" bool");
}
static J capture(const yard::Visit&v){
 auto j=catalog::object();auto put=[&](J&o,const char*k,J x){catalog::put(o,k,std::move(x));};put(j,"snapshot",v.snapshot());auto e=catalog::object();
 const auto&p=v.eva;
 for(auto [k,n]:std::vector<std::pair<const char*,double>>{{"maxHealth",p.maxHealth},{"maxShield",p.maxShield},{"maxJet",p.maxJet},{"walkFactor",p.walkFactor},{"flightFactor",p.flightFactor},{"x",p.x},{"y",p.y},{"walk",p.walk},{"phase",p.phase},{"health",p.health},{"shield",p.shield},{"jetFuel",p.jetFuel},{"shieldRechargeDelay",p.shieldRechargeDelay},{"facing",double(p.facing)}}){put(e,k,catalog::json(n));}put(j,"eva",e);
 put(j,"doorFlash",catalog::json(v.doorFlash));put(j,"saleTime",catalog::json(v.saleTime));put(j,"millTime",catalog::json(v.millTime));put(j,"roomCount",catalog::json(v.roomCount()));
 J n;if(auto near=v.near()){n=catalog::object();put(n,"to",catalog::json(near->to));put(n,"x",catalog::json(near->x));if(near->arrive){put(n,"id",catalog::json(near->id));put(n,"arrive",catalog::json(*near->arrive));}}put(j,"near",n);
 auto actions=catalog::array();for(auto&a:v.actions()){auto x=catalog::array();x.values={catalog::json(a.key),catalog::json(a.label)};if(!a.to.empty())x.values.push_back(catalog::json(a.to));actions.values.push_back(x);}put(j,"actions",actions);
 auto ship=catalog::object();put(ship,"phase",catalog::json(v.shipPhase()));put(ship,"aboard",catalog::json(v.aboard()));put(ship,"canNavigate",catalog::json(v.canNavigate()));put(ship,"free",catalog::json(v.walk()));put(ship,"x",catalog::json(v.def().shipX));put(ship,"doorFoot",catalog::json(v.doorFoot()));put(ship,"doorFootY",catalog::json(0));put(ship,"fuel",catalog::json(v.fuel));put(ship,"pose",v.pose());put(j,"ship",ship);return j;
}
int main(){try{
 gzFile f=gzopen("reference/yard-visit-1.6.11/vectors.jsonl.gz","rb");ck(f,"oracle exists");char buf[32768];std::string line;std::map<std::string,int>counts;long ticks=0;std::map<std::string,int>stages,panels;
 while(gzgets(f,buf,sizeof buf)){line+=buf;if(line.back()!='\n')continue;auto row=web::Parser{line}.parse();auto op=text(row.get(u"op"));where=op+" "+std::to_string(counts[op]);auto&i=row.get(u"input"),&expected=row.get(u"result");
  yard::Visit v(uint32_t(number(i.get(u"seed"))),i.get(u"crew"),i.get(u"visited"),i.get(u"levels"));
  if(i.has(u"record"))v.restore(i.get(u"record"));
  if(op=="plan")same(catalog::json(v.def()),expected);
  else if(op=="construct"||op=="restore")same(capture(v),expected);
  else if(op=="trace"){
   auto&steps=i.get(u"steps").values;ck(steps.size()==expected.values.size(),"trace size");for(size_t k=0;k<steps.size();++k){auto&a=steps[k].values;auto event=v.step(number(a[0]),number(a[1]),boolean(a[2]),boolean(a[3]));auto&r=expected.values[k];same(event.empty()?J{}:catalog::json(event),r.get(u"event"));where=op+" "+std::to_string(counts[op])+" tick"+std::to_string(k);same(capture(v),r.get(u"state"));++ticks;++stages[v.stage];if(!event.empty())++panels[event];}
  }else throw std::runtime_error("unknown operation");
  ++counts[op];line.clear();
 }
 int err;gzerror(f,&err);ck(line.empty()&&(err==Z_OK||err==Z_STREAM_END),"complete gzip");gzclose(f);
 ck(counts["plan"]==128&&counts["construct"]==512&&counts["restore"]==4096&&counts["trace"]==7712,"complete oracle coverage");for(auto s:{"hold","capture","berth","exit","walk","board","release"})ck(stages[s]>0,std::string("stage ")+s);for(auto s:{"shop","workbench","mineralMill","shipyard","armory"})ck(panels[s]>0,std::string("panel ")+s);
 where="native boundaries and RI-01 ownership";
 yard::Visit v(7);auto before=web::stringify(capture(v));for(auto dt:{0.,-1.,double(NAN),double(INFINITY),3600.1}){bool threw=false;try{v.step(dt,0,true,true);}catch(...){threw=true;}ck(threw&&web::stringify(capture(v))==before,"invalid dt all-or-nothing");}
 bool threw=false;try{v.step(.016,NAN,true,false);}catch(...){threw=true;}ck(threw&&web::stringify(capture(v))==before,"nonfinite move no change");auto alien=v.snapshot();catalog::put(alien,"seed",catalog::json(1));ck(!v.restore(alien)&&web::stringify(capture(v))==before,"foreign snapshot rejected unchanged");
 auto copy=v;copy.step(.016,0,true,false);ck(v.stage=="hold"&&copy.stage=="capture","session copies isolated");copy.step(3600,0,true,true);ck(copy.stage=="berth"&&copy.timer==0,"overshoot completes one stage only, no carry or action reuse");
 for(uint32_t seed=0;seed<64;++seed){reactor::State expedition;expedition.credits=40;expedition.eva.slots[0]={4,30,false};expedition.eva.slots[1]={4,64,true};expedition.cargo.add(4,64);auto stock=expedition.eva;yard::ReactorVisit s(seed,expedition);ck(s.buy()=="coreAtLab"&&s.state().eva==stock&&s.state().credits==40,"no fabricated service at hold");
  s.step(.016,0,true,false);ck(s.visit().stage=="capture","capture starts");s.step(3.4,0,false,false);s.step(.016,0,true,true);ck(s.visit().stage=="exit","B priority over A at berth");s.step(1.55,0,false,false);ck(s.visit().walk(),"disembark walk");
  auto goX=[&](double x){for(int k=0;k<1000&&std::abs(s.visit().eva.x-x)>.000001;++k){double d=x-s.visit().eva.x;s.step(std::min(.05,std::abs(d)/(100*s.visit().eva.walkFactor)),d<0?-1:1,false,false);}ck(std::abs(s.visit().eva.x-x)<.000001,"reach actual coordinate");};
  auto&dock=s.visit().def().node("D0");auto door=std::find_if(dock.doors.begin(),dock.doors.end(),[](auto&d){return d.to=="M-01";});ck(door!=dock.doors.end(),"real lab door");goX(door->x);s.step(.016,0,false,true);ck(s.visit().node=="M-01"&&!s.visit().aboard(),"actual door traversal");ck(s.buy()=="coreAtLab","room alone not service");s.step(.3,0,false,false);goX(224);ck(s.visit().near()&&s.visit().near()->to=="coreCradle","actual fixture within30");ck(s.buy()=="coreAtLab","near alone does not fabricate modal");ck(s.step(.016,0,false,true)=="shipyard"&&s.modal()=="shipyard","explicit service use opens matching panel");auto paused=web::stringify(capture(s.visit()));s.step(1,1,true,true);ck(web::stringify(capture(s.visit()))==paused,"service panel freezes deck/timers");auto quoted=s.quote();ck(quoted.why.empty()&&quoted.stock&&s.state().eva==stock,"quote pure");ck(s.buy().empty()&&s.state().credits==20&&s.state().eva.count(1)==1&&s.state().eva.count(4)==64&&s.state().cargo.count(4)==64&&!s.state().core.installed,"actual mechanical yard delivers owned piece, no free core/ore/cargo spending");ck(s.state().eva.slots[1].favorite,"favorite preserved");auto after=s.state().eva;ck(s.buy()=="coreOwned"&&s.state().eva==after&&s.state().credits==20,"duplicate purchase blocked");s.close();ck(s.buy()=="coreAtLab","closed modal revokes service");
  goX(42);s.step(.016,0,false,true);s.step(.3,0,false,false);ck(s.visit().node=="D0","back through door");goX(s.visit().doorFoot());s.step(.016,0,false,true);s.step(1.55,0,false,false);ck(s.visit().stage=="berth","board settles");s.step(.016,0,true,false);s.step(2.8,0,false,false);ck(s.visit().stage=="hold"&&s.visit().canNavigate(),"release and re-navigation facade");ck(s.state().eva==after&&s.state().credits==20&&!s.state().core.installed,"departure preserves purchased piece and credits");ck(expedition.eva==stock&&expedition.credits==40,"input expedition is owned copy");
 }
 long total=0;for(auto&[k,n]:counts){(void)k;total+=n;}
 std::cout<<"YARD68_CPU_PASS oracleRows="<<total<<" traceTicks="<<ticks<<" purchaseTours=64 checks="<<checks<<" maxAbsError="<<maxError<<" ORIGINAL_1_6_11=1 ORDINARY_YARD_ONLY=1 NO_APP_SAVE_ACTIVATION=1\n";
}catch(const std::exception&e){std::cerr<<"YARD68_CPU_FAIL "<<e.what()<<'\n';return 1;}}
