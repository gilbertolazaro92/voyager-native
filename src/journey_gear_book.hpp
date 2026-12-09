#pragma once
#include "journey.hpp"
#include "journey_book.hpp"
#include "journey_gear_text143.hpp"
namespace vy::expedition {
//143 Consultation only. Never stores a resource owner/quote, invokes a purchase,
// marks field-book discoveries read or serializes navigation. AC/ship systems and
// an unimplemented live exposure meter are deliberately NOT represented here.
struct JourneyGearBook {
 bool open=false;int sheet=-1,page=0;
 struct Row {std::string id,title,code,kind,state;int n=0,max=0,price=0;bool capped=false;double from=0,to=0;};
 using Block=std::pair<std::string,std::string>;
 static constexpr int COUNT=10,LINES=12;
 static bool available(const Journey&j){return j.cargoPanelReady()&&j.modal().empty()&&(j.phase()==Journey::Phase::Flight||j.phase()==Journey::Phase::Station||j.phase()==Journey::Phase::Return&&j.returning().arrived());}
 static workshop::Record work(const Journey&j){
  if(j.phase()==Journey::Phase::Station)return j.station().session().yard().state().work;
  if(j.phase()==Journey::Phase::Return)return j.returning().resources().state().work;
  return {}; // Initial Native owner has base capabilities, never paid historical stock.
 }
 void close(){open=false;sheet=-1;page=0;}
 void show(){close();open=true;}
 void choose(int n){if(n>=0&&n<COUNT){sheet=n;page=0;}}
 void back(){if(sheet>=0){sheet=-1;page=0;}else close();}
 static std::string format(const std::string&id,double x){return id=="mine"?std::string("×")+(x==1?"1.00":x==1.25?"1.25":"1.50"):std::to_string(int(x))+(id=="walk"||id=="flight"||id=="tank"?"%":id=="charger"?" disparos":"");}
 static std::string t(const std::string&key,std::initializer_list<std::pair<std::string,std::string>>args={}){
  auto s=gear143::text(key);for(auto&a:args){auto key="{"+a.first+"}";size_t at=0;while((at=s.find(key,at))!=std::string::npos){s.replace(at,key.size(),a.second);at+=a.second.size();}}return s;
 }
 static std::array<Row,COUNT>rows(const workshop::Record&w){
  static const char*ids[]={"health","shield","walk","flight","tank","charger","mine","cold","heat","rad"};
  static const char*titles[]={"evaHealth","evaShield","evaWalkModule","evaFlight","evaTank","evaCharger","evaMining","eqCold","eqHeat","eqRad"};
  std::array<Row,COUNT>out;
  for(int i=0;i<COUNT;++i){auto&r=out[i];r.id=ids[i];r.title=t(titles[i]);
   if(i<7){auto q=*workshop::upgradeQuote(w,r.id);r.code="EVA / 0"+std::to_string(i+1);r.kind="level";r.state=q.n?"on":"off";r.n=q.n;r.max=q.max;r.from=q.from;r.to=q.to;r.capped=!q.price;r.price=q.price.value_or(0);}
   else{auto q=*workshop::linerQuote(w,r.id);r.kind="liner";r.state=q.fitted?"on":"off";r.price=q.price;r.code=i==7?"FR-01":i==8?"CT-01":"RD-01";}
  }return out;
 }
 static std::vector<Block>guide(const workshop::Record&w,int at){
  if(at<0||at>=COUNT)return {};auto r=rows(w)[at];std::vector<Block>b;auto put=[&](const char*k,std::string v){b.emplace_back(t(k),std::move(v));};
  auto money=[&]{put("eqCredits",t("eqTrade",{{"room","A-01"},{"scrap","1"},{"iron","1"},{"copper","2"},{"io","3"},{"th","4"},{"ve","4"}}));};
  if(r.kind=="level"){
   put("eqProgress",t("eqLv",{{"n",std::to_string(r.n)},{"max",std::to_string(r.max)}})+" / "+format(r.id,r.from)+(r.capped?"":" > "+format(r.id,r.to)));
   if(r.capped){put("eqFit",r.id=="mine"?"Los dos niveles ya están montados. No queda nada que comprar.":t("eqComplete"));return b;}
   put("eqWhere",t("eqEvaRoute",{{"room","B-01"}}));
   auto price=t("eqNext",{{"level",std::to_string(r.n+1)},{"price",std::to_string(r.price)}});
   price+=r.id=="mine"?std::string(" + 2 Cu")+(r.n?" + 1 Fe.":"."):" (3 / 6 / 9 CR).";
   put("eqCost",price);put("eqFit",t("eqInstallLevel",{{"name",r.title}}));money();
  }else{
   put("eqWhere",t("eqEnvRoute",{{"room","B-01"}}));put("eqCost",t("eqOnce",{{"price",std::to_string(r.price)}}));
   put("eqFit",r.state=="on"?t("eqPassive"):t("eqInstallLiner",{{"name",r.title}}));
   put("eqRole",t(r.id=="cold"?"eqColdNote":r.id=="heat"?"eqHeatNote":"eqRadNote"));if(r.state!="on")money();
   b.emplace_back("Atenuación nominal","75%: una entrada de 100% equivale a 25% con el filtro. Referencia, NO lectura ambiental actual ni daño.");
  }
  return b;
 }
 struct Line {std::string text;bool heading=false;};
 //146 Native addendum: original137/1750 eqTrade text remains verbatim in guide().
 // Display alongside it, not as an edit to the archived translation oracle.
 static const char* goldAddendum(){return "ORBE A-01: oro libre 1 unidad = 1 CR. Canje UNO/TODOS; favoritos y bodega no se gastan. TODOS se rechaza entero si supera el saldo maximo.";}
 static std::vector<Line>lines(const workshop::Record&w,int at){std::vector<Line>out;for(auto&b:guide(w,at)){out.push_back({b.first,true});for(auto&line:startup::BookUI::words(b.second,422))out.push_back({line,false});}if(at>=0&&at<COUNT){out.push_back({"Canje / base 1.7.50",true});for(auto&line:startup::BookUI::words(goldAddendum(),422))out.push_back({line,false});}return out;}
 int pages(const workshop::Record&w)const{return std::max(1,int((lines(w,sheet).size()+LINES-1)/LINES));}
 void turn(const workshop::Record&w,int delta){page=std::clamp(page+delta,0,pages(w)-1);}
 startup::Canvas render(const workshop::Record&w)const{
  startup::Canvas c(480,270);c.R(0,0,480,270,"#0c1c27");startup::BookUI::plate(c,{20,4,440,260},"#15252e","#50626b");
  auto text=[&](const std::string&s,int x,int y,const char*col){startup::uiText(c,s,x,y,col);};
  text("CUADERNO EVA / SOLO CONSULTA",30,14,"#a8e5c6");text("Estado actual / "+std::to_string(w.credits)+" CR",30,27,"#aeb9c0");auto list=rows(w);
  if(sheet<0){
   text("Mejoras del traje",30,45,"#a8e5c6");text("Proteccion ambiental",257,45,"#a8dcea");
   for(int i=0;i<COUNT;++i){auto&r=list[i];int x=i<7?30:257,y=63+(i<7?i:i-7)*24;
    text(r.title,x,y,r.state=="on"?"#a8e5c6":"#aeb9c0");text(i<7?r.code+"  "+std::to_string(r.n)+"/"+std::to_string(r.max):r.code+" / "+t(r.state=="on"?"eqOn":"eqOff"),x,y+10,"#f4e8cb");
   }text("Elige una ficha en el panel derecho.",30,239,"#ffc08b");
  }else if(sheet<COUNT){auto&r=list[sheet];text(r.title+" / "+r.code,30,45,"#f4e8cb");text(t(r.state=="on"?"eqOn":"eqOff")+(r.kind=="level"?" / "+std::to_string(r.n)+"/"+std::to_string(r.max):""),30,57,"#a8e5c6");
   auto content=lines(w,sheet);int p=std::clamp(page,0,pages(w)-1);for(int i=0;i<LINES&&p*LINES+i<int(content.size());++i){auto&line=content[p*LINES+i];text(line.text,line.heading?30:34,77+i*12,line.heading?"#ffc08b":"#f4e8cb");}
   text("Pagina "+std::to_string(p+1)+" / "+std::to_string(pages(w))+" - flechas o panel",30,239,"#aeb9c0");
  }return c;
 }
};
} // namespace vy::expedition
