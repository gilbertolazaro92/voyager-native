#pragma once
#include "build_identity.hpp"
#include "journey_host.hpp"
#include "journey_slots.hpp"
#include "journey_desk.hpp"
namespace vy::expedition {
class JourneyManager {
public:
 using Page=JourneyDesk::Page;
 struct Entry {std::filesystem::path path;bool directory;std::string label;};
 struct Input {bool up=false,down=false,accept=false,back=false,refresh=false,copy=false,click=false;double x=0,y=0;bool local=false,fresh=false,left=false,right=false,erase=false;bool neutral()const{return !up&&!down&&!accept&&!back&&!refresh&&!copy&&!click&&!local&&!fresh&&!left&&!right&&!erase;}};
private:
 JourneySlots slots_;SDL_Window*window_;pc::Devices devices_;std::unique_ptr<JourneyHost>host_;
 JourneyAudio::Options sound_;std::array<int,9>levels_;
 Page page_=Page::Slots;std::array<JourneySlots::Slot,JourneySlots::COUNT>view_{};
 std::vector<Entry>entries_;std::filesystem::path directory_;std::optional<JourneySlots::Preview>preview_;std::optional<JourneySlots::SourceBundle>bundle_;
 std::optional<JourneySlots::ExportPreview>export_;
 std::array<bool,SDL_NUM_SCANCODES>keys_{};bool click_=false,focused_=true,armed_=false,quit_=false;
 double mouseX_=0,mouseY_=0;int width_=960,height_=540;int selected_=0,target_=0;int64_t device_=-2;bool replace_=false; //275 explicit overwrite of the chosen slot, confirmed later
 std::string seedText_="12345",newSummary_;bool replaceSeed_=true;
 std::vector<std::string>bodyChoices_;surface::FreshOrigin fresh_;
 bool parseNewSeed(uint32_t&seed)const{return !seedText_.empty()&&seedText_.size()<=10&&parseSeed(seedText_,seed);}
 void newSeedStep(int delta){uint32_t seed;if(!parseNewSeed(seed))throw std::runtime_error("Semilla: entero entre 0 y 4294967295");seedText_=std::to_string(delta>0?seed+uint32_t(1):seed-uint32_t(1));replaceSeed_=true;}
 void newExpedition(){
  if(host_||page_!=Page::Slots)return;
  refresh();int target=selected_;
  if(target<0||target>=JourneySlots::COUNT||view_[target].status!=JourneySlots::Status::Empty){target=-1;for(int i=0;i<JourneySlots::COUNT;++i)if(view_[i].status==JourneySlots::Status::Empty){target=i;break;}}
  replace_=false;
  if(target<0){
   //275 Full store: creating over the SELECTED valid slot is allowed only as
   //an explicit replace, re-confirmed at NewConfirm; an invalid slot never is.
   if(selected_>=0&&selected_<JourneySlots::COUNT&&view_[selected_].status==JourneySlots::Status::Valid){target=selected_;replace_=true;}
   else throw std::runtime_error("No hay ranuras vacias: la seleccionada ocupada no valida no se reemplaza; reparala desde tu respaldo");
  }
  auto seed=std::string("12345");
  seedText_.swap(seed);target_=target;replaceSeed_=true;bodyChoices_.clear();newSummary_.clear();fresh_=surface::FreshOrigin{};
  preview_.reset();bundle_.reset();export_.reset();page_=Page::NewSetup;selected_=2;
  notice_=replace_?"Sin ranuras vacias: crear aqui REEMPLAZA la ranura "+std::to_string(target_+1)+" y descarta esa partida (confirmacion explicita al final)":"Nueva rama independiente; no viaja ni transfiere stock de otra partida. Cancelar predeterminado";fence();
 }
 std::string notice_="Ranuras separadas: no reemplazan las partidas habituales";
 void fence(){armed_=false;}
 void refresh(){view_=slots_.scan();}
 void browse(const std::filesystem::path&dir,bool exporting=false){
  std::vector<Entry>next;auto absolute=std::filesystem::absolute(dir).lexically_normal();auto parent=absolute.parent_path();if(parent!=absolute)next.push_back({parent,true,".. / SUBIR"});
  std::vector<Entry>children;std::error_code ec;size_t seen=0;bool truncated=false;
  std::filesystem::directory_iterator it(absolute,ec),end;if(ec)throw std::runtime_error("No se puede leer esta carpeta");
  for(;it!=end;it.increment(ec)){if(ec)throw std::runtime_error("Carpeta cambio durante lectura");if(++seen>4096){truncated=true;break;}auto s=it->symlink_status(ec);if(ec){ec.clear();continue;}bool d=std::filesystem::is_directory(s);if(!d&&(exporting||!std::filesystem::is_regular_file(s)))continue;
   if(children.size()>=256){truncated=true;break;}auto label=it->path().filename().string();if(!label.empty()&&label[0]=='.')continue;children.push_back({it->path(),d,(d?"[DIR] ":"")+label});
  }
  std::sort(children.begin(),children.end(),[](const Entry&a,const Entry&b){return a.directory!=b.directory?a.directory>b.directory:a.label<b.label;});next.insert(next.end(),children.begin(),children.end());entries_.swap(next);directory_=absolute;page_=exporting?Page::ExportBrowse:Page::Browse;selected_=exporting?int(entries_.size())+1:0;notice_=exporting?"Elige carpeta y GUARDAR AQUI. Cancelar es predeterminado; no se reemplazan archivos":truncated?"Listado limitado; usa una carpeta mas pequena":"Elige Native, banco o Journey completo. El original no se modifica";fence();
 }
 int count()const{return page_==Page::NewSetup?4:page_==Page::NewStars?33:page_==Page::NewBodies?int(bodyChoices_.size())+1:page_==Page::NewConfirm?2:page_==Page::Slots?JourneySlots::COUNT+2:(page_==Page::Confirm||page_==Page::ExportConfirm||page_==Page::DeleteConfirm)?2:page_==Page::ExportBrowse?int(entries_.size())+2:page_==Page::Entries?int(bundle_->rows.size())+1:int(entries_.size())+1;}
 void confirm(JourneySlots::Preview p){preview_=std::move(p);page_=Page::Confirm;selected_=1;notice_=replace_?"Cancelar es la opcion predeterminada. IMPORTAR REEMPLAZARA la ranura "+std::to_string(target_+1)+": esa partida se descarta":"Cancelar es la opcion predeterminada. Se copia a una ranura VACIA";fence();}
 void prepare(const std::string&path){auto next=JourneySlots::inspect(path);if(!next.bank){confirm(JourneySlots::select(next,0));return;}bundle_=std::move(next);preview_.reset();page_=Page::Entries;selected_=int(bundle_->rows.size());notice_="Elige UNA entrada compatible. Volver es predeterminado; no se importa el banco completo";fence();}
 void prepareExport(){
  if(host_||page_!=Page::Slots||selected_<0||selected_>=JourneySlots::COUNT)throw std::runtime_error("Selecciona primero una ranura valida para copiar");
  auto candidate=slots_.exportPreview(selected_);target_=selected_;export_=std::move(candidate);browse(directory_,true);
 }
 void removeSelected(){
  if(host_||page_!=Page::Slots)return;
  refresh();
  if(selected_<0||selected_>=JourneySlots::COUNT)throw std::runtime_error("Elige una ranura para borrar");
  target_=selected_;
  if(view_[target_].status==JourneySlots::Status::Empty)throw std::runtime_error("Ranura vacia: nada que borrar");
  if(view_[target_].status==JourneySlots::Status::Invalid)throw std::runtime_error("Ranura ocupada o invalida: no se borra; repara desde tu respaldo");
  replace_=false;page_=Page::DeleteConfirm;selected_=1;
  notice_="Cancelar es predeterminado. La partida de la ranura "+std::to_string(target_+1)+" se borra del disco; no hay papelera";fence();
 }
 void localSources(){
  if(host_||(page_!=Page::Slots&&page_!=Page::Browse&&page_!=Page::Entries))return;
  refresh();int target=page_==Page::Slots?selected_:target_;
  if(target<0||target>=JourneySlots::COUNT||view_[target].status!=JourneySlots::Status::Empty){
   target=-1;for(int i=0;i<JourneySlots::COUNT;++i)if(view_[i].status==JourneySlots::Status::Empty){target=i;break;}
  }
  replace_=false;
  if(target<0){
   //275 Full store: import over the selected VALID slot, re-confirmed at Confirm.
   int chosen=page_==Page::Slots?selected_:target_;
   if(chosen>=0&&chosen<JourneySlots::COUNT&&view_[chosen].status==JourneySlots::Status::Valid){target=chosen;replace_=true;}
   else throw std::runtime_error("No hay ranuras vacias; la ocupada no valida no se reemplaza: reparala desde tu respaldo");
  }
  const char*x=std::getenv("XDG_DATA_HOME"),*h=std::getenv("HOME");
  if((!x||!*x)&&(!h||!*h))throw std::runtime_error("HOME/XDG no configurado");
  auto path=(x&&*x?std::filesystem::path(x):std::filesystem::path(h)/".local/share")/"voyager-native-dev-0.20";
  // Read-only discovery: no userDir(), mkdir, writes to Native banks or implicit
  // selection of a source. browse() stages the listing before replacing its view.
  browse(path);target_=target;preview_.reset();bundle_.reset();export_.reset();
 }
 void activate(){
  if(page_==Page::NewStars){
   if(selected_==32){page_=Page::NewSetup;selected_=2;fence();return;}
   uint32_t seed;if(!parseNewSeed(seed))throw std::runtime_error("Invalid galaxy seed");auto a=galaxy::makeGalaxy(seed);const auto&star=a.stars.at(size_t(selected_));
   surface::FreshOrigin next{star.seed,{},catalog::StellarOrigin{seed,selected_}};auto choices=catalog::originChoices(next.seed,next.stellar);
   fresh_=std::move(next);bodyChoices_.swap(choices);page_=Page::NewBodies;selected_=int(bodyChoices_.size());notice_="Origen perfilado NUEVO / no es un salto ni transfiere recursos. Fortalezas excluidas";fence();return;
  }
  if(page_==Page::NewSetup){
   if(selected_==3){uint32_t seed;if(!parseNewSeed(seed))throw std::runtime_error("Invalid galaxy seed");page_=Page::NewStars;selected_=32;notice_="Elige estrella real de galaxia inicial32 / partida independiente / VOLVER predeterminado";fence();return;}
   if(selected_==2){page_=Page::Slots;selected_=target_;fence();return;}
   if(selected_==0){newSeedStep(1);fence();return;}
   uint32_t seed;if(!parseNewSeed(seed))throw std::runtime_error("Semilla: entero entre 0 y 4294967295");
   auto choices=catalog::originChoices(seed);fresh_={seed,{}};bodyChoices_.swap(choices);page_=Page::NewBodies;selected_=int(bodyChoices_.size());notice_="Elige origen real. Recomendado conserva su receta historica; otros: receta completa actual";fence();return;
  }
  if(page_==Page::NewBodies){
   if(selected_==int(bodyChoices_.size())){page_=fresh_.stellar?Page::NewStars:Page::NewSetup;selected_=fresh_.stellar?32:2;fence();return;}
   surface::FreshOrigin next{fresh_.seed,bodyChoices_.at(size_t(selected_)),fresh_.stellar,bool(fresh_.stellar),bool(fresh_.stellar)};auto summary=next.summary();fresh_=std::move(next);newSummary_.swap(summary);page_=Page::NewConfirm;selected_=1;notice_="Se generara SOLO al confirmar. Terreno completo y recursos base; sin stock de otras partidas";fence();return;
  }
  if(page_==Page::NewConfirm){
   if(selected_==1){page_=Page::NewBodies;selected_=int(bodyChoices_.size());fence();return;}
   auto result=slots_.create(target_,fresh_,JourneySlots::Fault::None,replace_);replace_=false;page_=Page::Slots;selected_=target_;notice_.swap(result.message);refresh();fence();return;
  }
  if(page_==Page::ExportBrowse){
   if(selected_==int(entries_.size())+1){export_.reset();page_=Page::Slots;selected_=target_;fence();return;}
   if(selected_==int(entries_.size())){page_=Page::ExportConfirm;selected_=1;notice_="Copia independiente del ultimo registro en disco. No sincroniza recursos entre ramas";fence();return;}
   browse(entries_.at(size_t(selected_)).path,true);return;
  }
  if(page_==Page::ExportConfirm){
   if(selected_==1){export_.reset();page_=Page::Slots;selected_=target_;fence();return;}
   auto result=slots_.exportCopy(*export_,directory_.string());notice_.swap(result.message);export_.reset();page_=Page::Slots;selected_=target_;refresh();fence();return;
  }
  if(page_==Page::Slots){if(selected_==JourneySlots::COUNT+1){quit_=true;return;}if(selected_==JourneySlots::COUNT){refresh();notice_="Listado actualizado";fence();return;}target_=selected_;refresh();
   if(view_[target_].status==JourneySlots::Status::Invalid)throw std::runtime_error("Ranura ocupada o invalida: no se borra, repara desde tu respaldo");
   if(view_[target_].status==JourneySlots::Status::Empty){browse(directory_);return;}
   auto scene=slots_.resume(target_);host_=std::make_unique<JourneyHost>(window_,std::move(scene),sound_,levels_);hostFocus();return;
  }
  if(page_==Page::DeleteConfirm){
   if(selected_==1){page_=Page::Slots;selected_=target_;fence();return;}
   slots_.remove(target_);page_=Page::Slots;selected_=target_;notice_="Ranura "+std::to_string(target_+1)+" eliminada";refresh();fence();return;
  }
  if(page_==Page::Browse){if(selected_==int(entries_.size())){page_=Page::Slots;selected_=target_;fence();return;}auto e=entries_.at(size_t(selected_));if(e.directory)browse(e.path);else prepare(e.path.string());return;}
  if(page_==Page::Entries){if(selected_==int(bundle_->rows.size())){bundle_.reset();page_=Page::Slots;selected_=target_;fence();return;}confirm(JourneySlots::select(*bundle_,size_t(selected_)));return;}
  if(selected_==1){preview_.reset();bundle_.reset();page_=Page::Slots;selected_=target_;fence();return;}
  auto result=slots_.import(target_,*preview_,JourneySlots::Fault::None,replace_);replace_=false;notice_=result.message;preview_.reset();bundle_.reset();page_=Page::Slots;selected_=target_;refresh();fence();
 }
 static JourneyPanel::Rect deskRect(int i){auto r=JourneyDeskLayout::tool(i);return {r.x,r.y,r.w,r.h};}
 void hostFocus(){SDL_Event e{};e.type=SDL_WINDOWEVENT;e.window.windowID=SDL_GetWindowID(window_);e.window.event=focused_?SDL_WINDOWEVENT_FOCUS_GAINED:SDL_WINDOWEVENT_FOCUS_LOST;host_->event(e);}
public:
 JourneyManager(SDL_Window*w,const std::string&root,const std::filesystem::path&browseStart,JourneyAudio::Options sound=JourneyAudio::Options{}):slots_(root),window_(w),sound_(sound),levels_(JourneyAudio::settingsLevels()),directory_(browseStart){SDL_GetWindowSize(w,&width_,&height_);focused_=bool(SDL_GetWindowFlags(w)&SDL_WINDOW_INPUT_FOCUS);devices_.init();refresh();}
 JourneyManager(const JourneyManager&)=delete;JourneyManager&operator=(const JourneyManager&)=delete;
 int fpsLimit202()const{return host_?host_->fpsLimit202():30;}
 void presented(double seconds,double swapMs=-1,bool allowAdaptive=true){if(host_)host_->presented(seconds,swapMs,allowAdaptive);}
 bool quitting()const{return quit_;}bool playing()const{return bool(host_);}bool armed()const{return armed_;}Page page()const{return page_;}int selected()const{return selected_;}
 const std::string&notice()const{return notice_;}const std::vector<Entry>&entries()const{return entries_;}const auto&slots()const{return view_;}const JourneyHost*host()const{return host_.get();}
 void importPath(const std::string&path){
  if(host_)return; // no replace/import while a live owner exists
  export_.reset(); // a dropped/imported source cancels any pending export
  try{refresh();target_=-1;replace_=false;for(int i=0;i<JourneySlots::COUNT;++i)if(view_[i].status==JourneySlots::Status::Empty){target_=i;break;}
   if(target_<0){ //275 dropped import over a VALID slot re-confirms at Confirm
    for(int i=0;i<JourneySlots::COUNT;++i)if(view_[i].status==JourneySlots::Status::Valid){target_=i;replace_=true;break;}
    if(target_<0)throw std::runtime_error("No hay ranuras vacias: ninguna valida elegible para reemplazar");
   }
   prepare(path);}catch(const std::exception&e){notice_=e.what();fence();}
 }
 void event(const SDL_Event&e){
  devices_.event(e);
  if(host_){if(e.type==SDL_DROPFILE&&e.drop.file)SDL_free(e.drop.file);else host_->event(e);return;}
  auto id=SDL_GetWindowID(window_);
  if(e.type==SDL_QUIT){quit_=true;return;}
  if(e.type==SDL_WINDOWEVENT&&e.window.windowID==id){if(e.window.event==SDL_WINDOWEVENT_CLOSE){quit_=true;return;}if(e.window.event==SDL_WINDOWEVENT_FOCUS_LOST||e.window.event==SDL_WINDOWEVENT_MINIMIZED){focused_=false;keys_.fill(false);click_=false;fence();}else if(e.window.event==SDL_WINDOWEVENT_FOCUS_GAINED){focused_=true;fence();}else if(e.window.event==SDL_WINDOWEVENT_RESTORED){focused_=bool(SDL_GetWindowFlags(window_)&SDL_WINDOW_INPUT_FOCUS);fence();}else if(e.window.event==SDL_WINDOWEVENT_SIZE_CHANGED&&e.window.data1>=320&&e.window.data2>=180&&e.window.data1<=16384&&e.window.data2<=16384){width_=e.window.data1;height_=e.window.data2;fence();}}
  if(e.type==SDL_KEYDOWN&&e.key.windowID==id&&!e.key.repeat&&focused_&&armed_&&page_==Page::NewSetup&&selected_==0){
   auto sc=e.key.keysym.scancode;int digit=sc==SDL_SCANCODE_0?0:sc>=SDL_SCANCODE_1&&sc<=SDL_SCANCODE_9?int(sc-SDL_SCANCODE_1)+1:sc==SDL_SCANCODE_KP_0?0:sc>=SDL_SCANCODE_KP_1&&sc<=SDL_SCANCODE_KP_9?int(sc-SDL_SCANCODE_KP_1)+1:-1;
   if(digit>=0){auto next=replaceSeed_?std::string{}:seedText_;if(next.size()<10){next+=char('0'+digit);seedText_.swap(next);replaceSeed_=false;}fence();}
   else if(sc==SDL_SCANCODE_BACKSPACE){if(!seedText_.empty())seedText_.pop_back();replaceSeed_=false;fence();}
  }
  if((e.type==SDL_KEYDOWN||e.type==SDL_KEYUP)&&e.key.windowID==id){auto sc=e.key.keysym.scancode;if(sc>=0&&sc<SDL_NUM_SCANCODES)keys_[sc]=e.type==SDL_KEYDOWN;}
  if((e.type==SDL_MOUSEBUTTONDOWN||e.type==SDL_MOUSEBUTTONUP)&&e.button.windowID==id&&e.button.button==SDL_BUTTON_LEFT){click_=e.type==SDL_MOUSEBUTTONDOWN;mouseX_=e.button.x;mouseY_=e.button.y;}
  if(e.type==SDL_DROPFILE&&e.drop.file){std::string path=e.drop.file;SDL_free(e.drop.file);if(focused_&&(e.drop.windowID==id||!e.drop.windowID))importPath(path);}
 }
 void pump(){SDL_Event e;while(SDL_PollEvent(&e))event(e);SDL_GameControllerUpdate();}
 void frame(double dt,bool physical=true){
  if(!std::isfinite(dt)||dt<=0||dt>1)throw std::runtime_error("Tick de gestor invalido");if(quit_)return;
  if(host_){host_->frame(dt,physical);if(host_->quitting()){host_.reset();SDL_GetWindowSize(window_,&width_,&height_);focused_=bool(SDL_GetWindowFlags(window_)&SDL_WINDOW_INPUT_FOCUS);keys_.fill(false);click_=false;refresh();notice_="Regreso al gestor; la ranura conserva solo lo publicado en disco";fence();device_=-2;}return;}
  if(physical&&focused_){auto*k=SDL_GetKeyboardState(nullptr);for(size_t i=0;i<keys_.size();++i)keys_[i]=k[i];int x,y;click_=SDL_GetMouseState(&x,&y)&SDL_BUTTON_LMASK;mouseX_=x;mouseY_=y;}
  auto pad=devices_.read();if(pad.device!=device_){device_=pad.device;fence();}
  Input in;in.up=keys_[SDL_SCANCODE_UP]||keys_[SDL_SCANCODE_W]||pad.buttons[12]||pad.axes[1]<-.55;in.down=keys_[SDL_SCANCODE_DOWN]||keys_[SDL_SCANCODE_S]||pad.buttons[13]||pad.axes[1]>.55;in.accept=keys_[SDL_SCANCODE_RETURN]||keys_[SDL_SCANCODE_SPACE]||pad.buttons[0];in.back=keys_[SDL_SCANCODE_ESCAPE]||pad.buttons[1];in.refresh=keys_[SDL_SCANCODE_F5]||pad.buttons[3];in.copy=keys_[SDL_SCANCODE_F6]||pad.buttons[2];in.local=keys_[SDL_SCANCODE_F7]||pad.buttons[4];in.fresh=keys_[SDL_SCANCODE_F8]||pad.buttons[5];in.left=keys_[SDL_SCANCODE_LEFT]||pad.buttons[14]||pad.axes[0]<-.55;in.right=keys_[SDL_SCANCODE_RIGHT]||pad.buttons[15]||pad.axes[0]>.55;in.erase=keys_[SDL_SCANCODE_DELETE]||pad.buttons[6];in.click=click_;in.x=mouseX_;in.y=mouseY_;
  bool allNeutral=true;for(bool key:keys_)allNeutral=allNeutral&&!key;for(bool b:pad.buttons)allNeutral=allNeutral&&!b;for(double a:pad.axes)allNeutral=allNeutral&&std::abs(a)<=.18;allNeutral=allNeutral&&!click_;
  if(!focused_){fence();return;}if(!armed_){if(allNeutral)armed_=true;return;}if(in.neutral())return;fence();
  try{
   if(in.back){if(page_==Page::Slots)quit_=true;else{page_=Page::Slots;selected_=std::max(0,target_);replace_=false;preview_.reset();bundle_.reset();export_.reset();}return;}
   if(in.erase&&page_==Page::Slots){removeSelected();return;}
   if(in.fresh){newExpedition();return;}
   if(page_==Page::NewSetup&&selected_==0&&(in.left||in.right)){newSeedStep(in.right?1:-1);return;}
   if(in.local){localSources();return;}
   if(in.copy){prepareExport();return;}
   if(in.up||in.down){selected_=(selected_+(in.down?1:count()-1))%count();return;}
   if(in.refresh){if(page_==Page::Browse||page_==Page::ExportBrowse)browse(directory_,page_==Page::ExportBrowse);else refresh();return;}
   if(in.click){auto pt=JourneyPanel::Layout::fit(width_,height_,0).point(in.x,in.y);if(!pt)return;if((page_==Page::Slots||page_==Page::Browse||page_==Page::Entries)&&deskRect(0).contains(pt->first,pt->second)){localSources();return;}if(page_==Page::Slots&&deskRect(1).contains(pt->first,pt->second)){newExpedition();return;}if(page_==Page::Slots&&deskRect(2).contains(pt->first,pt->second)){prepareExport();return;}if(auto hit=JourneyDeskLayout::hit(pt->first,pt->second,selected_,count())){selected_=*hit;activate();}return;}
   if(in.accept)activate();
  }catch(const std::exception&e){if(page_==Page::ExportConfirm){export_.reset();page_=Page::Slots;selected_=target_;}notice_=e.what();refresh();fence();}
 }
 JourneyDesk desk()const{
  JourneyDesk d;d.page=page_;d.selected=selected_;d.total=count();d.armed=armed_;d.notice=notice_;
  d.title=page_==Page::Slots?"PARTIDAS / EXPEDICIONES":page_==Page::Browse?"IMPORTAR / ELEGIR ARCHIVO":page_==Page::Entries?"IMPORTAR / ENTRADA DEL BANCO":page_==Page::Confirm?"CONFIRMAR IMPORTACION":page_==Page::ExportBrowse?"EXPORTAR / ELEGIR CARPETA":page_==Page::ExportConfirm?"CONFIRMAR COPIA COMPLETA":page_==Page::NewSetup?"NUEVA EXPEDICION / SEMILLA":page_==Page::NewBodies?"NUEVA EXPEDICION / ORIGEN":page_==Page::NewStars?"NUEVA EXPEDICION / ESTRELLA":page_==Page::DeleteConfirm?"CONFIRMAR BORRADO":"CONFIRMAR NUEVA EXPEDICION";
  d.subtitle=page_==Page::NewConfirm?newSummary_:page_==Page::NewSetup?"SEMILLA "+seedText_+" / RANURA "+std::to_string(target_+1):page_==Page::NewStars?"GALAXIA "+seedText_+" / RAMA INDEPENDIENTE":page_==Page::NewBodies?"SISTEMA "+std::to_string(fresh_.seed):page_==Page::DeleteConfirm?slots_.rootPath()+"/"+JourneySlots::name(target_):page_==Page::Slots?slots_.rootPath():(page_==Page::Browse||page_==Page::ExportBrowse)?directory_.string():page_==Page::ExportConfirm&&export_?export_->summary:page_==Page::Entries?bundle_->path:preview_?preview_->summary:"";
  d.lead=page_==Page::NewSetup?"SEMILLA: DIGITOS/BORRAR / IZQ-DER / ENTER +1":page_==Page::NewStars?"CREA OTRA PARTIDA; NO ES UN SALTO":page_==Page::NewBodies?"ORIGEN REAL / NO TRANSFIERE RECURSOS":page_==Page::NewConfirm?(replace_?"LA RANURA "+std::to_string(target_+1)+" SE REEMPLAZA AL CONFIRMAR":"SE GENERA SOLO AL CONFIRMAR"):page_==Page::DeleteConfirm?"BORRADO A MANO / SIN PAPELERA":page_==Page::Slots?"VACIA: IMPORTAR / VALIDA: REANUDAR / SUPR: BORRAR":page_==Page::ExportBrowse?"GUARDAR AQUI / NUNCA REEMPLAZA":page_==Page::ExportConfirm?"COPIA INDEPENDIENTE / ORIGINAL INTACTO":page_==Page::Browse?"SOLO LECTURA / SIN ENLACES SIMBOLICOS":page_==Page::Entries?"ELIGE UNA ENTRADA / ORIGINAL INTACTO":"RANURA VACIA / ORIGINAL INTACTO";
  int first=(selected_/8)*8;for(int i=first;i<std::min(first+8,count());++i){std::string label;bool bad=false;
   if(page_==Page::NewSetup)label=i==0?"SEMILLA "+seedText_+" / IZQ-DER: -1 / +1":i==1?"ELEGIR PLANETA O LUNA (RECETA HISTORICA)":i==2?"CANCELAR (predeterminado)":"ELEGIR ESTRELLA / PERFIL REAL (NUEVA RAMA)";
   else if(page_==Page::NewStars){if(i==32)label="VOLVER (predeterminado)";else{uint32_t seed=0;parseNewSeed(seed);auto star=galaxy::makeGalaxy(seed).stars.at(size_t(i));label=star.id+" / "+star.name+" / "+std::string(1,"KGA"[star.spec])+" / "+(star.port?"CON S0":"SIN S0")+" / semilla "+std::to_string(star.seed);}}
   else if(page_==Page::NewBodies){if(i==int(bodyChoices_.size()))label="VOLVER (predeterminado)";else{surface::FreshOrigin o{fresh_.seed,bodyChoices_[i],fresh_.stellar,bool(fresh_.stellar),bool(fresh_.stellar)};label=(i==0?"RECOMENDADO / ":"")+o.summary();}}
   else if(page_==Page::NewConfirm)label=i==0?(replace_?"CREAR Y REEMPLAZAR RANURA "+std::to_string(target_+1)+" (la actual se descarta)":"CREAR EN RANURA "+std::to_string(target_+1)+" (sin reemplazo)"):"VOLVER (predeterminado)";
   else if(page_==Page::Slots){if(i<JourneySlots::COUNT){label="RANURA "+std::to_string(i+1)+" / "+view_[i].title;if(view_[i].status==JourneySlots::Status::Invalid)bad=true;}else label=i==JourneySlots::COUNT?"ACTUALIZAR LISTADO":"SALIR DEL GESTOR";}
   else if(page_==Page::DeleteConfirm)label=i==0?"BORRAR RANURA "+std::to_string(target_+1)+" / "+view_[target_].title:"CANCELAR (predeterminado)";
   else if(page_==Page::ExportBrowse)label=i==int(entries_.size())?"GUARDAR AQUI / "+directory_.string():i==int(entries_.size())+1?"CANCELAR (predeterminado)":entries_[i].label;
   else if(page_==Page::ExportConfirm)label=i==0?"EXPORTAR JOURNEY COMPLETO (sin reemplazo)":"CANCELAR (predeterminado)";
   else if(page_==Page::Browse)label=i==int(entries_.size())?"VOLVER A RANURAS":entries_[i].label;
   else if(page_==Page::Entries){label=i==int(bundle_->rows.size())?"VOLVER (predeterminado)":"ENTRADA "+std::to_string(i+1)+" / "+bundle_->rows[i].summary;if(i<int(bundle_->rows.size())&&!bundle_->rows[i].error.empty())bad=true;}
   else label=i==0?(replace_?"IMPORTAR Y REEMPLAZAR RANURA "+std::to_string(target_+1)+" (la actual se descarta)":"IMPORTAR A RANURA "+std::to_string(target_+1)+" (sin reemplazo)"):"CANCELAR (predeterminado)";

   if(i==selected_)d.detail=label;d.rows.push_back({i,std::move(label),bad});
  }
  if(page_==Page::ExportConfirm)d.detail=directory_.string();if(page_==Page::Confirm&&preview_)d.detail=preview_->path;if(page_==Page::DeleteConfirm)d.detail=view_[target_].title+(view_[target_].detail.empty()?"":" / "+view_[target_].detail);
  return d;
 }
 void draw(){
  if(host_){host_->draw();return;}int dw,dh;SDL_GL_GetDrawableSize(window_,&dw,&dh);glViewport(0,0,dw,dh);glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,width_,height_,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();glDisable(GL_DEPTH_TEST);glDisable(GL_TEXTURE_2D);glDisable(GL_SCISSOR_TEST);glDisable(GL_BLEND);glClearColor(.025f,.04f,.065f,1);glClear(GL_COLOR_BUFFER_BIT);
  auto layout=JourneyPanel::Layout::fit(width_,height_,0);auto rect=[&](double x,double y,double w,double h,uint32_t c){glColor4ub(c>>24,c>>16,c>>8,c);x=layout.offsetX+x*2*layout.scale;y=layout.offsetY+y*2*layout.scale;w*=2*layout.scale;h*=2*layout.scale;glVertex2d(x,y);glVertex2d(x+w,y);glVertex2d(x+w,y+h);glVertex2d(x,y+h);};
  JourneyText raster(layout.scale*2,layout.offsetX,layout.offsetY,width_,height_,dw,dh);
  auto text=[&](const std::string&s,double x,double y,double w,uint32_t c){raster.draw(JourneyVisual::codepoints(s),x,y,{x,y,w,9},[&](double xx,double yy,double ww,double hh){rect(xx,yy,ww,hh,c);});};
  auto model=desk();glBegin(GL_QUADS);JourneyDesk::draw(model,rect,text);glEnd();
 }

};
inline int journeyMenuEntry(int argc,char**argv){
 SDL_Window*window=nullptr;SDL_GLContext gl=nullptr;int result=0;
 try{std::string root,start,import,hardwarePath;double probeSeconds=0;int frames=0;JourneyAudio::Options sound;
  for(int i=1;i<argc;++i){std::string a=argv[i];auto value=[&](){if(++i>=argc)throw std::runtime_error("Falta valor de opcion");return std::string(argv[i]);};
   if(a=="--hardware-report")hardwarePath=value();else if(a=="--probe-seconds")probeSeconds=hardware::duration(value());else if(a=="--journey-menu")continue;else if(a=="--journey-slots")root=value();else if(a=="--journey-browse")start=value();else if(a=="--journey-import")import=value();else if(a=="--journey-no-audio")sound.enabled=false;else if(a=="--journey-silent")sound.muted=true;else if(a=="--journey-frames"||a=="--journey-volume"){auto v=value();size_t used=0;int n=std::stoi(v,&used);if(used!=v.size()||n<(a=="--journey-volume"?0:1)||n>(a=="--journey-volume"?100:10000))throw std::runtime_error("Valor de opcion invalido");if(a=="--journey-volume")sound.volume=n;else frames=n;}else throw std::runtime_error("Opcion de gestor desconocida: "+a);
  }
  if(!hardwarePath.empty())hardware::Report::destination(hardwarePath);
  if(probeSeconds>0&&(hardwarePath.empty()||frames||!import.empty()))throw std::runtime_error("Manager probe requires --hardware-report, without frame budget/import");
  if(root.empty()){const char*x=std::getenv("XDG_DATA_HOME"),*h=std::getenv("HOME");if((!x||!*x)&&(!h||!*h))throw std::runtime_error("HOME/XDG no configurado");auto base=x&&*x?std::filesystem::path(x):std::filesystem::path(h)/".local/share";std::filesystem::create_directories(base);root=(base/"voyager-native-expeditions").string();}
  if(start.empty()){const char*h=std::getenv("HOME");start=h&&*h?h:std::filesystem::absolute(root).parent_path().string();}
  if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER))throw std::runtime_error(SDL_GetError());SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);window=SDL_CreateWindow(VY_BUILD_TITLE " / Gestor",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI);if(!window)throw std::runtime_error(SDL_GetError());SDL_SetWindowMinimumSize(window,320,180);gl=SDL_GL_CreateContext(window);if(!gl)throw std::runtime_error(SDL_GetError());SDL_GL_SetSwapInterval(1);
  {JourneyManager manager(window,root,start,sound);if(!import.empty())manager.importPath(import);int rendered=0;Uint64 before=SDL_GetPerformanceCounter();PresentationPacer pacing211;PresentationTicks ticks211;int swap211=1;double updatePending211=0;
   std::optional<hardware::Report> report;if(!hardwarePath.empty())report.emplace(window,"journey_manager",frames?"deterministic_frame_budget":probeSeconds>0?"render_only_wall_clock_probe":"interactive");
   while(!manager.quitting()){
    double updateBegin=report?report->elapsed():0;manager.pump();auto now=SDL_GetPerformanceCounter();double dt=double(now-before)/SDL_GetPerformanceFrequency();before=now;
    if(!frames&&probeSeconds==0){auto n=ticks211.take(std::max(0.,dt));for(unsigned i=0;i<n&&!manager.quitting();++i)manager.frame(STEP);}
    if(manager.quitting())break;
    double seconds=double(now)/SDL_GetPerformanceFrequency();int rate=manager.fpsLimit202();
    int interval=frameSwapInterval(rate);if(interval!=swap211){SDL_GL_SetSwapInterval(interval);swap211=interval;}
    if(report)updatePending211+=report->elapsed()-updateBegin;
    if(!frames&&!pacing211.due(seconds,rate)){SDL_Delay(1);continue;}
    double drawBegin=report?report->elapsed():0;manager.draw();
    if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Manager OpenGL error");
    double drawEnd=report?report->elapsed():0;auto swapBegin212=manager.host()&&manager.host()->renderSettings212().adaptive?SDL_GetPerformanceCounter():0;SDL_GL_SwapWindow(window);pacing211.drawn(seconds,rate);
    if(!frames)manager.presented(double(SDL_GetPerformanceCounter())/SDL_GetPerformanceFrequency(),swapBegin212?1000.*double(SDL_GetPerformanceCounter()-swapBegin212)/SDL_GetPerformanceFrequency():-1,probeSeconds==0);
    if(report){report->frame(updatePending211,drawEnd-drawBegin,report->elapsed()-drawEnd);updatePending211=0;}
    if((frames&&++rendered>=frames)||(probeSeconds>0&&report->elapsed()>=probeSeconds))break;
   }
   if(report){exportNewFile(hardwarePath,report->json(window));std::cout<<"HARDWARE_REPORT_WRITTEN=1\n";}
  }
 }catch(const std::exception&e){std::cerr<<"JOURNEY_MANAGER_ERROR "<<e.what()<<'\n';result=1;}
 if(gl)SDL_GL_DeleteContext(gl);if(window)SDL_DestroyWindow(window);SDL_Quit();return result;
}
inline int journeyLaunch(int argc,char**argv){for(int i=1;i<argc;++i)if(std::string(argv[i])=="--journey-menu")return journeyMenuEntry(argc,argv);return journeyEntry(argc,argv);}
} // namespace vy::expedition
