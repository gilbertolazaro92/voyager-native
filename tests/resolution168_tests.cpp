// Run the historical settings/mixer/UI assertions unchanged, then new policy checks.
#define main settings168_legacy_entry
#include "settings_tests.cpp"
#undef main
int main(){try{
 check(settings168_legacy_entry()==0,"Historical settings assertions remain intact");
 auto path=std::filesystem::path("qa/resolution168-settings.txt");
 check(internalResolutions.size()==4,"Exactly four supported choices");
 check(defaultResolution==0,"Default is minimum");
 const int widths[]={480,640,800,960},heights[]={272,360,450,540};
 for(int i=0;i<4;++i){auto r=internalResolutions[i];check(r.w==widths[i]&&r.h==heights[i],"Exact selectable sizes");check(r.w>=480&&r.h>=272,"No undersized choices");}
 for(int old=0;old<=6;++old){atomicWrite(path,"internalResolution "+std::to_string(old)+"\nquality 5\nfps 60\nzoom 137\nwind 17\n");auto c=loadConfig(path);check(c.resolution==std::max(0,old-3),"Legacy IDs migrate without changing high presets");check(c.quality==5&&c.fps==60&&c.zoom==137&&c.levels[1]==17,"Migration preserves independent preferences");saveConfig(c,path);auto d=loadConfig(path);check(d.resolution==c.resolution&&d.levels==c.levels,"Migrated preferences stable after save");std::ifstream f(path);std::string line,text;while(std::getline(f,line))text+=line+'\n';check(text.find("internalResolution "+std::to_string(std::max(3,old))+"\n")!=std::string::npos,"Serialized legacy identity stable");}
 for(int index:{-100,0,1,2,3,4,100}){Config c;c.resolution=index;saveConfig(c,path);check(loadConfig(path).resolution==clamp(index,0,3),"Out-of-range memory preferences serialize safely");}
 for(auto text:{"internalResolution 6\ninternalResolution -1\n", "internalResolution 6\ninternalResolution 7\n", "internalResolution 6\ninternalResolution NaN\n"}){atomicWrite(path,text);check(loadConfig(path).resolution==3,"Malformed later line preserves last valid choice");}
 std::filesystem::remove(path);
 std::cout<<"RESOLUTION168_CASES_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;
 }catch(const std::exception&e){std::cerr<<"RESOLUTION168_FAIL "<<e.what()<<'\n';return 1;}}
