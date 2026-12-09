#ifndef VY130_MODEL_SUPPORT_INCLUDED
#define VY129_NO_MAIN
#include "harvest129_tests.cpp"
#endif
#include "../src/journey_material_fx.hpp"
using Mat130=expedition::JourneyMaterialFX;
struct Plant130 {std::unique_ptr<J88>j;double x=0,y=0;int item=-1;size_t index=0;};
static Plant130 plant130(bool full=false){
 auto s=surface::State::open(Fresh117{41,"P2"}.native());s.access.phase="outside";s.encounter.unit.fire=false;auto&v=*s.vegetation;ecology::Tool tool;
 for(size_t i=0;i<v.nativePlants.size();++i){const auto&p=v.nativePlants[i];if(p.cut||(p.drop!="fiber"&&p.drop!="crystal"))continue;s.player.putOnSurface(s.world,p.x-8);s.player.facing=1;
  for(int dy=-12;dy<=0;++dy)for(int dx=-3;dx<=3;++dx){double x=p.x+dx,y=p.y+dy;if(drill::point(s.world,x,y))continue;auto aim=tool.point(s.world,v.nativeTrees,v.nativePlants,v.forestTrees,v.treeLibrary,x,y);if(!aim||aim->tree||aim->index!=i||!inMiningRange(s.world,s.player.x,s.player.y,aim->x,aim->y,s.player.facing))continue;
   if(full)for(auto&slot:s.inventory.slots)slot={6,64,false};return {J88::openInitialSurface(s.save(true,1)),x,y,p.drop=="fiber"?9:10,i};
  }
 }throw std::runtime_error("130 no reachable real generated plant fixture");
}
static void oracle130(){
 std::ifstream f("reference/material137-130/spawn.tsv");std::vector<Mat130::Flyer>samples;int id,tx,ty;double cx,cy,width,r,x,y,age,dur,leap;
 while(f>>id>>tx>>ty>>cx>>cy>>width>>r>>x>>y>>age>>dur>>leap){auto a=Mat130::make(wrapDelta(cx,tx*16+8,width),ty*16+8-cy,0xb5813fff,r);ck(a.x0==x&&a.y0==y&&a.age==age&&std::abs(a.leap-leap)<1e-12&&dur==Mat130::DURATION,"130 verbatim original spawn/wrap/leap/duration");samples.push_back(a);}ck(samples.size()==12,"130 every original spawn row consumed");
 std::ifstream d("reference/material137-130/draws.tsv");double x1,y1,ww,hh;std::string color;size_t row=0;
 while(d>>id>>age>>x1>>y1>>x>>y>>ww>>hh>>color){Mat130 m;m.count=1;m.flyers[0]=samples.at(id);m.flyers[0].age=age;std::vector<std::array<double,5>>q;m.draw(x1,y1,[&](double xx,double yy,double w,double h,uint32_t c){q.push_back({xx,yy,w,h,double(c)});});auto c=color=="rgba(0,0,0,0.35)"?0x00000059u:color=="rgba(255,255,255,0.45)"?0xffffff73u:0xb5813fffu;auto z=q[row%3];ck(z[0]==x&&z[1]==y&&z[2]==ww&&z[3]==hh&&z[4]==c,"130 exact original smoothstep/arc/round/size/layers/colors incl retarget");++row;}ck(row==720,"130 all verbatim original draw records");
 std::ifstream l("reference/material137-130/life.tsv");size_t count,rows=0;double dt;
 while(l>>id>>age>>dt>>count){Mat130 m;m.count=2;m.flyers[0]=samples.at(id);m.flyers[1]=m.flyers[0];m.flyers[0].age=age;m.flyers[1].age=.1;m.step(dt);ck(m.count==count,"130 original inclusive expiry without needing draw");for(size_t i=0;i<count;++i){double a;l>>a;ck(std::abs(m.flyers[i].age-a)<1e-12,"130 stable surviving order/age");}size_t tones;l>>tones;ck(tones==2-count,"130 original arrival side effect documented; native intentionally visual-only");++rows;}ck(rows==240,"130 complete life oracle");
 Mat130 m;for(int i=0;i<30;++i)m.emit(i,20,8);ck(m.count==24&&m.dropped==6&&m.flyers[0].x0==6,"130 fixed queue drops oldest, no unbounded allocation");auto before=m.random.a;size_t calls=0;m.draw(404,156,[&](double,double,double,double,uint32_t){++calls;});m.draw(10,8,[&](double,double,double,double,uint32_t){++calls;});ck(calls==144&&m.random.a==before,"130 drawing/retarget never consumes random or updates effect state");m.clear();ck(!m.count,"130 clear removes presentation without replay");
}
static Scene129::Outcome step130(Scene129&s,bool held,const Plant130*p=nullptr){if(!p)return step129(s,held);auto v=s.controller().journey().surface();auto c=expedition::GroundView::from(v);auto at=c.point(p->x,p->y);Scene129::Frame f;f.stamp=s.panel().stamp;f.dt=.05;f.mouse.present=true;f.mouse.left=held;f.mouse.x=jr(at.first);f.mouse.y=jr(at.second);return s.tick(f);}
static void scene130(const fs::path&root,int kind){
 ck(fs::create_directory(root),"130 exclusive CPU pair");bool plant=kind==1||kind==2;Plant130 p;if(plant)p=plant130(kind==2);auto j=plant?std::move(p.j):fixture129(kind==3,false,kind==4);fs::create_directory(root/"a");fs::create_directory(root/"b");Repo118 ra((root/"a").string()),rb((root/"b").string());ra.save(*j,"");rb.save(*j,"");j.reset();auto a=Scene129::resume((root/"a").string()),b=Scene129::resume((root/"b").string());a->focus(true);b->focus(true);Mat130 fx;
 for(int n=0;n<6;++n){fx.observe(*a,step130(*a,false));step130(*b,false);}auto disk=disk88(root/"a/journey.vyjourney");auto slots=a->controller().journey().evaStock().slots;Scene129::Outcome delivered;bool hit=false;
 for(int n=0;n<180&&!hit;++n){auto out=kind==3?step129(*a,true,true):step130(*a,true,plant?&p:nullptr);if(kind==3)step129(*b,true,true);else step130(*b,true,plant?&p:nullptr);fx.observe(*a,out);ck(Ar88::encode(a->controller().journey())==Ar88::encode(b->controller().journey()),"130 observing flyers never changes full archive/resources/terrain/PRNG");ck(disk88(root/"a/journey.vyjourney")==disk,"130 visual events never write storage");hit=plant?bool(out.result.ground.plantRemoved):kind==3?bool(out.result.ground.cutTree):bool(out.result.ground.brokenTile);if(hit)delivered=out;
 }
 ck(hit,"130 actual mining/plant/tree completion event produced");if(kind==3){ck(!fx.count&&!fx.started,"130 manual tree chopping never invents flyer absent in original137");return;}
 ck(fx.count==1&&fx.started==1&&std::abs(fx.flyers[0].age-.05)<1e-12,"130 actual completion emits one flyer aged only by applied owner tick");fx.observe(*a,delivered);ck(fx.started==1,"130 duplicate result cannot emit twice");if(kind==2)ck(a->controller().journey().evaStock().slots==slots,"130 original full-bag plant-removal visual is NOT a claim of gained loot");
 auto archive=Ar88::encode(a->controller().journey());auto rng=fx.random.a;auto previousAge=fx.flyers[0].age;a->pause(true);fx.observe(*a,delivered);for(int n=0;n<5;++n)fx.observe(*a,step130(*a,false));ck(fx.started==1&&fx.flyers[0].age==previousAge&&fx.random.a==rng&&Ar88::encode(a->controller().journey())==archive,"130 pause/stale generation freezes visual stream and owner");
 Scene129::Outcome reload;reload.result.code=expedition::JourneyController::Code::Reloaded;fx.observe(*a,reload);ck(!fx.count,"130 reload clears flyers without regenerating from saved cut/terrain");auto decoded=Ar88::decode(archive);ck(Ar88::encode(*decoded)==archive,"130 exact save roundtrip has no flyer fields");
}
static void blocked130(const fs::path&root){
 ck(fs::create_directory(root),"130 private blocked-mine slot");auto j=initial113();auto s=surface::State::open(native113(*j));s.encounter.unit.fire=false;for(auto&slot:s.inventory.slots)slot={6,64,false};j=J88::openInitialSurface(s.save(true,1));Repo118 repo(root.string());repo.save(*j,"");auto scene=Scene129::resume(root.string());scene->focus(true);Mat130 fx;for(int i=0;i<6;++i)fx.observe(*scene,step129(*scene));auto tiles=scene->controller().journey().surface().world().tiles;auto stock=scene->controller().journey().evaStock().slots;
 for(int i=0;i<24;++i){auto out=step129(*scene,true);fx.observe(*scene,out);ck(!out.result.ground.brokenTile&&!out.result.ground.plantRemoved,"130 denied mining emits no false removal fact");}ck(!fx.count&&!fx.started&&scene->controller().journey().surface().world().tiles==tiles&&scene->controller().journey().evaStock().slots==stock,"130 inventory-full mining produces neither flyer nor edit nor loot");fx.emit(300,300,9);Scene129::Outcome failure;failure.kind=Scene129::Kind::Failure;fx.observe(*scene,failure);ck(!fx.count,"130 recovery/failure clears material transients");
}
#ifndef VY130_NO_MAIN
int main(int argc,char**argv){try{ck(argc==2,"130 scratch required");fs::path root=fs::absolute(argv[1]);ck(fs::create_directory(root),"130 exclusive parent");oracle130();blocked130(root/"blocked");for(int kind=0;kind<5;++kind)scene130(root/std::to_string(kind),kind);std::cout<<"MATERIAL130_CPU_PASS checks="<<checks<<" ORIGINAL137_VERBATIM_ACTUAL_REMOVAL_READONLY=1\n";return 0;}catch(const std::exception&e){std::cerr<<"MATERIAL130_CPU_FAIL "<<e.what()<<'\n';return 1;}}
#endif
