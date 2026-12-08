#include "../src/record_copy.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sys/wait.h>
namespace fs=std::filesystem;
using C=vy::expedition::RecordCopy;
static int checks=0;
static void ck(bool b){++checks;if(!b)throw std::runtime_error("92 record copy contract");}
template<class F>static void bad(F f){bool hit=false;try{f();}catch(const std::exception&){hit=true;}ck(hit);}
static std::string read(const fs::path&p){std::ifstream f(p,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
int main(){try{
 auto root=fs::absolute(fs::path("qa/copy92-"+std::to_string(getpid())));ck(fs::create_directory(root));auto dir=root/"out";ck(fs::create_directory(dir));const std::string bytes(513,'Z');
 for(auto f:{C::Fault::BeforeTemp,C::Fault::MidWrite,C::Fault::AfterWrite,C::Fault::AfterSync,C::Fault::BeforePublish}){bad([&]{C::create(dir.string(),"copy.vyjourney",bytes,f);});ck(fs::is_empty(dir));}
 for(auto leaf:{"",".","..","../file","a/b","/abs",".hidden","x\ny","a\\b"})bad([&]{C::create(dir.string(),leaf,bytes);});ck(fs::is_empty(dir));
 bad([&]{C::create(dir.string(),"copy.vyjourney","");});bad([&]{C::create(dir.string(),"copy.vyjourney",std::string(12*1024*1024+1,'x'));});ck(fs::is_empty(dir));
 fs::create_directory_symlink(dir,root/"alias");bad([&]{C::create((root/"alias").string(),"copy.vyjourney",bytes);});ck(fs::is_empty(dir));
 auto w=C::create(dir.string(),"copy.vyjourney",bytes);ck(w.published&&w.durable&&w.filename=="copy.vyjourney"&&read(dir/w.filename)==bytes);struct stat st{};ck(::stat((dir/w.filename).c_str(),&st)==0&&(st.st_mode&0777)==0600&&st.st_nlink==1);
 bad([&]{C::create(dir.string(),"copy.vyjourney","other");});ck(read(dir/"copy.vyjourney")==bytes);
 fs::create_symlink(dir/"copy.vyjourney",dir/"link.vyjourney");bad([&]{C::create(dir.string(),"link.vyjourney","other");});ck(read(dir/"copy.vyjourney")==bytes);
 fs::create_hard_link(dir/"copy.vyjourney",dir/"hard.vyjourney");bad([&]{C::create(dir.string(),"hard.vyjourney","other");});ck(read(dir/"copy.vyjourney")==bytes);fs::remove(dir/"hard.vyjourney");
 fs::create_directory(dir/"directory.vyjourney");bad([&]{C::create(dir.string(),"directory.vyjourney",bytes);});
 auto u=C::create(dir.string(),"uncertain.vyjourney",bytes,C::Fault::DirectorySync);ck(u.published&&!u.durable&&read(dir/u.filename)==bytes);bad([&]{C::create(dir.string(),u.filename,bytes);});
 // Real two-process race to same name; renameat2 NOREPLACE, not precheck alone.
 int children[2];for(int i=0;i<2;++i){children[i]=fork();ck(children[i]>=0);if(children[i]==0){try{C::create(dir.string(),"race.vyjourney",std::string(512,char('A'+i)));_exit(17);}catch(...){_exit(18);}}}
 int won=0;for(int child:children){int status=0;ck(waitpid(child,&status,0)==child&&WIFEXITED(status));auto code=WEXITSTATUS(status);ck(code==17||code==18);won+=code==17;}auto race=read(dir/"race.vyjourney");ck(won==1&&(race==std::string(512,'A')||race==std::string(512,'B')));
 for(auto&e:fs::directory_iterator(dir))ck(e.path().filename().string().rfind(".journey-copy92-",0)!=0);
 fs::remove_all(root);std::cout<<"RECORD_COPY92_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
