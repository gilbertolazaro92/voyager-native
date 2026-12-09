#include "../src/journey_engineering_panel.hpp"
#include <zlib.h>
#include <iostream>
using namespace vy;using UI=expedition::JourneyEngineeringPanel;
static long checks=0;static void ck(bool b,const char*m){++checks;if(!b)throw std::runtime_error(m);}
int main(){try{
 gzFile f=gzopen("reference/engineering1750-148/oracle.jsonl.gz","rb");ck(bool(f),"148 original1750 oracle");char buf[16384];int rows=0;
 while(gzgets(f,buf,sizeof buf)){auto j=web::Parser{buf}.parse();auto&e=j.get(u"result");auto n=[&](const char16_t*k){return int(j.get(k).number);};auto b=[&](const char16_t*k){return j.get(k).boolean;};auto str=[&](const char16_t*k){return web::narrow(j.get(k).string);};
 if(str(u"kind")=="mill"){
  supply::State s;s.eva.add(6,n(u"d"));s.eva.add(7,n(u"s"));s.eva.slots[15]={6,64,true};auto before=s.eva;auto q=supply::millQuote(s.eva,j.get(u"want"));
  ck(q.d==e.get(u"d").number&&q.s==e.get(u"s").number&&q.lo==e.get(u"lo").number&&q.hi==e.get(u"hi").number&&q.soil==e.get(u"soil").number&&q.stone==e.get(u"stone").number&&q.ready==e.get(u"ready").boolean,"148 all original clamp fields");
  for(int soil=0;soil<=8;++soil){auto o=UI::mix(s,soil);ck(o.offer.enabled==(q.ready&&soil>=q.lo&&soil<=q.hi),"148 only exact available mixes enabled");ck(o.offer.label.size()<=40&&s.eva==before&&s.millCount==0,"148 quote never consumes or advances serial");ck(UI::mix(s,soil,1).offer.enabled==o.offer.enabled,"148 animation is not a new cooldown");}
 }else if(str(u"kind")=="charge"){
  reactor::State s;s.core={b(u"installed"),n(u"charge")};s.cabin.aboard=b(u"aboard");s.cabin.phase="inside";s.eva.add(2,n(u"ore"));for(auto&v:s.eva.slots)if(v)v.favorite=b(u"fav");auto before=s.eva;auto r=reactor::reserve(s.core);auto q=reactor::chargeQuote(s);auto&er=e.get(u"reading");auto&eq=e.get(u"quote");
  ck(r.charge==er.get(u"charge").number&&r.jumps==er.get(u"jumps").number&&r.warning==web::narrow(er.get(u"warning").string),"148 original reserve warnings");for(int k=0;k<5;++k)ck(r.segments[k]==er.get(u"segments").values[k].number,"148 original bands");ck(q.n==eq.get(u"n").number&&q.free==eq.get(u"free").number&&q.why==web::narrow(eq.get(u"why").string),"148 original charge quote exact");auto o=UI::charge(q);ck(o.enabled==q.why.empty()&&o.label.size()<=40&&s.eva==before,"148 charge read only bounded");auto lines=UI::systemsLines(q,r);ck(lines.size()==4&&lines.back().find("no habilitados")!=std::string::npos,"148 reserve is not Galaxy travel permission");if(!q.why.empty())ck(lines[1]==expedition::engineering148::text(q.why),"148 reason translated from live quote");
 }else if(str(u"kind")=="core"){
  reactor::State s;s.eva.add(4,n(u"io"));s.credits=n(u"credits");if(b(u"filled"))for(int k=1;k<16;++k)s.eva.slots[k]={7,64,true};auto owned=str(u"owned");s.core.installed=owned=="installed";if(owned=="eva")s.eva.slots[15]={1,1,true};if(owned=="hold")s.cargo.add(1,1);auto bag=s.eva,hold=s.cargo;auto q=reactor::coreQuote(s);ck(q.why==web::narrow(e.get(u"why").string),"148 original core price/space/owned quote");auto o=UI::core(s,q);ck(o.enabled==q.why.empty()&&o.label.size()<=40&&s.eva==bag&&s.cargo==hold,"148 core read only");ck(UI::coreLines(s,q).size()==7,"148 core resource and location card");
 }else ck(expedition::engineering148::text(str(u"key"),str(u"lang")=="en")==str(u"value"),"148 original ES EN texts verbatim");++rows;
 }gzclose(f);ck(rows==1131,"148 complete independent corpus");
 // Candidate capacity AFTER both debits, without inspecting/rolling the RNG.
 for(int dirt:{4,64})for(int stone:{4,64})for(int partial:{0,2,4}){
  supply::State s;for(auto&v:s.eva.slots)v={7,64,true};s.eva.slots[0]={6,dirt,false};s.eva.slots[1]={7,stone,false};if(partial)s.eva.slots[2]={partial,63,false};auto before=s.eva;auto o=UI::mix(s,4);bool released=dirt==4||stone==4;ck(o.fitsTX==(released||partial==2)&&o.fitsIO==(released||partial==4),"148 capacity after debit, both possible ores independently");ck(o.offer.enabled==(released||partial!=0)&&s.eva==before&&s.millCount==0,"148 no room blocks, partial room warns but no guessed RNG");if(!released&&partial)ck(o.offer.label.find("HUECO PARCIAL")!=std::string::npos,"148 warns outcome-dependent space");
 }
 reactor::State s;s.cargo.slots[31]={1,1,true};ck(UI::location(s).find("bodega")!=std::string::npos,"148 core in protected hold visible");s.eva.slots[0]={1,1,true};ck(UI::location(s).find("mochila")!=std::string::npos,"148 core in protected EVA visible");s.core.installed=true;ck(UI::location(s).find("instalado")!=std::string::npos,"148 installed takes precedence");
 std::cout<<"ENGINEERING148_CPU_CASES_PASS checks="<<checks<<" originalRows="<<rows<<" NO_MUTATION_NO_RNG=1\n";return 0;
 }catch(const std::exception&e){std::cerr<<"ENGINEERING148_CPU_FAIL "<<e.what()<<'\n';return 1;}}
