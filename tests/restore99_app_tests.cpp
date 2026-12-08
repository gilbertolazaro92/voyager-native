#ifndef VY97_EVIDENCE_PREFIX
#define VY97_EVIDENCE_PREFIX "qa/regression99-"
#endif
#include "../qa/mining99-adapted.cpp"
#include "ecology_fixture.hpp"
#include "cultivation_fixture.hpp"
#include "../qa/thermal99-adapted.cpp"
#define VY97_APP_ALREADY_INCLUDED
#define VY97_COMBINED
#include "surface97_app_tests.cpp"
int main(int argc,char**argv){
 for(auto test:{mining99_regression_entry,ecology99_regression_entry,cultivation99_regression_entry}){int result=test();if(result)return result;}
 int i=0;for(auto test:{water99_regression_entry,frost99_regression_entry,lava99_regression_entry,scorch99_regression_entry,recovery99_regression_entry}){
  const char*names[]={"water","frost","lava","scorch","recovery"};auto output=std::filesystem::path(argc>1?argv[1]:"qa/surface99-app")/(std::string(names[i++])+"-fixture.vyn");std::string name=output.string();char flag[]="--fixture";char*args[]={argv[0],flag,name.data(),nullptr};int result=test(3,args);if(result)return result;
 }
 return surface97_app::run(argc,argv);
}
