// Generated adapted includes keep historical tests unchanged. They only rename
// entrypoints (explicit return0), redirect evidence, and share the App include.
#ifndef VY97_EVIDENCE_PREFIX
#define VY97_EVIDENCE_PREFIX "qa/regression97-"
#endif
#include "../qa/mining97-adapted.cpp"
#include "../qa/thermal97-adapted.cpp"
#define VY97_APP_ALREADY_INCLUDED
#define VY97_COMBINED
#include "surface97_app_tests.cpp"
int main(int argc,char**argv){
 int result=mining97_regression_entry();if(result)return result;
 for(auto test:{water97_regression_entry,frost97_regression_entry,lava97_regression_entry,scorch97_regression_entry,recovery97_regression_entry}){
  const char*names[]={"water","frost","lava","scorch","recovery"};
  static int i=0;auto output=std::filesystem::path(argc>1?argv[1]:"qa/surface97-app")/(std::string(names[i++])+"-fixture.vyn");
  std::string name=output.string();char flag[]="--fixture";char*args[]={argv[0],flag,name.data(),nullptr};
  result=test(3,args);if(result)return result;
 }
 return surface97_app::run(argc,argv);
}
