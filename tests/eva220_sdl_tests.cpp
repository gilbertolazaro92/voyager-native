//220 Fase1/§4.1: EVA/herramienta — la existencia del puntero húmedo/caliente ya no
// fuerza glTexSubImage2D; sólo lo provoca un cambio real en la ventana ambiental o en
// la pose/marks. GL 1.4 real, sin hardware (Mesa/Xvfb).
#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
#include <zlib.h>
size_t checks220g=0;
static void ckg220(bool ok,const char*why){++checks220g;if(!ok)throw std::runtime_error(why);}
static World world220g(){
 World w;w.seed=2197;w.cols=32;w.rows=16;w.tiles.assign(size_t(w.cols)*w.rows,0);w.original=w.tiles;w.surface.assign(w.cols,256);return w;
}
int main(){
 SDL_Window *window=nullptr;SDL_GLContext ctx=nullptr;
 try{
  if(SDL_Init(SDL_INIT_VIDEO)!=0)throw std::runtime_error(SDL_GetError());
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);
  window=SDL_CreateWindow("Voyager220 ambient key",0,0,480,270,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);
  if(!window)throw std::runtime_error(SDL_GetError());
  ctx=SDL_GL_CreateContext(window);
  if(!ctx)throw std::runtime_error(SDL_GetError());
  glDisable(GL_DITHER);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  World w=world220g();
  water::Flow water(w);water.enabled=true;
  water::Flow lava(w);lava.enabled=true;lava.lava=true;
  eva::Pose pose;pose.time=2.31;pose.phase=3.2;pose.direction=1;pose.lamp=1;pose.tool=.3;pose.walk=0;pose.air=0;pose.fly=0;pose.thrust=0;pose.crouch=0;pose.rise=0;pose.swim=0;pose.stroke=.7;
  const double scale=.8,x=100.3,y=150.6; // y alto: celdas cerca del pie del sprite en el mundo
  const double cx=x-240, cy=y-135; // cámara de ejemplo; en el juego cx/cy son crudos
  Painter ink;SceneArt art;
  auto draw=[&](){ink.begin(window);glClearColor(0,0,0,0);glClear(GL_COLOR_BUFFER_BIT);
   art.drawEva(pose,x,y,ink,scale,&water,cx,cy,&lava,nullptr,nullptr);ink.end();};
  // 0) primera subida: un único glTexSubImage2D real
  draw();ckg220(art.evaUploads==1&&art.evaBuilds==1&&art.evaHits==0,"220 first draw uploads once");
  // 1) misma escena: caché acierta, cero re-subidas aunque el puntero wet siga vivo
  draw();draw();ckg220(art.evaUploads==1&&art.evaHits==2,"220 unchanged scene reuses texture despite live flows");
  // localizar una celda que SÍ está bajo la ventana y otra que NO (sondeo vía huella)
  const uint64_t base=vy::ambientWindow(jr(x-42*scale),jr(y-73*scale),std::max(1,jr(88*scale)),std::max(1,jr(100*scale)),cx,cy,1,&water,&lava);
  int nearKey=-1,farKey=-1;
  for(int row=0;row<w.rows&&(nearKey<0||farKey<0);++row)for(int col=0;col<w.cols;++col){
   if(nearKey>=0&&farKey>=0)break;
   water.put(row*w.cols+col,5);
   bool changed=vy::ambientWindow(jr(x-42*scale),jr(y-73*scale),std::max(1,jr(88*scale)),std::max(1,jr(100*scale)),cx,cy,1,&water,&lava)!=base;
   water.cells.erase(row*w.cols+col);
   if(changed){if(nearKey<0)nearKey=row*w.cols+col;}else if(farKey<0)farKey=row*w.cols+col;
  }
  ckg220(nearKey>=0&&farKey>=0,"220 probe finds near/far cells");
  // 2) celda lejana: la ventana ambiental no cambia ⇒ hits, cero re-subidas
  water.put(farKey,7);draw();
  ckg220(art.evaUploads==1&&art.evaHits==3,"220 far water cell does not invalidate EVA texture");
  // 3) celda cercana: la ventana cambia ⇒ reconstruye exactamente una vez
  water.put(nearKey,9);draw();
  ckg220(art.evaUploads==2&&art.evaBuilds==2,"220 near water cell rebuilds EVA texture");
  draw();
  ckg220(art.evaUploads==2&&art.evaHits==4,"220 rebuilt texture then stable");
  water.cells.erase(nearKey);water.cells.erase(farKey);
  // 4) la lava cercana también invalida (sin umbral frost)
  const uint64_t baseHot=vy::ambientWindow(jr(x-42*scale),jr(y-73*scale),std::max(1,jr(88*scale)),std::max(1,jr(100*scale)),cx,cy,1,&water,&lava);
  int nearHot=-1;
  for(int k=0;k<w.cols*w.rows;++k){lava.put(k,4);
   bool changed=vy::ambientWindow(jr(x-42*scale),jr(y-73*scale),std::max(1,jr(88*scale)),std::max(1,jr(100*scale)),cx,cy,1,&water,&lava)!=baseHot;
   lava.cells.erase(k);if(changed){nearHot=k;break;}}
  if(nearHot>=0){lava.put(nearHot,4);draw();ckg220(art.evaUploads==3,"220 near lava cell rebuilds EVA texture");lava.cells.erase(nearHot);}
  draw(); // vuelve a la base: otra subida legítima
  ckg220(art.evaUploads>=4,"220 ambient return to baseline rebuilds EVA texture");
  // 5) marcas: mismo paint local ⇒ hit; desplazamiento fraccionario distinto ⇒ rebuild
  scorch::Marks marks;marks.p.fill(scorch::SOOT);
  auto drawMarks=[&](double px){ink.begin(window);glClearColor(0,0,0,0);glClear(GL_COLOR_BUFFER_BIT);
   art.drawEva(pose,px,y,ink,scale,&water,cx,cy,&lava,&marks,nullptr);ink.end();};
  const uint64_t upPre=art.evaUploads;
  drawMarks(x);ckg220(art.evaUploads==upPre+1,"220 marks first draw rebuilds");
  drawMarks(x);ckg220(art.evaUploads==upPre+1,"220 identical marks+offset reuse texture");
  drawMarks(x+.5);ckg220(art.evaUploads==upPre+2,"220 shifted local paint offset rebuilds texture");
  // 6) destroy(): la recreación GL fuerza re-subida completa aunque no cambie nada
  GLuint texture=art.evaTexture;(void)texture;
  art.destroy(ink);
  ckg220(!art.evaTexture&&!art.haveEva,"220 destroy releases EVA GL state");
  ckg220(art.evaUploads==0,"220 destroy resets evaUploads counter");
  draw();ckg220(art.evaUploads==1,"220 post-destroy redraw rebuilds texture");
  // 7) herramienta: misma semántica, sin marks
  auto drawTool=[&](){ink.begin(window);glClearColor(0,0,0,0);glClear(GL_COLOR_BUFFER_BIT);
   art.drawTool(pose,x,y,pose.time,ink,&water,cx,cy,nullptr,nullptr);ink.end();};
  const uint64_t toolPre=art.toolUploads;
  drawTool();ckg220(art.toolUploads==toolPre+1,"220 first tool draw uploads once");
  drawTool();drawTool();ckg220(art.toolUploads==toolPre+1&&art.toolHits>=2,"220 unchanged tool reuses texture despite live flow");
  water.put(farKey,7);drawTool(); // farKey es lejano para la EVA; puede no serlo para la herramienta
  water.cells.erase(farKey);
  drawTool(); // re-sincroniza la firma almacenada con flujos vacíos antes del sondeo
  const uint64_t toolMid=art.toolUploads;
  // buscar celdas cercanas/lejanas para la geometría real de la herramienta
  const auto &frame=tool::get(pose.tool,pose.time);(void)frame;
  auto grip=eva::grip(pose,x,y);const double gx=jr(grip[0]),gy=jr(grip[1]);const int f=pose.direction;
  const double tl=gx-f*24,tt=gy-26;const uint64_t tbase=vy::ambientWindow(tl,tt,54,52,cx,cy,f,&water,&lava);
  int tNear=-1,tFar=-1;
  for(int row=0;row<w.rows&&(tNear<0||tFar<0);++row)for(int col=0;col<w.cols;++col){
   if(tNear>=0&&tFar>=0)break;
   water.put(row*w.cols+col,6);
   bool changed=vy::ambientWindow(tl,tt,54,52,cx,cy,f,&water,&lava)!=tbase;
   water.cells.erase(row*w.cols+col);
   if(changed){if(tNear<0)tNear=row*w.cols+col;}else if(tFar<0)tFar=row*w.cols+col;
  }
  ckg220(tNear>=0&&tFar>=0,"220 tool probe finds near/far cells");
  water.put(tFar,5);drawTool();ckg220(art.toolUploads==toolMid,"220 far water cell does not invalidate tool texture");water.cells.erase(tFar);
  water.put(tNear,8);drawTool();ckg220(art.toolUploads==toolMid+1,"220 near water cell rebuilds tool texture");water.cells.erase(tNear);
  // 8) destroy() también invalida la herramienta (destroy() resetea toolUploads a 0)
  GLuint ttex=art.toolTexture;(void)ttex;art.destroy(ink);
  ckg220(!art.toolTexture&&art.toolUploads==0,"220 destroy releases tool GL state");
  drawTool();ckg220(art.toolUploads==1,"220 post-destroy tool redraw rebuilds texture");
  ckg220(glGetError()==GL_NO_ERROR,"220 no GL errors");
  SDL_GL_DeleteContext(ctx);ctx=nullptr;SDL_DestroyWindow(window);window=nullptr;SDL_Quit();
  std::cout<<"EVA220_SDL_PASS checks="<<checks220g<<"\n";
  return 0;
 }catch(const std::exception&e){
  std::cerr<<"EVA220_SDL_FAIL "<<e.what()<<'\n';
  if(ctx)SDL_GL_DeleteContext(ctx);if(window)SDL_DestroyWindow(window);SDL_Quit();return 1;
 }
}
