#pragma once
#include "journey_bench_layout.hpp"
#include "journey_engineering_panel.hpp"
#include "journey.hpp"
#include "alcaudon_model.hpp"
namespace vy::expedition {
//174 Read-only, discarded after paint. No Inventory, owner, quote callback or RNG.
struct JourneyBenchData {
 using V=JourneyBenchLayout::View;
 struct Row {std::string id,title,why;int n=0,max=0,price=0,copper=0,iron=0;double from=0,to=0;bool enabled=false,on=false;};
 V view=V::None;std::vector<Row>rows;size_t selected=0;int soil=0,stone=8,freeSoil=0,freeStone=0,freeIO=0,freeTX=0,load=0;int64_t credits=0;bool less=false,more=false,confirm=false;std::string detail,reason,location,notice;bool receipt=false;reactor::Reading reserve;double millTime=0;alcaudon::Reading ac{};int freeFe=0,freeCu=0;
 bool open()const{return view!=V::None;}
 static bool accepts(const Journey&j){auto m=j.modal();return m=="systems"&&(j.phase()==Journey::Phase::Station||j.phase()==Journey::Phase::Return)||j.phase()==Journey::Phase::Station&&(m=="workbench"||m=="shipyard"||m=="mineralMill");}
 static JourneyBenchData project(const Journey&j,size_t selected=0,int want=4){
  JourneyBenchData d;if(!accepts(j))return d;auto m=j.modal();
  if(m=="systems"){
   auto q=j.chargeQuote();d.reserve=j.phase()==Journey::Phase::Station?j.station().reserve():reactor::reserve(j.returning().resources().state().core);bool fitted=j.phase()==Journey::Phase::Station?j.station().session().yard().state().core.installed:j.returning().resources().state().core.installed;
   d.view=fitted?V::SystemsPower:V::SystemsEmpty;d.freeTX=q.free;d.load=q.n;d.confirm=q.why.empty()&&q.n>0;d.reason=q.why.empty()?"LISTO PARA RECARGAR":engineering148::text(q.why);d.detail=d.reserve.warning.empty()?"RESERVA OPERATIVA":engineering148::text(d.reserve.warning);return d;
  }
  const auto&s=j.station();const auto&yard=s.session().yard();const auto&stock=yard.state();d.credits=stock.work.credits;
  if(m=="workbench"){
   bool env=yard.page()=="env";d.view=env?V::Environment:V::Modules;
   static const char*ids[]={"health","shield","walk","flight","tank","charger","mine"};
   if(env)for(auto id:workshop::CHANNELS){auto q=*workshop::linerQuote(stock.work,id);d.rows.push_back({id,id==std::string("cold")?"FRIO":id==std::string("heat")?"CALOR":"RADIACION",q.why,q.fitted?1:0,1,q.price,0,0,100,25,q.why.empty(),q.fitted});}
   else for(auto id:ids){auto q=*workshop::upgradeQuote(stock.work,id,&stock.eva);d.rows.push_back({id,JourneyServicePanel::name(id),q.why,q.n,q.max,q.price.value_or(0),q.copper,q.iron,q.from,q.to,q.why.empty(),q.n>0});}
   d.selected=std::min(selected,d.rows.size()-1);const auto&q=d.rows[d.selected];d.confirm=q.enabled;
   d.reason=q.why=="evaDone"?"NIVEL MAXIMO":q.why=="eqAlready"?"YA INSTALADO":q.why=="evaShort"?"CREDITOS INSUFICIENTES":q.why=="evaMaterialsShort"?"FALTAN MINERALES LIBRES":"LISTO PARA INSTALAR";
   d.detail=env?JourneyServicePanel::liner(stock,q.id).label:JourneyServicePanel::upgrade(stock,q.id).label;
  }else if(m=="shipyard"){
   bool shrike=yard.page()=="shrike";d.freeFe=reactor::spendable(stock.eva,alcaudon::IRON_ITEM);d.freeCu=reactor::spendable(stock.eva,alcaudon::COPPER_ITEM);d.ac=alcaudon::reading(stock.alcaudon);
   if(shrike){
    d.view=V::Shrike;auto why=alcaudon::alcaudonQuote(stock.eva,&stock.cargo,stock.work.credits,stock.alcaudon.issued,stock.alcaudon.installed,stock.storage).why;d.confirm=why.empty();d.reason=why.empty()?"ENTREGA EL AC-01 A LA MOCHILA":engineering148::text(why);
    d.detail=d.ac.installed?"AC-01 ACOPLADO A ALONDRA":d.ac.issued?"En la cabina elige Instalar":"Instala en cabina desde el pack EVA";
   }else{
    d.view=V::Core;auto q=s.coreQuote();auto rs=yard.reactorState();d.confirm=q.why.empty();d.freeIO=reactor::spendable(stock.eva,4);d.reason=q.why.empty()?"ENTREGA UNA PIEZA A LA MOCHILA":engineering148::text(q.why);d.location=JourneyEngineeringPanel::location(rs);
   }
  }else{
   d.view=V::Mill;auto q=supply::millQuote(stock.eva,catalog::json(want));d.soil=q.soil;d.stone=q.stone;d.freeSoil=q.d;d.freeStone=q.s;d.less=q.ready&&q.soil>q.lo;d.more=q.ready&&q.soil<q.hi;auto offer=JourneyEngineeringPanel::mix(stock,q.soil,yard.visit().millTime);d.confirm=offer.offer.enabled;d.reason=offer.offer.label;d.millTime=yard.visit().millTime;d.detail="8 UNIDADES LIBRES / UN MINERAL";
  }
  return d;
 }
};
}
