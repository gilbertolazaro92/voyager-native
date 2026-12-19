#ifndef VY129_MODEL_SUPPORT_INCLUDED
#define VY120_NO_MAIN
#include "local120_tests.cpp"
#endif
#include "../src/journey_harvest_fx.hpp"
using FX129=expedition::JourneyHarvestFX;using Scene129=expedition::JourneyScene;
static const int coords129[][2]={{0,0},{1,4},{-17,-31},{-1,65},{2147483647,-2147483647-1},{2047,4095}};
static FX129::Palette palette129(int i){FX129::Palette p;p.n=i==0?0:i==1?1:i==2?3:4;const char*c[]={"#44505a","#606b6e","#7c8582","#abcdef"};for(size_t k=0;k<p.n;++k)p.colors[k]=startup::rgb(i==1?"#a9a090":i==2?(k==0?"#55483d":k==1?"#795d45":"#977b59"):c[k]);return p;}
static bool rgb129(RGB a,const std::string&str){auto b=startup::rgb(str.c_str());return a.r==b.r&&a.g==b.g&&a.b==b.b;}
static void oracle129(){
 std::ifstream palettes("reference/harvest137-129/palettes.tsv");std::string line;size_t rows=0;while(std::getline(palettes,line)){std::istringstream s(line);int tile;s>>tile;std::string accent;s>>accent;auto p=FX129::palette(tile,accent=="-"?nullptr:accent.c_str());size_t n=0;std::string color;while(s>>color){ck(n<p.n&&rgb129(p.colors[n],color),"129 tileBreakColors original137 geologic ramp/accent order exact");++n;}ck(n==p.n,"129 exact original palette length");++rows;}ck(rows==60,"129 complete palette oracle");
 std::ifstream parts("reference/harvest137-129/parts.tsv");int ci,pi,i,size;double vx,vy;std::string color;rows=0;while(parts>>ci>>pi>>i>>vx>>vy>>size>>color){auto b=FX129::make(8,24,palette129(pi),coords129[ci][0],coords129[ci][1]);auto&p=b.parts[i];ck(std::abs(p.vx-vx)<1e-12&&std::abs(p.vy-vy)<1e-12&&p.size==size&&rgb129(p.color,color),"129 original137 tile-local PRNG exact velocities/size/palette fallback incl int32 edges");++rows;}ck(rows==192,"129 all original particle records consumed");
 std::ifstream draw("reference/harvest137-129/draws.tsv");double age,cx,x,y,ww,hh,alpha;rows=0;
 while(draw>>ci>>pi>>age>>cx>>x>>y>>ww>>hh>>alpha>>color){FX129 f;f.blockCount=1;f.bursts[0]=FX129::make(8,24,palette129(pi),coords129[ci][0],coords129[ci][1]);f.bursts[0].age=age;std::vector<std::array<double,5>>commands;f.drawBlocks(cx,7,256,[&](double xx,double yy,double w,double h,uint32_t c){commands.push_back({xx,yy,w,h,double(c)});});
  size_t n=rows%8;auto c=startup::rgb(color.c_str());uint32_t rgba=uint32_t(c.r)<<24|uint32_t(c.g)<<16|uint32_t(c.b)<<8|uint32_t(jr(alpha*255));ck(commands[n]==std::array<double,5>{x,y,ww,hh,double(rgba)},"129 original137 rounded cylindrical fragment command and alpha exact");++rows;
 }ck(rows==3072,"129 complete draw oracle");
 std::ifstream life("reference/harvest137-129/life.tsv");double dt;int count;rows=0;while(std::getline(life,line)){std::istringstream s(line);s>>age>>dt>>count;FX129 f;f.blockCount=2;f.bursts[0].age=age;f.bursts[1].age=.1;f.stepBlocks(dt);ck(f.blockCount==size_t(count),"129 original .36s retirement inclusive");for(int k=0;k<count;++k){double value;s>>value;ck(std::abs(f.bursts[k].age-value)<1e-14,"129 exact lifetime remaining order");}++rows;}ck(rows==20,"129 complete lifetime oracle");
 std::ifstream trees("reference/harvest137-129/trees.tsv");int height,width,phase,dir,section;double l,t,w,h,a,dx,dy,angle;rows=0;
 while(trees>>height>>width>>phase>>dir>>age>>section>>l>>t>>w>>h>>a>>dx>>dy>>angle){FX129::Fall f;f.tree.height=height;f.tree.width=width;f.tree.phase=phase;f.direction=dir;f.age=age;auto q=FX129::sections(f)[section];
  ck(std::abs(q.left-l)<1e-10&&std::abs(q.top-t)<1e-10&&std::abs(q.width-w)<1e-10&&std::abs(q.height-h)<1e-10&&std::abs(q.alpha-a)<1e-10&&std::abs(q.dx-dx)<1e-10&&std::abs(q.dy-dy)<1e-10&&std::abs(q.angle-angle)<1e-10,"129 original137 tree section clips/fade/translation/rotation");++rows;
 }ck(rows==432,"129 complete original two-section tree transform oracle");
 FX129 f;generation::Tree tree;tree.kind="seco";tree.height=33;tree.width=19;for(int k=0;k<30;++k){f.block({k,1,3});f.tree(tree,false,-1);}ck(f.blockCount==24&&f.treeCount==24&&f.dropped==12&&f.bursts[0].x==6*TILE+8,"129 bounded queues evict oldest without model bookkeeping");f.stepTrees(.48);f.stepBlocks(.36);ck(!f.blockCount&&!f.treeCount,"129 both effects retire without draw or saved flags");
}
static Scene129::Outcome step129(Scene129&s,bool held=false,bool tree=false){auto v=s.controller().journey().surface();auto c=expedition::GroundView::from(v);Scene129::Frame f;f.stamp=s.panel().stamp;f.dt=.05;f.keys.tool=held;f.mouse.present=true;
 f.mouse.x=337+10;f.mouse.y=v.passenger().y-c.y+(tree?-10:5);return s.tick(f);
}
static std::unique_ptr<J88>fixture129(bool tree=false,bool full=false,bool paid=false){
 if(!tree){auto j=paid?orbital120():initial113();if(paid){land93(*j);ck(j->surfaceContext(),"129 paid Return actually disembarks");ground110(*j);}if(j->surface().tool().fire)j->toggleSurfaceTool();return j;}
 auto s=surface::State::open(Fresh117{41,"P2"}.native());auto&trees=s.vegetation->nativeTrees;ck(!trees.empty(),"129 real generated garden has tree fixtures");auto&t=trees[0];s.player.putOnSurface(s.world,t.x-10.);s.access.phase="outside";s.encounter.unit.fire=false;
 if(full)for(auto&slot:s.inventory.slots)slot={6,64,false};
 return J88::openInitialSurface(s.save(true,1));
}
static void scene129(const fs::path&root,bool tree=false,bool full=false,bool paid=false){
 ck(fs::create_directory(root),"129 exclusive CPU scene directory");auto j=fixture129(tree,full,paid);fs::create_directory(root/"a");fs::create_directory(root/"b");Repo118 ra((root/"a").string()),rb((root/"b").string());ra.save(*j,"");rb.save(*j,"");auto a=Scene129::resume((root/"a").string()),b=Scene129::resume((root/"b").string());a->focus(true);b->focus(true);FX129 fx;
 for(int k=0;k<6;++k){auto o=step129(*a);fx.observe(*a,o);step129(*b);}auto disk=disk88(root/"a/journey.vyjourney");
 if(tree&&full){ // 1.8.2 · saco lleno: la tala se rechaza entera y el árbol queda en pie
  auto slotsFull=a->controller().journey().evaStock().slots;
  for(int n=0;n<40;++n){auto outcome=step129(*a,true,true);step129(*b,true,true);fx.observe(*a,outcome);ck(!bool(outcome.result.ground.cutTree),"129 full bag never reports a cut");ck(Ar88::encode(a->controller().journey())==Ar88::encode(b->controller().journey()),"129 full-bag refusal keeps archives equal");ck(disk88(root/"a/journey.vyjourney")==disk,"129 full-bag refusal writes nothing");}
  ck(!fx.treesStarted&&!fx.treeCount,"129 full-bag refusal emits no fall or flyer");
  ck(!a->controller().journey().surface().vegetation().nativeTrees[0].cut,"129 full-bag refusal leaves the tree standing");
  ck(a->controller().journey().evaStock().slots==slotsFull,"129 full-bag refusal preserves stock byte for byte");
  return;
 }
 bool event=false;Scene129::Outcome delivered;
 for(int n=0;n<200&&!event;++n){auto old=Ar88::encode(a->controller().journey());auto outcome=step129(*a,true,tree);step129(*b,true,tree);fx.observe(*a,outcome);auto now=Ar88::encode(a->controller().journey());ck(now==Ar88::encode(b->controller().journey()),"129 successful real tool ticks with/without FX preserve exact full state/resources/environment");ck(disk88(root/"a/journey.vyjourney")==disk,"129 particles do not checkpoint/write storage");
  event=tree?bool(outcome.result.ground.cutTree):bool(outcome.result.ground.brokenTile);if(event){delivered=outcome;ck(old!=now,"129 FX sourced only after actual authoritative edit");auto count=tree?fx.treesStarted:fx.blocksStarted;ck(count==1&&(tree?fx.treeCount>0:fx.blockCount>0),"129 actual successful tool result starts exactly one effect");fx.observe(*a,outcome);ck((tree?fx.treesStarted:fx.blocksStarted)==count,"129 repeated result delivery cannot replay event");}
 }
 ck(event,"129 real physical tool produces requested event");auto saved=Ar88::encode(a->controller().journey());auto clone=Ar88::decode(saved);ck(Ar88::encode(*clone)==saved,"129 archive persists current mining/tala but no ephemeral effects");
 a->pause(true);auto starts=tree?fx.treesStarted:fx.blocksStarted;fx.observe(*a,delivered);ck((tree?fx.treesStarted:fx.blocksStarted)==starts,"129 stale pre-fence successful result cannot be replayed after pause generation change");auto ages=tree?fx.falls[0].age:fx.bursts[0].age;for(int n=0;n<5;++n)fx.observe(*a,step129(*a));ck((tree?fx.falls[0].age:fx.bursts[0].age)==ages&&Ar88::encode(a->controller().journey())==saved,"129 pause freezes local effect clock and model");
 Scene129::Outcome reload;reload.result.code=expedition::JourneyController::Code::Reloaded;fx.observe(*a,reload);ck(!fx.treeCount&&!fx.blockCount,"129 explicit reload drops transient effects instead of replaying cut history");
}
static void blocked129(const fs::path&root){
 ck(fs::create_directory(root),"129 private blocked mining slot");auto j=initial113();auto s=surface::State::open(native113(*j));s.encounter.unit.fire=false;for(auto&slot:s.inventory.slots)slot={6,64,false};j=J88::openInitialSurface(s.save(true,1));Repo118 repo(root.string());repo.save(*j,"");auto scene=Scene129::resume(root.string());scene->focus(true);FX129 fx;
 for(int n=0;n<6;++n)fx.observe(*scene,step129(*scene));auto tiles=scene->controller().journey().surface().world().tiles;auto stock=scene->controller().journey().evaStock().slots;
 for(int n=0;n<24;++n){auto out=step129(*scene,true);fx.observe(*scene,out);ck(!out.result.ground.brokenTile&&!out.result.ground.cutTree,"129 blocked full inventory emits no successful harvest fact");}
 ck(!fx.blocksStarted&&!fx.treesStarted&&scene->controller().journey().surface().world().tiles==tiles&&scene->controller().journey().evaStock().slots==stock,"129 attempted mining does not fabricate particles, terrain removal or yield when inventory full");
}
#ifndef VY129_NO_MAIN
int main(int argc,char**argv){try{ck(argc==2,"129 isolated scratch required");fs::path root=fs::absolute(argv[1]);ck(fs::create_directory(root),"129 exclusive parent");oracle129();blocked129(root/"blocked");scene129(root/"mine");scene129(root/"paid-mine",false,false,true);scene129(root/"tree",true);scene129(root/"full-tree",true,true);std::cout<<"HARVEST129_CPU_PASS checks="<<checks<<" ORIGINAL137_DIFFERENTIAL_ACTUAL_TOOL_READONLY=1\n";return 0;}catch(const std::exception&e){std::cerr<<"HARVEST129_CPU_FAIL "<<e.what()<<'\n';return 1;}}
#endif
