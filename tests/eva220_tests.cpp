//220 Fase1/§4.1: huella ambiental local — propiedades independientes del render GL.
#include "../src/ambient_window.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
using namespace vy;
size_t checks220=0;
void ck220(bool ok,const char*why){++checks220;if(!ok)throw std::runtime_error(why);}

static World world220(){
 World w;w.seed=2197;w.cols=32;w.rows=16;w.tiles.assign(size_t(w.cols)*w.rows,0);w.original=w.tiles;w.surface.assign(w.cols,256);return w;
}
// Réplica independiente de la aritmética per-píxel de SceneArt::wetTint para recolectar celdas visitadas.
static std::set<int> bruteVisits220(const water::Flow*f,double left,double top,int w,int h,double cx,double cy,int dir){
 std::set<int>keys;
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){
  double sx=dir==1?left+x+.5:left-x-.5, sy=top+y+.5;
  int col=int(std::floor((sx-jr(-cx))/16)), row=int(std::floor((sy-jr(-cy))/16));
  if(row<0||row>=f->h)continue;
  keys.insert(row*f->w+wrapi(col,f->w));
 }
 return keys;
}
int main(){
 try{
  World w=world220();
  water::Flow water(w);
  water::Flow lava(w);lava.enabled=true;lava.lava=true;
  const double scale=.8,x=100.3,y=120.6,cx=50.25,cy=60.75;
  const double left=jr(x-42*scale), top=jr(y-73*scale);
  const int ew=std::max(1,jr(88*scale)), eh=std::max(1,jr(100*scale));
  ck220(left==67&&top==62&&ew==70&&eh==80,"220 fixture window matches jr arithmetic");
  const uint64_t base=vy::ambientWindow(left,top,ew,eh,cx,cy,1,&water,&lava);
  ck220(base==vy::ambientWindow(left,top,ew,eh,cx,cy,1,&water,&lava),"220 ambient deterministic");

  // 1) Celda bajo la ventana (fila 8, col 9): cambia; tras borrarla, restaura exacto.
  const int under=8*32+9;
  water.put(under,6);
  const uint64_t wetNow=vy::ambientWindow(left,top,ew,eh,cx,cy,1,&water,&lava);
  ck220(wetNow!=base,"220 near water cell changes window");
  water.cells.erase(under);
  ck220(vy::ambientWindow(left,top,ew,eh,cx,cy,1,&water,&lava)==base,"220 clearing near cell restores exact window");

  // 2) Celda LEJOS de la ventana (fila 0, col 0): fuera de rango → huella idéntica.
  water.put(0,7);
  ck220(vy::ambientWindow(left,top,ew,eh,cx,cy,1,&water,&lava)==base,"220 far water cell invisible to window");
  water.cells.erase(0);

  // 3) frost.locked de celda cercana: cambia; al liberar, restaura exacto.
  water.put(under,6);
  const uint64_t wet=vy::ambientWindow(left,top,ew,eh,cx,cy,1,&water,&lava);
  water.frost.locked.insert(under);
  const uint64_t frozen=vy::ambientWindow(left,top,ew,eh,cx,cy,1,&water,&lava);
  ck220(frozen!=wet,"220 frost lock in window changes tripwire");
  water.frost.locked.erase(under);
  ck220(vy::ambientWindow(left,top,ew,eh,cx,cy,1,&water,&lava)==wet,"220 frost unlock restores exact window");

  // 4) Frost de la LAVA no interviene (paridad estricta con wetTint).
  lava.put(under,3);
  const uint64_t hot=vy::ambientWindow(left,top,ew,eh,cx,cy,1,&water,&lava);
  lava.frost.locked.insert(under);
  ck220(vy::ambientWindow(left,top,ew,eh,cx,cy,1,&water,&lava)==hot,"220 lava frost ignored exactly like wetTint");
  lava.frost.locked.erase(under);
  lava.cells.erase(under);
  water.cells.erase(under);

  // 5) cy sub-umbral: bot idéntico por fila ⇒ huella idéntica.
  const double cy2=cy+0.001;
  bool botSame=true;
  for(int row=7;row<=12;++row) if(jr((row+1)*16-cy)!=jr((row+1)*16-cy2)) botSame=false;
  ck220(botSame,"220 fixture cy delta stays below per-row bot threshold");
  ck220(vy::ambientWindow(left,top,ew,eh,cx,cy2,1,&water,&lava)==vy::ambientWindow(left,top,ew,eh,cx,cy,1,&water,&lava),"220 sub-threshold cy move keeps identical window");

  // 6) cy que cruza umbrales de bot: la huella cambia.
  const double cyBig=cy+3.5;
  ck220(vy::ambientWindow(left,top,ew,eh,cx,cyBig,1,&water,&lava)!=vy::ambientWindow(left,top,ew,eh,cx,cy,1,&water,&lava),"220 cy crossing bot threshold changes window");

  // 7) Espejo dir=-1: direccionalmente sensible.
  water.put(8*32+2,5);
  const uint64_t mir=vy::ambientWindow(left,top,ew,eh,cx,cy,-1,&water,&lava);
  water.cells.erase(8*32+2);
  const uint64_t mirDry=vy::ambientWindow(left,top,ew,eh,cx,cy,-1,&water,&lava);
  ck220(mir!=mirDry,"220 mirrored-direction window is direction-sensitive");

  // 8) Flujos ausentes: inerte y determinista (el llamador aporta 0 a la clave).
  ck220(vy::ambientWindow(left,top,ew,eh,cx,cy,1,nullptr,nullptr)==vy::ambientWindow(left,top,ew,eh,cx,cy,1,nullptr,nullptr),"220 inert flows deterministic");

  // 9) Mundo más bajo que la ventana: sin crash, determinista.
  {World small=world220();small.rows=4;small.surface.assign(small.cols,64);water::Flow tiny(small);
   ck220(vy::ambientWindow(left,top,ew,eh,cx,cy,1,&tiny,nullptr)==vy::ambientWindow(left,top,ew,eh,cx,cy,1,&tiny,nullptr),"220 short world deterministic");}

  // 10) Borde izquierdo con wrap: cols -1..3 envuelven; col 31 alcanzable, col 30 no.
  {water::Flow wrapped(w);
   const double cx0=0., leftEdge=-10.; // jrcx=0; colOf(0)=floor(-9.5/16)=-1
   auto colOf=[&](int xp){double sx=leftEdge+xp+.5;return int(std::floor(sx/16));};
   ck220(colOf(0)==-1&&colOf(69)==3,"220 seam fixture cols span -1..3");
   const uint64_t dry=vy::ambientWindow(leftEdge,top,ew,eh,cx0,cy,1,&wrapped,nullptr);
   wrapped.cells[8*w.cols+31]=5;   // ≡ col -1
   const uint64_t viaWrap=vy::ambientWindow(leftEdge,top,ew,eh,cx0,cy,1,&wrapped,nullptr);
   ck220(viaWrap!=dry,"220 seam cell reachable through wrap changes window");
   wrapped.cells.erase(8*w.cols+31);
   wrapped.cells[8*w.cols+30]=5;   // no visitada
   ck220(vy::ambientWindow(leftEdge,top,ew,eh,cx0,cy,1,&wrapped,nullptr)==dry,"220 unvisited seam-adjacent cell changes nothing");}

  // 11) La ventana cubre exactamente las celdas visitadas per-píxel (réplica independiente).
  for(double sc:{.616,.8,1.})for(int d:{-1,1})for(double fx:{0.,.25,.5,.75}){
   double px=100.3+fx, py=120.6+fx*.5;
   double l=jr(px-42*sc), t=jr(py-73*sc);int W=std::max(1,jr(88*sc)),H=std::max(1,jr(100*sc));
   water::Flow probe(w);probe.cells.clear();
   uint32_t r=1234;
   for(int i=0;i<14;++i){r=r*1664525u+1013904223u;int col=(r>>16)%w.cols,row=(r>>8)%w.rows;probe.cells[row*w.cols+col]=1+int((r>>24)%9);}
   int jrcx=jr(-cx), jrcy=jr(-cy);
   auto colOf=[&](int xp){double sx=d==1?l+xp+.5:l-xp-.5;return int(std::floor((sx-jrcx)/16));};
   int colA=colOf(0),colB=colOf(std::max(0,W-1));if(colB<colA)std::swap(colA,colB);
   int rowA=int(std::floor((t+.5-jrcy)/16)), rowB=int(std::floor((t+(H-1)+.5-jrcy)/16));
   auto brute=bruteVisits220(&probe,l,t,W,H,cx,cy,d);
   bool cover=true;
   for(int k:brute){int row=k/probe.w, col=k%probe.w;
    if(row<rowA||row>rowB){cover=false;break;}
    bool inside=false;for(int c=colA;c<=colB;++c)if(wrapi(c,probe.w)==wrapi(col,probe.w)){inside=true;break;}
    if(!inside){cover=false;break;}}
   ck220(cover,"220 window covers every per-pixel visited cell");
   ck220(vy::ambientWindow(l,t,W,H,cx,cy,d,&probe,nullptr)==vy::ambientWindow(l,t,W,H,cx,cy,d,&probe,nullptr),"220 probe window deterministic");
  }
  std::cout<<"EVA220_CPU_PASS checks="<<checks220<<"\n";
  return 0;
 }catch(const std::exception&e){std::cerr<<"EVA220_CPU_FAIL "<<e.what()<<'\n';return 1;}
}
