#include "../src/habitat_survey.hpp"
#include "../src/web_save.hpp"
#include <zlib.h>
#include <iostream>
#include <set>
using namespace vy;using namespace vy::habitat163;
static int checks163=0;static void ck163(bool b,const char*m){++checks163;if(!b)throw std::runtime_error(m);}static void eq163(double a,double b,const char*m){ck163(std::isfinite(a)&&std::abs(a-b)<1e-9,m);}
static World world163(const web::Json&a){World w;w.cols=int(a.get(u"cols").number);w.rows=int(a.get(u"rows").number);w.surface.clear();for(auto&x:a.get(u"surface").values)w.surface.push_back(float(x.number));w.tiles.assign(size_t(w.cols)*w.rows,0);for(int y=0;y<w.rows;++y)for(int x=0;x<w.cols;++x)if(y*TILE>=w.surface[x])w.tiles[size_t(y)*w.cols+x]=3;for(auto&q:a.get(u"veins").values)w.tiles[size_t(q.get(u"ty").number)*w.cols+size_t(q.get(u"tx").number)]=14;for(auto&q:a.get(u"holes").values)w.tiles[size_t(q.values[1].number)*w.cols+size_t(q.values[0].number)]=0;return w;}
static void oracle163(){auto f=gzopen("reference/survey1750-163/oracle.jsonl.gz","rb");ck163(f,"163 original1750 corpus");char buf[65536];int rows=0,footprints=0,previews=0;std::set<std::string>reasons;
 while(gzgets(f,buf,sizeof buf)){auto j=web::Parser{buf}.parse();if(j.get(u"type").is("preview")){double width=j.get(u"width").number;eq163(range(width),j.get(u"range").number,"163 original build range");eq163(offset(j.get(u"old").number,j.get(u"delta").number,width),j.get(u"offset").number,"163 original clamp movement");++previews;}
 else {const auto&a=j.get(u"input");auto w=world163(a);Snapshot s{w};auto n=[&](const char16_t*k){return a.get(k).number;};s.playerX=n(u"playerX");s.playerY=n(u"playerY");s.playerWidth=n(u"playerWidth");s.shipX=n(u"shipX");s.free=a.get(u"free").boolean;s.onGround=a.get(u"onGround").boolean;s.hab=a.get(u"hab").boolean;s.crewBlocked=a.get(u"crewBlocked").boolean;
 if(a.get(u"post").type==web::Json::Number)s.post=n(u"post");if(a.get(u"site").type==web::Json::Object){auto&t=a.get(u"site");s.site=Site{t.get(u"x").number,t.get(u"habX").number,t.get(u"oreX").number};}
 for(auto&q:a.get(u"trees").values)if(!q.values[1].boolean)s.trees.push_back(q.values[0].number);for(auto&q:a.get(u"plants").values)if(!q.values[1].boolean)s.plants.push_back(q.values[0].number);
 for(auto&q:a.get(u"ruins").values)s.reserved.push_back({q.get(u"x").number,q.get(u"kind").is("lab")?61.:40.});for(auto&q:a.get(u"veins").values)if(w.at(int(q.get(u"tx").number),int(q.get(u"ty").number))==14)s.veins.push_back(q.get(u"x").number);
 auto before=w.tiles;auto p=footprint(s,n(u"rawX"));const auto&e=j.get(u"result");if(p.why!=web::narrow(e.get(u"why").string))std::cout<<"ROW163 "<<rows<<" reason="<<p.why<<" expected="<<web::narrow(e.get(u"why").string)<<std::endl;ck163(p.why==web::narrow(e.get(u"why").string),"163 original reason and precedence");reasons.insert(p.why);eq163(p.x,e.get(u"x").number,"163 original x/round/wrap");eq163(p.y,e.get(u"y").number,"163 original y");eq163(p.door,e.get(u"door").number,"163 original actor span door");for(int i=0;i<4;++i)eq163(p.feet[i],e.get(u"feet").values[i].number,"163 original feet");ck163(w.tiles==before,"163 survey no terrain writes");++footprints;}
 ++rows;
 }gzclose(f);ck163(rows==771&&footprints==491&&previews==280&&reasons.size()==12,"163 full original1750 11 rejections plus valid");
}
static void invalid163(){World w;w.cols=128;w.rows=128;w.tiles.assign(128*128,3);w.surface.assign(128,640);Snapshot s{w};s.playerY=640;for(double x:{std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN(),1e20}){bool bad=false;try{footprint(s,x);}catch(const std::exception&){bad=true;}ck163(bad,"163 invalid coordinate fails before indexing");}for(double width:{0.,-1.,std::numeric_limits<double>::infinity()}){bool bad=false;try{range(width);}catch(const std::exception&){bad=true;}ck163(bad,"163 invalid viewport");}ck163(std::string(reason("habFoot")).find("Suelo")!=std::string::npos,"163 explanatory reason");}
#ifndef VY163_KERNEL_NO_MAIN
int main(){try{oracle163();invalid163();std::cout<<"SURVEY163_KERNEL_CASES_PASS checks="<<checks163<<"\n";return 0;}catch(const std::exception&e){std::cerr<<"SURVEY163_KERNEL_FAIL "<<e.what()<<'\n';return 1;}}
#endif
