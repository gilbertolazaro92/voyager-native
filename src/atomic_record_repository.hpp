#pragma once
#include <memory>
#include <string>
#include <stdexcept>
#include <cstdint>
//072 shared Linux atomic bounded-record IO, extracted without weakening071 behavior.
#include <cerrno>
#include <atomic>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
//071 Linux-only isolated repository; caller supplies a test/model directory, never native slots.
namespace vy {
template<class Codec>class AtomicRecordRepository {
 using Value=typename Codec::Value;
 struct Fd {int n=-1;explicit Fd(int fd=-1):n(fd){}~Fd(){if(n>=0)::close(n);}Fd(const Fd&)=delete;Fd&operator=(const Fd&)=delete;};
 Fd root_;
 static void need(bool ok,const char*why){if(!ok)throw std::runtime_error(why);}
 static void regular(int fd){struct stat st{};need(::fstat(fd,&st)==0&&S_ISREG(st.st_mode)&&st.st_nlink==1,"Unsafe yard repository file");}
 struct Guard {Fd fd;Guard(int root,bool exclusive):fd(::openat(root,Codec::LOCK_NAME,O_RDWR|O_CREAT|O_NOFOLLOW|O_CLOEXEC|O_NONBLOCK,0600)){need(fd.n>=0,"Cannot open yard repository lock");regular(fd.n);need(::flock(fd.n,exclusive?LOCK_EX:LOCK_SH)==0,"Cannot lock yard repository");}};
 std::string read()const{
  Fd f(::openat(root_.n,Codec::FILE_NAME,O_RDONLY|O_NOFOLLOW|O_CLOEXEC|O_NONBLOCK));if(f.n<0&&errno==ENOENT)return {};need(f.n>=0,"Cannot read yard repository file");regular(f.n);struct stat st{};need(::fstat(f.n,&st)==0&&st.st_size>0&&uint64_t(st.st_size)<=Codec::MAX_BYTES,"Invalid yard repository size");std::string raw(size_t(st.st_size),'\0');size_t done=0;while(done<raw.size()){ssize_t n=::read(f.n,raw.data()+done,raw.size()-done);if(n<0&&errno==EINTR)continue;need(n>0,"Truncated yard repository read");done+=size_t(n);}char extra;need(::read(f.n,&extra,1)==0,"Yard file changed during read");return raw;
 }
 static void writeAll(int fd,const char*bytes,size_t n){size_t done=0;while(done<n){ssize_t k=::write(fd,bytes+done,n-done);if(k<0&&errno==EINTR)continue;need(k>0,"Cannot write yard repository");done+=size_t(k);}}
public:
 enum class Fault {None,BeforeTemp,MidWrite,AfterWrite,AfterSync,BeforeRename,DirectorySync};
 struct Loaded {std::unique_ptr<Value>session;std::string token;};
 struct Written {bool published=false,durable=false;std::string token,warning;};
 explicit AtomicRecordRepository(const std::string&directory):root_(::open(directory.c_str(),O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC)){need(root_.n>=0,"Invalid yard repository directory");}
 AtomicRecordRepository(const AtomicRecordRepository&)=delete;AtomicRecordRepository&operator=(const AtomicRecordRepository&)=delete;
 Loaded load()const{Guard lock(root_.n,false);auto raw=read();need(!raw.empty(),"No yard session archive");auto s=Codec::decode(raw);return {std::move(s),std::move(raw)};}
 std::string loadInto(std::unique_ptr<Value>&target)const{auto candidate=load();target.swap(candidate.session);return std::move(candidate.token);}
 // Empty expected token = create only; otherwise exact prior bytes, checked under lock.
 // CRC is corruption detection, NOT authentication. Existing malformed files are never overwritten.
 Written save(const Value&s,const std::string&expected={},Fault fault=Fault::None){
  auto raw=Codec::encode(s);Guard lock(root_.n,true);auto old=read();need(old==expected,"Stale yard archive token / create conflict");if(!old.empty())Codec::decode(old);
  Written result{false,false,{},"Archive published, directory sync unconfirmed; do NOT retry as if unchanged"};
  need(fault!=Fault::BeforeTemp,"Injected before-temp fault");static std::atomic<uint64_t>seq{0};auto serial=seq.fetch_add(1,std::memory_order_relaxed);need(serial<9007199254740991ull,"Yard temp counter exhausted");auto name=std::string(Codec::TEMP_PREFIX)+std::to_string(::getpid())+"-"+std::to_string(serial)+".tmp";
  Fd tmp(::openat(root_.n,name.c_str(),O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW|O_CLOEXEC,0600));need(tmp.n>=0,"Cannot create exclusive yard temp");bool published=false;
  try{
   if(fault==Fault::MidWrite){writeAll(tmp.n,raw.data(),raw.size()/2);throw std::runtime_error("Injected partial-write fault");}
   writeAll(tmp.n,raw.data(),raw.size());need(fault!=Fault::AfterWrite,"Injected after-write fault");need(::fsync(tmp.n)==0,"Cannot sync yard archive");need(fault!=Fault::AfterSync,"Injected after-sync fault");need(fault!=Fault::BeforeRename,"Injected before-rename fault");
   need(::renameat(root_.n,name.c_str(),root_.n,Codec::FILE_NAME)==0,"Cannot publish yard archive");published=true;
   bool durable=fault!=Fault::DirectorySync&&::fsync(root_.n)==0;result.published=true;result.durable=durable;result.token=std::move(raw);if(durable)result.warning.clear();return result;
  }catch(...){if(!published)::unlinkat(root_.n,name.c_str(),0);throw;}
 }
};
} // namespace vy
