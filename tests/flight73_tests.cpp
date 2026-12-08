#include "../src/ship_flight.hpp"
#include <zlib.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <set>
using namespace vy;
static long checks=0;static int tc=0,tick=0;static std::string field;
static void ck(bool b,const std::string&s){++checks;if(!b)throw std::runtime_error(s);}
static void near(double a,double b){ck(std::isfinite(a)&&std::isfinite(b)&&std::abs(a-b)<=2e-8*std::max({1.,std::abs(a),std::abs(b)}),"field="+field+" got="+std::to_string(a)+" expected="+std::to_string(b));}
static std::string corpus(){auto f=gzopen("reference/ship-flight-1.6.11/motion.txt.gz","rb");ck(bool(f),"open flight oracle");std::string all;char b[32768];int n;while((n=gzread(f,b,sizeof b))>0)all.append(b,n);ck(n==0&&gzclose(f)==Z_OK,"gzip");return all;}
static World terrain(int kind,int cols){World w;w.seed=12345;w.cols=cols;w.rows=80;w.surface.resize(cols);w.tiles.resize(cols*80);for(int x=0;x<cols;++x){int h=45+(kind==1?(x%32>=16?-1:0):kind==2?(x%32>=16?-8:0):kind==3?(x%32>=16?8:0):kind==4?x/4%6:0);w.surface[x]=h*16;for(int y=h;y<80;++y)w.tiles[y*cols+x]=y==79?9:1;}w.original=w.tiles;return w;}
int main(){try{std::istringstream in(corpus());std::string line;World w;ship::Flight s;ship::Passenger p;ship::Reservations r;double dt=0;long rows=0,orbits=0,emergencies=0;std::set<std::string>phases;
 while(std::getline(in,line)){std::istringstream row(line);if(line.rfind("CASE ",0)==0){std::string tag;int kind,cols,reserve;double x,fuel;row>>tag>>kind>>cols>>x>>dt>>fuel>>reserve;w=terrain(kind,cols);ship::Access access;access.x=wrap(x,w.width());access.y=ship::floor(w,access.x);access.fuel=fuel;s=ship::Flight(access);r={};if(reserve==1)r.habitation=x;if(reserve==2)r.beacon=ship::Beacon{x+300,-20};if(reserve==3)r.ruins={{x+100,false},{x+250,true}};p=ship::Passenger{};p.putOnSurface(w,ship::foot(w,s.x));++tc;tick=0;continue;}
  int command,ret;double ax,ay;row>>command>>ax>>ay>>ret;bool actual=command==1?s.context(w,p):command==2?s.primary():false;ck(actual==bool(ret),"command reply");s.step(w,p,dt,ax,ay,r);++tick;++rows;phases.insert(s.phase);orbits+=s.canNavigate();emergencies+=s.emergency;
  {double expected;row>>expected;field="x";near(s.x,expected);}
  {double expected;row>>expected;field="y";near(s.y,expected);}
  {double expected;row>>expected;field="vx";near(s.vx,expected);}
  {double expected;row>>expected;field="vy";near(s.vy,expected);}
  {double expected;row>>expected;field="elapsed";near(s.elapsed,expected);}
  {double expected;row>>expected;field="clock";near(s.clock,expected);}
  {double expected;row>>expected;field="fuel";near(s.fuel,expected);}
  {double expected;row>>expected;field="gear";near(s.gear,expected);}
  {double expected;row>>expected;field="ramp";near(s.ramp,expected);}
  {double expected;row>>expected;field="hatch";near(s.hatch,expected);}
  {double expected;row>>expected;field="pilot";near(s.pilot,expected);}
  {double expected;row>>expected;field="leftPower";near(s.leftPower,expected);}
  {double expected;row>>expected;field="rightPower";near(s.rightPower,expected);}
  {double expected;row>>expected;field="compression";near(s.compression,expected);}
  {double expected;row>>expected;field="rcs";near(s.rcs,expected);}
  {double expected;row>>expected;field="tilt";near(s.tilt,expected);}
  {double expected;row>>expected;field="targetY";near(s.targetY,expected);}
  {double expected;row>>expected;field="fromH";near(s.fromH,expected);}
  {double expected;row>>expected;field="descT";near(s.descT,expected);}
  {double expected;row>>expected;field="flareH";near(s.flareH,expected);}
  {double expected;row>>expected;field="brakeGear";near(s.brakeGear,expected);}
  {double expected;row>>expected;field="lastDelta";near(s.lastDelta,expected);}
  {double expected;row>>expected;field="stuck";near(s.stuck,expected);}
  {double expected;row>>expected;field="trips";near(s.trips,expected);}
  {double expected;row>>expected;field="altitude";near(s.altitude,expected);}
  {double expected;row>>expected;field="spaceBlend";near(s.spaceBlend,expected);}
  {double expected;row>>expected;field="inOrbit";near(s.inOrbit,expected);}
  {double expected;row>>expected;field="emergency";near(s.emergency,expected);}
  {double expected;row>>expected;field="padDeparture";near(s.padDeparture,expected);}
  {double expected;row>>expected;field="canNavigate";near(s.canNavigate(),expected);}
  {double expected;row>>expected;field="eva.x";near(p.x,expected);}
  {double expected;row>>expected;field="eva.y";near(p.y,expected);}
  {double expected;row>>expected;field="eva.vx";near(p.vx,expected);}
  {double expected;row>>expected;field="eva.vy";near(p.vy,expected);}
  {double expected;row>>expected;field="eva.power";near(p.power,expected);}
  {double expected;row>>expected;field="eva.onGround";near(p.onGround,expected);}
  {double expected;row>>expected;field="eva.evaScale";near(p.evaScale,expected);}
  {double expected;row>>expected;field="eva.fallStartY";near(p.fallStartY,expected);}
  std::string phase,extra;row>>phase;ck(s.phase==phase,"exact phase="+s.phase+" expected="+phase);ck(!row.fail()&&!(row>>extra),"exact oracle columns");
 }
 // Directed numeric boundaries complement the original trace, not an alternate oracle.
 {auto ground=terrain(0,64);ship::Access a;a.x=512;a.y=ship::floor(ground,a.x);a.phase="ready";a.ramp=a.hatch=0;a.pilot=1;a.fuel=7.999;ship::Flight f(a);ck(!f.launch(),"launch strictly requires fuel8");f.fuel=8;ck(f.launch(),"launch at8");f.fuel=0;ship::Passenger e;f.step(ground,e,.01);ck(f.emergency&&f.phase=="touchdown"&&f.engine()==0,"fuel exhaustion during ignition is safe touchdown");
  f=ship::Flight(a);f.phase="flight";f.fuel=50;for(auto sample:std::vector<std::pair<double,bool>>{{1149.999,false},{1150,true},{900,true},{890,true},{889.999,false}}){f.y=ship::floor(ground,f.x)-sample.first;f.altitudeAt(ground);ck(f.inOrbit==sample.second&&f.canNavigate()==sample.second,"original1150/890 orbital hysteresis");}f.y=ship::floor(ground,f.x)-1300;f.altitudeAt(ground);f.emergency=true;ck(!f.canNavigate(),"emergency revokes navigation");f.emergency=false;f.mooredWreck=true;ck(!f.canNavigate(),"moored wreck never grants navigation");
 }
 ck(tc==36&&rows==79200&&orbits>0&&emergencies>0&&phases.size()==14,"all corpus phases orbit/emergency");
 std::cout<<"FLIGHT73_ORIGINAL_PASS cases="<<tc<<" ticks="<<rows<<" phases="<<phases.size()<<" orbitTicks="<<orbits<<" emergencyTicks="<<emergencies<<" checks="<<checks<<" SHIP_1_6_11=1 NO_FX_RENDER_OR_APP=1\n";
}catch(const std::exception&e){std::cerr<<"FLIGHT73_FAIL case="<<tc<<" tick="<<tick<<" "<<e.what()<<'\n';return 1;}}
