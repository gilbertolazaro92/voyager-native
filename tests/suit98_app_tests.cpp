//098 Reuse real-App consumer suites without modifying historical test sources.
#ifndef VY97_EVIDENCE_PREFIX
#define VY97_EVIDENCE_PREFIX "qa/regression98-"
#endif
#include "../qa/mining98-adapted.cpp"
#include "../qa/thermal98-adapted.cpp"
#define VY97_APP_ALREADY_INCLUDED
#define VY97_COMBINED
#include "surface97_app_tests.cpp"
int main(int argc,char**argv){
 int result=mining98_regression_entry();if(result)return result;int i=0;
 for(auto test:{water98_regression_entry,frost98_regression_entry,lava98_regression_entry,scorch98_regression_entry,recovery98_regression_entry}){
  const char*names[]={"water","frost","lava","scorch","recovery"};auto output=std::filesystem::path(argc>1?argv[1]:"qa/surface98-app")/(std::string(names[i++])+"-fixture.vyn");std::string name=output.string();char flag[]="--fixture";char*args[]={argv[0],flag,name.data(),nullptr};result=test(3,args);if(result)return result;
 }
 return surface97_app::run(argc,argv);
}
