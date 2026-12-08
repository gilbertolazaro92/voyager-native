#include "station75_support.hpp"
int main(){try{
 for(int version=24;version<=29;++version){
  auto raw=doorstep(native(version));auto f=Flight::open(raw);const auto terrain=f->world().tiles;auto anchor=f->habitat().anchorX;auto water=f->retainedSystems().water.cells;auto lava=f->retainedSystems().lava.cells;
  // Favorite is always meaningful even if no free transfer capacity remains.
  int slot=-1;for(int i=0;i<16;++i)if(f->evaStock().slots[i]){slot=i;break;}ck(slot>=0,"100 original Native has real EVA stock");
  auto old=f->checkpoint();ck(f->cargoChange(cargo::Operation::FavoriteEva,slot).changed,"100 actual initial-flight cargo publication");
  const auto&s=f->retainedSystems();ck(s.inventory.slots==f->evaStock().slots&&s.cargo.slots==f->holdStock().slots,"100 materialized stock refreshed in same cargo candidate");
  auto rebuilt=surface::restore(f->retainedSurface());auto a=s.book.capture(s.inventory,s.cargo),b=rebuilt.systems.book.capture(rebuilt.systems.inventory,rebuilt.systems.cargo);ck(a.known==b.known&&a.unread==b.unread,"100 projected field book matches durable Native rehydration");
  ck(f->world().tiles==terrain&&s.water.cells==water&&s.lava.cells==lava&&f->habitat().anchorX==anchor,"100 cargo projection never regenerates geology/fluids/anchor");ck(!f->restore(old),"100 pre-cargo physical rollback remains revoked");
  auto snapshot=f->retainedSurface();ck(!f->cargoChange(cargo::Operation::Send,-1).changed&&f->retainedSurface()==snapshot&&s.inventory.slots==f->evaStock().slots,"100 invalid cargo cannot desynchronize materialized state");
 }
 std::cout<<"MATERIALIZE100_CARGO_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" NATIVE24to29=1 JOINT_PROJECTION=1\n";return 0;
}catch(const std::exception&e){std::cerr<<"MATERIALIZE100_CARGO_FAIL "<<e.what()<<'\n';return 1;}}
