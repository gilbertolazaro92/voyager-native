#define VY114_NO_MAIN
#include "journey_book114_tests.cpp"
#include <zlib.h>
using Gear143=expedition::JourneyGearBook;
static auto gear143(expedition::JourneyScene&s,expedition::JourneyPanel::Kind kind,int row=-1){
 arm113(s);auto p=s.panel();for(size_t n=0;n<p.buttons.size();++n)if(p.buttons[n].kind==kind&&(row<0||p.buttons[n].cargoIndex==row)){ck(p.buttons[n].enabled,"143 actual enabled consultation action");return s.activate(p.stamp,n);}throw std::runtime_error("143 missing gear action");
}
static void oracle143(){
 gzFile f=gzopen("reference/gear137-143/oracle.jsonl.gz","rb");ck(bool(f),"143 independent137 gear oracle");std::vector<char>buf(24000);int records=0;
 while(gzgets(f,buf.data(),int(buf.size()))){auto j=web::Parser{buf.data()}.parse();workshop::Record w;w.credits=int(j.get(u"credits").number);int n=int(j.get(u"n").number),bits=int(j.get(u"bits").number);w.levels.fill(n);w.mine=std::min(2,n);for(int k=0;k<3;++k)w.env[k]=bits&(1<<k);auto before=web::stringify(workshop::json(w));auto rows=Gear143::rows(w);int at=0;
  for(auto&entry:j.get(u"result").values){auto&e=entry.get(u"row");auto&r=rows[at];ck(e.get(u"id").is(r.id.c_str())&&e.get(u"code").is(r.code.c_str())&&e.get(u"kind").is(r.kind.c_str())&&e.get(u"state").is(r.state.c_str()),"143 all ten original row IDs/kinds/codes/state");if(at<7){ck(e.get(u"n").number==r.n&&e.get(u"max").number==r.max,"143 rank caps from actual quote incl mine2");auto&q=entry.get(u"quote");ck(r.from==q.get(u"from").number&&r.to==q.get(u"to").number,"143 actual effects equal original");}
   auto blocks=Gear143::guide(w,at);auto&expected=entry.get(u"blocks").values;ck(blocks.size()==expected.size()+(at>=7?1:0),"143 complete original guide blocks except explicit omitted live gauge");
   for(size_t k=0;k<expected.size();++k){auto title=web::narrow(expected[k].values[0].string),value=web::narrow(expected[k].values[1].string);
    // Original guide mistakenly appends percent to shot count, and says three
    // levels at the two-rank mine cap. Native labels deliberately correct those.
    if(r.id=="charger"&&k==0){auto pct=[&](int v){auto find=std::to_string(v)+"%";auto at=value.find(find);if(at!=std::string::npos)value.replace(at,find.size(),std::to_string(v)+" disparos");};pct(int(r.from));if(r.to!=r.from)pct(int(r.to));}
    if(r.id=="mine"&&r.capped&&k==1)value="Los dos niveles ya están montados. No queda nada que comprar.";
    if(blocks[k].first!=title||blocks[k].second!=value)std::cerr<<"MISMATCH "<<r.id<<" n="<<n<<" block="<<k<<" expected="<<value<<" actual="<<blocks[k].second<<"\n";
    ck(blocks[k].first==title&&blocks[k].second==value,"143 original guide translation/route/CR/CuFe/install/trade exact (documented corrections only)");
   }
   Gear143 ui;ui.show();ui.choose(at);auto lines=ui.lines(w,at);ck(!lines.empty()&&lines.size()<=60&&ui.pages(w)<=4,"143 bounded complete readable guide pagination");for(auto&line:lines)ck(startup::BookUI::width(line.text)<=422,"143 UTF8-aware guide line fits canvas");ui.turn(w,999);ck(ui.page==ui.pages(w)-1,"143 next page clamps");ui.turn(w,-999);ck(ui.page==0,"143 previous page clamps");auto image=ui.render(w);ck(image.r.w==480&&image.r.h==270,"143 native canvas size");ck(before==web::stringify(workshop::json(w)),"143 no modification by rows/guide/pagination/render");++at;
  }ck(at==10,"143 all ten even unowned consultable");++records;
 }gzclose(f);ck(records==128,"143 all independent combinations consumed");
}
static void owners143(){
 auto j=initial89();Adapter88 a{*j};capture(a);enter(a,"A-01");ck(j->exchange(true)&&j->recycle("scrap")==20,"143 actual credits obtained by exchange");a.close();enter(a,"B-01");ck(j->upgrade("health").empty()&&j->environment(true)&&j->liner("cold").empty(),"143 actual paid suit upgrade and environmental liner");a.close();auto before=Ar88::encode(*j);auto rows=Gear143::rows(Gear143::work(*j));ck(rows[0].n==1&&rows[7].state=="on"&&Gear143::work(*j).credits==11&&Ar88::encode(*j)==before,"143 station consults current paid state without buying twice");release(a);ck(j->acceptDeparture()&&j->beginReturn(),"143 actual paid return boundary");ck(!Gear143::available(*j),"143 moving return cannot open consultation");land93(*j);ck(Gear143::available(*j),"143 landed cabin permits consultation");before=Ar88::encode(*j);rows=Gear143::rows(Gear143::work(*j));ck(rows[0].n==1&&rows[7].state=="on"&&rows[8].state=="off"&&Gear143::work(*j).credits==11&&Ar88::encode(*j)==before,"143 return projects current departure owner, never initial historical base");j=Ar88::decode(before);ck(Gear143::work(*j).levels[0]==1&&Gear143::work(*j).env[0]&&Ar88::encode(*j)==before,"143 save reload keeps authoritative paid ranks/liners not UI state");
}
static void scene143(const fs::path&root){
 using PK=expedition::JourneyPanel::Kind;ck(fs::create_directory(root),"143 exclusive scene slot");auto j=library114();board114(*j);auto original=Ar88::encode(*j);put88(root/"journey.vyjourney",original);j.reset();auto s=Scene113::resume(root.string());arm113(*s);auto serial=s->controller().view().lastCommand;
 gear143(*s,PK::GearOpen);ck(s->panel().gear.open&&!s->panel().library.open&&s->panel().panelFocus,"143 new independent modal, not material book or world");
 for(int n=0;n<10;++n){gear143(*s,PK::GearRow,n);ck(s->panel().gear.sheet==n,"143 every unowned entry opens a guide");Scene113::Keys k;k.save=k.tool=k.book=true;tick113(*s,k);tick113(*s);ck(Ar88::encode(s->controller().journey())==original&&disk88(root/"journey.vyjourney")==original&&s->controller().view().lastCommand==serial,"143 consultation does not step/pay/read/discover/save/issue serial");gear143(*s,PK::GearBack);}
 gear143(*s,PK::GearRow,7);Scene113::Keys k;k.right=true;tap114(*s,k);ck(s->panel().gear.page==1,"143 keyboard right paginates native guide");s->focus(false);k={};k.enter=k.primary=true;tick113(*s,k);s->focus(true);tick113(*s,k);ck(s->panel().releaseRequired&&s->panel().gear.sheet==7,"143 held action after focus cannot leave modal or act");tick113(*s);arm113(*s);k={};k.pause=true;tap114(*s,k);ck(s->panel().gear.open&&s->panel().gear.sheet==-1&&!s->controller().view().paused,"143 Escape detail returns index not pause");tap114(*s,k);ck(!s->panel().gear.open,"143 second Escape closes");
 gear143(*s,PK::GearOpen);auto saved=s->automaticCheckpoint();ck(!s->controller().view().dirty&&Ar88::encode(s->controller().journey())==original,"143 auto checkpoint sees no artificial consultation dirtiness");gear143(*s,PK::GearClose);activate114(*s,PK::Checkpoint);s.reset();s=Scene113::resume(root.string());ck(!s->panel().gear.open&&s->panel().gear.sheet==-1&&Ar88::encode(s->controller().journey())==original,"143 reload has no transient UI persisted or resource mutation");
 // Historical field book must retain its permission/read semantics and no
 // command has been emitted by equipment browsing, including a future serial.
 oracle114();
}
int main(int argc,char**argv){try{ck(argc>1,"143 scratch argument");auto root=fs::absolute(argv[1]);ck(fs::create_directory(root),"143 fresh CPU root");oracle143();owners143();scene143(root/"scene");std::cout<<"GEAR143_NATIVE_PASS checks="<<checks<<" originalRows=1280 POINTER_BITS="<<sizeof(void*)*8<<" PURE_CONSULTATION_NO_READ_NO_SERIAL=1\n";return 0;}catch(const std::exception&e){std::cerr<<"GEAR143_NATIVE_FAIL "<<e.what()<<'\n';return 1;}}
