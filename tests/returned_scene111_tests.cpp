#define main model110_regression_main
#include "returned_surface110_tests.cpp"
#undef main
#include "../src/journey_scene.hpp"
using S111=expedition::JourneyScene;
static auto tick111(S111&s,S111::Keys k={},S111::Pointer m={},pc::Snapshot pad={}){S111::Frame f;f.stamp=s.panel().stamp;f.dt=.05;f.keys=k;f.mouse=m;f.pad=pad;return s.tick(f);}
static void arm111(S111&s){for(int n=0;n<5&&s.panel().releaseRequired;++n)tick111(s);ck(!s.panel().releaseRequired,"111 fresh neutral scene arms");}
static auto bytes111(const S111&s){return Ar88::encode(s.controller().journey());}
static auto view111(const S111&s){return s.controller().journey().returning().surface();}
static void tap111(S111&s,S111::Keys k){arm111(s);auto out=tick111(s,k);ck(out.kind!=S111::Kind::Failure,"111 accepted scene action");tick111(s);}
int main(int argc,char**argv){try{
 auto dir=fs::absolute(fs::path(argc>1?argv[1]:"/home/user/.cache/scene111/cpu-profile"));ck(fs::create_directory(dir),"111 exclusive new profile");auto j=returnedSuit98();put88(dir/"journey.vyjourney",Ar88::encode(*j));j.reset();auto s=S111::resume(dir.string());arm111(*s);
 S111::Keys k;k.context=true;tap111(*s,k);ck(s->controller().journey().returning().surfaceActive(),"111 E activates real full returned owner");
 for(int n=0;n<200&&!view111(*s).access().free();++n)tick111(*s);ck(view111(*s).access().free(),"111 scene runs entire physical ramp/disembark");current110(s->controller().journey());
 auto before=bytes111(*s);auto gen=s->controller().view().generation;auto badFrame=expedition::JourneyInput::Frame{gen,.05};badFrame.aimX=std::numeric_limits<double>::quiet_NaN();expedition::JourneyInput gate;badFrame.generation=gate.generation();bad([&]{gate.sample(badFrame);});ck(!gate.armed()&&before==bytes111(*s),"111 invalid aim rejected before input/owner mutation");
 auto x=view111(*s).passenger().x;k={};k.right=true;for(int n=0;n<8;++n)tick111(*s,k);ck(view111(*s).passenger().x!=x,"111 held keyboard walk, not edge-only drive");tick111(*s);
 // No press survives focus loss/reacquisition, even sustained-tool-only input.
 s->focus(false);before=bytes111(*s);k={};k.tool=true;tick111(*s,k);ck(bytes111(*s)==before,"111 unfocused held tool frozen");s->focus(true);tick111(*s,k);ck(s->panel().releaseRequired&&bytes111(*s)==before,"111 tool included in release fence");tick111(*s);arm111(*s);
 // Same screen/world projection used by render; hold mouse for actual mining.
 if(view111(*s).tool().fire){k={};k.toggle=true;tap111(*s,k);}
 auto tiles=view111(*s).world().tiles;auto stock=view111(*s).evaStock().slots;bool dug=false;for(int n=0;n<180&&!dug;++n){auto v=view111(*s);auto c=expedition::GroundView::from(v);auto p=c.point(v.passenger().x+10,v.passenger().y+5);S111::Pointer m;m.present=m.left=true;m.x=p.first;m.y=p.second;auto out=tick111(*s,{},m);ck(out.kind!=S111::Kind::Failure,"111 held mouse tool succeeds");dug=out.result.ground.excavated;}
 ck(dug&&view111(*s).world().tiles!=tiles&&view111(*s).evaStock().slots!=stock,"111 mouse mining changes current terrain AND Session stock");tick111(*s);current110(s->controller().journey());
 k={};k.tab=true;tap111(*s,k);before=bytes111(*s);k={};k.tool=true;k.right=true;for(int n=0;n<3;++n)tick111(*s,k);ck(bytes111(*s)==before,"111 panel focus freezes whole owner and tool");tick111(*s);k={};k.tab=true;tap111(*s,k);
 // Mapped pad movement and hotplug fence; right stick is neutral-required too.
 pc::Snapshot pad;pad.device=111;pad.axes[0]=.8;k={};before=bytes111(*s);tick111(*s,k,{},pad);ck(bytes111(*s)==before&&s->panel().releaseRequired,"111 hotplug revokes world input");pad.axes[0]=0;tick111(*s,k,{},pad);pad.axes[0]=.8;x=view111(*s).passenger().x;for(int n=0;n<5;++n)tick111(*s,k,{},pad);ck(x!=view111(*s).passenger().x,"111 mapped pad held movement");pad.axes[0]=0;tick111(*s,k,{},pad);tick111(*s);arm111(*s);
 // Save airborne/free outside and resume complete environment/current receipt.
 k={};k.save=true;tap111(*s,k);auto disk=disk88(dir/"journey.vyjourney");auto re=S111::resume(dir.string());ck(bytes111(*re)==disk,"111 F5/resume actual current environment and stock");current110(re->controller().journey());
 // Walk back with resolved inputs only, no pose or inventory setters.
 for(int n=0;n<300;++n){auto v=view111(*s);if(v.access().canBoard(v.world(),v.passenger())){k={};k.context=true;tap111(*s,k);break;}double d=wrapDelta(v.passenger().x,v.access().x,v.world().width());k={};k.left=d<0;k.right=d>=0;k.primary=n%18==0;tick111(*s,k);}
 k={};tick111(*s);arm111(*s);for(int n=0;n<300&&!s->controller().journey().returning().cabinReady();++n)tick111(*s);ck(s->controller().journey().returning().cabinReady(),"111 scene actual approach/boarding/closing reaches cabin");
 auto frozen=bytes111(*s);auto stamp=s->panel().stamp;S111::Frame stale;stale.stamp=stamp;stale.dt=.05;s->resize(800,600);ck(s->tick(stale).kind==S111::Kind::Rejected&&bytes111(*s)==frozen,"111 stale queued input after viewport change rejected");arm111(*s);
 // Retain model atomicity regression separately in runner. This suite exercises
 // consumer mapping and actual IO, never uses direct model mutation after resume.
 s.reset();re.reset();fs::remove_all(dir);std::cout<<"RETURNED_SCENE111_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" DISembark_WALK_MINE_BOARD_SAVE_RESUME=1\n";return 0;
}catch(const std::exception&e){alloc103::track=false;std::cerr<<"RETURNED_SCENE111_CPU_FAIL "<<e.what()<<'\n';return 1;}}
