#pragma once
#include "journey_jump_survey.hpp"
#include "journey_surface_chart.hpp"
#include "journey_book.hpp"
#include "journey_destination_scope.hpp"
#include "stellar_chart.hpp"
namespace vy::expedition {
//144 Immutable presentation snapshot; never retains Journey/resource pointers.
//152 Explicit151 origins locate the chart. Historical records remain G00 reference.
// Never a navigation owner, charge debit or jump permission.
struct JourneyAtlas {
 struct Snapshot {std::vector<catalog::Origin>origins;stellar::Chart chart;std::optional<catalog::System> system;JourneyJumpSurvey::Reading reserve;std::vector<std::string>jumpReasons;};
 bool located()const{return data&&bool(data->chart.here);}
 std::string location()const{return located()?"Posicion guardada "+data->chart.atlas->stars[data->chart.from()].id+" / "+origin:"Sin procedencia estelar / referencia G00 / "+origin;}
 std::optional<JourneyJumpSurvey::Quote> quote()const{if(!located())return {};return JourneyJumpSurvey::quote(data->chart.atlas->stars[data->chart.from()],data->chart.star(),data->reserve);}
 std::shared_ptr<const Snapshot> data;int body=0;std::string origin;bool confirming=false;
 std::string jumpReason()const{return located()&&data->chart.selected<data->jumpReasons.size()?data->jumpReasons[data->chart.selected]:"explicit-stellar-origin";}
 bool open()const{return bool(data);}
 bool remote()const{return data&&bool(data->system);}
 struct Source {uint32_t systemSeed;std::string body;std::optional<catalog::StellarOrigin>stellar;};
 static std::optional<Source> source(const Journey&j){
  if(j.phase()==Journey::Phase::Station)return Source{j.station().systemSeed(),j.station().body(),j.station().retainedSurfaceHistory().retainedMeta().origin->stellar};
  std::optional<catalog::Origin> at;
  if(j.phase()==Journey::Phase::Flight)at=j.flight().retainedMeta().origin;
  if(j.phase()==Journey::Phase::Return&&j.returning().arrived())at=j.returning().trajectory().retainedMeta().origin;
  return at?std::optional<Source>{{at->systemSeed,at->body,at->stellar}}:std::nullopt;
 }
 static bool available(const Journey&j){return j.modal().empty()&&bool(source(j));}
 void close(){data.reset();body=0;origin.clear();confirming=false;}
 bool show(const Journey&j){auto at=source(j);if(!at||!available(j))return false;auto next=std::make_shared<Snapshot>();next->origins=j.surfaceOrigins();next->chart.bind(at->stellar?at->stellar->galaxySeed:at->systemSeed);if(at->stellar){catalog::originStar(at->systemSeed,*at->stellar);next->chart.locate(size_t(at->stellar->star));next->reserve=JourneyJumpSurvey::read(j);for(const auto&star:next->chart.atlas->stars)next->jumpReasons.push_back(j.jumpReason(star.id));}origin=at->body;data=std::move(next);body=0;confirming=false;return true;}
 bool signal(const Journey&j,const signals::Key&key){
  if(!key.stellar||!show(j)||!located()||data->chart.atlas->seed!=key.stellar->galaxySeed){close();return false;}
  command(2000+key.stellar->star);command(3);return true;
 }
 // Atomic prepare/publish for allocating interface changes. No mutation of the
 // owner's generation, serial, resources, terrain or discovery ledger.
 void command(int id){
  if(!data)return;
  if(confirming){if(id==8||id==14)confirming=false;return;}
  if(id==13){if(remote()&&jumpReason().empty())confirming=true;return;}
  if(id==0||id==8&&!remote()){close();return;}
  if(remote()){
   if(id==8){auto next=std::make_shared<Snapshot>(*data);next->system.reset();data=std::move(next);body=0;}
   else if(id==1||id==2){auto n=int(data->system->bodies.size());if(n)body=(body+(id==1?-1:1)+n)%n;}
   return;
  }
  auto next=std::make_shared<Snapshot>(*data);auto&c=next->chart;
  if(id>=2000&&id<2032)c.select(size_t(id-2000));
  else if(id==1||id==2)c.move(id==1?-1:1);
  else if(id==4)c.port();else if(id==5)c.showRoute=!c.showRoute;
  else if(id==10)c.select(0);
  else if(id==11)c.first();else if(id==12)c.select(c.from());
  else if(id==3){next->system=located()?surfaceChart(c.star()->seed,catalog::StellarOrigin{c.atlas->seed,int(c.selected)},next->origins):galaxy::systemFor(*c.star());body=0;}
  else if(id==9)c.notice="Solo coordenadas / sin partida";
  else return;
  data=std::move(next);
 }
 std::optional<int>hit(double x,double y)const{
  if(!data||confirming||remote()||!std::isfinite(x)||!std::isfinite(y))return {};x/=2;y/=2;
  // Only map stars and its two direct navigation chevrons. Other controls are
  // shared Panel targets; never leave a legacy invisible hotspot underneath.
  auto hit=data->chart.hit(x,y);if(!hit)return {};
  if(*hit==1||*hit==2||*hit>=2000&&*hit<2032)return hit;
  return {};
 }
 std::string code()const{return data?data->chart.code():std::string{};}
 startup::Canvas render()const{
  startup::Canvas c(480,270);if(!data)return c;
  auto text=[&](const std::string&s,int x,int y,const char*color){startup::uiText(c,s,x,y,color);};
  if(!remote()){
   data->chart.draw(true,[&](double x,double y,double w,double h,const char*color){c.R(x,y,w,h,color);},[&](const std::string&s,int x,int y,const char*color){
    if(y==211)text(located()?"Ubicado / sin salto":"Referencia / no es GPS",x,y,color);else if(y==224)text("Sistema: Enter / A",x,y,color);else text(s,x,y,color);
   });
   c.R(0,0,480,23,"#192f3c");text(located()?"NAVEGACION / POSICION GUARDADA":"CARTA ESTELAR / SOLO CONSULTA",8,8,"#8be1ce");
   c.R(0,242,480,28,"#091722");for(auto b:stellar::Chart::controls()){if(b.command==0||b.command==8)continue;const char*label=b.command==1?"<":b.command==2?">":b.command==4?"PUERTO":b.command==5?"RUTA":b.command==3?"SISTEMA":b.command==9?"CODIGO":"SOL";c.R(b.box.x,b.box.y,b.box.w,b.box.h,"#24404d");text(label,b.box.x+5,b.box.y+6,"#e2eee8");}
  }else{
   auto&s=*data->system;auto&star=*data->chart.star();c.R(0,0,480,270,"#091722");text("SISTEMA / "+star.id+" "+star.name,12,10,"#8be1ce");
   text(confirming?"ARRIBO "+s.start+" / PERFIL INSPECCIONADO NO CAMBIA DESTINO":"Solo consulta / NO VIAJA ni genera terreno",12,24,"#ffd78b");int page=body/8;for(int n=page*8;n<std::min(int(s.bodies.size()),page*8+8);++n){auto&b=s.bodies[n];int y=45+(n%8)*12;if(n==body)c.R(9,y-2,460,11,"#24404d");text(b.id+" / "+b.name+" / "+b.kind+" / R"+std::to_string(b.danger)+(b.id==s.start?" / INICIO":"")+(JourneyDestinationScope::fortress(b)?" / FORTALEZA":""),12,y,JourneyDestinationScope::fortress(b)?"#ffd78b":"#e2eee8");}
   if(body>=0&&body<int(s.bodies.size())){auto&b=s.bodies[body];text(b.type+" / "+b.zone+" / "+std::to_string(b.temperature)+" C / ancho "+std::to_string(b.width),12,151,"#8be1ce");text(JourneyDestinationScope::hasAtmosphere(b)?"Con atmosfera (clasificacion)":"Sin atmosfera (clasificacion)",12,164,"#9db6bc");text("Cuerpo "+std::to_string(body+1)+" / "+std::to_string(s.bodies.size())+" - flechas",12,179,"#e2eee8");}
   // Detail has a compact three-value quote. No unobserved mineral estimate,
   // mandatory return reserve. Permission is revalidated by the live owner.
   if(auto q=quote()){
    text("RI-01 "+std::to_string(q->charge)+" / IDA "+(q->cost?std::to_string(*q->cost):"--")+" / RESTO "+(q->left?std::to_string(*q->left):"--"),12,194,"#8be1ce");
    text(JourneyJumpSurvey::reason(*q),12,207,q->why.empty()?"#8be1ce":"#ffd78b");
    text("TX libre EVA "+std::to_string(data->reserve.evaOre)+" / bodega "+std::to_string(data->reserve.holdOre)+" / local: sin sondear",12,220,"#9db6bc");
    text(confirming?"CONFIRMAR guarda llegada y debita RI-01 una sola vez":jumpReason().empty()?"Salto de ida disponible / SIN reserva obligada de vuelta":"Salto bloqueado / "+jumpReason(),12,233,"#ffd78b");
    text(s.yard?"S0 ordinaria presente / F0 por asedio orbital":"Sin S0 / F0 por asedio orbital",12,246,"#9db6bc");
   }else{
    text(s.yard?"S0: estacion ordinaria de referencia":"Sin estacion ordinaria en el catalogo",12,196,"#9db6bc");text("Fortalezas / F0: asedio orbital y abordaje",12,210,"#ffd78b");text("Sin origen estelar: no se cotiza un salto",12,224,"#9db6bc");text(code(),12,241,"#e2eee8");
   }
  }
  return c;
 }
};
} // namespace vy::expedition
