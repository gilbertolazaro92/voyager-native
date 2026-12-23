#pragma once
#include "journey_scene.hpp"
#include "surface_new_game.hpp"
#include "save_exchange.hpp"
#include "record_copy.hpp"
#include <dirent.h>
#include <sys/syscall.h>
#include <linux/fs.h>
#include <ctime>
namespace vy::expedition {
// Dedicated slots. Native/default-App slots are NEVER opened for writing.
class JourneySlots {
 struct FD {int n=-1;explicit FD(int v=-1):n(v){}~FD(){if(n>=0)::close(n);}FD(const FD&)=delete;FD&operator=(const FD&)=delete;};
 FD root_;std::string rootPath_;
 static void need(bool b,const char*s){if(!b)throw std::runtime_error(s);}
 std::string anchor()const{return "/proc/self/fd/"+std::to_string(root_.n)+"/";}
 static std::string readFD(int fd,size_t limit){struct stat s{};need(fd>=0&&fstat(fd,&s)==0&&S_ISREG(s.st_mode)&&s.st_nlink==1&&s.st_size>0&&uint64_t(s.st_size)<=limit,"Archivo inseguro, vacio o demasiado grande");std::string bytes(size_t(s.st_size),'\0');size_t n=0;while(n<bytes.size()){auto k=::read(fd,bytes.data()+n,bytes.size()-n);if(k<0&&errno==EINTR)continue;need(k>0,"Lectura incompleta");n+=size_t(k);}char extra;need(::read(fd,&extra,1)==0,"El archivo cambio durante la lectura");return bytes;}
 static std::string phaseName(const Journey&j){switch(j.phase()){case Journey::Phase::Return:return "REGRESO / "+j.returning().trajectory().ship().phase;case Journey::Phase::Flight:return "VUELO / "+j.flight().ship().phase;case Journey::Phase::Transit:return "TRANSITO";case Journey::Phase::Arrival:return "LLEGADA PENDIENTE";case Journey::Phase::Station:return "ESTACION / "+j.station().session().yard().visit().node;}return "?";}
 struct Lock {FD fd;explicit Lock(int root):fd(::openat(root,".slots.lock",O_RDWR|O_CREAT|O_NOFOLLOW|O_CLOEXEC|O_NONBLOCK,0600)){struct stat s{};need(fd.n>=0&&fstat(fd.n,&s)==0&&S_ISREG(s.st_mode)&&s.st_nlink==1,"Lock de ranuras inseguro");need(::flock(fd.n,LOCK_EX)==0,"No se pudo bloquear ranuras");}};
public:
 static constexpr int COUNT=6;
 enum class Status {Empty,Valid,Invalid};
 struct Slot {Status status=Status::Empty;std::string title="VACIA",detail,date,time;};
 enum class SourceKind {Native,Journey};
 struct ExportPreview {int slot=-1;std::string bytes,summary;};
 struct Preview {std::string path,bytes,summary;int version=0;SourceKind kind=SourceKind::Native;std::shared_ptr<const std::string>sourceToken;size_t entry=0;};
 struct SourceRow {std::string raw,summary,error;int version=0;SourceKind kind=SourceKind::Native;};
 struct SourceBundle {std::string path;std::shared_ptr<const std::string>token;std::vector<SourceRow>rows;bool bank=false;};
 enum class Fault {None,BeforeStage,RecordMidWrite,AfterRecord,BeforePublish,DirectorySync};
 struct Imported {bool published=false,durable=false;std::string message;};
 static std::string name(int index){need(index>=0&&index<COUNT,"Ranura invalida");return "slot-0"+std::to_string(index+1);}
 explicit JourneySlots(const std::string&root):rootPath_(root){
  need(!root.empty(),"Falta directorio de expediciones");
  // Parent must exist; no recursive tree creation or traversal of a final symlink.
  bool created=::mkdir(root.c_str(),0700)==0;if(!created)need(errno==EEXIST,"No se puede crear directorio de expediciones");
  root_.n=::open(root.c_str(),O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC);need(root_.n>=0,"Directorio de expediciones inseguro");
  {FD parent(::openat(root_.n,"..",O_RDONLY|O_DIRECTORY|O_CLOEXEC));need(parent.n>=0&&::fsync(parent.n)==0,"Directorio creado, sincronizacion del padre sin confirmar; reabrir antes de importar");}
 }
 JourneySlots(const JourneySlots&)=delete;JourneySlots&operator=(const JourneySlots&)=delete;
 const std::string&rootPath()const{return rootPath_;}
 // Use only while this bank is alive; the receiving repository binds its own FD.
 std::string boundPath(int index)const{return anchor()+name(index);}
 static std::string source(const std::string&path,size_t limit=4*1024*1024){FD f(::open(path.c_str(),O_RDONLY|O_NOFOLLOW|O_CLOEXEC|O_NONBLOCK));return readFD(f.n,limit);}
 static SourceBundle inspect(const std::string&path){
  SourceBundle bundle;bundle.path=std::filesystem::absolute(path).lexically_normal().string();bundle.token=std::make_shared<const std::string>(source(bundle.path,MAX_NATIVE_BANK));
  const auto&bytes=*bundle.token;
  if(bytes.rfind("VY-JOURNEY-",0)==0){
   auto journey=JourneyArchive::decode(bytes);
   need(JourneyArchive::encode(*journey)==bytes,"Journey no canonico: vuelve a guardar con una version compatible");
   SourceRow row;row.raw=bytes;row.kind=SourceKind::Journey;row.version=int(JourneyArchive::payload(*journey).get(u"version").number);
   row.summary="Journey"+std::to_string(row.version)+" COMPLETO / "+phaseName(*journey);
   bundle.rows.push_back(std::move(row));return bundle;
  }
  std::vector<BankEntry>entries;
  if(bytes.rfind("VOYAGER-NATIVE-PROTOTYPE ",0)==0)entries.push_back({bytes,0,0});
  else if(bytes.rfind("VOYAGER-NATIVE-EXCHANGE ",0)==0){entries=decodeBank(bytes,true);bundle.bank=true;}
  else if(bytes.rfind("VOYAGER-NATIVE-BANK ",0)==0){entries=decodeBank(bytes,false);bundle.bank=true;}
  else throw std::runtime_error("Solo Native, banco nativo o Journey completo; no JSON web");
  for(auto&e:entries){SourceRow row;row.raw=std::move(e.raw);
   try{need(!row.raw.empty(),"Entrada vacia");need(row.raw.size()<=4*1024*1024,"Native demasiado grande");auto record=parsePrototype(row.raw);auto journey=Journey::openInitialSurface(row.raw);auto&f=journey->flight();
    row.version=record.version;row.summary="Native"+std::to_string(row.version)+" / "+phaseName(*journey)+" / EVA COMPLETA / FUEL "+std::to_string(int(f.ship().fuel));
   }catch(const std::exception&e){row.error=e.what();row.summary="NO COMPATIBLE / "+row.error;}
   bundle.rows.push_back(std::move(row));
  }return bundle;
 }
 static Preview select(const SourceBundle&b,size_t index){
  need(index<b.rows.size()&&bool(b.token),"Entrada de banco invalida");auto&row=b.rows[index];if(!row.error.empty())throw std::runtime_error(row.error);
  Preview p;p.path=b.path;p.bytes=row.raw;p.version=row.version;p.summary=(b.bank?"ENTRADA "+std::to_string(index+1)+" / ":"")+row.summary;p.sourceToken=b.token;p.entry=index;p.kind=row.kind;return p;
 }
 static Preview preview(const std::string&path,size_t index=0){return select(inspect(path),index);}
 std::array<Slot,COUNT>scan()const{
  std::array<Slot,COUNT>slots;
  for(int i=0;i<COUNT;++i){auto n=name(i);struct stat s{};if(::fstatat(root_.n,n.c_str(),&s,AT_SYMLINK_NOFOLLOW)!=0){if(errno==ENOENT)continue;slots[i]={Status::Invalid,"ERROR DE LECTURA","Sin permiso o directorio inaccesible"};continue;}
   try{need(S_ISDIR(s.st_mode),"No es directorio propio regular");FD d(::openat(root_.n,n.c_str(),O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC));need(d.n>=0,"Directorio de ranura inaccesible");FD f(::openat(d.n,JourneyCodec::FILE_NAME,O_RDONLY|O_NOFOLLOW|O_NONBLOCK|O_CLOEXEC));auto raw=readFD(f.n,JourneyArchive::MAX_BYTES);auto j=JourneyArchive::decode(raw);slots[i]={Status::Valid,phaseName(*j),"Registro valido; abrir no cambia la partida"};
    // Metadata only, from the SAME opened file as the decoded record. Never a
    // new game sidecar, never a fabricated Web date or a write while scanning.
    struct stat stamp{};if(::fstat(f.n,&stamp)==0){std::time_t seconds=stamp.st_mtim.tv_sec;std::tm local{};char date[32]{},time[16]{};if(::localtime_r(&seconds,&local)&&std::strftime(date,sizeof date,"%d/%m/%Y",&local)&&std::strftime(time,sizeof time,"%H:%M",&local)){slots[i].date=date;slots[i].time=time;slots[i].detail=slots[i].date+" "+slots[i].time+" / Registro completo";}}
}
   catch(const std::exception&e){slots[i]={Status::Invalid,"OCUPADA / NO ABRIR",e.what()};}
  }return slots;
 }
 Imported import(int index,const Preview&p,Fault fault=Fault::None,bool overwrite=false){
  auto slot=name(index);auto current=inspect(p.path);
  need(p.sourceToken&&*p.sourceToken==*current.token,"El archivo fuente cambio: vuelve a previsualizar");
  auto checked=select(current,p.entry);need(!p.bytes.empty()&&checked.bytes==p.bytes&&checked.kind==p.kind,"La entrada seleccionada cambio durante la validacion");
  auto candidate=p.kind==SourceKind::Journey?JourneyArchive::decode(checked.bytes):Journey::openInitialSurface(checked.bytes);
  return publish(index,std::move(candidate),fault,p.kind==SourceKind::Journey?&checked.bytes:nullptr,overwrite);
 }
 Imported create(int index,const surface::FreshOrigin&origin,Fault fault=Fault::None,bool overwrite=false){
  // Validate name/choice before expensive generation. Publication rechecks while
  // locked, so a concurrent creator can never overwrite even a broken slot
  // unless the caller explicitly confirmed replacing that exact slot.
  (void)name(index);auto candidate=Journey::openInitialSurface(origin.native());
  return publish(index,std::move(candidate),fault,nullptr,overwrite);
 }
//119 Normal title uses the same complete recipe and exclusive publisher.
 Imported createGame(int index,const Config&config,Fault fault=Fault::None,bool overwrite=false){
  (void)name(index);need(config.catalogStart,"Una partida con vuelo necesita origen de sistema");
  auto candidate=Journey::openInitialSurface(surface::freshNative(config));
  return publish(index,std::move(candidate),fault,nullptr,overwrite);
 }
 //275 Explicit erase of one slot under the bank lock. Mirrors scan(): only a
 //canonical record is erasable unless the caller confirmed erasing a broken
 //slot; a symlink slot is never followed or removed through this path.
 void remove(int index,bool allowInvalid=false){
  auto slot=name(index);
  Lock lock(root_.n);struct stat s{};
  if(::fstatat(root_.n,slot.c_str(),&s,AT_SYMLINK_NOFOLLOW)!=0){
   if(errno==ENOENT)throw std::runtime_error("Ranura vacia: nada que borrar");
   throw std::runtime_error("No se pudo inspeccionar la ranura");
  }
  need(!S_ISLNK(s.st_mode),"Ranura insegura (enlace simbolico): no se borra por esta via");
  need(S_ISDIR(s.st_mode),"Ranura insegura: no es un directorio propio");
  FD d(::openat(root_.n,slot.c_str(),O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC));need(d.n>=0,"Ranura inaccesible");
  bool valid=false;
  try{FD f(::openat(d.n,JourneyCodec::FILE_NAME,O_RDONLY|O_NOFOLLOW|O_NONBLOCK|O_CLOEXEC));auto raw=readFD(f.n,JourneyArchive::MAX_BYTES);auto j=JourneyArchive::decode(raw);valid=JourneyArchive::encode(*j)==raw;}catch(...){valid=false;}
  need(valid||allowInvalid,"Ranura ocupada o invalida: no se borra; repara desde tu respaldo");
  need(::unlinkat(d.n,JourneyCodec::FILE_NAME,0)==0||errno==ENOENT,"No se pudo borrar el registro de la ranura");
  ::unlinkat(d.n,JourneyCodec::LOCK_NAME,0);
  need(::unlinkat(root_.n,slot.c_str(),AT_REMOVEDIR)==0,"No se pudo retirar el directorio de la ranura");
  need(::fsync(root_.n)==0,"Ranura borrada sin confirmar; revisa el listado");
 }
 //202 Explicit pause save: empty slots publish exclusively; occupied slots use
 // the displayed exact revision and repository CAS, never scan-then-overwrite.
 // Returned anchored path is valid while this bank lives. Receiver binds its own FD.
 std::string workspace(const std::string&bytes)const{
  auto candidate=JourneyArchive::decode(bytes);need(JourneyArchive::encode(*candidate)==bytes,"Workspace no canonico");
  static std::atomic<uint64_t>seq{0};auto serial=seq.fetch_add(1);need(serial<9007199254740991ull,"Contador de workspace agotado");
  auto n=".resume202-"+std::to_string(getpid())+"-"+std::to_string(serial);need(::mkdirat(root_.n,n.c_str(),0700)==0,"No se creo workspace exclusivo");
  auto path=anchor()+n;bool published=false;
  try{JourneyRepository repo(path);auto out=repo.save(*candidate,{});published=out.published;need(out.published&&out.durable&&::fsync(root_.n)==0,"Workspace sin confirmar; no se abre");return path;}
  catch(...){if(!published){FD d(::openat(root_.n,n.c_str(),O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC));if(d.n>=0){::unlinkat(d.n,JourneyCodec::FILE_NAME,0);::unlinkat(d.n,JourneyCodec::LOCK_NAME,0);}::unlinkat(root_.n,n.c_str(),AT_REMOVEDIR);}throw;}
 }

 std::string snapshot(int index)const{auto n=name(index);FD d(::openat(root_.n,n.c_str(),O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC));need(d.n>=0,"Ranura inaccesible");FD f(::openat(d.n,JourneyCodec::FILE_NAME,O_RDONLY|O_NOFOLLOW|O_NONBLOCK|O_CLOEXEC));auto bytes=readFD(f.n,JourneyArchive::MAX_BYTES);auto j=JourneyArchive::decode(bytes);need(JourneyArchive::encode(*j)==bytes,"Ranura no canonica");return bytes;}
 Imported saveSnapshot(int index,const std::string&bytes,const std::string&expected,Fault fault=Fault::None){
  auto candidate=JourneyArchive::decode(bytes);need(JourneyArchive::encode(*candidate)==bytes,"Snapshot no canonico");
  if(expected.empty())return publish(index,std::move(candidate),fault,&bytes);
  auto n=name(index);Lock lock(root_.n);FD d(::openat(root_.n,n.c_str(),O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC));need(d.n>=0,"Ranura inaccesible");JourneyRepository repo("/proc/self/fd/"+std::to_string(d.n)+"/.");auto f=fault==Fault::RecordMidWrite?JourneyRepository::Fault::MidWrite:fault==Fault::BeforeStage||fault==Fault::BeforePublish||fault==Fault::AfterRecord?JourneyRepository::Fault::BeforeRename:fault==Fault::DirectorySync?JourneyRepository::Fault::DirectorySync:JourneyRepository::Fault::None;auto out=repo.save(*candidate,expected,f);return {out.published,out.durable,out.warning};
 }
private:
 //275 Explicit overwrite replaces a slot atomically (RENAME_EXCHANGE) only
 //when the caller already showed a confirmation naming the discarded save.
 //The default path stays exclusive: never overwrites, as before.
 Imported publish(int index,std::unique_ptr<Journey>candidate,Fault fault,const std::string*exact,bool overwrite=false){
  auto slot=name(index);
  Lock lock(root_.n);struct stat s{};
  if(overwrite){
   if(::fstatat(root_.n,slot.c_str(),&s,AT_SYMLINK_NOFOLLOW)==0){
    need(!S_ISLNK(s.st_mode),"Ranura insegura (enlace simbolico): no se reemplaza por esta via");
    need(S_ISDIR(s.st_mode),"Ranura insegura: no es un directorio propio");
   }else need(errno==ENOENT,"No se pudo inspeccionar la ranura destino");
  }else need(::fstatat(root_.n,slot.c_str(),&s,AT_SYMLINK_NOFOLLOW)!=0&&errno==ENOENT,"Ranura ocupada: nunca se sobrescribe");
  Imported result{false,false,"Ranura publicada, durabilidad del directorio sin confirmar. NO repetir creacion/importacion; reabrir para recuperar"};std::string success=overwrite?"Ranura reemplazada a proposito; la partida anterior se descarto. Selecciona la ranura para entrar":"Expedicion publicada; selecciona la ranura para entrar";
  need(fault!=Fault::BeforeStage,"Fallo antes de staging");static std::atomic<uint64_t>seq{0};auto serial=seq.fetch_add(1);need(serial<9007199254740991ull,"Contador de importacion agotado");auto temp=".import85-"+std::to_string(getpid())+"-"+std::to_string(serial);
  need(::mkdirat(root_.n,temp.c_str(),0700)==0,"No se pudo crear staging exclusivo");bool published=false;
  try{
   // The same durable full-record staging for either source. Native gets the
   // COMPLETE initial owner113, not a frame-only import followed by dirty activation.
   auto expected=JourneyArchive::encode(*candidate);JourneyRepository staged(anchor()+temp);
   auto written=staged.save(*candidate,{},fault==Fault::RecordMidWrite?JourneyRepository::Fault::MidWrite:JourneyRepository::Fault::None);
   need(written.durable&&written.token==expected,"Staging no coincide con copia completa");
   if(exact)need(written.token==*exact,"Staging Journey cambio el registro original");
   need(fault!=Fault::AfterRecord&&fault!=Fault::BeforePublish,"Fallo antes de publicar ranura");
   if(overwrite){
    if(::syscall(SYS_renameat2,root_.n,temp.c_str(),root_.n,slot.c_str(),RENAME_EXCHANGE)==0){
     published=true; // temp now holds the discarded slot; the new record is live
     FD old(::openat(root_.n,temp.c_str(),O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC));
     if(old.n>=0){::unlinkat(old.n,JourneyCodec::FILE_NAME,0);::unlinkat(old.n,JourneyCodec::LOCK_NAME,0);}
     ::unlinkat(root_.n,temp.c_str(),AT_REMOVEDIR);
    }else if(errno==ENOENT){
     need(::syscall(SYS_renameat2,root_.n,temp.c_str(),root_.n,slot.c_str(),RENAME_NOREPLACE)==0,"No se pudo publicar la ranura");published=true;
    }else need(false,"No se pudo reemplazar la ranura de forma atomica");
   }else{
    need(::syscall(SYS_renameat2,root_.n,temp.c_str(),root_.n,slot.c_str(),RENAME_NOREPLACE)==0,"No se pudo publicar sin reemplazo");published=true;
   }
   result.published=true;result.durable=fault!=Fault::DirectorySync&&::fsync(root_.n)==0;
   if(result.durable)result.message.swap(success);return result; // no allocation after publication
  }catch(...){if(!published){FD d(::openat(root_.n,temp.c_str(),O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC));if(d.n>=0){::unlinkat(d.n,JourneyCodec::FILE_NAME,0);::unlinkat(d.n,JourneyCodec::LOCK_NAME,0);}::unlinkat(root_.n,temp.c_str(),AT_REMOVEDIR);}throw;}
 }
public:
 ExportPreview exportPreview(int index)const{
  auto slot=name(index);FD dir(::openat(root_.n,slot.c_str(),O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC));need(dir.n>=0,"Ranura no disponible para copiar");
  FD file(::openat(dir.n,JourneyCodec::FILE_NAME,O_RDONLY|O_NOFOLLOW|O_NONBLOCK|O_CLOEXEC));
  auto bytes=readFD(file.n,JourneyArchive::MAX_BYTES);auto journey=JourneyArchive::decode(bytes);
  need(JourneyArchive::encode(*journey)==bytes,"Solo se exporta un registro canonico completo");
  auto summary="RANURA "+std::to_string(index+1)+" / "+phaseName(*journey);
  return {index,std::move(bytes),std::move(summary)};
 }
 RecordCopy::Written exportCopy(const ExportPreview&p,const std::string&directory,RecordCopy::Fault fault=RecordCopy::Fault::None)const{
  // Last source observation is the snapshot boundary, not a cross-file lock.
  // An independent writer may advance AFTER this check; copied bytes stay exact.
  auto current=exportPreview(p.slot);need(!p.bytes.empty()&&current.bytes==p.bytes,"La ranura cambio: vuelve a preparar la copia");
  static std::atomic<uint64_t>seq{0};auto serial=seq.fetch_add(1);need(serial<9007199254740991ull,"Contador de exportaciones agotado");
  auto filename="expedicion-"+name(p.slot)+"-"+std::to_string(getpid())+"-"+std::to_string(serial)+".vyjourney";
  return RecordCopy::create(directory,filename,current.bytes,fault);
 }
 std::unique_ptr<JourneyScene>resume(int index){
  auto slot=name(index);FD d(::openat(root_.n,slot.c_str(),O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC));need(d.n>=0,"Ranura no disponible");
  // Sync publication of the slot directory too; opening bytes alone is not fsync.
  need(::fsync(root_.n)==0,"No se pudo confirmar directorio; conserva los archivos y reintenta");
  return JourneyScene::resume("/proc/self/fd/"+std::to_string(d.n)+"/.");
 }
};
} // namespace vy::expedition
