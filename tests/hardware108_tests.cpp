#include "../src/hardware_metrics.hpp"
#include <iostream>
#include <vector>
using namespace vy::hardware;
int checks108=0;
static void check108(bool b){++checks108;if(!b)throw std::runtime_error("hardware108 check "+std::to_string(checks108));}
template<class F>static void reject108(F f){bool hit=false;try{f();}catch(const std::exception&){hit=true;}check108(hit);}
int main(){try{
 for(const auto&s:{"0.1","1","1.25","120","001.5",".5","1."})check108(duration(s)>=.1);
 for(const auto&s:{"","0","0.099","120.1","121","nan","inf","1x","-1","+1"," 1","1 ","1,2","1..2","1e1",".","000000001"})reject108([&]{duration(s);});
 check108(quote("x\n\t\"\\\1") == "\"x\\u000a\\u0009\\\"\\\\\\u0001\"");
 Distribution d;check108(d.count==0&&d.percentile(.95)==0);d.add(0);check108(d.count==1&&d.sum==0&&d.maximum==0);
 for(int n=1;n<=10000;n++)d.add(n/100000.);
 check108(d.count==10001&&d.maximum==100);check108(d.percentile(.95)>=95&&d.percentile(.95)<95*1.125+.001);
 auto before=d.json();for(double v:{-1.,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN(),86401.})reject108([&]{d.add(v);});check108(d.json()==before);
 d.add(86400);check108(d.buckets.back()==1);Distribution over;over.add(86400);check108(over.json().find("\"p95_upper_ms\":null")!=std::string::npos);
 Metrics m;m.sample(0,.5,.1,.1,.1);check108(m.totalFrames==1&&m.frame.count==0);
 m.sample(.5,1.01,.1,.1,.1);check108(m.frame.count==0);m.sample(1.01,1.03,.003,.005,.004);check108(m.frame.count==1&&std::abs(m.frame.sum-20)<1e-10);
 check108(m.json(true).find("\"measured_fps\":null")!=std::string::npos);check108(m.json(false).find("\"measured_fps\":50")!=std::string::npos);
 auto original=m.json(false);
 reject108([&]{m.sample(1.02,1.04,0,0,0);});reject108([&]{m.sample(1.04,1.03,0,0,0);});reject108([&]{m.sample(1.03,1.04,.05,0,0);});reject108([&]{m.sample(1.03,1.04,-1,0,0);});check108(m.json(false)==original);
 // Long-running constant-storage accumulation, no sample-vector growth.
 Metrics longRun;double t=0;for(int n=0;n<200000;n++){longRun.sample(t,t+.02,.001,.002,.003);t=longRun.wall;}
 check108(longRun.totalFrames==200000&&longRun.frame.count>199900&&sizeof(Metrics)<5000);
 std::cout<<"HARDWARE108_CPU_PASS checks="<<checks108<<" pointerBits="<<sizeof(void*)*8<<" FIXED_STORAGE="<<sizeof(Metrics)<<"\n";
 std::cout<<"JSON_SAMPLE "<<longRun.json(false)<<"\n";return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
