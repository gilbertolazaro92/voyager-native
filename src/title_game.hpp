#pragma once
#include "journey_slots.hpp"
namespace vy::expedition {
//119 Menu metadata only. Never holds a second simulated world, portable stock,
// or a sidecar 'current game' pointer. Full records stay in the existing slots.
class TitleGame {
 std::string root_;
 std::array<JourneySlots::Slot,JourneySlots::COUNT> rows_{};
 Config origin_;
public:
 static std::string defaultRoot(){
  const char*x=std::getenv("XDG_DATA_HOME"),*h=std::getenv("HOME");
  if((!x||!*x)&&(!h||!*h))throw std::runtime_error("HOME/XDG no configurado");
  auto base=x&&*x?std::filesystem::path(x):std::filesystem::path(h)/".local/share";
  std::filesystem::create_directories(base);
  return std::filesystem::absolute(base/"voyager-native-game-slots").lexically_normal().string();
 }
 static Config flightOrigin(const Config&settings){
  auto c=settings;
  // Local CLI laboratory settings do NOT acquire forged catalogue provenance.
  // A normal NEW game explicitly uses the recommended recipe in this case;
  // the confirmation shows its real identity before generation/publication.
  if(!c.catalogStart)c=surface::FreshOrigin{settings.seed,{}}.config();
  (void)catalog::selectedOrigin(c.seed,c.catalogBody);return c;
 }
 void open(const Config&settings,const std::string&root=defaultRoot()){
  auto origin=flightOrigin(settings);JourneySlots slots(root);auto rows=slots.scan();
  root_=root;origin_=std::move(origin);rows_=std::move(rows);
 }
 const auto&rows()const{return rows_;}
 const Config&origin()const{return origin_;}
 std::string summary()const{return surface::FreshOrigin{origin_.seed,origin_.catalogBody}.summary();}
 int firstEmpty()const{for(int i=0;i<3;++i)if(rows_[i].status==JourneySlots::Status::Empty)return i;return -1;}
 std::string directory(int slot)const{return root_+"/"+JourneySlots::name(slot);}
 std::string preview(int slot)const{JourneySlots s(root_);return s.exportPreview(slot).bytes;}
 void validateResume(int slot,const std::string&expected)const{
  if(expected.empty()||preview(slot)!=expected)throw std::runtime_error("La partida cambio; vuelve a seleccionarla");
 }
 int latest()const{
  int selected=-1;timespec best{};
  for(int i=0;i<4;++i)if(rows_[i].status==JourneySlots::Status::Valid){
   struct stat st{};auto p=directory(i)+"/journey.vyjourney";
   if(::lstat(p.c_str(),&st)||!S_ISREG(st.st_mode))continue;
   if(selected<0||st.st_mtim.tv_sec>best.tv_sec||(st.st_mtim.tv_sec==best.tv_sec&&st.st_mtim.tv_nsec>best.tv_nsec)){selected=i;best=st.st_mtim;}
  }return selected;
 }
 JourneySlots::Imported create(int slot,JourneySlots::Fault fault=JourneySlots::Fault::None,bool overwrite=false)const{
  if(slot<0||slot>=3)throw std::runtime_error("Solo tres ranuras manuales; auto es independiente");JourneySlots s(root_);return s.createGame(slot,origin_,fault,overwrite);
 }
 //275 Explicit erase from the title slot picker; the autosave slot (index 3)
 //is never erasable here. Rows refresh from the same origin recipe.
 void remove(int slot){
  if(slot<0||slot>=3)throw std::runtime_error("Solo se borran las tres ranuras manuales; el autoguardado es independiente");
  JourneySlots s(root_);s.remove(slot);rows_=s.scan();
 }
};
} // namespace vy::expedition
