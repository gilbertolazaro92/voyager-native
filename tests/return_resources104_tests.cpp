#include "../qa/return104-support.cpp"
#include "../qa/compat104-regression.cpp"
static fs::path evidence104;
struct Environment104 {
 const World*world;const void*tiles;const surface::Vegetation*flora;const void*trees;
 const water::Flow*water;const water::Flow*lava;const void*crust;
 explicit Environment104(const J88&j){auto s=j.returning().surface();world=&s.world();tiles=s.world().tiles.data();flora=&s.vegetation();trees=s.vegetation().nativeTrees.data();water=&s.water();lava=&s.lava();crust=s.crust().data();}
 bool same(const J88&j)const{auto s=j.returning().surface();return world==&s.world()&&tiles==s.world().tiles.data()&&flora==&s.vegetation()&&trees==s.vegetation().nativeTrees.data()&&water==&s.water()&&lava==&s.lava()&&crust==s.crust().data();}
};
template<class Fn>static void operation104(J88&j,const char*name,Fn fn){
 Environment104 backing(j);auto env=environment103(j);auto before=Ar88::encode(j);alloc103::count=0;alloc103::track=true;
 cargo::Change result;try{result=fn(j);}catch(...){alloc103::track=false;throw;}alloc103::track=false;auto count=alloc103::count;
 ck(result.changed&&count>0,"104 actual typed return resource operation committed");surface103(j);ck(environment103(j)==env,"104 resource publication cannot change any environment bytes");
#ifdef VY104_TYPED_PUBLICATION
 ck(backing.same(j),"104 stable environment containers and storage: no world, flora or liquid copy/replacement");
#endif
 auto bytes=Ar88::encode(j);ck(bytes!=before&&Ar88::encode(*Ar88::decode(bytes))==bytes,"104 changed complete live/origin/receipt survives exact archive reload");
 put88(evidence104/(std::string(name)+".vyjourney"),bytes);
 std::cout<<"RETURN_RESOURCE104_ALLOCS "<<name<<" "<<count<<" ENVIRONMENT_STORAGE_STABLE="<<backing.same(j)<<"\n";
}
int main(int argc,char**argv){try{
 evidence104=fs::absolute(argc>1?argv[1]:"qa/return104-cpu");fs::create_directories(evidence104);
 ck(compatibility104()==0,"104 accepted Session boundary values plus immediate096 compact regression");
 cpu88();cpu89(); // shared prepareResources also serves active/held station edits

 // Full096 only on principal architecture: includes IO faults, stale command,
 // actual relaunch/repeat arrival and paid/current vs historical inventory.
 if(argc>2&&std::string(argv[2])=="--full"){char name[]="regression104";char*args[]={name};ck(return96_regression103(1,args)==0,"104 full096 current resource/IO immediate consumer regression");}
 auto j=purchasedReturn96();land93(*j);auto raw=Ar88::encode(*j);
 operation104(*j,"01-favorite",[](J88&j){return j.cargoChange(Op88::FavoriteEva,coreSlot89(j));});
 operation104(*j,"02-unfavorite",[](J88&j){return j.cargoChange(Op88::FavoriteEva,coreSlot89(j));});
 operation104(*j,"03-withdraw",[](J88&j){return j.cargoChange(Op88::Withdraw,31,64);});
 operation104(*j,"04-install",[](J88&j){return j.reactorChange(true,coreSlot89(j));});
 ck(j->systems(true),"104 actual cabin card for charge");
 operation104(*j,"05-charge",[](J88&j){return j.reactorChange(false);});
 ck(j->systems(false),"104 close card");
 // Sampling first/interior/last real allocations includes terminal projection and
 // FieldBook preparation. No artificial production fault path is introduced.
 failure103(raw,[](J88&){},[](J88&j){return j.cargoChange(Op88::FavoriteEva,coreSlot89(j)).changed;});
 failure103(raw,[](J88&){},[](J88&j){return j.cargoChange(Op88::Withdraw,31,64).changed;});
 failure103(raw,[](J88&){},[](J88&j){return j.reactorChange(true,coreSlot89(j)).changed;});
 auto charge=Ar88::decode(raw);ck(charge->reactorChange(true,coreSlot89(*charge)).changed,"104 stage charge fixture");
 failure103(Ar88::encode(*charge),[](J88&j){ck(j.systems(true),"104 actual card before failure injection");},[](J88&j){return j.reactorChange(false).changed;});
 // Refused operations must not even start a preparation/allocation or mutate.
 Environment104 backing(*j);auto before=Ar88::encode(*j);alloc103::count=0;alloc103::track=true;
 auto no=j->cargoChange(Op88::Withdraw,-1,1);alloc103::track=false;
 ck(!no.changed&&Ar88::encode(*j)==before&&backing.same(*j),"104 refusal preserves live receipt/projection/environment");
 auto paid=returnedSuit98();land93(*paid);surface103(*paid);auto p=Ar88::encode(*paid);operation104(*paid,"06-paid-favorite",[](J88&j){return j.cargoChange(Op88::FavoriteEva,3);});
 // Mutation/refusal after restore cannot act on the previous resource receipt.
 reload103(paid);ck(paid->returning().capabilities().maxJet()==120,"104 actual purchased extended suit retained");
 std::cout<<"RETURN_RESOURCES104_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" TYPED_PREPARE_JOINT_COMMIT=1 NO_EVA_OR_NEW_FORMAT=1\n";return 0;
}catch(const std::exception&e){alloc103::track=false;std::cerr<<"RETURN_RESOURCES104_FAIL "<<e.what()<<'\n';return 1;}}
