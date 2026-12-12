#include "../src/journey_pack.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <map>
using namespace vy::expedition;
static int checks=0;static void ck(bool b,const char*m){++checks;if(!b)throw std::runtime_error(m);}
int main(int argc,char**argv){try{ck(argc==3,"172 geometry and pixel oracles required");
 std::ifstream g(argv[1]);std::string key;double x,y,w,h;size_t cases=0;
 while(g>>key>>x>>y>>w>>h){JourneyPackLayout::Rect r;auto name=key.substr(key.find('/')+1);if(name=="panel")r=JourneyPackLayout::panel;else if(name=="close")r=JourneyPackLayout::close;else if(name=="tab:eva")r=JourneyPackLayout::eva;else if(name=="tab:ship")r=JourneyPackLayout::hold;else if(name=="page")r=JourneyPackLayout::page;else if(name=="q:all")r=JourneyPackLayout::amount(0);else if(name=="q:half")r=JourneyPackLayout::amount(1);else if(name=="q:one")r=JourneyPackLayout::amount(2);else if(name.rfind("slot:",0)==0)r=JourneyPackLayout::slot(size_t(std::stoul(name.substr(5))));else if(name=="send")r=JourneyPackLayout::action(0);else if(name=="fav")r=JourneyPackLayout::action(1);else if(name=="match")r=JourneyPackLayout::action(2);else if(name=="install")r=JourneyPackLayout::action(3);else throw std::runtime_error(key);
  ck(r.x==x&&r.y==y&&r.w==w&&r.h==h,"172 geometry exact original1750 inv_ui");++cases;
 }ck(cases>=70,"172 full original grid, both banks/pages/buttons covered");
 std::ifstream icons(argv[2]);for(int n=0;n<19;++n){std::string id;icons>>id;ck(id==vy::items::catalog[n].id,"172 stable native item id");std::array<uint32_t,144>got{};JourneyPack::icon(n,0,0,[&](double x,double y,double ww,double hh,uint32_t c){ck(x>=0&&x<12&&y>=0&&y<12&&ww==1&&hh==1,"172 bounded12x12 icon pixels");got[size_t(y)*12+size_t(x)]=c;});for(auto c:got){uint64_t expected;icons>>expected;ck(bool(icons)&&c==expected,"172 item icon exact original1750 pixel/color");}}
 for(int width:{480,640,641,800,960,1024})for(int height:{272,360,480,540,600})for(int count:{16,32})for(int page=0;page<count/16;++page){JourneyPanel p;p.cargoOpen=true;p.cargoRows.resize(count);p.cargoItems.resize(count);p.cargoSlot=page*16;p.layout=JourneyPanel::Layout::fit(width,height,0);p.layout.pack=true;
  for(int i=0;i<16;++i){auto r=JourneyPanel::cargoRow(i);double xx=p.layout.offsetX+(r.x+r.w/2)*p.layout.scale,yy=p.layout.offsetY+(r.y+r.h/2)*p.layout.scale;auto hit=p.cargoHit(xx,yy);ck(hit&&*hit==size_t(page*16+i),"172 pointer only selects visible page, including31");ck(!p.cargoHit(p.layout.offsetX-1,yy),"172 no letterbox ghost cells");}
  ck(!p.cargoHit(p.layout.offsetX+365*p.layout.scale,p.layout.offsetY+142*p.layout.scale),"172 gap/details do not hit cells");
 }
 std::cout<<"PACK172_CPU_PASS checks="<<checks<<" originalGeometry="<<cases<<" ICONS19_PIXEL_EXACT=1\n";return 0;
 }catch(const std::exception&e){std::cerr<<"PACK172_CPU_FAIL "<<e.what()<<'\n';return 1;}}
