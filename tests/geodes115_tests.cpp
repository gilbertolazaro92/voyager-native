#define VY114_NO_MAIN
#include "journey_book114_tests.cpp"
#include "../src/action_sound.hpp"
static int num115(const web::Json&j){return int(j.number);}
static void oracle115(){
 auto text=disk88("reference/geodes-115/oracle.json");ck(!text.empty(),"115 independent oracle exists");auto j=web::Parser{text}.parse();ck(j.get(u"yield").number==4&&tileYield(16,"normal")==4&&minedItem(16)==18,"115 original yield4/catalogue ID18");ck(std::abs(miningTime(16)-1.64)<1e-12&&std::abs(miningTime(16,true)-2.14)<1e-12&&std::string(sound::mineralCue(16,"vesperita"))=="mineCrystal","115 original hardness/chained time/audio mapping");
 for(const auto&row:j.get(u"rows").values){int i=num115(row.get(u"i"));World w;w.cols=64+(i%4)*32;w.rows=i%11==0?18:72;w.spawnX=i%7==0?8:w.cols*8;std::vector<int16_t>heights(w.cols);w.tiles.assign(size_t(w.cols)*w.rows,0);w.surface.resize(w.cols);
  for(int x=0;x<w.cols;++x)heights[x]=3+x%3;for(int y=0;y<w.rows;++y)for(int x=0;x<w.cols;++x)if(y>=heights[x])w.tiles[size_t(y)*w.cols+x]=y%7==0&&x%5!=0?0:std::array<int,6>{3,5,7,8,2,9}[(x+y+i)%6];
  w.original=w.tiles;catalog::Celestial b;b.kind=i%13==0?"station":i%2?"luna":"planeta";b.seed=(uint32_t(i)*0x85ebca6bu)^0xfffffff1u;b.width=w.cols;auto r=vesper::seed(w,heights,b,i%3==0?32:w.cols);const auto&expected=row.get(u"veins").values;ck(r.geodes.size()==expected.size(),"115 exact original quota count128");
  for(size_t k=0;k<r.geodes.size();++k){auto&q=r.geodes[k];auto&e=expected[k];const char*faces[]={"up","down","left","right"};ck(q.tx==e.get(u"tx").number&&q.ty==e.get(u"ty").number&&q.x()==e.get(u"x").number&&q.y()==e.get(u"y").number&&e.get(u"face").is(faces[q.face])&&q.variant==e.get(u"variant").number&&q.matrix==e.get(u"matrix").number,"115 original tx/ty/face/variant/matrix and PRNG stream exact");}
  for(auto&f:row.get(u"facets").values){const auto&a=f.values;double x=(a[0].number+.5)*16+a[2].number,y=(a[1].number+.5)*16+a[3].number;ck(bool(vesper::facet(w,r,x,y))==a[4].boolean,"115 original inclusive facet edges and cylindrical wrap");}
  auto clone=w;for(auto&q:r.geodes)clone.mine(q.tx,q.ty);for(auto&q:r.geodes)ck(!vesper::facet(clone,r,q.x(),q.y()),"115 extracted geode no longer targetable");
 }
 for(auto&a:j.get(u"arts").values){vesper::Geode q{2,2,num115(a.get(u"face")),num115(a.get(u"variant")),3};size_t n=0;auto&e=a.get(u"rects").values;vesper::crystal(q,40,40,[&](double x,double y,double w,double h,const char*c){ck(n<e.size(),"115 art rect bound");auto&v=e[n++].values;ck(x==v[0].number&&y==v[1].number&&w==v[2].number&&h==v[3].number&&v[4].is(c),"115 original pixel spans/line/transform/colors exact12");});ck(n==e.size(),"115 all original art commands consumed");}
 ck(hasGrain[16]&&grainColors[16][0].r==24&&materialColors[16][5].g==197,"115 appended full tile16 palettes no array overrun");
}
static std::string geodeNative115(int layout,bool doorstepPose=true){
 auto r=parsePrototype(native(layout));auto p=planetForRecord(r);Player e;e.spawn(p.world);int bag[5]{};SaveMeta m;applyPrototype(r,p.world,e,bag,&m);m.geodes=vesper::generate(regenerate(m.identity),*m.origin,*m.surfaceShipX,*m.heat,*m.iolite);vesper::install(p.world,*m.geodes);
 // Stock is a separate current-state fixture; never grants Vesperita.
 m.inventory=Inventory{};m.cargoHold=Inventory{32};m.book=book::Record{};for(int&v:bag)v=0;m.combat->unit.fire=false;
 auto passenger=m.access->passenger(e);if(doorstepPose)passenger.putOnSurface(p.world,ship::foot(p.world,*m.surfaceShipX));m.access=ship::AccessState::capture(m.access->access,passenger);
 return serializePrototype(p.world,passenger,bag,&m);
}
static std::string checksum115(std::string raw){auto at=raw.rfind("CHECKSUM ");ck(at!=std::string::npos,"115 checksum footer exists");auto body=raw.substr(0,at);return body+"CHECKSUM "+std::to_string(saveChecksum(body))+"\n";}
static std::string cave115(std::string raw){
 auto s=surface::State::open(raw);ck(s.geodes&&s.geodes->geodes.size(),"115 actual natural geode generated");const auto&q=s.geodes->geodes.front();bool placed=false;
 for(int y=q.ty-3;y<=q.ty+3&&!placed;++y)for(int x=q.tx-3;x<=q.tx+3&&!placed;++x){double px=(x+.5)*16,py=y*16;if(y>=1&&y<s.world.rows&&s.world.at(x,y)&&!occupied(s.world,px,py,s.player.w,s.player.h)&&inMiningRange(s.world,px,py,q.tx,q.ty,0)){s.player.x=wrap(px,s.world.width());s.player.y=py;s.player.vx=s.player.vy=0;s.player.onGround=true;s.player.fallStartY=py;placed=true;}}
 if(!placed){
  // Legal prior tunnelling fixture, serialized broken ledger AFTER natural seeding.
  // No game teleport or generator changes. The host geode itself stays intact.
  for(int x:q.face==2?std::array<int,2>{q.tx-1,q.tx+1}:std::array<int,2>{q.tx+1,q.tx-1}){
   int y=q.ty+1;if(s.world.at(x,y)==0||s.world.at(x,y)==9)continue;
   for(int yy=y-4;yy<y;++yy)for(int xx=x-1;xx<=x+1;++xx)if(!(xx==q.tx&&yy==q.ty)&&s.world.at(xx,yy)!=9)s.world.mine(xx,yy);
   double px=(x+.5)*16,py=y*16;if(!occupied(s.world,px,py,s.player.w,s.player.h)){s.player.x=wrap(px,s.world.width());s.player.y=py;s.player.vx=s.player.vy=0;s.player.onGround=true;s.player.fallStartY=py;placed=true;break;}
  }
 }
 ck(placed,"115 natural cavity or explicit pre-excavated legal support near intact geode");s.player.facing=wrapDelta(s.player.x,q.x(),s.world.width())<0?-1:1;s.encounter.unit.fire=false;s.encounter.unit.waitRelease=false;return s.save(true,1);
}
static void codec115(bool small){
 for(int layout=27;layout<=29;++layout){auto legacy=doorstep(native(layout));auto old=surface::State::open(legacy);ck(!old.geodes,"115 legacy geology absent");auto a=snapshot113(old);ck(!parsePrototype(a).meta.geodes&&parsePrototype(a).version==layout,"115 legacy edited load/resave never seeds or upgrades");
  auto raw=geodeNative115(layout);auto r=parsePrototype(raw);auto s=surface::State::open(raw);ck(r.version==30&&s.geodes&&bool(s.meadowWatch)==(layout==28)&&bool(s.probeField)==(layout==29),"115 Native30 full explicit optional ecology27/28/29");ck(snapshot113(surface::State::open(snapshot113(s)))==snapshot113(s),"115 full environment canonical Native30 capture");
  auto natural=s.world.original;auto geodes=s.geodes->geodes;ck(!geodes.empty(),"115 real native fixture generates natural cave geode");for(auto&q:geodes)ck(s.world.at(q.tx,q.ty)==16&&s.world.original[size_t(q.ty)*s.world.cols+q.tx]==q.matrix,"115 overlay matrix belongs to unchanged natural terrain");
  auto copy=s;auto q=geodes.front();copy.world.mine(q.tx,q.ty);auto edited=snapshot113(copy);auto restored=surface::State::open(edited);ck(restored.geodes->geodes==geodes&&restored.world.tiles==copy.world.tiles&&restored.world.original==natural&&snapshot113(restored)==edited,"115 full identity AND extracted tile persist without reseeding");
  auto probe=expedition::SurfaceFlight::open(edited);ck(bool(probe->retainedMeta().geodes),"115 full aware flight owner accepts30");
  auto before=snapshot113(s);for(int mode=0;mode<7;++mode){auto badraw=raw;auto at=badraw.find("GEODES30 1 ");ck(at!=std::string::npos,"115 explicit codec presence marker");if(mode==0)badraw.replace(at,8,"GEODES31");if(mode==1)badraw.replace(at+11,2,"26");if(mode==2)badraw.replace(at+11,2,layout==29?"28":"29");if(mode==3){auto end=badraw.find('\n',at);badraw.replace(at,end-at,"GEODES30 1 27 65");}if(mode==4){auto start=badraw.find('\n',at)+1;auto end=badraw.find('\n',start);badraw.replace(start,end-start,"-1 1 0 0 3");}if(mode==5)badraw.resize(at+15);if(mode==6){auto start=badraw.find('\n',at)+1;auto end=badraw.find('\n',start);std::ostringstream line;line<<q.tx<<' '<<q.ty<<" 0 99 3";badraw.replace(start,end-start,line.str());}if(mode!=5)badraw=checksum115(badraw);bad([&]{s.replace(badraw);});ck(snapshot113(s)==before,"115 malformed CRC-valid candidate leaves whole State unchanged");}
  auto m=s.capture(true,1);m.geodes->geodes.front().variant=(q.variant+1)%3;int bag[5]{};bad([&]{serializePrototype(s.world,s.player,bag,&m);});m=s.capture(true,1);m.geodes.reset();bad([&]{serializePrototype(s.world,s.player,bag,&m);});
  // Corruption must not silently downgrade or add a feature to active Journey5.
  auto j=J88::open(raw);ck(j->activateInitialSurface(),"115 Native30 initial complete Journey activation");round113(j);if(!small&&layout==29){auto before=Ar88::encode(*j);oom113(before,[](J88&x){surface::TickInput i;i.dt=.05;i.drive=.1;x.stepSurface(i);},"Native30-current-tick");}
  ck(j->surface().geodes().has_value(),"115 current view owns natural geology");oracle113(*j,small?1:4);
 }
}
static void mine115(bool small){
 auto raw=cave115(geodeNative115(29));auto s=surface::State::open(raw);auto q=s.geodes->geodes.front();auto j=J88::open(raw);ck(j->activateInitialSurface(),"115 cave owner activated through public current API");surface::TickInput i;i.dt=.05;i.pointer=true;i.toolHeld=true;i.toolX=q.x();i.toolY=q.y()-12;bool mined=false;
 for(int n=0;n<90&&!mined;++n){auto out=j->stepSurface(i);if(out.tool.excavated){ck(out.tool.tile==16,"115 actual facet drill result tile16");mined=true;}}
 ck(mined&&j->evaStock().count(18)==4&&j->surface().world().at(q.tx,q.ty)==0,"115 real complete tick mines natural geode4 into current bag");ck(book::contains(j->surface().book().data.known,18)&&book::contains(j->surface().book().data.unread,18),"115 actual mined material discovers current library");round113(j);ck(j->evaStock().count(18)==4&&j->surface().world().at(q.tx,q.ty)==0,"115 Joint5 resume cannot restore ore or duplicate yield");
 // Full pack rejects extraction atomically; no partial4 or silent source removal.
 auto full=surface::State::open(raw);for(auto&slot:full.inventory.slots)slot={7,64,false};full.inventory.slots[0]={18,61,false};auto tiles=full.world.tiles;surface::ToolInput t{.05,true,true,q.x(),q.y()-12,0,false,true};for(int n=0;n<50;++n)surface::tool(full.toolView(),t,[&](int id){return full.yield(id);});ck(full.world.tiles==tiles&&full.inventory.count(18)==61,"115 capacity3 refuses full yield4 without terrain edit");
 auto current=surface::State::open(native113(*j));auto atDoor=doorstep(snapshot113(current));j=J88::open(atDoor);ck(j->activateInitialSurface(),"115 explicit route fixture changes only physical pose, edited complete state retained");board113(*j);orbit113(*j);auto sys=catalog::makeSystem(j->orbit()->systemSeed);j->beginTransit(sys.yard->id);round113(j);ck(j->cancelTransit(),"115 cancel retains extracted-geode state");j->beginTransit(sys.yard->id);j->stepTransit(1);j->stepTransit(1);ck(j->acceptArrival(),"115 actual first station arrival with Native30 history");Adapter88 a{*j};capture(a);enter(a,"A-01");ck(j->exchange(true)&&j->recycle("vesperita")==1&&j->evaStock().count(18)==0,"115 mined4 Vesperita actual ORBE1 credit debit, not test seeded spendable stock");a.close();release(a);ck(j->acceptDeparture()&&j->beginReturn(),"115 real current paid departure/return");land93(*j);ck(j->surfaceContext(),"115 activate returned complete current surface");ground110(*j);round110(j);
 auto missing=surface::State::open(env110(*j));missing.geodes.reset();auto badPayload=Ar88::payload(*j),badState=badPayload.get(u"state");catalog::put(badState,"environment",catalog::json(snapshot113(missing)));catalog::put(badPayload,"state",badState);reject110(j,badPayload);
 if(!small)oom113(Ar88::encode(*j),[](J88&x){surface::TickInput i;i.dt=.05;x.stepSurface(i);},"Native30-returned-tick");
 ck(j->surface().world().at(q.tx,q.ty)==0&&j->surface().geodes()->geodes==s.geodes->geodes&&j->evaStock().count(18)==0,"115 returned4 Native30 preserves identity/excavation and spent current resources");
}
#ifndef VY115_NO_MAIN
int main(int argc,char**argv){try{bool small=argc>1&&std::string(argv[1])=="--small";oracle115();codec115(small);mine115(small);std::cout<<"GEODES115_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" ORIGINAL128_ART12_FULL_NATIVE30_LAYOUTS27_28_29_REAL_MINE4_ORBE_RETURN=1\n";return 0;}catch(const std::exception&e){alloc103::track=false;alloc103::fail=-1;std::cerr<<"GEODES115_FAIL "<<e.what()<<'\n';return 1;}}
#endif
