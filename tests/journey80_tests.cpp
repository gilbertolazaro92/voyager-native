//080 Scene contract suite, executed by the journey80 target. Assertions describe the
// production scene/panel contracts (startup fence, hidden contextual panel, disabled
// UI fencing, real UI paths for travel/shop/bench, baked fixtures native24-29).
#include "../src/journey_scene.hpp"
#include "station75_support.hpp"
#include <filesystem>
namespace fs=std::filesystem;
using Scene80=expedition::JourneyScene;
using Panel80=expedition::JourneyPanel;
using Controller80=expedition::JourneyController;
using Phase80=expedition::Journey::Phase;
using Action80=Controller80::Action;
using Fault80=Controller80::Fault;
using Kind80=Panel80::Kind;
static std::string bytes80(const Scene80&s){return expedition::JourneyArchive::encode(s.controller().journey());}
static Scene80::Outcome tick80(Scene80&s,Scene80::Keys keys={},double dt=.025,Scene80::Pointer mouse={},pc::Snapshot pad={}){
 Scene80::Frame f;f.stamp=s.panel().stamp;f.dt=dt;f.keys=keys;f.mouse=mouse;f.pad=pad;return s.tick(f);
}
static void arm80(Scene80&s){if(s.panel().releaseRequired){tick80(s);ck(!s.panel().releaseRequired,"neutral scene sample clears local release without model tick");}}
static size_t index80(const Panel80&p,Kind80 kind,Action80 action=Action80::ClosePanel,const std::string&id="",int soil=4,const std::string&batch=""){
 for(size_t i=0;i<p.buttons.size();++i){const auto&b=p.buttons[i];if(b.kind==kind&&(kind==Kind80::Game?(b.action==action&&b.id==id&&b.soil==soil&&(batch.empty()||b.batch==batch)):(id.empty()||b.id==id)))return i;}
 throw std::runtime_error("Expected scene action not offered kind="+std::to_string(int(kind))+" action="+std::to_string(int(action))+" id="+id+" phase="+std::to_string(int(p.state.phase))+" modal="+p.modal+" confirming="+std::to_string(p.confirming));
}
static Scene80::Outcome choose80(Scene80&s,Kind80 kind,Action80 action=Action80::ClosePanel,const std::string&id="",Fault80 fault=Fault80::None,int soil=4,const std::string&batch=""){
 arm80(s);auto p=s.panel();auto i=index80(p,kind,action,id,soil,batch);ck(p.buttons[i].enabled,"prepared UI action enabled");auto out=s.activate(p.stamp,i,fault);
 if(kind==Kind80::Game&&out.kind==Scene80::Kind::Interface)ck(out.result.code==Controller80::Code::Applied||out.result.published,"service/boundary reached actual model rather than a silent refusal");return out;
}
static void advance80(Scene80&s,double duration,double x=0,double y=0,bool a=false,bool b=false){
 arm80(s);bool first=true;
 while(duration>1e-10){Scene80::Keys k;k.left=x<0;k.right=x>0;k.up=y<0;k.down=y>0;k.primary=first&&a;k.context=first&&b;
  double dt=std::min(.25,duration);tick80(s,k,dt);duration-=dt;first=false;}
}
struct Deck80 {
 Scene80&s;
 const yard::Session&session()const{return s.controller().journey().station().session();}
 void close(){if(!session().yard().modal().empty())choose80(s,Kind80::Game,Action80::ClosePanel);}
 std::string step(double dt,double x,bool a,bool b){advance80(s,dt,x,0,a,b);return {};}
};
static void write80(const fs::path&path,const std::string&bytes){std::ofstream f(path,std::ios::binary|std::ios::trunc);ck(bool(f),"own test record open");f<<bytes;}
int main(){try{
 static_assert(std::is_same_v<decltype(std::declval<const Scene80&>().controller()),const Controller80&>);
 auto root=fs::path("qa")/("journey80-temp-"+std::to_string(getpid()));ck(!fs::exists(root),"fresh own scene test directory");fs::create_directories(root);
 // Half-open geometry, letterboxing, paginated action hit testing and bounds.
 for(auto wh:{std::pair<int,int>{960,540},{1280,720},{1024,768},{320,180}}){
  auto l=Panel80::Layout::fit(wh.first,wh.second,12);auto r=Panel80::Layout::row(0);
  auto hit=l.hit(l.offsetX+(r.x+1)*l.scale,l.offsetY+(r.y+1)*l.scale,24);
  ck(hit&&*hit==10,"scrolled physical pointer maps through exact same layout");
  ck(!r.contains(r.x+r.w,r.y)&&!r.contains(r.x,r.y+r.h),"half-open edges cannot double activate rows");
  ck(!l.hit(l.offsetX+675*l.scale,l.offsetY+200*l.scale,24),"padding consumes UI but offers no command");
 }
 bad([]{Panel80::Layout::fit(0,540,0);});bad([]{Panel80::Layout::fit(960,17000,0);});
 int tours=0;
 for(int version=24;version<=29;++version){
  auto dir=root/("v"+std::to_string(version));fs::create_directory(dir);auto s=Scene80::create(dir.string(),doorstep(native(version)));
  auto start=bytes80(*s);auto p=s->panel();ck(p.releaseRequired&&!p.buttons[0].enabled&&!p.credits,"startup fences all UI, unknown credits not fabricated as zero");
  auto paint=p.paint();ck(paint.empty(),"hidden contextual panel paints nothing at startup");
  Scene80::Keys held;held.context=true;tick80(*s,held);ck(bytes80(*s)==start&&s->panel().releaseRequired,"held startup context never boards");
  arm80(*s);ck(bytes80(*s)==start&&!s->controller().view().dirty,"release frame does not advance world");
  auto stale=s->panel().stamp;tick80(*s);auto dirty=bytes80(*s);
  Scene80::Frame old;old.stamp=stale;old.dt=.1;old.keys.context=true;
  ck(s->tick(old).kind==Scene80::Kind::Rejected&&bytes80(*s)==dirty,"duplicate UI/frame ticket cannot replay");
  auto invalid=old;invalid.stamp=s->panel().stamp;invalid.dt=0;auto beforeInvalid=s->panel().stamp;bad([&]{s->tick(invalid);});
  ck(s->panel().stamp.revision==beforeInvalid.revision&&bytes80(*s)==dirty,"invalid framing fails before ticket/model mutation");
  invalid.dt=.1;invalid.pad.buttons[0]=true;bad([&]{s->tick(invalid);});
  ck(bytes80(*s)==dirty,"absent pad cannot inject phantom buttons");
  // Disabled reload and empty UI consume pointer plus any simultaneous keyboard
  // primary, with a mandatory release before a drag can cross to the world.
  // El panel experimental lo abre la app desde la PAGINA Experimental del menu de
  // pausa (ver journey_host): unpause + panelFocus, hojas cerradas. Tab pertenece
  // al inventario y no sirve aqui. Las filas llevan targets packed (480x270 doblado).
  s->experimental();arm80(*s);ck(s->panel().panelFocus,"experimental action sheet opens");
  p=s->panel();auto reload=index80(p,Kind80::Reload);auto rect=p.layout.targets[reload];
  auto openPanel=bytes80(*s); // abrir la hoja no toca el modelo
  Scene80::Pointer mouse{true,true,false,rect.x+1,rect.y+1,0};Scene80::Keys primary;primary.primary=true;
  tick80(*s,primary,.025,mouse);ck(bytes80(*s)==openPanel&&s->panel().releaseRequired,"disabled UI click fences simultaneous world input");
  mouse.x=100;tick80(*s,primary,.025,mouse);ck(bytes80(*s)==openPanel,"drag out cannot become primary in world");arm80(*s);
  // La sesion aun esta limpia; ensucia el mundo con la EVA inicial real antes del
  // tramo de guardado fallido (Checkpoint exige sesion sucia para estar habilitado).
  choose80(*s,Kind80::Game,Action80::ActivateInitialSurface);dirty=bytes80(*s);
  auto io=choose80(*s,Kind80::Checkpoint,Action80::ClosePanel,"",Fault80::MidWrite);
  ck(io.kind==Scene80::Kind::Failure&&s->controller().view().blocked&&bytes80(*s)==dirty,"failed panel save retains local owner");
  arm80(*s);tick80(*s,held);ck(bytes80(*s)==dirty,"blocked scene does not simulate");
  ck(choose80(*s,Kind80::Checkpoint).result.published&&!s->controller().view().blocked,"panel retry persists same result without replay");
  arm80(*s);s->pause(true);arm80(*s);auto paused=bytes80(*s);tick80(*s,held,.5);ck(bytes80(*s)==paused,"paused UI frame never ticks gameplay");
  ck(choose80(*s,Kind80::Resume).kind==Scene80::Kind::Interface,"resume reachable while paused");arm80(*s);
  s->focus(false);tick80(*s,held,.5);s->focus(true);tick80(*s,held);ck(bytes80(*s)==paused&&s->panel().releaseRequired,"focus regain requires full release");arm80(*s);
  // All physical pad buttons/axes participate in release, including unused right
  // stick. Switching IDs invalidates queued tickets without fake focus changes.
  pc::Snapshot pad;pad.device=100;pad.buttons[0]=true;tick80(*s,{},.025,{},pad);
  ck(s->panel().releaseRequired&&s->controller().view().focused,"device attach fences without toggling focus");
  pad.buttons.fill(false);pad.axes[2]=.8;tick80(*s,{},.025,{},pad);ck(s->panel().releaseRequired,"unused held axis also prevents arming");
  pad.axes.fill(0);tick80(*s,{},.025,{},pad);ck(!s->panel().releaseRequired,"pad neutral arms");
  pad.device=101;tick80(*s,{},.025,{},pad);ck(s->panel().releaseRequired,"pad replacement fences even neutral device");
  tick80(*s,{},.025,{},pad);tick80(*s);ck(s->panel().releaseRequired,"device detach fences");arm80(*s);
  // La hoja experimental sigue abierta; "Mochila" abre el inventario por el camino
  // real de UI, Tab lo cierra (Tab pertenece al inventario). La navegacion del
  // inventario no mueve tripulacion ni avanza transito; el mundo solo vuelve tras soltar.
  auto beforePanel=bytes80(*s);choose80(*s,Kind80::CargoOpen);ck(s->panel().cargoOpen&&bytes80(*s)==beforePanel,"Mochila opens inventory without touching the world");
  Scene80::Keys down;down.down=true;tick80(*s,down);ck(bytes80(*s)==beforePanel,"inventory navigation leaves world and transit untouched");
  tick80(*s);Scene80::Keys tab;tab.tab=true;tick80(*s,tab);ck(!s->panel().cargoOpen&&s->panel().releaseRequired,"Tab closes inventory only behind release");arm80(*s);
  // Explicit discard has its own two-button context and defaults to cancel.
  tick80(*s);auto local=bytes80(*s);choose80(*s,Kind80::AskDiscard);p=s->panel();
  ck(p.confirming&&p.buttons.size()==2&&p.selected==1,"destructive dialog defaults to cancel");
  auto askStamp=p.stamp;arm80(*s);ck(s->activate(askStamp,0).kind==Scene80::Kind::Rejected&&bytes80(*s)==local,"queued pre-release confirm is stale");
  choose80(*s,Kind80::CancelDiscard);ck(!s->panel().confirming&&bytes80(*s)==local,"cancel never reloads or drops pending state");
  auto path=dir/expedition::JourneyCodec::FILE_NAME;std::ifstream current(path,std::ios::binary);std::string disk((std::istreambuf_iterator<char>(current)),{});current.close();
  choose80(*s,Kind80::AskDiscard);write80(path,"corrupt");
  auto failed=choose80(*s,Kind80::ConfirmDiscard);ck(failed.kind==Scene80::Kind::Failure&&s->controller().view().blocked&&bytes80(*s)==local,"failed explicit recovery preserves valid owner");
  write80(path,disk);choose80(*s,Kind80::AskDiscard);ck(choose80(*s,Kind80::ConfirmDiscard).result.code==Controller80::Code::Reloaded,"successful confirmed recovery replaces only from valid current record");
  ck(bytes80(*s)==disk&&!s->controller().view().dirty&&s->panel().releaseRequired,"recovery fences old input and removes pending changes only explicitly");
  // Physical travel through the actual079 controller, not direct mutable setup.
  advance80(*s,.025,0,0,false,true);
  for(int n=0;n<1000&&!s->controller().journey().flight().ship().seated();++n)advance80(*s,.025);
  ck(s->controller().journey().flight().ship().seated(),"scene physical boarding");advance80(*s,.025,0,0,true,false);
  for(int n=0;n<2500&&!s->controller().journey().flight().ship().canNavigate();++n)advance80(*s,.025,0,-1);
  ck(s->controller().journey().flight().ship().canNavigate(),"scene physical ascent");
  if(version==24){p=s->panel();ck(std::none_of(p.buttons.begin(),p.buttons.end(),[](auto&b){return b.action==Action80::BeginTransit;}),"unlinked native24 has no fabricated destination button");choose80(*s,Kind80::Checkpoint);++tours;continue;}
  auto system=catalog::makeSystem(s->controller().journey().flight().orbit()->systemSeed);auto destination=system.yard->id;
  p=s->panel();ck(p.buttons[index80(p,Kind80::Game,Action80::BeginTransit,destination)].enabled,"dirty ascent may travel; UI relies on auto-save before departure");
  ck(choose80(*s,Kind80::Game,Action80::BeginTransit,destination).result.published,"travel auto-saves pending changes and departs through existing owner/token");
  advance80(*s,1.7);ck(s->controller().view().phase==Phase80::Arrival&&s->controller().view().dirty,"scene reaches pending arrival not fabricated station");
  //238 xdc: llegada a pantalla completa, sin botones. La frontera de la
  //escena acepta el aterrizaje en el siguiente tick neutro (sin Enter ni
  //clic); la frontera autoguarda y publica la fase Estacion en un solo gesto.
  //238 xdc: llegada a pantalla completa, sin botones. Tras el fence del cruce
  //hace falta un tick neutro para re-armar; el siguiente tick acepta en la frontera.
  arm80(*s);
  auto arrival=tick80(*s);
  ck(arrival.result.published&&s->controller().view().phase==Phase80::Station,"scene auto-accepts and persists real arrival through the boundary");
  Deck80 deck{*s};ck(!deck.session().departureReady(),"initial station hold is not a completed departure");capture(deck);enter(deck,"A-01");
  ck(s->panel().modal=="shop","HUD follows real fixture modal");choose80(*s,Kind80::Game,Action80::ExchangeOpen);
  auto sale=choose80(*s,Kind80::Game,Action80::Recycle,"scrap",Fault80::None,4,"all");ck(sale.result.amount==64,"actual resources sold once through scene UI");
  auto afterSale=state(deck.session());auto duplicate=s->panel().stamp;
  ck(s->activate(duplicate,index80(s->panel(),Kind80::Game,Action80::Recycle,"scrap")).kind==Scene80::Kind::Rejected,"held/release-required UI cannot repeat economic action");
  choose80(*s,Kind80::Checkpoint);ck(state(deck.session())==afterSale,"save does not replay sale");
  // La mesa de canje solo expone lote/accion para la fila seleccionada: primero hay
  // que elegir la fila IRON (camino real de UI) y despues vender.
  choose80(*s,Kind80::TradeRow,Action80::ClosePanel,"iron");
  choose80(*s,Kind80::Game,Action80::Recycle,"iron");
  choose80(*s,Kind80::Game,Action80::ExchangeClose);choose80(*s,Kind80::Game,Action80::VendKit);
  enter(deck,"B-01");for(auto id:workshop::BRANCHES){choose80(*s,Kind80::BenchRow,Action80::ClosePanel,id);choose80(*s,Kind80::Game,Action80::Upgrade,id);}
  choose80(*s,Kind80::Game,Action80::EnvironmentOpen);for(auto id:workshop::CHANNELS){choose80(*s,Kind80::BenchRow,Action80::ClosePanel,id);choose80(*s,Kind80::Game,Action80::Liner,id);}
  choose80(*s,Kind80::Game,Action80::EnvironmentClose);enter(deck,catalog::recyclerRoom(visit(deck).def()));
  auto mill=choose80(*s,Kind80::Game,Action80::Mill,"",Fault80::None,4);ck(mill.result.mill.error.empty(),"bounded mill choice routed");
  enter(deck,"M-01");choose80(*s,Kind80::Game,Action80::BuyCore);release(deck);
  ck(deck.session().departureReady(),"read-only completion view observes legitimate physical release");
  choose80(*s,Kind80::Checkpoint);choose80(*s,Kind80::Game,Action80::AcceptDeparture);auto settled=bytes80(*s);arm80(*s);tick80(*s);
  ck(bytes80(*s)==settled&&!s->controller().view().dirty,"settled hold does not run services/physics");
  choose80(*s,Kind80::Game,Action80::DockAgain);ck(s->controller().journey().station().visitNumber()==2,"repeat visit consumes same current owner");
  choose80(*s,Kind80::Checkpoint);auto resumed=Scene80::resume(dir.string());ck(bytes80(*resumed)==bytes80(*s)&&resumed->panel().releaseRequired,"restart does not reuse UI tickets or input state");
  auto beforeResize=bytes80(*resumed);resumed->resize(1024,768);ck(resumed->panel().releaseRequired&&bytes80(*resumed)==beforeResize,"resize changes layout/input only");++tours;
 }
 fs::remove_all(root);std::cout<<"JOURNEY80_CPU_PASS tours="<<tours<<" checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" SCENE_ADAPTER_ONLY_NOT_APP_SDL_GL_OR_HARDWARE=1\n";
}catch(const std::exception&e){std::cerr<<"JOURNEY80_FAIL "<<e.what()<<'\n';return 1;}}
