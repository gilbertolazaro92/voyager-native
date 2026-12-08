#pragma once
#include <atomic>
#include <cerrno>
#include <cstdint>
#include <fcntl.h>
#include <linux/fs.h>
#include <stdexcept>
#include <string>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <unistd.h>
namespace vy::expedition {
//092 Bytes-only single-file publication: no Journey/resource/model callbacks.
// Destination must be a real existing directory; no replacement, even symlinks.
class RecordCopy {
 struct FD{int n;explicit FD(int x):n(x){}~FD(){if(n>=0)::close(n);}FD(const FD&)=delete;FD&operator=(const FD&)=delete;};
 static void need(bool b,const char*s){if(!b)throw std::runtime_error(s);}
 static void writeAll(int fd,const char*b,size_t size){for(size_t done=0;done<size;){auto n=::write(fd,b+done,size-done);if(n<0&&errno==EINTR)continue;need(n>0,"No se pudo escribir copia");done+=size_t(n);}}
public:
 enum class Fault{None,BeforeTemp,MidWrite,AfterWrite,AfterSync,BeforePublish,DirectorySync};
 struct Written{bool published=false,durable=false;std::string filename,message;};
 static Written create(const std::string&directory,const std::string&filename,const std::string&bytes,Fault fault=Fault::None){
  need(!filename.empty()&&filename.size()<=180&&filename!="."&&filename!=".."&&filename[0]!='.',"Nombre de copia invalido");
  for(unsigned char c:filename)need((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='-'||c=='_'||c=='.',"Nombre de copia inseguro");
  need(!bytes.empty()&&bytes.size()<=12*1024*1024,"Tamano de copia invalido");
  FD dir(::open(directory.c_str(),O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC));need(dir.n>=0,"Carpeta destino insegura o inaccesible");
  struct stat st{};need(::fstatat(dir.n,filename.c_str(),&st,AT_SYMLINK_NOFOLLOW)!=0&&errno==ENOENT,"El destino ya existe: no se reemplaza");
  Written out{false,false,filename,"Copia publicada: "+filename+"; sincronizacion de carpeta incierta. NO repetir; comprueba el archivo"};
  std::string success="Copia confirmada: "+filename;
  need(fault!=Fault::BeforeTemp,"Fallo antes de temporal");
  static std::atomic<uint64_t>seq{0};auto n=seq.fetch_add(1);need(n<9007199254740991ull,"Contador de copias agotado");
  auto temp=".journey-copy92-"+std::to_string(getpid())+"-"+std::to_string(n);
  FD fd(::openat(dir.n,temp.c_str(),O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW|O_CLOEXEC,0600));need(fd.n>=0,"No se pudo crear temporal exclusivo");bool published=false;
  try{
   if(fault==Fault::MidWrite){writeAll(fd.n,bytes.data(),bytes.size()/2);throw std::runtime_error("Fallo de escritura parcial");}
   writeAll(fd.n,bytes.data(),bytes.size());need(fault!=Fault::AfterWrite,"Fallo tras escritura");need(::fsync(fd.n)==0,"No se pudo sincronizar copia");need(fault!=Fault::AfterSync&&fault!=Fault::BeforePublish,"Fallo antes de publicar copia");
   need(::syscall(SYS_renameat2,dir.n,temp.c_str(),dir.n,filename.c_str(),RENAME_NOREPLACE)==0,"No se pudo publicar sin reemplazo");published=true;
   // All strings allocated before publication. No throwing operations here.
   out.published=true;out.durable=fault!=Fault::DirectorySync&&::fsync(dir.n)==0;if(out.durable)out.message.swap(success);return out;
  }catch(...){if(!published)::unlinkat(dir.n,temp.c_str(),0);throw;}
 }
};
} // namespace vy::expedition
