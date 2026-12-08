#include "../src/journey_autosave.hpp"
#include <iostream>
#include <limits>
using A=vy::expedition::JourneyAutosave;
static int n=0;
static void ck(bool b){++n;if(!b)throw std::runtime_error("91 policy contract");}
int main(){try{
 A a;A::Sample s;s.dt=.25;s.neutral=true;
 for(int i=0;i<140;++i)ck(!a.due(s));
 s.dirty=true;for(int i=0;i<119;++i)ck(!a.due(s));ck(a.due(s)&&a.inhibited());
 for(int i=0;i<140;++i)ck(!a.due(s));
 a.confirmed();s.neutral=false;for(int i=0;i<140;++i)ck(!a.due(s));
 s.neutral=true;ck(!a.due(s)&&a.due(s));
 for(int mask=1;mask<8;++mask){a.confirmed();s.suspendEdge=true;s.blocked=mask&1;s.confirming=mask&2;s.closing=mask&4;ck(!a.due(s));}
 s.blocked=s.confirming=s.closing=false;s.focused=false;s.neutral=false;a.confirmed();ck(a.due(s));
 a.confirmed();s.suspendEdge=false;s.paused=true;s.focused=true;s.neutral=true;for(int i=0;i<140;++i)ck(!a.due(s));s.suspendEdge=true;ck(a.due(s));
 for(double dt:{0.,-1.,2.,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()}){bool rejected=false;s.dt=dt;try{a.due(s);}catch(const std::exception&){rejected=true;}ck(rejected);}
 a.confirmed();s.dt=.25;s.paused=false;s.suspendEdge=false;s.dirty=false;ck(!a.due(s));s.dirty=true;
 for(int i=0;i<119;++i)ck(!a.due(s));s.neutral=false;ck(!a.due(s));s.neutral=true;ck(!a.due(s)&&a.due(s));
 std::cout<<"AUTOSAVE91_POLICY_PASS checks="<<n<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
