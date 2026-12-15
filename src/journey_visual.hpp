#pragma once
#include "journey_panel.hpp"
#include "ship_cabin.hpp"
#include "ship_flight_art.hpp"
#include "tree_art.hpp"
#include "journey_ground_view.hpp"
#include "prairie_art.hpp"
#include "sail_art.hpp"
#include "combat_art.hpp"
#include "flora_spatial_index.hpp"
#include <array>
#include <algorithm>
namespace vy::expedition {
//083 Presentation only. No scene/controller mutation, clock, GL object or resource owner.
struct JourneyVisual {
 FloraSpatialIndex treeIndex207,plantIndex207;
 //217/218: claves de presentación de tamaño fijo (antes std::vector<double>
 // temporal por llamada). Mismos campos, orden y comparación exacta; cero heap.
 struct FixedKey{
  static constexpr size_t Max=64;
  std::array<double,Max> v{};uint8_t n=0;bool overflow=false;
  void push(double d){if(n<Max)v[n++]=d;else overflow=true;}
  // Overflow => nunca igual: el peor caso es reconstruir, nunca confundir claves.
  bool same(const FixedKey&o)const{return !overflow&&!o.overflow&&n==o.n&&std::equal(v.begin(),v.begin()+n,o.v.begin());}
 };
 uint64_t articulatedBuilds=0,articulatedHits=0,shipImageBuilds=0,shipImageHits=0,evaBuilds=0,evaHits=0;
 ship::flight_art::ArtStats artStats{};
 struct Camera {
  double x=0,y=0,width=0;
  std::pair<double,double> point(double wx,double wy)const{return {337+wrapDelta(x,wx,width),wy-y};}
 };
 static Camera cameraAt(double x,double y,double vx,double vy,double width){
  if(!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(vx)||!std::isfinite(vy)||!std::isfinite(width)||width<=0)throw std::runtime_error("Invalid visual camera");
  return {wrap(x+std::clamp(vx*.25,-48.,48.),width),y-300+std::clamp(vy*.2,-35.,35.),width};
 }
 static const startup::Glyph*glyph(uint32_t ch){
  if(ch==' ')return nullptr;auto*g=startup::glyph(ch,true);return g?g:startup::glyph('?',true);
 }
 static std::string integer(double value){return std::isfinite(value)&&std::abs(value)<=1e12?std::to_string(static_cast<int64_t>(value)):"--";}
 static Camera camera(const SurfaceFlight&f){
  const auto&s=f.ship();const auto&e=f.passenger();
  // Stateless and bounded look-ahead: independent of render rate and reload.
  // Use shortest wrapped delta for every actor, never interpolate across a seam.
  return cameraAt(s.free()?e.x:s.x,s.free()?e.y:s.y,s.vx,s.vy,f.world().width());
 }
 static Camera camera(const ReturnFlight::SurfaceView&v){auto c=GroundView::from(v);return {c.x,c.y,c.width};}
 static std::vector<uint32_t> codepoints(const std::string&s){
  std::vector<uint32_t>out;out.reserve(s.size());
  for(size_t i=0;i<s.size();){uint8_t b=s[i];if(b<128){out.push_back(b);++i;continue;}
   int n=b>=0xc2&&b<=0xdf?2:b>=0xe0&&b<=0xef?3:b>=0xf0&&b<=0xf4?4:0;uint32_t c=n?b&((1u<<(7-n))-1):0;bool ok=n&&i+size_t(n)<=s.size();
   for(int k=1;k<n&&ok;++k){uint8_t a=s[i+k];if((a&0xc0)!=0x80)ok=false;else c=(c<<6)|(a&63);}
   if(ok&&(c<(n==2?0x80u:n==3?0x800u:0x10000u)||c>0x10ffff||(c>=0xd800&&c<=0xdfff)))ok=false;
   out.push_back(ok?c:uint32_t('?'));i+=ok?size_t(n):1;
  }return out;
 }
 static std::vector<std::vector<uint32_t>> lines(const std::string&s,size_t columns,size_t rows){
  if(!columns||!rows)return {};auto chars=codepoints(s);std::vector<std::vector<uint32_t>>out(1);
  for(size_t i=0;i<chars.size();++i){auto c=chars[i];if(c=='\r')continue;
   if(c=='\n'||out.back().size()==columns){if(out.size()==rows){auto&last=out.back();while(last.size()>columns-std::min(size_t(3),columns))last.pop_back();for(size_t k=0;k<std::min(size_t(3),columns);++k)last.push_back('.');return out;}out.emplace_back();if(c=='\n')continue;}
   out.back().push_back(c<32?' ':c);
  }return out;
 }
 struct Span {int x,y,w;uint32_t rgba;};
 struct Sprite {
  Raster pixels;std::vector<Span>spans;uint64_t revisions=0;
  void set(Raster next){
   if(pixels.w==next.w&&pixels.h==next.h&&pixels.data==next.data)return;
   pixels=std::move(next);spans.clear();
   for(int y=0;y<pixels.h;++y)for(int x=0;x<pixels.w;){auto color=[&](int at){size_t k=(size_t(y)*pixels.w+at)*4;return uint32_t(pixels.data[k])<<24|uint32_t(pixels.data[k+1])<<16|uint32_t(pixels.data[k+2])<<8|pixels.data[k+3];};uint32_t c=color(x);int first=x++;while(x<pixels.w&&color(x)==c)++x;if(c&255)spans.push_back({first,y,x-first,c});}
   ++revisions;
  }
  template<class Rect>void draw(Rect rect,double x,double y,double scale)const{for(const auto&s:spans)rect(x+s.x*scale,y+s.y*scale,s.w*scale,scale,s.rgba);}
 };
 //099 Bounded read-only environment presentation. Keys include all raster
 // inputs, not addresses or tree indices that can alias after reload/cargo copy.
 using FloraKey=std::tuple<int,std::string,int,int,int,double,int,bool>;
 struct Foliage {Sprite sprite;int ax=0,ay=0;uint64_t used=0;};
 std::map<FloraKey,Foliage>foliage;
 botany::Library floraLibrary;
 uint64_t floraAge=0,floraBuilds=0,floraWindUses=0;
 double floraTime=0,floraWind=0;
 static constexpr size_t FLORA_LIMIT=64;
 // Only oak/conifer stages with an actual wind raster need a second cache key.
 // No time or wind amplitude in the key: at most still/breeze, never per frame.
 static bool breeze(const generation::Tree&t,double time,double wind){return botany::canopyKind(t.kind)&&t.kind!="cactus"&&t.phase!=0&&botany::sway(t,time,wind);}
 Foliage&treeImage(const generation::Tree&t,bool forest,bool windy=false){
  windy=windy&&botany::canopyKind(t.kind)&&t.kind!="cactus"&&t.phase!=0;
  if(windy)++floraWindUses;
  FloraKey key{0,t.kind,t.height,t.width,t.phase,t.variant,int(windy),forest};
  auto it=foliage.find(key);if(it==foliage.end()){
   if(foliage.size()>=FLORA_LIMIT){auto old=foliage.begin();for(auto q=foliage.begin();q!=foliage.end();++q)if(q->second.used<old->second.used)old=q;foliage.erase(old);}
   auto image=botany::canopyKind(t.kind)?botany::canopy(floraLibrary,t,forest,windy):botany::fallback(t);
   Foliage f;f.ax=image.ax;f.ay=image.ay;f.sprite.set(std::move(image.image));it=foliage.emplace(key,std::move(f)).first;++floraBuilds;
  }it->second.used=++floraAge;return it->second;
 }
 Foliage&plantImage(const generation::Plant&p){
  FloraKey key{1,p.kind,0,0,0,p.variant,p.x,false};auto it=foliage.find(key);if(it==foliage.end()){
   if(foliage.size()>=FLORA_LIMIT){auto old=foliage.begin();for(auto q=foliage.begin();q!=foliage.end();++q)if(q->second.used<old->second.used)old=q;foliage.erase(old);}
   Foliage f;f.ax=11;f.ay=15;f.sprite.set(landscape::plant(p));it=foliage.emplace(key,std::move(f)).first;++floraBuilds;
  }it->second.used=++floraAge;return it->second;
 }
 template<class Draw>static void wrappedCopies(double cx,double width,double x,double margin,Draw draw){
  if(!std::isfinite(cx+width+x+margin)||width<=0||margin<0||width<16||std::abs(cx)>1e12||std::abs(x)>1e12||margin>1024)throw std::runtime_error("Invalid habitat projection");
  double base=wrap(x,width),left=base+std::floor((cx-base-margin)/width)*width;
  for(double wx=left;wx<=cx+674+margin;wx+=width)if(wx>=cx-margin)draw(wx-cx);
 }
 template<class Rect>void habitatImage(const SurfaceFlight&f,const Camera&camera,Rect rect,double time=0,double wind=0){
  const auto&h=f.habitat();
  habitatImage(f.world(),h.trees,h.plants,h.forest,camera,rect,time,wind);
 }
 template<class Rect>void habitatImage(ReturnFlight::SurfaceView f,const Camera&camera,Rect rect,double time=0,double wind=0){
  const auto&v=f.vegetation();habitatImage(f.world(),v.nativeTrees,v.nativePlants,v.forestTrees,camera,rect,time,wind);
 }
 template<class Rect>void habitatImage(const World&w,const std::vector<generation::Tree>&trees,const std::vector<generation::Plant>&plants,const std::vector<bool>&forest,const Camera&camera,Rect rect,double time=0,double wind=0){
  floraTime=time;floraWind=wind;
  double cx=camera.x-337,cy=camera.y;
  // Repeat wrapped copies on narrow worlds; shortest delta alone omits visible
  // neighbours when the viewport is wider than one circumference.
  auto copies=[&](double x,double y,double margin,auto draw){
   if(y-cy < -32||y-cy>445+520)return;
   wrappedCopies(cx,w.width(),x,margin,[&](double sx){draw(sx,y-cy);});
  };
  const auto*treeCandidates=treeIndex207.tryCandidates(trees,w.width(),cx-520,674+1040);
  for(size_t k=0;k<(treeCandidates?treeCandidates->size():trees.size());++k){size_t i=treeCandidates?(*treeCandidates)[k]:k;const auto&t=trees[i];if(t.cut)continue;
   copies(t.x,t.y,520,[&](double x,double y){auto&image=treeImage(t,forest[i],breeze(t,time,wind));if(x-image.ax>674||x-image.ax+image.sprite.pixels.w<0||y-image.ay>445||y-image.ay+image.sprite.pixels.h<0)return;
    if(botany::canopyKind(t.kind))botany::roots(w,t,[&](int u,int v,RGB c){rect(jr(x)+u,jr(y)+v,1,1,uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|255);});
    image.sprite.draw(rect,jr(x)-image.ax,jr(y)-image.ay,1);
   });
  }
  const auto*plantCandidates=plantIndex207.tryCandidates(plants,w.width(),cx-24,674+48);
  for(size_t k=0;k<(plantCandidates?plantCandidates->size():plants.size());++k){size_t i=plantCandidates?(*plantCandidates)[k]:k;const auto&p=plants[i];if(!p.cut)copies(p.x,p.y,24,[&](double x,double y){auto&image=plantImage(p);image.sprite.draw(rect,jr(x)-image.ax,jr(y)-image.ay,1);});}
  //124 Fluids/frost now belong to the native Host surface-FX passes, never two overlays.
 }
 ship::CabinCompositor cabin;Sprite vessel,actor;
 FixedKey shipKey,actorKey;
 void shipImage(const ship::GroundPose&p,const ship::CabinPose&c,double ramp,bool supports){
  const Raster&body=cabin.get(c);
  FixedKey key;key.push(double(cabin.revision));key.push(p.legL);key.push(p.legR);key.push(p.anchorL);key.push(p.anchorR);key.push(ramp);key.push(double(supports));
  if(supports)for(const auto&point:p.deck){key.push(point[0]);key.push(point[1]);}
  if(key.same(shipKey)){++shipImageHits;return;}
  // Ground renderer is reused unchanged; flight uses the native hull/cabin only,
  // not a fabricated landing pose. Full original articulated flight art remains pending.
  if(supports)vessel.set(ship::render(p,false,320,320,140,128,1,true,&body,ramp));
  else{startup::Canvas image(320,320);image.image(body,14,9);vessel.set(std::move(image.r));}
  shipKey=key;++shipImageBuilds;
 }
 //095 Cache only derived presentation. Exact same pose reuses raster and spans;
 // time participates only while dynamic flames/RCS/compression buzz can change.
 void articulatedImage(const ship::flight_art::Pose&p){
  const auto&body=cabin.get(p.cabin,false);
  (void)body;
  bool moving=p.left>=.035||p.right>=.035||std::abs(p.rcs)>.06||p.engine>.74;
  FixedKey key;key.push(-95);key.push(double(cabin.revision));key.push(moving?p.time:0.);key.push(p.gear);key.push(p.compression);key.push(p.engine);key.push(p.left);key.push(p.right);key.push(p.altitude);key.push(p.vx);key.push(p.rcs);key.push(p.tilt);key.push(p.ramp);key.push(p.legL);key.push(p.legR);key.push(p.anchorL);key.push(p.anchorR);key.push(double(p.deck));
  if(p.deck)for(auto&q:p.points){key.push(q[0]);key.push(q[1]);}
  if(key.same(shipKey)){++articulatedHits;return;}
  ++articulatedBuilds;
  auto image=ship::flight_art::render(p,cabin,&artStats);
  vessel.set(std::move(image));shipKey=key;
 }
 void flightImage(const SurfaceFlight&f){articulatedImage(ship::flight_art::pose(f.world(),f.ship()));}
 // Same default-livery renderer at the real D0 berth. No terrain or fabricated ship flight.
 void dockImage(const yard::Visit&v){
  auto q=v.pose();auto n=[&](const char*k){return q.get(web::u16(k)).number;};
  ship::flight_art::Pose p;p.time=n("time");p.gear=n("gear");p.compression=n("compression");p.engine=n("engine");p.left=p.right=p.engine;p.altitude=n("altitude");p.ramp=n("ramp");
  p.cabin={p.time,n("hatch"),n("pilot"),false,false,false};articulatedImage(p);
 }
 void evaImage(const eva::Pose&p){
  FixedKey key;key.push(p.time);key.push(p.phase);key.push(p.walk);key.push(p.air);key.push(p.fly);key.push(p.thrust);key.push(p.crouch);key.push(p.rise);key.push(double(p.direction));key.push(double(p.lamp));key.push(p.tool);key.push(p.stroke);key.push(double(p.swim));
  if(key.same(actorKey)){++evaHits;return;}
  ++evaBuilds;actor.set(eva::model(p));actorKey=key;
 }
 static std::string guidance(const Journey&j,const JourneyPanel&p){
  if(p.confirming)return "Recuperacion: confirma el descarte o cancela para conservar cambios.";
  if(p.state.blocked)return "Disco bloqueado: conserva el estado local; reintenta guardar o recupera explicitamente.";
  if(!p.state.focused)return "Sin foco: simulacion detenida. Al volver, suelta botones y ejes.";
  if(p.state.paused)return "Pausa: Esc/Start continua; F5/Y guarda sin reanudar.";
  if(p.modal=="beaconLog")return "Parte de campo: pista hacia un emplazamiento real. E/X/B/Enter cierra; F5 guarda; Esc pausa. Sin transferencia de recursos.";
  if(p.modal=="name")return "Placa N01: texto o teclado virtual. Enter firma; Tab / X / B cancela. F5 guarda solo el nombre confirmado. No cuesta recursos.";
  if(p.modal=="locker")return "Armario N01 local: Dep. deposita desde EVA (E); Ret. retira del armario (A). 1 o pila. Proteger bloquea transferencias. Flechas + Enter/A o raton; E/X cierra. F5 guarda.";
  if(p.modal=="passcode")return "Canal del custodio: una respuesta sin pistas. 1/2/3, raton o flechas + Enter/A. Esc pausa; F5 guarda. La defensa y el reloj esperan.";
  if(p.releaseRequired)return "Suelta teclas, botones y ejes antes de la siguiente accion.";
  if(j.surfaceActive()&&p.modal.empty()&&!p.panelFocus){auto v=j.surface();if(v.habitatVisit())return "N01: A/D o stick mover; E / X junto a puertas: esclusa, camarote y salida. E / X a 25 del armario: depositar/retirar. E / X junto a la placa: renombrar; sin curacion.";if(habitat165::at(v.world(),v.habitat()?&*v.habitat():nullptr,v.passenger(),v.access().free()))return "N01 listo: E / X entrar en la esclusa.";if(v.rooms()&&v.rooms()->inside){if(notes200::room(v)&&v.rooms()->inside->flash<=0&&std::abs(v.rooms()->inside->x-beacon::LOG_X)<=19)return "E / X leer el rastro de campo. El rumbo envuelve el horizonte.";if(beacon199::near(v)==beacon199::Event::LogEast||beacon199::near(v)==beacon199::Event::LogWest)return "L-07: E / X leer el parte de campo de B-03.";}if(v.rooms()&&v.rooms()->inside)return "Camara interior: A/D o stick mover; E junto a la puerta salir. C/RB disparar, Q/B cambiar. E junto al cofre: D-12 materiales, L-07 creditos. Canal de custodio: una respuesta.";if(v.selene()&&!v.interior()&&!v.recovery().phase&&v.vital().health>0){auto e=selene201::near(v);if(e!=selene201::Event::None)return e==selene201::Event::Lit?"SELENE: E / X instalar 1 cristal.":e==selene201::Event::Already?"SELENE en linea: E / X consultar.":selene201::text(e);{double d=wrapDelta(v.passenger().x,v.selene()->terminalX,v.world().width());return std::string(v.selene()->seen?"SELENE / ":"ECO / ")+(v.selene()->online?"EN LINEA / ":"BUSCA CRISTAL / ")+(d<0?"OESTE ":"ESTE ")+std::to_string(int(std::round(std::abs(d)/TILE)))+(v.selene()->online?" / BALIZA ACTIVA.":" / C-RB extraer cristal; E-X consola.");}}if(v.beacon()&&!v.recovery().phase&&v.vital().health>0&&v.access().free()){
 auto at=beacon::beaconNear(v.world(),v.beacon()->site,{v.passenger().x,v.passenger().y,true,false,false});if(at){if(*at=="bDig")return "B-03: sensor enterrado. C / RB: retirar el hielo que lo cubre; no perforar su apoyo.";if(*at=="bLift")return "B-03: E / X recuperar el sensor descubierto. No ocupa mochila; pertenece a este mundo.";if(*at=="bFit")return "B-03: E / X montar el sensor recuperado en este mastil.";if(*at=="bMast")return "B-03: mastil sin sensor. Sigue la ladera y desentierra el receptor cercano.";return "B-03 en linea: "+std::string(v.weather().active?"precipitacion activa; proximo cambio en ":"proximo cambio en ")+std::to_string(int(std::ceil(std::max(0.,v.weather().next-v.weather().t))))+" s. E / X consultar.";}}
 if(!v.recovery().phase&&v.ruins())if(auto q=ruins::near(v.world(),*v.ruins(),v.passenger(),v.access().free()))return "Vestigio "+std::string(q->kind=="lab"?"L-07":"D-12")+": E / X entrar en la camara. Cofres D-12 / CR L-07 dentro; canal de custodio de una respuesta.";}
  if(j.phase()==Journey::Phase::Return){const auto&r=j.returning();
   if(!r.arrived())return "Regreso local al planeta de origen. Sin regeneracion durante el transito.";
   if(r.surfaceActive()&&!r.surface().access().aboard())return r.surface().recovery().phase?"Recuperacion del traje en curso. F5 / Y guarda tambien esta fase.":"A-D / stick: caminar. Espacio / A: saltar. W: jet. C / RB / click: herramienta. Q / B: cambiar. E / X: embarcar cerca de nave. F5 / Y guarda.";
   if(r.trajectory().ship().seated())return "Aterrizaje completo. E / X: desembarcar. Espacio / A: despegar. Tab / Back: bodega y sistemas. F5 / Y guarda.";
   return r.trajectory().orbit()?"Orbita actual: guarda con F5 / Y. Tab / Back: naturales pacificos o astillero; Espacio / A aterriza.":"Regreso en nave: Espacio / A aterriza; ejes controlan vuelo. Sin EVA ni saltos. F5 / Y guarda.";
  }
  if(j.phase()==Journey::Phase::Flight){const auto&f=j.flight();const auto&s=f.ship();
   if(s.mooredWreck)return "Nave inmovilizada: esta importacion no permite embarcar.";
   if(f.surfaceActive()&&s.free())return "A-D / stick: caminar. Espacio / A: salto. W: jet. C / RB / click: herramienta. Q / B: modo. E / X: embarcar. F5 / Y guarda.";
   if(!f.surfaceActive()&&ship::accessPhase(s.phase))return "Tab / Back: activar EVA inicial completa. El modo anterior sigue disponible sin activarla.";
   if(s.free())return s.canBoard(f.world(),f.passenger())?"E / X: embarcar. EVA libre y mineria aun no estan en este modo.":"Fuera de alcance: importa junto a la nave o usa la demo. No hay teletransporte ni EVA libre.";
   if(s.seated())return "Espacio / A: encender motores. E / X: salir a superficie.";
   if(s.canNavigate())return p.state.dirty?"Orbita alcanzada: F5 / Y guarda antes de viajar.":"Orbita confirmada: Tab / Back abre panel para elegir el viaje.";
   if(s.phase=="flight")return "W / eje arriba: ascender. A-D / eje horizontal: deriva. Espacio / A: aterrizar.";
   return "Maniobra: "+s.phase+". Espera su final; no se omiten fases.";
  }
  if(j.phase()==Journey::Phase::Transit)return "Transito en curso. El panel permite cancelar tras guardar el estado actual.";
  if(j.phase()==Journey::Phase::Arrival)return p.state.dirty?"Llegada pendiente: F5 / Y guarda primero.":"Tab / Back: acepta la llegada desde el panel. No vuelvas a importar la partida.";
  const auto&s=j.station();const auto&v=s.session().yard().visit();
  if(s.holding())return "Espera segura: panel para volver a entrar en esta misma estacion.";
  if(!p.modal.empty())return "Servicio: "+p.modal+". Tab / Back y Enter / A para elegir; permisos y precios del modelo.";
  if(v.stage=="hold")return "Espacio / A: solicitar captura de la nave.";
  if(v.stage=="berth")return "E / X: salir a cubierta. Espacio / A solicita liberacion cuando proceda.";
  if(v.walk()){auto near=v.near();return near?"E / X: interactuar con "+near->to+". Flechas / eje: caminar.":"Flechas / eje: caminar hasta una puerta o servicio. E / X interactua al acercarte.";}
  return "Maniobra de estacion: "+v.stage+". Espera; el estado real dirige la animacion.";
 }
 static uint32_t terrain(uint8_t tile){static constexpr uint32_t colors[]={0,0x736a50ff,0x7d6555ff,0x556a64ff,0x606c5bff,0x87764fff,0x67768aff,0x527e8cff,0x8b7767ff,0x303746ff};return colors[std::min(size_t(tile),size_t(9))];}
};
} // namespace vy::expedition
