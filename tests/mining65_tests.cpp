#include "../src/drill.hpp"
#include "../src/pc_controls.hpp"
#include "../src/vegetation_tool.hpp"
#include <fstream>
#include <iostream>
using namespace vy;
int main(){try{
 long checks=0,rows=0;auto ck=[&](bool b,const char*m){++checks;if(!b)throw std::runtime_error(std::string(m)+" row="+std::to_string(rows));};World w;w.cols=32;w.rows=64;w.tiles.assign(2048,0);w.surface.assign(32,800);
 auto fill=[&](int mode){for(int y=0;y<64;++y)for(int x=0;x<32;++x)w.tiles[y*32+x]=mode==0?(x*17+y*23)%19:mode==1?(y>=20?1+(x+y)%15:0):mode==2?((x*7+y*11)%9==0?3:0):((x+y)%3==0?0:3);};
 auto same=[&](auto q,int x,int y,int tile){ck(q?(q->x==x&&q->y==y&&q->tile==tile):x==-999,"original1.6.11 target");};
 std::ifstream in("reference/mining-1.6.11/vectors.txt");ck(bool(in),"oracle vectors present");char tag;while(in>>tag){++rows;double px,py,ax,ay;int face,tx,ty,tile,mode,i,lx,ly;
  if(tag=='R'){int expected;in>>px>>py>>face>>tx>>ty>>expected;ck(inMiningRange(w,px,py,tx,ty,face)==bool(expected),"original range");}
  else if(tag=='C'){double x,y,dt,ex,ey;in>>face>>x>>y>>dt>>ex>>ey;pc::Controls c;c.mode=pc::Mode::Pad;c.sample.axes[2]=x;c.sample.axes[3]=y;c.aim(dt,face);ck(std::abs(c.cursorX-ex)<1e-10&&std::abs(c.cursorY-ey)<1e-10,"original padToolPoint cursor");}
  else if(tag=='D'){int held,fx,fy,near,outface;in>>mode>>px>>py>>face>>held>>ax>>ay>>fx>>fy>>tx>>ty>>tile>>near>>outface;fill(mode);Player e;e.x=px;e.y=py;e.facing=face;drill::Run run;auto avail=[](int,int,int){return true;};std::optional<drill::Target>facet;if(fx!=-999)facet=drill::Target{fx,fy,3};run.step(w,e,0,held,true,ax,ay,1,avail,false,facet);same(run.ray,tx,ty,tile);ck(e.facing==outface,"original drillPoint early orientation");if(run.ray)ck(inMiningRange(w,e.x,e.y,run.ray->x,run.ray->y,e.facing)==bool(near),"original drillPoint near after turn");}
  else if(tag=='P'){in>>mode>>px>>py>>face>>tx>>ty>>tile;fill(mode);same(drill::pick(w,px,py,face),tx,ty,tile);}
  else{in>>mode>>i>>px>>py>>face>>ax>>ay;fill(mode);auto available=[&](int x,int y,int){return(x*3+y+i)%5!=0;};if(tag=='S'){in>>tx>>ty>>tile;same(drill::snap(w,px,py,ax,ay,available,face),tx,ty,tile);}else{ck(tag=='N',"known row");in>>lx>>ly>>tx>>ty>>tile;same(drill::next(w,px,py,ax,ay,{lx,ly,0},available,face),tx,ty,tile);}}
  ck(bool(in),"complete oracle row");
 }
 ck(rows==106212,"all rows parsed");std::fill(w.tiles.begin(),w.tiles.end(),0);Player p;p.x=168;p.y=334;p.facing=-1;int head=int(std::floor((p.y-30)/16)),top=head-2;w.tiles[top*32+12]=3;auto room=[](int,int,int){return true;};drill::Run r;
 r.step(w,p,.01,false,true,200,top*16+8,0,room);ck(p.facing==-1&&!r.firing,"hover no early turn");r.step(w,p,.01,true,true,200,top*16+8,-1,room);ck(p.facing==1&&r.target&&r.firing,"held direct early-turn even opposite drive");double progress=r.progress;r.step(w,p,.01,true,true,0,0,0,room);ck(r.target&&r.target->x==12&&r.progress>progress,"latched target ignores cursor motion");p.facing=-1;r.step(w,p,.01,true,true,200,top*16+8,0,room);ck(r.stopped&&r.target&&!r.ray,"latched range respects changed facing");r.step(w,p,.01,true,true,200,top*16+8,0,room);ck(r.stopped&&p.facing==-1,"stopped needs release not turn");r.step(w,p,0,false,true,200,top*16+8,0,room);r.step(w,p,.01,true,true,200,top*16+8,0,room);ck(r.firing&&p.facing==1,"release rearms direct target");
 // Facet uses the owner's block, not the point above it, and takes the direct turn rule.
 r.reset();p.facing=-1;r.step(w,p,.01,true,true,200,top*16-3,1,room,false,drill::Target{12,top,3});ck(r.target&&r.target->y==top&&r.firing&&p.facing==1,"facet early-turn before reach");
 // Assisted snap does not turn before determining whether an upper target is legal.
 r.reset();p.facing=-1;r.step(w,p,.01,true,true,200,(top+1)*16+1,0,room,true);ck(!r.target&&p.facing==-1,"snap cannot early-turn into rear corridor");p.facing=1;r.step(w,p,.01,true,true,200,(top+1)*16+1,0,room,true);ck(r.target&&r.firing,"snap forward upper tile");
 // Two rows below maximum; circle remains 3.35, not an expanded rectangle.
 r.reset();int base=20;w.tiles[(base+3)*32+10]=3;r.step(w,p,2,true,true,168,(base+3)*16+8,0,room);ck(!r.firing&&!r.target,"third row down rejected");ck(inMiningRange(w,p.x,p.y,13,base,1)&&!inMiningRange(w,p.x,p.y,13,base+2,1),"unchanged circular horizontal radius");
 pc::Controls controls;controls.mode=pc::Mode::Pad;controls.sample.axes[3]=-1;controls.aim(2,1);ck(controls.cursorY==-80&&controls.cursorX==17,"upper pad clamp -80");controls.sample.axes[3]=1;controls.aim(4,1);ck(controls.cursorY==57,"lower pad clamp unchanged");
 // Vegetation uses the same facing-aware reach, but never direct-terrain early turning.
 w.tiles[top*32+12]=0;ecology::Tool tool;std::vector<generation::Tree>trees;std::vector<generation::Plant>plants(1);plants[0].x=200;plants[0].y=top*16+8;plants[0].kind="hongo";plants[0].drop="crystal";std::vector<bool>forest;botany::Library library;double swing=0;p.facing=-1;
 ck(tool.step(w,trees,plants,forest,library,p,.01,true,true,200,plants[0].y-3,0,true,swing)&&!tool.firing&&p.facing==-1,"vegetation range rejects rear corridor no early-turn");tool.reset();p.facing=1;tool.step(w,trees,plants,forest,library,p,.01,true,true,200,plants[0].y-3,0,true,swing);ck(tool.firing,"vegetation forward corridor allowed");p.facing=-1;tool.step(w,trees,plants,forest,library,p,.01,true,true,200,plants[0].y-3,0,true,swing);ck(tool.stopped&&!tool.firing,"vegetation latch range rechecked");
 std::cout<<"MINING65_CPU_PASS oracleRows="<<rows<<" range=72072 pick=9600 snap=9600 next=9600 directPoint=4800 padCursor=540 checks="<<checks<<" REFERENCE=1.6.11\n";
}catch(const std::exception&e){std::cerr<<"MINING65_CPU_FAIL "<<e.what()<<'\n';return 1;}}
