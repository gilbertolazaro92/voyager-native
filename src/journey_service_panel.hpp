#pragma once
#include "yard_economy.hpp"
namespace vy::expedition {
//142 Read-only quotations for the EXISTING owners. No purchase callback, stock
// owner, stored quote, random roll or archive. Commands always revalidate live state.
struct JourneyServicePanel {
 struct Offer {std::string label;bool enabled=false;};
 static const char*name(const std::string&id){
  if(id=="health")return "Vida";if(id=="shield")return "Escudo";if(id=="walk")return "Paso";
  if(id=="flight")return "Vuelo";if(id=="tank")return "Jet";if(id=="charger")return "Cargador";
  if(id=="mine")return "Mineria";if(id=="scrap")return "Chatarra";if(id=="iron")return "Hierro";
  if(id=="gold")return "Oro";if(id=="copper")return "Cobre";if(id=="iolite")return "Iolita";if(id=="termoxita")return "Termoxita";return "Vesperita";
 }
 static std::string factor(double x){return x==1?"1.00":x==1.25?"1.25":"1.50";}
 static Offer upgrade(const supply::State&s,const std::string&id){
  auto q=workshop::upgradeQuote(s.work,id,&s.eva);if(!q)return {"Mejora desconocida",false};
  auto value=[&](double x){return id=="mine"?std::string("x")+factor(x):std::to_string(int(x))+(id=="walk"||id=="flight"?"%":"");};
  std::string label=std::string(name(id))+std::to_string(q->n)+"/"+std::to_string(q->max)+" "+value(q->from);
  if(q->price){label+=">"+value(q->to)+" "+std::to_string(*q->price)+"CR";if(q->copper)label+=" 2Cu";if(q->iron)label+=" 1Fe";}
  else label+=" MAX";
  if(q->why=="evaShort")label+=" -CR";if(q->why=="evaMaterialsShort")label+=" -Cu/Fe";
  return {label,q->why.empty()};
 }
 static Offer liner(const supply::State&s,const std::string&id){
  auto q=workshop::linerQuote(s.work,id);if(!q)return {"Filtro desconocido",false};
  std::string label=id=="cold"?"FR-01 Frio":id=="heat"?"CT-01 Calor":"RD-01 Radiacion";
  label+=q->fitted?" INSTALADO":" "+std::to_string(q->price)+"CR -75%";if(q->why=="evaShort")label+=" -CR";
  return {label,q->why.empty()};
 }
 static Offer kit(const supply::State&s,double sale){
  auto q=supply::shopQuote(s.eva);std::string label="Kit 20IO / libres "+std::to_string(q.avail);
  if(sale>0)label+=" ESPERA";else if(q.why=="ioShort")label+=" -IO";else if(q.why=="ioFull")label+=" SIN HUECO";
  return {label,q.why.empty()&&sale<=0};
 }
 static Offer lot(const supply::State&s,double sale,bool paid){
  auto quote=s;quote.ctx.kind="orbeOre";quote.ctx.saleTime=sale;quote.ctx.page=paid?"receipt":"";
  auto why=supply::lotReason(quote);std::string label="20 Termoxitas / 10CR";
  label+=why=="lotReceipt"?" RECIBIDO":why=="lotShort"?" -CR":why=="lotFull"?" SIN HUECO":why.empty()?"":" ESPERA";
  return {label,why.empty()};
 }
 static Offer metal(const supply::State&s,const std::string&id,double sale){
  auto q=supply::metalQuote(s,id);if(!q)return {"Metal desconocido",false};
  std::string label=std::string(name(id))+" x1 / "+std::to_string(q->price)+"CR / "+std::to_string(q->free)+"L";
  label+=sale>0?" ESPERA":q->why=="orbeNoRoom"?" SIN HUECO":q->why=="orbeNoCash"?" -CR":q->why.empty()?"":" INVALIDO";
  return {label,q->why.empty()&&sale<=0};
 }
 static Offer exchange(const supply::State&s,const std::string&id,double sale,const std::string&batch="all"){
  auto q=supply::exchangeQuote(s.eva,id);if(!q)return {"Canje desconocido",false};
  std::string label=std::string(name(id))+" "+std::to_string(q->free)+"L/"+std::to_string(q->lots)+"CR R"+std::to_string(q->remainder)+" ("+std::to_string(q->cost)+":1)";
  int gain=batch=="one"?1:q->lots;
  bool cap=s.work.credits<0||s.work.credits>workshop::MAX_CREDITS-gain;
  if(sale>0)label+=" ESPERA";else if(cap)label+=" MAXCR";
  return {label,q->lots>0&&!cap&&sale<=0&&(batch=="one"||batch=="all")};
 }
};
} // namespace vy::expedition
