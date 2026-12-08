#include "../qa/return106-support.cpp"
static bool near106(double a,double b){return std::abs(a-b)<=1e-9*std::max({1.,std::abs(a),std::abs(b)});}
static std::string envelope106(const char*h,const catalog::J&j){auto b=web::stringify(j);return std::string(h)+"\n"+std::to_string(b.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(b.data()),uInt(b.size())))+"\n"+b;}
static catalog::J payload106(const std::string&s){auto p=s.find('\n');p=s.find('\n',p+1);p=s.find('\n',p+1);return web::Parser{s.substr(p+1)}.parse();}
static void sync106(const J88&j){const auto&r=j.returning();auto s=r.surface();const auto&v=r.resources().state();auto&t=*r.resources().tool();
 ck(s.shield().value==v.shield&&s.shield().delay==v.shieldRechargeDelay,"106 receipt and live projection share current shield/delay");
 ck(s.tool().heat==t.heat()&&s.tool().lock==t.lock()&&s.tool().delay==t.delay()&&s.tool().waitRelease==t.waitRelease()&&s.tool().flash==t.flash(),"106 live tool and receipt identical, no snapshot normalization");
 ck(s.passenger().x==r.trajectory().passenger().x&&s.passenger().t==r.trajectory().passenger().t&&s.access().clock==r.trajectory().ship().clock&&s.access().phase==r.trajectory().ship().phase,"106 physical frame and projection publish together");
 ck(s.evaStock().slots==v.eva.slots&&s.holdStock().slots==v.cargo.slots&&s.vital().health==v.health&&s.passenger().fuel==v.jetFuel,"106 maintenance does not create/move stock or heal/refill jet");}
// Codec compatibility fixture, NOT a claim these damaged/hot values were earned
// in disabled JourneyEVA. Identity/equipment originate from actual service chain.
static std::string fixture106(const catalog::J&base,int level,double delay,double heat,double lock){
 auto j=base;auto station=payload106(web::narrow(j.get(u"state").string));auto session=payload106(web::narrow(station.get(u"session").string));
 for(auto key:{"live","origin"}){auto f=session.get(web::u16(key)),state=f.get(u"state"),v=state.get(u"vitals"),tool=f.get(u"tool");
  catalog::put(v,"shield",catalog::json(100+20*level-37));catalog::put(v,"shieldRechargeDelay",catalog::json(delay));catalog::put(v,"health",catalog::json(83));catalog::put(v,"jetFuel",catalog::json(77));catalog::put(state,"vitals",v);
  catalog::put(tool,"mode",catalog::json("fuego"));catalog::put(tool,"heat",catalog::json(std::min(heat,tool.get(u"cap").number)));catalog::put(tool,"lock",catalog::json(lock));catalog::put(tool,"delay",catalog::json(.18));catalog::put(f,"state",state);catalog::put(f,"tool",tool);catalog::put(session,key,f);
 }
 auto ys=envelope106("VY-YARD-SESSION-1",session);ck(bool(yard::SessionArchive::decode(ys)),"106 accepted Session1 broader bounds");catalog::put(station,"session",catalog::json(ys));auto st=envelope106("VY-STATION-EXPEDITION-1",station);ck(bool(expedition::StationArchive::decode(st)),"106 accepted complete station record");catalog::put(j,"state",catalog::json(st));auto owner=Ar88::decode(envelope106("VY-JOURNEY-1",j));ck(owner->beginReturn(),"106 actual current held departure becomes return");return Ar88::encode(*owner);
}
static catalog::J base106(bool paid){auto j=paid?paidSuit98():purchase89();Adapter88 a{*j};release(a);ck(j->acceptDeparture(),"106 real station physical departure");return Ar88::payload(*j);}
static void failures106(const std::string&raw){
 auto dry=Ar88::decode(raw);alloc103::count=0;alloc103::track=true;dry->stepFlight(.025);alloc103::track=false;auto total=alloc103::count;ck(total>3,"106 actual service transaction allocates before commit");
 std::set<long>points{0,1,2,total-1,total-2,total-3};for(int i=1;i<8;++i)points.insert(total*i/8);
 for(long n:points){if(n<0||n>=total)continue;auto j=Ar88::decode(raw);auto before=Ar88::encode(*j),env=environment103(*j);auto s=j->returning().surface();const auto*tiles=s.world().tiles.data();alloc103::count=0;alloc103::fail=n;alloc103::track=true;bool failed=false;
  try{j->stepFlight(.025);}catch(const std::bad_alloc&){failed=true;}alloc103::track=false;alloc103::fail=-1;ck(failed,"106 sampled real throwing allocation hit");ck(Ar88::encode(*j)==before&&environment103(*j)==env&&j->returning().surface().world().tiles.data()==tiles,"106 OOM before final publication preserves physics, receipt, origin, stock and environment");sync106(*j);
 }
}
#ifndef VY106_NO_MAIN
int main(int argc,char**argv){try{
 bool full=argc>1&&std::string(argv[1])=="--full";bool only=argc>1&&std::string(argv[1])=="--service-only";char name[]="consumer106",small[]="--small";char*args[]={name,small};if(!only)ck(return96_regression103(full?1:2,args)==0,"106 immediate096 reactor/cargo/current owner regression");
 if(full){cpu88();cpu89();}
 auto bases=std::array<catalog::J,2>{base106(false),base106(true)};
 gzFile file=gzopen("reference/return-service-106/vectors.txt.gz","rb");ck(file,"106 independent original corpus exists");char buffer[2048];int cases=0,ticks=0;std::string hot;
 while(gzgets(file,buffer,sizeof(buffer))){std::istringstream h(buffer);std::string tag;int level,count;double delay,heat,lock,dt;h>>tag>>level>>delay>>heat>>lock>>count>>dt;ck(tag=="CASE"&&bool(h),"106 original case header");std::cout<<"CASE106 "<<cases<<" level="<<level<<" delay="<<delay<<" heat="<<heat<<" lock="<<lock<<std::endl;auto raw=fixture106(bases.at(level),level,delay,heat,lock);auto j=Ar88::decode(raw);
  auto initial=Ar88::encode(*j);j->stepFlight(1);ck(Ar88::encode(*j)!=initial&&j->returning().resources().state().shieldRechargeDelay==delay,"106 departure transit advances passage only, no suit catch-up");j->stepFlight(1);
  auto env=environment103(*j);auto before=j->returning().surface();auto*tiles=before.world().tiles.data();auto*flora=&before.vegetation();auto bags=j->evaStock().slots,hold=j->holdStock().slots;
  if(cases==0)hot=Ar88::encode(*j);
  for(int n=0;n<count;++n){ck(gzgets(file,buffer,sizeof(buffer)),"106 original tick row exists");std::istringstream line(buffer);double shield,shDelay,uHeat,uLock,uDelay,wait,flash;line>>tag>>shield>>shDelay>>uHeat>>uLock>>uDelay>>wait>>flash;ck(tag=="T"&&bool(line),"106 original tick parses");j->stepFlight(dt);const auto&r=j->returning().resources();const auto&v=r.state();const auto&t=*r.tool();
   ck(t.fire()&&t.cap()==j->capabilities().shots()&&near106(v.shield,shield)&&near106(v.shieldRechargeDelay,shDelay)&&near106(t.heat(),uHeat)&&near106(t.lock(),uLock)&&near106(t.delay(),uDelay)&&double(t.waitRelease())==wait&&t.flash()==flash,"106 current returned owner agrees original Player.service+ScrewUnit every tick");
   sync106(*j);++ticks;
   if(n==0||n==149||n==count-1){auto saved=Ar88::encode(*j);auto re=Ar88::decode(saved);ck(Ar88::encode(*re)==saved,"106 evolved current suit survives exact Journey2 reload without old resources returning");j.swap(re);tiles=j->returning().surface().world().tiles.data();flora=&j->returning().surface().vegetation();}
   else ck(j->returning().surface().world().tiles.data()==tiles&&&j->returning().surface().vegetation()==flora,"106 no environmental backing copies per physics/service tick");
  }
  ck(j->evaStock().slots==bags&&j->holdStock().slots==hold&&j->returning().resources().state().health==83&&j->returning().resources().state().jetFuel==77&&environment103(*j)==env,"106 complete original environment and non-serviced resources conserved");++cases;
 }
 gzclose(file);ck(cases==24&&ticks==7200,"106 all original cases/ticks consumed");failures106(hot);
 auto j=Ar88::decode(hot);for(double dt:{0.,-1.,1.001,std::numeric_limits<double>::quiet_NaN()}){auto b=Ar88::encode(*j);bad([&]{j->stepFlight(dt);});ck(Ar88::encode(*j)==b,"106 invalid dt no partial physics or service");}
 // Actually land; open the existing card with a partially depleted current suit.
 auto modal=Ar88::decode(fixture106(bases[1],1,99,7.5,1.25));land93(*modal);auto v=modal->returning().resources().state();ck(modal->systems(true),"106 real landed systems modal");auto b=Ar88::encode(*modal);modal->stepFlight(.5,1,-1);ck(Ar88::encode(*modal)==b,"106 modal suspends service and physics without deferred catchup");modal->systems(false);modal->stepFlight(.1);ck(near106(modal->returning().resources().state().shieldRechargeDelay,v.shieldRechargeDelay-.1),"106 closing modal resumes only actual current dt");
 auto root=fs::absolute(fs::path("qa/service106-io-"+std::to_string(getpid())));fs::create_directory(root);put88(root/"journey.vyjourney",hot);auto c=C88::resume(root.string());arm88(*c);auto oldDisk=disk88(root/"journey.vyjourney");c->frame({c->view().generation,.025});auto live=Ar88::encode(c->journey());ck(live!=oldDisk&&c->view().dirty,"106 real controller frame dirties evolved physics and current service together");
 for(auto f:{C88::Fault::BeforeTemp,C88::Fault::MidWrite,C88::Fault::BeforeRename}){bad([&]{c->checkpoint(f);});ck(disk88(root/"journey.vyjourney")==oldDisk&&Ar88::encode(c->journey())==live,"106 failed IO keeps old complete disk/new complete live suit");}
 ck(c->checkpoint().durable,"106 retry durable current suit");auto resumed=C88::resume(root.string());ck(Ar88::encode(resumed->journey())==live,"106 actual repository resume exact updated suit and physics");auto damaged=live;damaged.back()='!';bad([&]{Ar88::replace(j,damaged);});fs::remove_all(root);
 std::cout<<"RETURN_SERVICE106_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" ORIGINAL_CASES="<<cases<<" ORIGINAL_TICKS="<<ticks<<" JOINT_PHYSICS_SUIT=1 NO_EVA_OR_FORMAT_CHANGE=1\n";return 0;
}catch(const std::exception&e){alloc103::track=false;std::cerr<<"RETURN_SERVICE106_FAIL "<<e.what()<<'\n';return 1;}}

#endif
