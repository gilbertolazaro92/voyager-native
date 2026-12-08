#define main surface97_base_entry
#include "surface97_tests.cpp"
#undef main
#include <fstream>
#include <zlib.h>
namespace suit98 {
static long rows=0,motions=0,profiles=0,weapons=0,services=0,rescues=0;
static void near(double a,double b,const char*why){ck(std::isfinite(a)&&std::isfinite(b)&&std::abs(a-b)<=2e-7*std::max({1.,std::abs(a),std::abs(b)}),why);}
static std::string unzip(){gzFile f=gzopen("reference/suit-098/vectors.txt.gz","rb");ck(bool(f),"98 independent original corpus exists");std::string out;char buf[32768];int n;while((n=gzread(f,buf,sizeof buf))>0)out.append(buf,n);ck(n==0&&gzclose(f)==Z_OK,"98 full original gzip read");return out;}
static std::vector<double>values(const Player&p){return {p.x,p.y,p.vx,p.vy,p.fuel,p.phase,p.t,p.prep,p.buffer,p.power,p.walk,p.air,p.fly,p.crouch,p.land,p.impact,double(p.facing),double(p.jetLatch),double(p.onGround),p.stroke,double(p.swimCarry),double(p.swimGuard)};}
static void compare(std::istream&in,const Player&p){for(double v:values(p)){double expected;in>>expected;near(v,expected,"98 original upgraded stride state");}}
static suit::Capabilities profile(int walk,int flight,int tank,int health=0,int shield=0,int charger=0){return suit::Capabilities::fromLevels({health,shield,walk,flight,tank,charger});}
static void configure(Fixture97&f,int width,int scenario,const suit::Capabilities&caps){
 f.w.cols=width;f.w.rows=64;f.w.tiles.assign(width*64,0);f.w.surface.assign(width,704);
 for(int y=44;y<64;y++)for(int x=0;x<width;x++)f.w.tiles[y*width+x]=y==63?9:1;f.w.original=f.w.tiles;f.crust=f.w.surface;f.water=water::Flow(f.w);f.lava=water::Flow(f.w);f.lava.lava=true;
 if(scenario==2)for(int y=40;y<44;y++)for(int x=0;x<width/2;x++)f.water.put(y*width+x,16);
 f.player={};f.player.putOnSurface(f.w,scenario==2?width*8-15:width*16-8);f.player.fuel=caps.maxJet()-(scenario==0?17:0);
 if(scenario==1){f.player.y=640;f.player.onGround=false;}f.player.fallStartY=f.player.y;
}
static void oracle(){
 auto text=unzip();std::istringstream in(text);char tag;Fixture97 f;suit::Capabilities caps;combat::Unit unit;combat::Shield shield;recovery::Vital vital;int rank=-1;
 while(in>>tag){++rows;
  if(tag=='S'){int n;in>>n;std::array<int,6>a{};for(auto&k:a){k=n%4;n/=4;}auto c=suit::Capabilities::fromLevels(a);for(double v:{double(c.maxHealth()),double(c.maxShield()),double(c.maxJet()),c.walkFactor(),c.flightFactor(),double(c.shots())}){double expected;in>>expected;near(v,expected,"98 all4096 original profile combinations");}++profiles;}
  else if(tag=='C'){int walk,flight,tank,width,scenario,count;in>>walk>>flight>>tank>>width>>scenario>>count;ck(count==100,"98 full stride case");caps=profile(walk,flight,tank);configure(f,width,scenario,caps);compare(in,f.player);}
  else if(tag=='M'){double dt,drive,thrust,speed,axis;int jump;in>>dt>>drive>>jump>>thrust>>speed>>axis;auto m=water::sampleLiquids(f.w,f.water,f.lava,f.player);for(double v:{m.fill,m.depth,m.water,m.lava,double(m.hot),double(m.deep)}){double expected;in>>expected;near(v,expected,"98 original medium independent sampling");}
   f.player.step(f.w,dt,drive,jump,thrust,speed<0?std::optional<double>{}:speed,m,axis,f.player.fallStartY,{},caps);if(f.player.events.fallReset)f.player.fallStartY=f.player.events.fallY;if(f.player.onGround)f.player.fallStartY=f.player.y;compare(in,f.player);++motions;
  }
  else if(tag=='W'){in>>rank;caps=profile(0,0,0,0,0,rank);unit={};unit.fire=true;unit.waitRelease=false;}
  else if(tag=='U'){double dt;int held,event,fired;in>>dt>>held>>event>>fired;if(event==1)unit.interrupt();if(event==2)unit.waitRelease=false;ck(unit.step(dt,held,caps)==bool(fired),"98 original charger firing decision");for(double v:{unit.heat,unit.lock,unit.delay,unit.flash,unit.appearance(caps),double(unit.bars(caps))}){double expected;in>>expected;near(v,expected,"98 original charger heat/lock/display");}unit.validate(caps);++weapons;}
  else if(tag=='V'){int r,i;double dt,hit;in>>r>>i>>dt>>hit;if(i==0){caps=profile(0,0,r,r,r);vital={};vital.enabled=true;vital.health=caps.maxHealth()-7;shield={};shield.value=caps.maxShield()-20;}shield.service(dt,caps);if(hit)shield.hit(vital,hit,false);for(double v:{vital.health,shield.value,shield.delay}){double expected;in>>expected;near(v,expected,"98 original extended shield service/hit");}vital.validate(caps);shield.validate(caps);++services;}
  else if(tag=='R'){int r,i,phase;double time;in>>r>>i>>phase>>time;if(i==0){caps=profile(0,0,r,r,r);f=Fixture97{};f.vital.health=f.player.fuel=f.combat.shield.value=0;f.player.vx=9;f.player.jetLatch=true;f.rescue.phase=1;}auto b=f.body();b.capabilities=caps;if(f.rescue.phase)surface::rescue(b,.1);ck(f.rescue.phase==phase,"98 original recovery phase timing");near(f.rescue.time,time,"98 original recovery remainder");for(double v:{f.vital.health,f.combat.shield.value,f.player.fuel,f.vital.grace,f.player.vx,double(f.player.jetLatch)}){double expected;in>>expected;near(v,expected,"98 original upgraded recovery maxima and reset");}recovery::requirePair(f.rescue,f.vital,&f.bag,caps);++rescues;}
  else ck(false,"98 known original vector tag");ck(bool(in),"98 complete original vector row");
 }
 ck(profiles==4096&&motions==51200&&weapons==1000&&services==320&&rescues==92,"98 exact independent corpus counts");
}
static void limits(){
 Fixture97 f;auto before=f.state();for(int n:{-1,4,INT_MIN,INT_MAX})for(int branch=0;branch<6;branch++){std::array<int,6>r{};r[branch]=n;bool denied=false;try{(void)suit::Capabilities::fromLevels(r);}catch(...){denied=true;}ck(denied&&f.state()==before,"98 invalid rank has no owner mutation");}
 for(double dt:{-1.,1.01,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()})denied97(f,[&]{surface::weapon(f.body(),dt,true);});
 auto high=profile(3,3,3,3,3,3);recovery::Vital v;v.enabled=true;v.health=160;v.validate(high);bool refused=false;try{v.validate();}catch(...){refused=true;}ck(refused,"98 legacy base vital validator not widened");combat::Shield shield;shield.value=160;shield.validate(high);refused=false;try{shield.validate();}catch(...){refused=true;}ck(refused,"98 legacy shield validator remains100");
 combat::Unit u;u.heat=14;u.lock=1;u.validate(high);refused=false;try{u.validate();}catch(...){refused=true;}ck(refused,"98 Native tool validator remains8");u.heat=8;u.validate(high);ck(u.heat==8&&u.lock==1,"98 installing charger while locked must not normalize existing heat");u.heat=7;refused=false;try{u.validate(high);}catch(...){refused=true;}ck(refused,"98 locked heat still requires reachable eight-plus even capacity");
 auto body=f.body();body.capabilities=high;f.player.fuel=159;surface::move(body,.1,1,false,0,0);ck(f.player.fuel==160,"98 actual shared move uses current tank limit");f.combat.shield.value=159;surface::service(body,.1);ck(f.combat.shield.value==160,"98 actual shared service uses current shield limit");f.combat.unit.fire=true;f.combat.unit.waitRelease=false;int shots=0;for(int n=0;n<14;++n)shots+=surface::weapon(body,.18,true);ck(shots==14&&f.combat.unit.lock==2&&f.combat.unit.heat==14,"98 actual shared weapon uses14 not historical8");
 // Same explicit assisted boarding speed: no accidental multiplication by walk modules.
 Fixture97 a,b;for(int n=0;n<60;n++){a.player.step(a.w,STEP,1,false,0,23);b.player.step(b.w,STEP,1,false,0,23,{}, {}, {}, {},high);}near(a.player.x,b.player.x,"98 assisted speed not multiplied by suit");
}
}
int main(){try{if(surface97_base_entry())return 1;suit98::oracle();suit98::limits();std::cout<<"SUIT98_CPU_PASS checks="<<checks<<" profiles="<<suit98::profiles<<" motion="<<suit98::motions<<" weapon="<<suit98::weapons<<" service="<<suit98::services<<" rescue="<<suit98::rescues<<" pointerBits="<<sizeof(void*)*8<<" ORIGINAL=1.6.11\n";return 0;}catch(const std::exception&e){std::cerr<<"SUIT98_CPU_FAIL row="<<suit98::rows<<" "<<e.what()<<'\n';return 1;}}
