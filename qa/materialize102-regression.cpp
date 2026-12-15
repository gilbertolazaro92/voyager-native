#define main restore99_regression_entry100
#include "../tests/restore99_tests.cpp"
#undef main
#include "../tests/materialize100_reference.hpp"
static std::string systems100(const surface::Systems&s,const World&w){
 std::ostringstream o;o<<std::setprecision(17)<<s.anchorX<<' '<<s.contact.in<<' ';
 for(const auto*bag:{&s.inventory,&s.cargo}){o<<bag->stockEpoch<<' ';for(const auto&q:bag->slots)o<<q.id<<' '<<q.n<<' '<<q.favorite<<' ';}book::write(o,s.book.capture(s.inventory,s.cargo));
 const auto&a=s.access;o<<a.phase<<' '<<a.x<<' '<<a.y<<' '<<a.clock<<' '<<a.elapsed<<' '<<a.fuel<<' '<<a.ramp<<' '<<a.hatch<<' '<<a.pilot<<' '<<a.stuck<<' '<<a.lastDelta<<' '<<a.mooredWreck;const auto&p=s.passenger;for(double v:{p.x,p.y,p.w,p.h,p.vx,p.vy,p.fuel,p.phase,p.t,p.prep,p.buffer,p.power,p.walk,p.air,p.fly,p.crouch,p.land,p.impact,p.stroke,p.evaScale,p.fallStartY})o<<' '<<v;o<<p.facing<<p.onGround<<p.jetLatch<<p.swimCarry<<p.swimGuard<<p.iceApex.value_or(-1e99);
 water::write(o,s.water);water::write(o,s.lava);scorch::write(o,s.marks);recovery::write(o,s.returns.first,s.returns.second);combat::write(o,s.combat);combat::writePatrol(o,s.combat);
 prairie::write(o,s.prairie);sail::write(o,s.sails);for(const auto&r:s.trail.save())for(auto n:r)o<<n<<' ';
 heat::write(o,s.heat);if(s.iolite)io::write(o,*s.iolite);if(s.meadow)meadow::write(o,*s.meadow);if(s.probes)probes::write(o,*s.probes);
 ck(!s.water.other&&!s.lava.other,"100 materialized flows contain no borrowed peer pointer");return o.str();
}
static void one100(const std::string&raw,bool modern){
 auto r=parsePrototype(raw);auto m=surface::restore(r);auto p=planetForRecord(r);auto w=p.world;Player e;e.spawn(w);int bag[5]{};SaveMeta meta;applyPrototype(r,w,e,bag,&meta);
 auto old=priorApp100(p,w,e,bag,meta);auto expected=systems100(old,w);ck(systems100(m.systems,m.world)==expected,"100 all dynamic fields exact lexical previousApp staging");
 ck(m.world.tiles==w.tiles&&m.world.iceCaps==w.iceCaps&&m.world.original==w.original,"100 staging matches edited world, no fresh fieldLayout");
 auto moved=std::move(m);ck(systems100(moved.systems,moved.world)==expected,"100 relocation no dangling owner pointers");auto copy=moved.systems;ck(systems100(copy,moved.world)==expected,"100 copied flow queues rebuild their iterators");
 if(modern){auto f=Flight::open(raw);ck(systems100(f->retainedSystems(),f->world())==expected,"100 actual SurfaceFlight consumes complete shared materialization");auto saved=f->checkpoint();for(int i=0;i<80;++i)f->step(.025);ck(f->restore(saved)&&systems100(f->retainedSystems(),f->world())==expected,"100 trajectory cannot tick historical hazards, vital, rescue, RNG or wildlife");auto before=f->retainedSurface();auto corrupt=raw;corrupt.back()^=8;bad([&]{Flight::replace(f,corrupt);});ck(f->retainedSurface()==before&&systems100(f->retainedSystems(),f->world())==expected,"100 failed replacement preserves all historical dynamic state");}
 // Direct staged-record adversaries supplement strict byte parser tests.
 for(int attack=0;attack<7;++attack){auto badMeta=meta;switch(attack){case 0:badMeta.inventory=Inventory(32);break;case 1:badMeta.cargoHold=Inventory(16);break;case 2:badMeta.surfaceShipX=-1;break;case 3:badMeta.returns=std::make_pair(recovery::State{},recovery::Vital{});badMeta.returns->first.phase=3;break;case 4:badMeta.water=water::Flow(w,false);badMeta.water->other=&copy.water;break;case 5:badMeta.lava=water::Flow(w,false);badMeta.lava->other=&copy.lava;break;case 6:badMeta.returns=std::make_pair(recovery::State{},recovery::Vital{});badMeta.returns->second.health=101;break;}
  auto candidate=w;bool rejected=false;try{surface::Systems rejectedFrame(p,candidate,e,bag,badMeta,moved.habitat);}catch(const std::exception&){rejected=true;}if(!rejected)throw std::runtime_error("Expected rejection attack="+std::to_string(attack)+" Native="+std::to_string(r.version));ck(rejected,"100 corrupt staged systems rejected");ck(systems100(moved.systems,moved.world)==expected,"100 rejected staging never mutates previously valid frame");
 }
}
int materialize_regression102(){try{
 ck(restore99_regression_entry100()==0,"100 immediate restore99 entire CPU regression");
 for(int v=24;v<=29;++v)one100(native(v),true);
 for(const char*type:{"normal","garden","desert","barren","scorched","frozen","regolith"}){generation::Options o;o.seed=12345;o.type=type;generation::Planet p(o);Player e;e.spawn(p.world);int bag[5]{};if(std::string(type)=="normal")one100(serializePrototype(p.world,e,bag),false);else{SaveMeta m;auto w=p.world;auto h=surface::Habitat::build(p,w,m);surface::Systems fresh(p,w,e,bag,m,h);auto old=priorApp100(p,p.world,e,bag,m);ck(systems100(fresh,w)==systems100(old,p.world),"100 empty legacy fields are not synthesized for other natural recipes");}}
 std::cout<<"MATERIALIZE100_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" SHARED_APP_FLIGHT_SYSTEMS=1 NO_NEW_FORMAT=1 NO_HISTORY_TICK=1\n";return 0;
}catch(const std::exception&e){std::cerr<<"MATERIALIZE100_FAIL "<<e.what()<<'\n';return 1;}}
