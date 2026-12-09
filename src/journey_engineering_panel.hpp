#pragma once
#include "journey_service_panel.hpp"
#include "journey_engineering_text148.hpp"
namespace vy::expedition {
// Private presentation only. Never rolls the press RNG, mutates live inventory,
// persists an offer, or substitutes for the live command's fixture checks.
struct JourneyEngineeringPanel {
 using Offer=JourneyServicePanel::Offer;
 struct MixOffer {Offer offer; supply::Mix quote;bool fitsTX=false,fitsIO=false;};
 static MixOffer mix(const supply::State&s,int soil,double wait=0){
  auto q=supply::millQuote(s.eva,catalog::json(soil));bool exact=soil>=0&&soil<=8&&q.soil==soil;
  bool tx=false,io=false;
  if(q.ready&&exact){auto next=s.eva;
   if(reactor::removeFree(next,6,q.soil)==q.soil&&reactor::removeFree(next,7,q.stone)==q.stone){auto a=next,b=next;tx=a.add(2,1,true)==1;io=b.add(4,1,true)==1;}}
  std::string label="Tierra "+std::to_string(soil)+" / Piedra "+std::to_string(8-soil);
  label+=!q.ready||!exact?" -MAT":!tx&&!io?" SIN HUECO":tx!=io?" HUECO PARCIAL":" > 1 mineral";
  return {{label,q.ready&&exact&&(tx||io)},q,tx,io};
 }
 static Offer core(const reactor::State&s,const reactor::CoreQuote&q){
  std::string label="RI-01 / 30IO + 20CR";
  label+=q.why=="coreOwned"?" YA DISPONIBLE":q.why=="corePrice"?" -IO/CR":q.why=="coreFull"?" SIN HUECO":"";
  return {label,q.why.empty()};
 }
 static Offer charge(const reactor::ChargeQuote&q){
  return {"Recargar RI-01 +"+std::to_string(q.n)+" / "+std::to_string(q.free)+"L",q.why.empty()&&q.n>0};
 }
 static std::string location(const reactor::State&s){
  if(s.core.installed)return "RI-01 instalado en Alondra.";
  if(s.eva.has(1))return "RI-01 en mochila. Instala en cabina.";
  if(s.cargo.has(1))return "RI-01 en bodega. Retira e instala en cabina.";
  if(auto p=parts::stored(s.storage,1))return "RI-01 en almacen: "+*p;
  return "Entrega: nucleo en mochila; no se instala ni recarga al comprar.";
 }
 static std::vector<std::string> millLines(const supply::State&s,double wait){
  auto q=supply::millQuote(s.eva);return {"RECICLADORA / RC-08", "8 unidades libres por lote. Favoritos y bodega excluidos.",
   "Tierra libre: "+std::to_string(q.d)+" / Piedra libre: "+std::to_string(q.s),
   "Termoxita 50% / Iolita 50%: una unidad por lote.",
   !q.ready?"Faltan materiales no favoritos.":wait>0?"Animacion del ultimo lote. Puedes elegir la siguiente mezcla.":"Elige la mezcla exacta en el panel y confirma.",
   "HUECO PARCIAL: un mineral podria no caber; el lote queda intacto.",
   "Sin coste en creditos. No instala ni recarga RI-01."};
 }
 static std::vector<std::string> coreLines(const reactor::State&s,const reactor::CoreQuote&q){
  return {"TALLER ALONDRA / RI-01", "Coste: 30 iolitas libres + 20 creditos.",
   "Iolita libre: "+std::to_string(reactor::spendable(s.eva,4))+"/30 / Creditos: "+std::to_string(s.credits)+"/20",
   q.why.empty()?"Adquirir entrega una pieza en la mochila.":engineering148::text(q.why),location(s),
   "Instalacion: selecciona el nucleo no favorito en MOCHILA, en cabina.","Reserva inicial: 0. Recarga explicita con termoxita libre a bordo."};
 }
 static std::vector<std::string> systemsLines(const reactor::ChargeQuote&q,const reactor::Reading&r){
  return {engineering148::text("riOre")+": "+std::to_string(q.free),
   q.why.empty()?"Recarga disponible: +"+std::to_string(q.n)+" (1 termoxita = 1 reserva).":engineering148::text(q.why),
   r.warning.empty()?"Reserva sin aviso de carga baja.":engineering148::text(r.warning),
   "Bandas de reserva: "+std::to_string(r.jumps)+"/5. Viajes interestelares no habilitados."};
 }
};
}
