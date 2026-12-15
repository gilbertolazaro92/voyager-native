#define main unused216
#include "/home/user/voyager-native/tests/proximity216_tests.cpp"
#undef main
int main(){auto w=world216(2048);for(int n:{0,1,4,8,16,31,32,100,600}){auto trees=trees216(n,w.cols*16);auto run=[&](bool old){auto st=std::chrono::steady_clock::now();for(int i=0;i<1000;++i)benchSink216=old?reference216ship::berth(w,trees,i+.2):ship::berth(w,trees,i+.2);return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-st).count();};std::cout<<n<<" old="<<run(true)<<" new="<<run(false)<<'\n';}}
