#include "../src/journey_service_panel.hpp"
#include <iostream>
#include <zlib.h>
using namespace vy;
static long checks=0;static void ck(bool b,const char*m){++checks;if(!b)throw std::runtime_error(m);}
using UI=expedition::JourneyServicePanel;
int main(){try{
 gzFile f=gzopen("reference/services137-142/oracle.jsonl.gz","rb");ck(bool(f),"142 independent original137");char buf[8192];int rows=0;
 while(gzgets(f,buf,sizeof buf)){auto j=web::Parser{buf}.parse();auto&e=j.get(u"result");int rank=int(j.get(u"n").number),bits=int(j.get(u"bits").number);std::string id=web::narrow(j.get(u"id").string);supply::State s;s.work.credits=int(j.get(u"credits").number);s.work.levels.fill(rank);s.work.mine=std::min(2,rank);s.eva.add(12,4);s.eva.add(13,1);auto bag=s.eva;for(int k=0;k<3;k++)s.work.env[k]=bits&(1<<k);auto original=web::stringify(workshop::json(s.work));bool liner=workshop::channel(id)>=0;auto offer=liner?UI::liner(s,id):UI::upgrade(s,id);auto why=web::narrow(e.get(u"why").string);ck(offer.enabled==why.empty(),"142 enable exactly original quote");ck(offer.label.size()<=40,"142 labels fit native row");
 if(liner){auto q=*workshop::linerQuote(s.work,id);ck(q.fitted==e.get(u"fitted").boolean&&q.price==e.get(u"price").number,"142 original liner price/state");ck((offer.label.find("INSTALADO")!=std::string::npos)==q.fitted,"142 installed status visible");}
 else{auto q=*workshop::upgradeQuote(s.work,id);ck(q.n==e.get(u"n").number&&q.max==e.get(u"max").number&&q.from==e.get(u"from").number&&q.to==e.get(u"to").number,"142 original upgrade range/effect");ck(bool(q.price)==(e.get(u"price").type!=catalog::J::Null),"142 original cap");ck((offer.label.find("MAX")!=std::string::npos)==!q.price,"142 MAX shown only at cap");if(q.price)ck(offer.label.find(std::to_string(*q.price)+"CR")!=std::string::npos,"142 exact price visible");}
 ck(web::stringify(workshop::json(s.work))==original&&s.eva==bag,"142 quotation pure");++rows;
 }gzclose(f);ck(rows==3200,"142 all original quotes");
 for(int free:{0,1,2,3,19,20,21,64,1000})for(bool favorite:{false,true})for(double wait:{0.,.001,2.1}){
 supply::State s;s.eva.add(4,free);s.eva.slots[15]={4,64,true};s.work.credits=20;if(favorite)for(auto&q:s.eva.slots)if(q)q.favorite=true;auto stock=s.eva;auto q=supply::shopQuote(s.eva);auto offer=UI::kit(s,wait);ck(offer.enabled==(q.why.empty()&&wait<=0),"142 kit affordability/full/favorites/cooldown follows model");ck(offer.label.size()<=40&&s.eva==stock,"142 kit read-only bounded");
 for(auto&item:supply::EXCHANGE_ITEMS){s.eva=Inventory{};s.eva.add(item.item,free);s.eva.slots[15]={item.item,64,true};if(favorite)for(auto&v:s.eva.slots)if(v)v.favorite=true;auto before=s.eva;auto x=*supply::exchangeQuote(s.eva,item.id);auto o=UI::exchange(s,item.id,wait);ck(o.enabled==(x.lots>0&&wait<=0),"142 exchange free lots and cooldown exact");ck(o.label.size()<=40&&s.eva==before,"142 exchange read-only bounded");s.work.credits=workshop::MAX_CREDITS;ck(!UI::exchange(s,item.id,wait).enabled,"142 credit cap never offers invalid ALL trade");s.work.credits=20;}
 }
 supply::State s;s.work.credits=100;s.work.mine=1;s.eva.add(12,2);s.eva.slots[15]={13,1,true};ck(!UI::upgrade(s,"mine").enabled&&UI::upgrade(s,"mine").label.find("-Cu/Fe")!=std::string::npos,"142 favorites do not hide missing mining minerals");
 ck(!UI::upgrade(s,"unknown").enabled&&!UI::liner(s,"unknown").enabled&&!UI::exchange(s,"unknown",0).enabled,"142 unknown IDs no actions");
 std::cout<<"SERVICES142_NATIVE_PASS checks="<<checks<<" originalRows="<<rows<<" pointerBits="<<sizeof(void*)*8<<" NO_ECONOMIC_MUTATION=1\n";return 0;
}catch(const std::exception&e){std::cerr<<"SERVICES142_FAIL "<<e.what()<<'\n';return 1;}}
