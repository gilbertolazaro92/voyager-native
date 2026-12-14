// Compiled after literal console182 test (entry renamed) and ReferenceHost194.
#include <chrono>
static std::vector<uint8_t> pixels194(){glFinish();int w,h;SDL_GL_GetDrawableSize(win82,&w,&h);std::vector<uint8_t>p(size_t(w)*h*4);glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,p.data());ck(glGetError()==GL_NO_ERROR,"194 GL0 framebuffer");return p;}
static void difference194(const std::vector<uint8_t>&a,const std::vector<uint8_t>&b,const std::string&label){size_t n=0;int worst=0;for(size_t i=0;i<a.size();++i)if(a[i]!=b[i]){++n;worst=std::max(worst,std::abs(int(a[i])-b[i]));}if(n){std::cout<<"DIFF194 "<<label<<" bytes="<<n<<" worst="<<worst<<'\n';int w,h;SDL_GL_GetDrawableSize(win82,&w,&h);int seen=0;for(size_t i=0;i<a.size()&&seen<24;i+=4)if(!std::equal(a.begin()+i,a.begin()+i+4,b.begin()+i)){std::cout<<"PIX "<<(i/4)%w<<","<<h-1-int((i/4)/w)<<" old="<<int(a[i])<<","<<int(a[i+1])<<","<<int(a[i+2])<<" new="<<int(b[i])<<","<<int(b[i+1])<<","<<int(b[i+2])<<"\n";++seen;}}ck(a==b,"194 full framebuffer identical to193");}
static void primitives194(){
 using Batch=expedition::JourneyRectBatchGL;
 int ww,hh;SDL_GL_GetDrawableSize(win82,&ww,&hh);glViewport(0,0,ww,hh);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,ww,hh,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 glDisable(GL_DEPTH_TEST);glDisable(GL_TEXTURE_2D);glDisable(GL_SCISSOR_TEST);
 auto setup=[&](){glClearColor(.11f,.19f,.27f,.37f);glClear(GL_COLOR_BUFFER_BIT);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glShadeModel(GL_SMOOTH);glColor4ub(1,2,3,4);};
 auto immediate=[](double x,double y,double w,double h,uint32_t c){glColor4ub(c>>24,(c>>16)&255,(c>>8)&255,c&255);glBegin(GL_QUADS);glVertex2d(x,y);glVertex2d(x+w,y);glVertex2d(x+w,y+h);glVertex2d(x,y+h);glEnd();};
 // Different fractional coordinates, overlap, zero alpha, repeated capacity flushes.
 for(int k=0;k<8;++k){
  double l=11.+k*.137,t=15.+k*.273,r=ww-19.177,b=hh-23.741;
  const GLdouble planes[4][4]={{1,0,0,-l},{-1,0,0,r},{0,1,0,-t},{0,-1,0,b}};
  for(int n=0;n<4;++n){glClipPlane(GL_CLIP_PLANE0+n,planes[n]);glEnable(GL_CLIP_PLANE0+n);}
  auto geometry=[&](auto rect){for(int n=0;n<8250;++n){uint32_t a=n<8200?255:std::array<uint32_t,5>{0,1,127,254,255}[n%5];uint32_t c=(uint32_t(n*11817)&0xffffff00u)|a;rect((n*31)%(ww+80)-30.+k*.17,(n*17)%(hh+80)-30.+k*.23,3.7+n%17,2.3+n%13,c);}rect(-300.,-300.,2.,2.,0x194a7d00u);};
  setup();geometry(immediate);auto old=pixels194();GLfloat oldColor[4];glGetFloatv(GL_CURRENT_COLOR,oldColor);
  GLfloat guard[16]{};
  glVertexPointer(2,GL_FLOAT,0,guard);glColorPointer(4,GL_FLOAT,0,guard);glNormalPointer(GL_FLOAT,0,guard);
  if(k%2){glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_COLOR_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);glClientActiveTexture(GL_TEXTURE1);glTexCoordPointer(2,GL_FLOAT,0,guard);glEnableClientState(GL_TEXTURE_COORD_ARRAY);}
  else{glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glClientActiveTexture(GL_TEXTURE0);}
  Batch batch;batch.bounds(l,t,r,b);setup();batch.begin();geometry([&](double x,double y,double w,double h,uint32_t c){batch.rect(x,y,x+w,y+h,c);});batch.end();auto now=pixels194();difference194(old,now,"primitive-fraction-alpha-cap");
  GLint shade;glGetIntegerv(GL_SHADE_MODEL,&shade);ck(shade==GL_SMOOTH&&glIsEnabled(GL_BLEND),"194 restores shade/blend");
  GLfloat color[4];glGetFloatv(GL_CURRENT_COLOR,color);ck(std::equal(color,color+4,oldColor),"194 restores last current color even clipped alpha zero");
  ck(bool(glIsEnabled(GL_VERTEX_ARRAY))==bool(k%2)&&bool(glIsEnabled(GL_COLOR_ARRAY))==bool(k%2)&&bool(glIsEnabled(GL_NORMAL_ARRAY))==bool(k%2),"194 restores inherited client array enables");
  void*pointer=nullptr;glGetPointerv(GL_VERTEX_ARRAY_POINTER,&pointer);ck(pointer==guard,"194 restores client vertex pointer");glGetPointerv(GL_COLOR_ARRAY_POINTER,&pointer);ck(pointer==guard,"194 restores client color pointer");
  GLint active;glGetIntegerv(GL_CLIENT_ACTIVE_TEXTURE,&active);ck(active==(k%2?GL_TEXTURE1:GL_TEXTURE0),"194 restores client texture unit");if(k%2)ck(glIsEnabled(GL_TEXTURE_COORD_ARRAY),"194 restores secondary texture array");for(int n=0;n<4;++n)ck(glIsEnabled(GL_CLIP_PLANE0+n),"194 restores clip planes");
 }
 glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glClientActiveTexture(GL_TEXTURE1);glDisableClientState(GL_TEXTURE_COORD_ARRAY);glClientActiveTexture(GL_TEXTURE0);glDisableClientState(GL_TEXTURE_COORD_ARRAY);
 for(int n=0;n<4;++n)glDisable(GL_CLIP_PLANE0+n);
 // Unmodified sprite path: independent spans oracle, including rotated alpha.
 Rng random(194);for(int k=0;k<24;++k){Raster raw(37,29);for(size_t p=0;p<raw.data.size();p+=4){uint32_t n=uint32_t(random.next()*4294967296.);raw.data[p]=uint8_t((n%4)*61);raw.data[p+1]=uint8_t((n%3)*71);raw.data[p+2]=uint8_t((n%5)*43);raw.data[p+3]=std::array<uint8_t,5>{0,1,127,254,255}[n%5];size_t row=p/(37*4),col=(p/4)%37;if(row%3)std::copy_n(raw.data.data()+p-37*4,4,raw.data.data()+p);else if(col%2)std::copy_n(raw.data.data()+p-4,4,raw.data.data()+p);}expedition::JourneyVisual::Sprite sprite;sprite.set(std::move(raw));double x=29.5+k*.131,y=41.125+k*.17,scale=std::array<double,6>{.6666667,1.,1.4243323442,2.,.9495548961,3.125}[k%6];auto transform=[&](){glPushMatrix();if(k>=12){glTranslated(x,y,0);glRotated((k-18)*7.13,0,0,1);glTranslated(-x,-y,0);}};setup();transform();for(const auto&s:sprite.spans)immediate(x+s.x*scale,y+s.y*scale,s.w*scale,scale,s.rgba);glPopMatrix();auto old=pixels194();setup();transform();sprite.draw(immediate,x,y,scale);glPopMatrix();difference194(old,pixels194(),"unchanged-original-sprite-path-including-rotations");}
 glDisable(GL_BLEND);ck(glGetError()==GL_NO_ERROR,"194 microcases GL0");
}
template<class Old,class New>static std::pair<double,double> paired194(Old old,New current,int count){
 using Clock=std::chrono::steady_clock;std::array<double,5>a{},b{};
 auto measure=[&](auto draw){auto start=Clock::now();for(int n=0;n<count;++n){draw();glFinish();}return std::chrono::duration<double,std::milli>(Clock::now()-start).count()/count;};
 for(int r=0;r<5;++r){if(r%2){b[r]=measure(current);a[r]=measure(old);}else{a[r]=measure(old);b[r]=measure(current);}}
 std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());return {a[2],b[2]};
}
static void terrainCases194(){
 int ww,hh;SDL_GL_GetDrawableSize(win82,&ww,&hh);glViewport(0,0,ww,hh);glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,ww,hh,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 glDisable(GL_DEPTH_TEST);glDisable(GL_SCISSOR_TEST);glActiveTexture(GL_TEXTURE0);
 const GLdouble planes[4][4]={{1,0,0,-13.25},{-1,0,0,double(ww)-17.75},{0,1,0,-19.125},{0,-1,0,double(hh)-23.375}};
 for(int n=0;n<4;++n){glClipPlane(GL_CLIP_PLANE0+n,planes[n]);glEnable(GL_CLIP_PLANE0+n);}
 expedition::JourneyTerrainGL current;expedition::ReferenceTerrain194 reference;
 auto setup=[](){glClearColor(.17f,.23f,.31f,.41f);glClear(GL_COLOR_BUFFER_BIT);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glShadeModel(GL_SMOOTH);};
 int cases=0;uint64_t finalQuads=0;bool full=false;
 for(int world=0;world<4;++world){Config config;config.seed=world==1?54321:12345+world;config.planetType=world==0?"normal":world==1?"garden":world==2?"scorched":"frozen";auto s=surface::State::open(surface::freshNative(config));
  for(int pass=0;pass<18;++pass){
   double cx=pass<3?0:pass%3==0?-700.:pass%3==1?s.world.width()-320.:pass*487.;double cy=pass<3?s.world.surface[0]-240:pass<10?s.world.surface[0]+(pass-3)*192:pass%2?s.world.height()-130:-1000.;
   if(pass==9){int col=int(wrap(cx,s.world.width())/16),row=int(std::clamp((cy+64)/16,0.,double(s.world.rows-4)));for(int dy=0;dy<4;++dy)for(int dx=0;dx<4;++dx){auto&tile=s.world.tiles[size_t(row+dy)*s.world.cols+(col+dx)%s.world.cols];tile=tile?0:1;}}
   const double scale=std::array<double,6>{1.,960./674.,640./674.,1.071234,2.,.75}[pass%6];int quality=pass%6;GLint env=pass==15?GL_ADD:pass==16?GL_DECAL:pass==17?GL_REPLACE:GL_MODULATE;glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,env);
   GLfloat guard[16]{};glVertexPointer(2,GL_FLOAT,0,guard);glColorPointer(4,GL_FLOAT,0,guard);glNormalPointer(GL_FLOAT,0,guard);glClientActiveTexture(GL_TEXTURE1);glTexCoordPointer(2,GL_FLOAT,0,guard);
   for(auto state:{GL_VERTEX_ARRAY,GL_COLOR_ARRAY,GL_NORMAL_ARRAY,GL_TEXTURE_COORD_ARRAY}){if(pass%2)glEnableClientState(state);else glDisableClientState(state);}glClientActiveTexture(GL_TEXTURE0);glTexCoordPointer(2,GL_FLOAT,0,guard);glEnableClientState(GL_TEXTURE_COORD_ARRAY);glClientActiveTexture(GL_TEXTURE1);
   auto draw=[&](auto&terrain){setup();terrain.draw(s.world,s.crust,s.vegetation->nativeBiomes,cx,cy,quality,31.125+pass*.137,27.375+pass*.231,scale);};
   draw(reference);auto before=pixels194();GLdouble oldCoord[4];glGetDoublev(GL_CURRENT_TEXTURE_COORDS,oldCoord);draw(current);difference194(before,pixels194(),"terrain-cold-warm-seam-depth-edit-quality-fraction");++cases;
   ck(current.stats().uploads==reference.stats().uploads,"194 atlas updates/order/revisions same as193");full=full||current.cacheStats().pages==128;ck(current.cacheStats().pages<=128&&!current.cacheStats().borrowed,"194 bounded atlas and no retained world borrow");
   GLint shade=0,mode=0,unit=0;glGetIntegerv(GL_SHADE_MODEL,&shade);glGetTexEnviv(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,&mode);glGetIntegerv(GL_CLIENT_ACTIVE_TEXTURE,&unit);ck(shade==GL_SMOOTH&&mode==env&&unit==GL_TEXTURE1,"194 restores shade texture environment and client unit");
   GLdouble coord[4];glGetDoublev(GL_CURRENT_TEXTURE_COORDS,coord);ck(std::equal(coord,coord+4,oldCoord),"194 preserves last immediate texture coordinate");void*pointer=nullptr;glGetPointerv(GL_VERTEX_ARRAY_POINTER,&pointer);ck(pointer==guard&&bool(glIsEnabled(GL_VERTEX_ARRAY))==bool(pass%2)&&bool(glIsEnabled(GL_COLOR_ARRAY))==bool(pass%2)&&bool(glIsEnabled(GL_NORMAL_ARRAY))==bool(pass%2),"194 restores inherited array pointers/enables");ck(glIsEnabled(GL_BLEND)&&!glIsEnabled(GL_TEXTURE_2D),"194 retains old blend/texture exit state");
   if(pass==0){auto a=current.stats();draw(current);auto b=current.stats();uint64_t quads=b.quads-a.quads,draws=b.draws-a.draws;ck(b.uploads==a.uploads&&quads>1&&draws==(quads+127)/128,"194 hot terrain one bounded batch, no reupload");finalQuads=quads;difference194(before,pixels194(),"terrain-second-hot-exact");++cases;
    if(world==0){auto times=paired194([&](){draw(reference);},[&](){draw(current);},12);std::cout<<"TERRAIN194_ISOLATED_BENCH old193_ms="<<times.first<<" new194_ms="<<times.second<<" warm_old_calls="<<quads<<" warm_new_calls="<<draws<<" alternating_median5=true\n";}
   }
  }
 }
 ck(full,"194 corpus really fills and reuses bounded atlas slots");
 for(int n=0;n<4;++n)glDisable(GL_CLIP_PLANE0+n);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);glClientActiveTexture(GL_TEXTURE1);glDisableClientState(GL_TEXTURE_COORD_ARRAY);glClientActiveTexture(GL_TEXTURE0);glDisableClientState(GL_TEXTURE_COORD_ARRAY);glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glDisable(GL_BLEND);
 std::cout<<"TERRAIN194_MICRO_PASS differential_frames="<<cases<<" warm_last_quads="<<finalQuads<<" GL_ERRORS="<<glGetError()<<'\n';
}

int main(int argc,char**argv){SDL_GLContext gl=nullptr;try{
 ck(argc>=3,"194 fresh scratch + reference include required");auto root=fs::absolute(argv[1]);ck(fs::create_directory(root),"194 fresh evidence");bool smoke=argc>3;setenv("XDG_CONFIG_HOME",(root/"config").c_str(),1);setenv("XDG_DATA_HOME",(root/"data").c_str(),1);
 ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"194 SDL");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Renderer194 comparison",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);gl=SDL_GL_CreateContext(win82);ck(gl,"194 GL14");SDL_GL_SetSwapInterval(0);
 if(!smoke){primitives194();terrainCases194();}
 expedition::JourneyAudio::Options sound;sound.enabled=false;int frames=0;
 for(int kind=0;kind<(smoke?1:11);++kind){
  Config config;config.seed=kind==1?54321:12345;config.planetType=kind==1?"garden":kind==2?"scorched":"normal";
  auto native=kind==0?surface::FreshOrigin{12345,""}.native():surface::freshNative(config);auto j=kind<3?J88::openInitialSurface(native):fixture182(kind-3);auto dir=root/("world"+std::to_string(kind));save182(dir,*j);auto raw=expedition::JourneyArchive::encode(*j);auto disk=disk88(dir/"journey.vyjourney");
  auto newScene=Scene82::resume(dir.string()),oldScene=Scene82::resume(dir.string());auto*ns=newScene.get();auto*os=oldScene.get();Host82 h(win82,std::move(newScene),sound,mixDefaults,1);expedition::ReferenceHost194 ref(win82,std::move(oldScene),sound,mixDefaults,1);
  for(auto size:std::vector<std::pair<int,int>>{{960,540},{640,480},{1024,600}}){SDL_SetWindowSize(win82,size.first,size.second);SDL_PumpEvents();ns->resize(size.first,size.second);os->resize(size.first,size.second);
   for(bool pause:{false,true}){ns->pause(pause);os->pause(pause);for(int pass=0;pass<2;++pass){ref.draw();auto before=pixels194();h.draw();auto after=pixels194();difference194(before,after,std::to_string(kind)+"-"+std::to_string(size.first)+"-"+std::to_string(pause));++frames;}}
  }
  ck(bytes82(h)==raw&&disk88(dir/"journey.vyjourney")==disk,"194 drawing/resize/pause preserves model and disk");auto stats=h.renderStats193();ck(stats.batches>0&&stats.quads>0,"194 real renderer uses optimized array path");
  if(kind==0&&!smoke){SDL_SetWindowSize(win82,960,540);SDL_PumpEvents();ns->resize(960,540);os->resize(960,540);ns->pause(false);os->pause(false);for(int n=0;n<8;++n){ref.draw();h.draw();}glFinish();auto times=paired194([&](){ref.draw();},[&](){h.draw();},12);double oldMs=times.first,newMs=times.second;auto hot=h.renderStats193();std::cout<<"RENDER194_BENCH renderer="<<glGetString(GL_RENDERER)<<" reference193_ms="<<oldMs<<" current194_ms="<<newMs<<" ratio="<<oldMs/newMs<<" batches="<<hot.batches<<" quads="<<hot.quads<<'\n';}
 }
 SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();auto own=checks;
 std::string dest=(root/"reg182").string();char*args[]={argv[0],dest.data(),argv[2]};checks=0;ck(console182_regression194(smoke?3:2,args)==0,"194 original182 save/load/route/input regression");checks=own;
 std::cout<<(smoke?"RENDER194_SMOKE_CASES_PASS":"RENDER194_SDL_PASS")<<" checks="<<checks<<" differential_frames="<<frames<<" GL_ERRORS=0\n";return 0;
 }catch(const std::exception&e){std::cerr<<"RENDER194_SDL_FAIL "<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
