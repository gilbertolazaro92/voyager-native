//278 El combate se juega y se cierra desde la pantalla: escena real, asalto real y solo
//las teclas que el cartel ofrece. INTRO o A del mando cierran un resultado, un abordaje
//ya mostrado o el vuelo sin municion; nunca cortan un combate con municion.
#define main sortie250_main
#include "sortie250_tests.cpp"
#undef main
#include "../src/journey_scene.hpp"
#include "../src/sortie_view.hpp"
using S278=expedition::JourneyScene;
static S278::Outcome tick278(S278&s,double dt,S278::Keys k={},pc::Snapshot pad={}){S278::Frame f;f.stamp=s.panel().stamp;f.dt=dt;f.keys=k;f.pad=pad;return s.tick(f);}
static const vy::sortie::Sortie*air278(S278&s){return s.controller().journey().legAir();}
static std::string settled278(S278&s){auto*t=s.controller().journey().legTicket();return t?t->settled:std::string("none");}
//Pierna P4->to con contacto: publica el viaje y deja la escena con el asalto en alarma.
static std::unique_ptr<S278> contact278(const fs::path&dir,const std::string&to){
 {auto c=C250::resume(dir.string());ck250(cmd250(*c,A250::BeginTransit,to).published,"278 leg published");
  if(!c->journey().legTicket()->contact){ck250(cmd250(*c,A250::CancelTransit).published,"278 pacific leg cancelled");ck250(cmd250(*c,A250::BeginTransit,to).published,"278 second leg published");}
  ck250(c->journey().legTicket()->contact,"278 fixture leg carries a contact");}
 auto s=S278::resume(dir.string());s->focus(true);tick278(*s,.025);tick278(*s,.025);
 for(int n=0;n<200&&!air278(*s);++n)tick278(*s,.05);
 ck250(air278(*s)&&air278(*s)->phase=="alert","278 the scene arms the assault by itself");return s;
}
//Pinta el estado vivo; lo que se ve no puede cambiar la partida.
static bool shows278(orbital::SortieView&v,S278&s,const std::string&part){
 const auto&j=s.controller().journey();const auto before=Ar250::encode(j);orbital::SortieInfo i;i.to="P5L0";i.serial=j.legTicket()->serial;i.board=j.legBoard();v.render(*air278(s),i);
 ck250(Ar250::encode(j)==before,"278 painting never changes the save");
 for(auto&l:v.labels)if(l.text.find(part)!=std::string::npos)return true;return false;
}
static void empty278(const fs::path&file){put250(file,craftBoardingAlcaudon(disk250(file)));}
int main(){
 fs::path root;
 try{
  root=fs::temp_directory_path()/("combat278-"+std::to_string(getpid()));fs::remove_all(root);fs::create_directories(root/"a");
  const auto base=root/"a";{Repo250 repo(base.string());ck250(repo.save(*journey250(),"",Repo250::Fault::None).published,"278 fixture published");}
  for(auto*name:{"b","c"})fs::copy(base,root/name,fs::copy_options::recursive);
  S278::Keys enter;enter.enter=true;S278::Keys fire;fire.primary=true;
  {//A Combate con municion: INTRO no lo corta; el resultado se cierra con INTRO y el viaje sigue.
   auto s=contact278(root/"a","P5L0");orbital::SortieView v;
   ck250(shows278(v,*s,"Contacto en ruta")&&shows278(v,*s,"Evitar combate"),"278 contact card on screen");
   tick278(*s,.05,enter);ck250(air278(*s)&&air278(*s)->phase=="alert"&&settled278(*s).empty(),"278 ENTER cannot skip an armed alarm");
   for(int n=0;n<80&&air278(*s)->phase!="fly";++n)tick278(*s,.05);
   ck250(air278(*s)->phase=="fly","278 flight reached through the scene");
   tick278(*s,.05);tick278(*s,.05,enter);ck250(air278(*s)&&air278(*s)->phase=="fly","278 ENTER cannot cut a flight with ammunition");
   for(int n=0;n<4000&&air278(*s)&&air278(*s)->phase=="fly";++n)tick278(*s,.05,fire);
   ck250(air278(*s)&&air278(*s)->phase=="result","278 the fight resolves with the fire key alone");
   const std::string result=air278(*s)->result;ck250(shows278(v,*s,result=="won"?"Ruta despejada":"Casco a cero"),"278 result card matches the model");
   for(int n=0;n<20;++n)tick278(*s,.05,fire);
   ck250(air278(*s)&&settled278(*s).empty(),"278 holding fire never dismisses the result");
   tick278(*s,.05);auto done=tick278(*s,.05,enter);
   ck250(done.result.published&&done.result.durable&&!air278(*s)&&settled278(*s)==result,"278 ENTER settles the real outcome durably");
   for(int n=0;n<80&&s->controller().journey().naturalPassage();++n)tick278(*s,.05);
   ck250(!s->controller().journey().naturalPassage()&&s->controller().journey().orbit()&&s->controller().journey().orbit()->body=="P5L0","278 the trip continues to the destination, as the card says");
  }
  {//B Sin municion: INTRO aborda, la ventana madura y el segundo INTRO cierra el recibo.
   auto s=contact278(root/"b","P5L0");ck250(s->controller().view().dirty,"278 armed leg pending save");
   {S278::Keys save;save.save=true;tick278(*s,.001);auto w=tick278(*s,.001,save);ck250(w.result.durable,"278 F5 during the alarm");}
   s.reset();empty278(root/"b"/"journey.vyjourney");s=S278::resume((root/"b").string());s->focus(true);tick278(*s,.001);tick278(*s,.001);
   orbital::SortieView v;ck250(air278(*s)&&shows278(v,*s,"INTRO / Abordaje"),"278 dry alarm offers boarding only");
   auto go=tick278(*s,.001,enter);ck250(go.result.published&&air278(*s)&&air278(*s)->phase=="boarding","278 ENTER boards when dry");
   tick278(*s,.05);tick278(*s,.05,enter);ck250(air278(*s)&&settled278(*s).empty(),"278 the boarding sequence cannot be cut");
   for(int n=0;n<60;++n)tick278(*s,.05);
   ck250(shows278(v,*s,"Total perdido"),"278 receipt on screen");
   auto done=tick278(*s,.05,enter);ck250(done.result.published&&!air278(*s)&&settled278(*s)=="boarded","278 ENTER closes the receipt");
  }
  {//C El mando tenia fuego pero ninguna orden de cierre: A cubre el mismo recorrido.
   auto s=contact278(root/"c","P5L0");pc::Snapshot idle;idle.device=4;auto a=idle;a.buttons[0]=1;
   for(int n=0;n<80&&air278(*s)->phase!="fly";++n)tick278(*s,.05,{},idle);
   for(int n=0;n<4000&&air278(*s)&&air278(*s)->phase=="fly";++n)tick278(*s,.05,{},a);
   ck250(air278(*s)&&air278(*s)->phase=="result","278 pad fight resolves");const std::string result=air278(*s)->result;
   for(int n=0;n<10;++n)tick278(*s,.05,{},a);
   ck250(air278(*s),"278 holding A never dismisses the result");
   tick278(*s,.05,{},idle);auto done=tick278(*s,.05,{},a);ck250(done.result.published&&!air278(*s)&&settled278(*s)==result,"278 A settles with the pad");
  }
  fs::remove_all(root);std::cout<<"COMBAT278_SCENE_PASS checks="<<ck250n_<<" pointerBits="<<sizeof(void*)*8<<" SCENE_ONLY_NOT_APP_SDL_GL=1\n";return 0;
 }catch(const std::exception&e){std::cerr<<"COMBAT278_SCENE_FAIL "<<e.what()<<'\n';return 1;}
}
